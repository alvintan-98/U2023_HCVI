//-----------------------------------------------------------------------------
// HSI2xBUTLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the Helios drivers.
// Requires a uno file with Two multilane ports, port1 and port2.
//  Multi-site is used to expand the pins utilized. 
//
//  Test utilizes PinGroups: 
//     port1_TX, port1_TXp, port1_TXn, port1_RXp, port1_RXn
//     port2_TX, port2_TXp, port2_TXn, port2_RXp, port2_RXn
//     All_TX, All_TXp, All_TXn, All_RX, All_RXp, All_RXn, All_port1, All_port2
// 
// dvmPin is a shared pin connecting to Slot208.DMM_1
// SysTrigTx is a shared pin connecting to SYSTRIGOUT_1
// SysTrigRx is a shared pin connecting to SYSTRIGOUT_2
// SysTrigBoth is a shared pin connecting to SYSTRIGOUT_3
// 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <Unison.h>
#include <PinSupport.h>
#include <Device.hxx>
#include <TestProg.hxx>

#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"

#include "cosmlib/numeric/EngValue.h"
#include "config/phx_hsi1x/HeliosGlobals.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SitelessHwResource.h"
#include "testerbus/manager/TesterBusIf.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/i2c/I2cGpio.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoard.h"
#include <iomanip>
//#include <boost/lexical_cast.hpp>
#include "testerbus/manager/ThreadInfo.h"
#include "../../../../vi/hsi2x_ppmu/hsi2x_ppmu.h"

// For registers.
#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"

using namespace UTL;
using namespace LTXC;
using namespace LTXC::PHX_HSI2x::SEG1::HS2;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace Cosmos;
using namespace std;

using Helios::SV3DResourceConverter;

namespace { // LoadBoard functions
  static bool IsSim () {
    static bool is_sim = UTL_DRIVER_MANAGER::GetDriverManager() -> isSimulator();
    return is_sim;
  }

  inline unsigned int encodeDAC(double dac_value, double dac_lsb) {
    return (round(dac_value / dac_lsb));
  }

  ////////////////////////////////////////////////////////////////////////////////
  //
  bool findSubstr(const char *s1, const char* s2)
  {
    if ((s1 != 0) && (s2 != 0))
      while (*s1 != 0) {
        const char *p1(s1++), *p2(s2);
        while(true) {
          char c1(tolower(*p1++)), c2(tolower(*p2++)); 
          if (c1 == c2) {
            if (c1 == 0) return true; // Found end of match
              continue;
          }
          if (!c1 || !c2) break; // Check next substring
        }
      }
    return false;
  }

  bool checkForMainStreet(Core::HWContext &hwc)
  {
    static int cFlag(-1);
    if (cFlag >= 0) return cFlag;

    cFlag = 0;
    Core::Resource lbrds("LoadBoard");
    if (lbrds.empty())
      std::cout<<" No Loadboard detected"<<std::endl;
    else
      for(Core::SlotRsrcIter sItr(lbrds); !sItr.atEnd(); ++sItr) {
        sItr.getInstrument().displayConfig(hwc, std::cout);
        if (findSubstr(sItr.getInstrument().getName().c_str(), "mainstreet"))
          cFlag = 1;
      }
    return cFlag;
  }

  // If pattern name contains "_INV" or "ALL_ZERO" or "28.5" 
  // Then use getLdbrdInvert(false).
  // Otherwise use getLdbrdInvert(true).
   
  const Cosmos::ArrayOfInt *normLbrdSetup() {
    Cosmos::ArrayOfInt *arr(new Cosmos::ArrayOfInt(4));
    (*arr)[0] = 0x00010101;
    (*arr)[1] = 0x01010101;
    (*arr)[2] = 0x01010101;
    (*arr)[3] = 0x01010101;
    return arr;
  }
  const Cosmos::ArrayOfInt *prbsLbrdSetup() {
    Cosmos::ArrayOfInt *arr(new Cosmos::ArrayOfInt(4));
    (*arr)[0] = 0x01000000;
    (*arr)[1] = 0x00000000;
    (*arr)[2] = 0x00000000;
    (*arr)[3] = 0x00000000;
    return arr;
  }
  const Cosmos::ArrayOfInt &getLbrdInvert(bool txPrbs) {
    if (txPrbs) {
      static const Cosmos::ArrayOfInt *prbsArr(prbsLbrdSetup());
      return *prbsArr;
    }
    static const Cosmos::ArrayOfInt *normArr(normLbrdSetup());
    return *normArr;
  }

  Core::I2C_Bus *getConnectCheckFingerBoard(Core::HWContext &hwc, int slot)
  {
    typedef std::map<int, Core::I2C_Bus*> I2C_Map;
    static I2C_Map fbMap; // Map is static so we only look up each slot 1 time.
    I2C_Map::iterator mItr(fbMap.find(slot));
    if (mItr != fbMap.end())
      return mItr->second; // Slot known, return prior lookup (possibly 0).
      
    Core::I2C_Bus *ibus(0);
    Core::SitelessHwResource mRsrc_dmdx(Core::Resource("PHX_MAINSTREET"));
    Core::SitelessHwResource mRsrc_dxv(Core::Resource("PHX_MAINSTREET_VTAP5"));
    Core::SitelessHwResource mRsrc;
    if (mRsrc_dmdx.any()) {
      std::cout << "PHX_MAINSTREET found!!!" << std::endl;
      mRsrc = mRsrc_dmdx;
    }
    else if (mRsrc_dxv.any()) {
      std::cout << "PHX_MAINSTREET_VTAP5 found!!!" << std::endl;
      mRsrc = mRsrc_dxv;
    }
    if (mRsrc.any()) {
      Core::HWContext::ResourcePusher p1(hwc, mRsrc); // Trigger mainstreet to power on (if needed).
      mRsrc.getFirstResourceItem().getInstrument().fullReset(hwc);
    }
    for(Core::SlotRsrcIter sItr(mRsrc); !sItr.atEnd(); ++sItr) {
      CommonSys::LoadBoard *mInstr = dynamic_cast<CommonSys::LoadBoard*>(&sItr.getInstrument());
      if (mInstr && (mInstr->getHwInterface().getProvider().getSlotId()/32 == slot/32)) {
        std::stringstream sName;
        sName<<"Slot"<<slot;
        Core::InstrumentModule *fbMod(mInstr->findModule("Finger"+sName.str()));
        if (fbMod && (fbMod->getId().partNum() == "974-1721")) {
          std::cout << "Finger card 947-1721 found!!!" << std::endl;
          ibus = mInstr->getBus().findI2cBus(sName.str());
          if (ibus) {
            Core::I2C_Gpio(*ibus, 48).setGpio(hwc, 0x24); // Set to default TxRx# loopback.
            Core::I2C_Gpio(*ibus, 54).setGpio(hwc, 0x24); // Set to default TxRx# loopback.
          }
        }
        break;
      }
    }
    fbMap[slot] = ibus; // Insert in table so we do not try again.
    return ibus;
  }

  void setupLbrdInvert(Core::HWContext &hwc, const Core::Resource &rsrc, bool doInv)
  {
    Core::Register &reg(hwc.getRegister());
    SV3DResourceConverter allLanes(rsrc);
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
      Core::I2C_Bus *fbI2c(getConnectCheckFingerBoard(hwc, segLaneItr.getSlotId()));
      if (!fbI2c && !IsSim()) { // Old style fingerboard.
        std::cout << "Old style Finger card found!!! - Manually set Tx invert to match screwed up loadboard" << std::endl;
        reg.setResource(*segLaneItr); // Manually set Tx invert to match screwed up loadboard after SERDES.Start(TX)
        reg.dmaWrite(HELIOS::SV3D::TX_POL_INV, getLbrdInvert(doInv));
      }
    }
  }
} // LoadBoard functions

namespace {
  enum TXSeqMode {
    TXStartSeq,
    TXNoActionSeq,
    TXStopSeq,
    TXStartStopSeq
  };

  static const char * GetReadStatusName(SerdesStatusS mode)
  {
    switch (mode)
    {
    case SERDES_STATUS_NO_ERROR:               return "SERDES_STATUS_NO_ERROR";
    case SERDES_STATUS_SIGNAL_DETECT:          return "SERDES_STATUS_SIGNAL_DETECT";
    case SERDES_STATUS_CLOCK_DATA_RECOVERY:    return "SERDES_STATUS_CLOCK_DATA_RECOVERY";
    case SERDES_STATUS_SYNC_KEY_TIMEOUT:       return "SERDES_STATUS_SYNC_KEY_TIMEOUT";
    case SERDES_STATUS_MATCH_KEY_TIMEOUT:      return "SERDES_STATUS_MATCH_KEY_TIMEOUT";
    case SERDES_STATUS_ACQUISITION_UNDERFLOW:  return "SERDES_STATUS_ACQUISITION_UNDERFLOW";
    case SERDES_STATUS_ACQUIRE_COUNT:          return "SERDES_STATUS_ACQUIRE_COUNT";
    case SERDES_STATUS_ALARM:                  return "SERDES_STATUS_ALARM";
    case SERDES_STATUS_MEMORY_INTERFACE:       return "SERDES_STATUS_MEMORY_INTERFACE";
    case SERDES_STATUS_TRACKING:               return "SERDES_STATUS_TRACKING";
    case SERDES_STATUS_PERIOD_LOCK:            return "SERDES_STATUS_PERIOD_LOCK";
    case SERDES_STATUS_COMPARE_FAILURES:       return "SERDES_STATUS_COMPARE_FAILURES";
    case SERDES_STATUS_COMPARE_OVERFLOW:       return "SERDES_STATUS_COMPARE_OVERFLOW";
    case SERDES_STATUS_IDLE:                   return "SERDES_STATUS_IDLE";
    case SERDES_STATUS_RUNNING:                return "SERDES_STATUS_RUNNING";
    case SERDES_STATUS_INFINITE_REPEAT:        return "SERDES_STATUS_INFINITE_REPEAT";
    case SERDES_STATUS_USER_KEEP_ALIVE:        return "SERDES_STATUS_USER_KEEP_ALIVE";
    case SERDES_STATUS_HOME_KEEP_ALIVE:        return "SERDES_STATUS_HOME_KEEP_ALIVE";
    default:                                   return "SERDES_STATUS_UNKOWN";
    }
  }
}

namespace { // Print funcitons
#if 0
  static void PrintFloatM1D (const FloatM1D& Values, const FloatM1D& Values_2, std::string  header = "")
  {
    std::cout << header << std::endl;
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
      for (int pinIndex = 0; pinIndex < Values.GetSize(); ++pinIndex)
        std::cout
          << "SITE = " << (*siter) << ", Pin = " << pinIndex 
          << ", Values = " << Values[(*siter)][pinIndex]
          << ", Values_2 = " << Values_2[(*siter)][pinIndex] 
          << ((Values[(*siter)][pinIndex] == Values_2[(*siter)][pinIndex]) ? " " : "   --- false" ) << std::endl;
  }
  static void PrintUnsignedM1D (const UnsignedM1D& Values, std::string  header = "")
  {
    std::cout << header << std::endl;
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
      std::cout << "SITE = " << (*siter) << ", Values =";
      const char *sep = " ";
      for (int pinIndex = 0; pinIndex < Values.GetSize(); ++pinIndex, sep = ", ")
        std::cout << sep << Values[(*siter)][pinIndex];
      std::cout << std::endl;
    }
  }

  static void PrintUnsignedM2D(
    PinML pins,
    const UnsignedM2D& Values,
    std::string  header = "",
    bool dlog= false,
    const Cosmos::BitMask &idMsk=Cosmos::BitMask::emptyMask())
  {
    int pid(0);
    if (dlog || idMsk.any()) std::cout << header << std::endl;
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr)
      for (int pIdx(0); pIdx < Values.GetSize(2); ++pIdx, ++pid) 
        if (dlog || idMsk[pid]) {
          std::cout << "SITE = " << (*sItr) << ", Pin["<< pIdx<<"] = " << pins[pIdx].GetChannelName(*sItr) << " = ";
          const char *sep = " ";
          for (int vIdx(0); vIdx < Values.GetSize(1); ++vIdx, sep = ", ")
            std::cout << sep << std::hex << "0x" << Values[(*sItr)][pIdx][vIdx];
          std::cout << std::endl;
        }
  }
#endif

  void printRdArrDec(const std::string &name, const Cosmos::ConstArrayOfInt &arr)
  {
    std::cout<<" RegData: "<<name;
    const char* sep =" = ";
    for(int i(0); i<arr.size(); ++i, sep=",")
      std::cout<<sep<<arr[i];
    std::cout<<std::dec<<std::endl;
  }
}

namespace { // EyeMeasure functions
#if 0
  static void PrintEyeMeasureResult (PinML pins, const UnsignedM2D& Values, std::string header = "")
  {
    int numPoints = Values.GetSize(1);
    int numPins = Values.GetSize(2);
     
    if ( ! (numPins == pins.GetNumPins()) ) {
      std::cout << "Error: Number of pins in PinML \"" << pins.GetNumPins() << "\" and Value size \"" << numPins << "\"don\'t match.  PrintEyeMeasureResult failed." << std::endl;
    }

    std::stringstream ss;
    ss << "=========================================================================================================\n";
    ss << header << ", Number of Test Points=" << numPoints << ", Number of Pins=" << numPins << "\n";
    ss << "=========================================================================================================";
    DLOG.Text(ss.str().c_str());

    std::string nullType("serdes_null");
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
      for (int pinIndex = 0; pinIndex < numPins; ++pinIndex)
      {
        std::string pinType(static_cast<const char*>( pins[pinIndex].GetPinType()));
        if (pinType.compare(nullType) != 0) {
          std::stringstream ss2;
          ss2 << "SITE = " << (*siter) << ", Pin = " << pins[pinIndex].GetName() << ", Channel = " << pins[pinIndex].GetChannelName(*siter);
          ss2 << ", FAILS: ";
          for (int ii = 0; ii < numPoints; ++ii)
          {
            ss2 << Values[(*siter)][pinIndex][ii] << ", ";
          }
          DLOG.Text(ss2.str().c_str());
        }
      }
    }

    std::stringstream ss3;
    ss3 << "=========================================================================================================\n";
    DLOG.Text(ss3.str().c_str());
  }
#endif

  static void PrintEyeMeasureResultWithStatus(
    PinML pins,
    const UnsignedM2D& Values,
    SerdesStatusM1D& Status,
    std::string header = "")
  {
    int numPoints = Values.GetSize(1);
    int numPins = Values.GetSize(2);
     
    if ( ! (numPins == pins.GetNumPins()) ) {
      std::cout << "Error: Number of pins in PinML \"" << pins.GetNumPins() << "\" and Value size \"" << numPins << "\"don\'t match.  PrintEyeMeasureResult failed." << std::endl;
    }

    std::stringstream ss;
    ss << "==================================================================================================================================================\n";
    ss << header << ", Number of Test Points=" << numPoints << ", Number of Pins=" << numPins << "\n";
    ss << "==================================================================================================================================================";
    DLOG.Text(ss.str().c_str());

    std::string nullType("serdes_null");
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
      for (int pinIndex = 0; pinIndex < numPins; ++pinIndex)
      {
        std::string pinType(static_cast<const char*>( pins[pinIndex].GetPinType()));
        if (pinType.compare(nullType) != 0) {
          std::stringstream ss2;
          ss2 << "Site = " << (*siter) << ", Pin = " << pins[pinIndex].GetName() << ", Channel = " << pins[pinIndex].GetChannelName(*siter); 
          ss2 << ", Fails = ";
          for (int ii = 0; ii < numPoints; ++ii)
          {
            ss2 << Values[(*siter)][pinIndex][ii] << ", ";
          }
          ss2 << "Status = " << GetReadStatusName(Status[(*siter)][pinIndex]);
          DLOG.Text(ss2.str().c_str());
        }
      }
    }

    std::stringstream ss3;
    ss3 << "==================================================================================================================================================\n";
    DLOG.Text(ss3.str().c_str());
  }

  enum ValidateEyeMeasMode {
    ValidateEyeMeasMode_AllPass,
    ValidateEyeMeasMode_AllFail,
    ValidateEyeMeasMode_FirstOrSecondPass,
    ValidateEyeMeasMode_FirstOrSecondFail
  };

  static const char * GetValidateEyeMeasModeName(ValidateEyeMeasMode mode)
  {
    switch (mode)
    {
    case ValidateEyeMeasMode_AllPass:           return "ValidateEyeMeasMode_AllPass";
    case ValidateEyeMeasMode_AllFail:           return "ValidateEyeMeasMode_AllFail";
    case ValidateEyeMeasMode_FirstOrSecondPass: return "ValidateEyeMeasMode_FirstOrSecondPass";
    case ValidateEyeMeasMode_FirstOrSecondFail: return "ValidateEyeMeasMode_FirstOrSecondFail";
    default:                                    return "ValidateEyeMeasMode_Unknown";
    }
  }


  static bool ValidateEyeMeasureResult(
    PinML pins,
    const UnsignedM2D& Values,
    ValidateEyeMeasMode validateMode = ValidateEyeMeasMode_FirstOrSecondPass)
  {
    int numPoints = Values.GetSize(1);
    int numPins = Values.GetSize(2);
     
    if ( !(numPins == pins.GetNumPins()) ||  (numPoints < 2) ) {
      std::cout << "numPins = " << numPins << ", " << pins.GetNumPins() << ", numPoints = " << numPoints << std::endl;
      return false;
    }   

    bool status(true);

    // Pass: At lease one of first 2 point for each pin should have 0 bit error count 
    std::string nullType("serdes_null");
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
      for (int pinIndex = 0; pinIndex < numPins; ++pinIndex)
      {
        std::string pinType(static_cast<const char*>( pins[pinIndex].GetPinType()));
        if (pinType.compare(nullType) != 0) {
          if (validateMode==ValidateEyeMeasMode_AllPass) {
            for (int npoint = 0; npoint < numPoints; ++npoint)
              if (Values[(*siter)][pinIndex][npoint] > 0)
                status = false;
          }
          else if (validateMode==ValidateEyeMeasMode_AllFail) {
            for (int npoint = 0; npoint < numPoints; ++npoint)
              if (Values[(*siter)][pinIndex][npoint] == 0)
                status = false;
          }
          else if (validateMode==ValidateEyeMeasMode_FirstOrSecondPass) {
            if ( (Values[(*siter)][pinIndex][0] > 0) && (Values[(*siter)][pinIndex][1] > 0) )
              status = false;
          }
          else if (validateMode==ValidateEyeMeasMode_FirstOrSecondFail) {
            if ( (Values[(*siter)][pinIndex][0] == 0) && (Values[(*siter)][pinIndex][1] == 0) )
              status = false;
          }
        }
      }       
    }
    return status;
  }
#if 0
  static bool Validate6PointEyeMeasureResult (PinML pins, UnsignedM2D& Values)
  {
    int numPoints = Values.GetSize(1);
    int numPins = Values.GetSize(2);
     
    if ( !(numPins == pins.GetNumPins()) ||  (numPoints < 6) ) {
      return false;
    }   

    // Pass: At lease one of (A,B) should have zero error count (Vswing = 800mV, 400mV swing on +ve and -ve)
    //       (C,E) should have greater than zero error count (Vod = 550mV)
    //       (D,F) should have greater than zero error count (Vod = -550mV)
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
      for (int pinIndex = 0; pinIndex < numPins; ++pinIndex)
      {
        if (pins[pinIndex].GetResourceInstance() != -1) { // Null Pin
          if (((Values[(*siter)][pinIndex][0] > 0) && (Values[(*siter)][pinIndex][1] > 0) ) ||
               (Values[(*siter)][pinIndex][2] == 0) || (Values[(*siter)][pinIndex][3] == 0) ||
               (Values[(*siter)][pinIndex][4] == 0) || (Values[(*siter)][pinIndex][5] == 0) ) {
            return false;
          }
        }
      }       
    }
    return true;
  }
#endif
}


//-----------------------------------------------------------------------------
// TESTS
//-----------------------------------------------------------------------------
TEST(Check_Resources)
{
  std::cout << std::endl << "----------------------------------------" << std::endl;
  std::cout              << "Testing Resources                       " << std::endl;
  std::cout              << "----------------------------------------" << std::endl;
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  checkForMainStreet(hwc); // Prints loadboard setup.

  OpVar op_var = OpVar::Find("En_CheckResourcesTest");
  if (op_var.Valid()) {
    const Expression expr = op_var.GetContent();
    if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
      cout << " ** Test is bypassed **" << endl;
      return;
    }
  }

  // Running on simulator with Helios instrument.
  UTL_RESOURCE_MANAGER *utlRMgr(UTL_RESOURCE_MANAGER::instance());
  int iDescriptorsCount = utlRMgr->GetDescriptorNum();
  std::cout << "  Resource Descriptors number is \t\t" << iDescriptorsCount << std::endl;
  UTL_RESOURCE_DESCRIPTOR *chkRDcr(NULL);
  for(int iDescIndex = 0; iDescIndex < iDescriptorsCount; ++iDescIndex) {
    UTL_RESOURCE_DESCRIPTOR *pTmpRDcr = utlRMgr->GetDescriptorByIndex(iDescIndex);
    if(pTmpRDcr && !strcmp(pTmpRDcr->GetResourceTypeName(), Helios::UTL_INSTR_NAME_HSI2x)) {
      chkRDcr = pTmpRDcr;
      break;
    }
  }
  CHECK(chkRDcr != 0);
  if (chkRDcr != 0) {
    std::cout << "  "<< Helios::UTL_INSTR_NAME_HSI2x << " Resource number = " << chkRDcr->GetResourceNum() << std::endl;
    std::cout << "     Lanes per board       = " << chkRDcr->GetNumChannelsPerBoard() << std::endl;
    std::cout << "     Resources per channel = " << chkRDcr->GetNumResourcesPerChannel() << std::endl;
    std::cout << "     First resource is     = " << chkRDcr->GetFirstResource() << std::endl;
    std::cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"
              << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    int NumInvalidChanneslPerBoard = 16;
    int num_fails = 0;
    int resNum = chkRDcr->GetResourceNum();
    int firstRes = chkRDcr->GetFirstResource();
    UTL_RESOURCE_MANAGER *utlRMgr(UTL_RESOURCE_MANAGER::instance());
    for(int Res = firstRes; Res < (resNum + firstRes); ++Res) {
      bool valid;
      int slot = -1;
      int lane = -1;
      utlRMgr->GetSlotAndChannel(Res, slot, lane);
      int instance = utlRMgr->GetInstance(Res);
      const char *rsrcName(utlRMgr->GetResourceName(Res));
      Core::Resource tbusRsrc(rsrcName, &valid);

      const Core::ResourceItem &rItem(tbusRsrc.getFirstResourceItem());
      const utl_PinSRec &pinSRec(utl_PinSRec::Lookup(rItem));
      if (slot     != pinSRec.GetBoardSlot())    valid = false;
      if (lane     != pinSRec.GetBoardChannel()) valid = false;
      if (instance != pinSRec.GetInstance())     valid = false;

      SV3DResourceConverter sv3dLane(tbusRsrc);

      std::cout <<"  " <<std::setw(20)<< rsrcName
                <<"  Slot=" << std::setw(2) << slot
                <<", Lane=" << std::setw(2) << lane
                <<", Instance=" << std::setw(3) <<instance
                <<", InstrRelId="<< std::setw(3) << pinSRec.GetTesterBusResourceItem().getInstrRelativeId()
                <<", Pgid=" << std::setw(5) << pinSRec.GetPgid()
                <<", HwType="<< std::setw(2) << pinSRec.GetHardwareType()
                <<", PinName="  << pinSRec.GetPinName()
                <<", TesterBus:RItem="  << rItem.getName()
                <<", TesterBus:Rsrc= "<< tbusRsrc
                <<", SV3DLane=" << sv3dLane;    

      if (!valid) {
        ++num_fails;
        std::cout << " **NotValid";
      }
      std::cout << std::endl;
    }
    CHECK(num_fails== ( NumInvalidChanneslPerBoard * (chkRDcr->GetResourceNum()/(chkRDcr->GetNumChannelsPerBoard()*chkRDcr->GetNumResourcesPerChannel()))  )   );
    std::cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"
      << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
  }
}

TEST(HWRegAccess)
{
  std::cout << std::endl << "----------------------------------------" << std::endl;
  std::cout              << "Performing HW RegAccess Test            " << std::endl;
  std::cout              << "----------------------------------------" << std::endl;

  OpVar op_var = OpVar::Find("En_HWRegAccessTest");
  if (op_var.Valid()) {
    const Expression expr = op_var.GetContent();
    if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
      cout << " ** Test is bypassed **" << endl;
      return;
    }
  }

  //CHECK(PrepSyncTable("MySyncTable"));

  PinML pins = "AllPins";
  CHECK(pins.Valid());

  Core::Resource allPinsRsrc("HSI2x");
  CHECK(!allPinsRsrc.empty());
    
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  int preFlg(reg.isTracingOn(0xff));
  reg.enableTracing(0xff);

  Sites origSites(ActiveSites);
  //SERDES.StopAll(); // Return all pins to home-keepalive (Zero pattern: TXp=0, TXn=1)

  //SERDES.SetVil (pins, 8.5e9); // Set 8.5GHz
  //SERDES.SetVih (pins, 0.53);  // Set all pins to 530mv swing
  SERDES.Connect(pins, SERDES_DCL_TO_DUT);
  //SERDES.SetJitterWaveform (pins, SERDES_JT_SINE_WAVE);
  SERDES.SetJitterAmplitude(pins, 0.24);
  SERDES.SetJitterFrequency(pins, 25.8e5);

  //SERDES.Start(xxx, yyy); // Trigger start to assure HW is loaded.
  RunTime.SetActiveSites(SITE_2+SITE_5+SITE_8+SITE_9+SITE_10+SITE_14);
  SERDES.SetJitterAmplitude(pins, 0.45);
  SERDES.SetJitterFrequency(pins, 23.1e4);

  RunTime.SetActiveSites(SITE_1+SITE_6+SITE_11);
  SERDES.SetJitterAmplitude(pins, 0.114);
  SERDES.SetJitterFrequency(pins, 42.1e6);

  RunTime.SetActiveSites(origSites); // Set back to all sites 
  Cosmos::ArrayOfInt rdArr(16); // 16 lanes per segment.
  SV3DResourceConverter allLanes(allPinsRsrc);
  for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
    reg.setResource(*segLaneItr); // Read all lanes for each segment.
    reg.dmaRead(HELIOS::SV3D::TX_JT_AMP,  rdArr);
    printRdArrDec(segLaneItr.getRegisterBus().getName()+"-JitAmpl", rdArr);
  }
  for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
    reg.setResource(*segLaneItr); // Read all lanes for each segment.
    reg.dmaRead(HELIOS::SV3D::TX_JT_FREQ, rdArr);
    printRdArrDec(segLaneItr.getRegisterBus().getName()+"-JitFreq", rdArr);
  }

  if (!preFlg)
    reg.disableTracing(0xff);
}

//----------------------------------------------------------------------------

namespace { // Status funcitons

  static bool CheckReadStatus (PinML pins, SerdesStatusM1D actual_values, SerdesStatusM1D expected_values) {
    bool ret = true;
    if (actual_values != expected_values) {
      ret = false;
      char buff[1024];
      for (int ii=0; ii<pins.GetNumPins(); ii++) {
        SiteIter site_iter = ActiveSites.Begin();
        for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
          if (actual_values[site_iter.GetValue()][ii] != expected_values[site_iter.GetValue()][ii])
            sprintf (buff, "*ERROR*");
          else {
            sprintf (buff, "       ");
          }
          fprintf (stdout, "%s readStatus pin:     %10s, site: %d, Channel: %s, actual mode: %s, expected mode: %s\n", 
                   buff,
                   (const char *)pins[ii].GetName(),
                   site_iter.GetValue(),
                   (const char *)pins[ii].GetChannelName(*site_iter),
                   GetReadStatusName (actual_values[site_iter.GetValue()][ii]),
                   GetReadStatusName (expected_values[site_iter.GetValue()][ii]));
        }
      }
    }
    return ret;
  }
}

#if 1
namespace { // BasicConnectState functions

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);
  UTL_DRIVER_MANAGER *driverMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  UTL_PROPERTY_MANAGER *serdesPM = driverMgr -> GetPropertyManager("serdes");

  int isDebug() {
    static char * debugStr(::getenv("DEBUG_CONNECT_STATE"));
    static int debug(debugStr == NULL ? 0 : atoi(debugStr));
    return debug;
  }

  void Breakpoint (const char* BPName)
  {
    if (RunTime.BreakpointActive(BPName)) 
    {
      StringS UserStr = "At Breakpoint: ";
      UserStr += BPName;
      RunTime.Breakpoint(BPName, UserStr);
    }
  }

  void readPmuConnectPath(const PinML & pins, VIConnectPathM1D & connectPathM1D)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWEnumM1DIter connectPathM1DItr(connectPathM1D, pinItr);
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      unsigned pmuCon((reg.read(DUT_CONNECT) & DUT_CONNECT_PMU_CON) >> DUT_CONNECT_PMU_CON_OFFSET);

      if (pmuCon == DUT_CONNECT_PMU_CON_RESET) {
        *connectPathM1DItr = VI_DISCONNECTED;
      } else {
        *connectPathM1DItr = VI_TO_DUT;
      }
    }
  }

  void readPmuConnect(
    const PinML & pins,
    VIConnectPathM1D & connectPathM1D,
    VIConnectModeM1D & connectModeM1D,
    BoolM1D & pmuDbgDutConM1D)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWEnumM1DIter connectPathM1DItr(connectPathM1D, pinItr);
    utl_IRWEnumM1DIter connectModeM1DItr(connectModeM1D, pinItr);
    utl_IRWBoolM1DIter pmuDbgDutConM1DItr(pmuDbgDutConM1D, pinItr);
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      unsigned const dutCon((reg.read(DUT_CONNECT) & DUT_CONNECT_PMU_CON) >> DUT_CONNECT_PMU_CON_OFFSET);
      *connectModeM1DItr = VI_MODE_LOCAL; // default to local in case of the path is disconnted
      if (dutCon != DUT_CONNECT_PMU_CON_RESET) {
        *connectPathM1DItr = VI_TO_DUT;
        if (dutCon == 1)
          *connectModeM1DItr = VI_MODE_VM;
        else if (dutCon == 2)
          *connectModeM1DItr = VI_MODE_LOCAL;
        else if (dutCon == 3)
          *connectModeM1DItr = VI_MODE_REMOTE;
      } else {
        *connectPathM1DItr = VI_DISCONNECTED;
      }

      unsigned const dbgDutCon((reg.read(DBG_DUT_CONNECT) & DBG_DUT_CONNECT_PMU_CTRL) >> DBG_DUT_CONNECT_PMU_CTRL_OFFSET);
      *pmuDbgDutConM1DItr = dbgDutCon ? true : false;
    }
  }

  void readDclConnectState(const PinML & pins, ConnectStateM1D & connectStateM1D)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWEnumM1DIter connectStateM1DItr(connectStateM1D, pinItr);
    if (isDebug()) {
      std::cout << "  Cache ConnectState: " << SERDES.GetConnectState(pins, SERDES_DCL_TO_DUT) << std::endl;
      std::cout << "  HW ConnectState:";
    }
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      unsigned drvCon((reg.read(DUT_CONNECT) & DUT_CONNECT_DRV_CON) >> DUT_CONNECT_DRV_CON_OFFSET);

      if (drvCon == DUT_CONNECT_DRV_CON_RESET) {
        *connectStateM1DItr = CONNECT_OFF;
        if (isDebug())
          std::cout << " OFF";
      } else {
        *connectStateM1DItr = CONNECT_ON;
        if (isDebug())
          std::cout << " ON";
      }
    }
     
    if (isDebug())
      std::cout << std::endl;
  }

  void readVcomMode(const PinML & pins, SerdesCommonModeM1D & vcomModeM1D)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWEnumM1DIter commonModeM1DItr(vcomModeM1D, pinItr);
    if (isDebug()) {
      std::cout << "  Cache CommonMode: " << SERDES.GetCommonMode(pins) << std::endl;
      std::cout << "  HW CommonMode:";
    }
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      unsigned vcomMode((reg.read(DUT_CONNECT) & DUT_CONNECT_VCOM_MODE) >> DUT_CONNECT_VCOM_MODE_OFFSET);

      if (vcomMode == DUT_CONNECT_VCOM_MODE_RESET) {
        *commonModeM1DItr = SERDES_COM_MODE_OFF;
        if (isDebug())
          std::cout << " OFF";
      } else {
        *commonModeM1DItr = SERDES_COM_MODE_ON;
        if (isDebug())
          std::cout << " ON";
      }
    }
    if (isDebug())
      std::cout << std::endl;
  }

  void setDUTSafeMode(const PinML & pins, bool value)
  {
    if (pins.Valid()) {
      Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());
      utl_IPinML iPins = UTL_GetInternalPinML(pins);
      const Core::Resource& allRsrcs = iPins.GetFilteredTesterBusResource();
      unsigned int data = DUT_CONNECT_DUT_SAFE_WE;
      if(value) {
        data |= DUT_CONNECT_DUT_SAFE;
      }
      for (Core::SegmentRsrcIter segItr(allRsrcs); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        reg.write(DUT_CONNECT, data);
      }
    }
  }

  void readDUTSafeMode(const PinML & pins, BoolM1D & stateM1D, BoolM1D & dbgStateM1D)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWBoolM1DIter stateM1DItr(stateM1D, pinItr);
    utl_IRWBoolM1DIter dbgStateM1DItr(dbgStateM1D, pinItr);
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      unsigned dutSafe((reg.read(DUT_CONNECT) & DUT_CONNECT_DUT_SAFE) >> DUT_CONNECT_DUT_SAFE_OFFSET);
      unsigned dbgDutSafe((reg.read(DBG_DUT_CONNECT) & DBG_DUT_CONNECT_DUT_SAFE) >> DBG_DUT_CONNECT_DUT_SAFE_OFFSET);
      *stateM1DItr = dutSafe ? true : false;
      *dbgStateM1DItr = dbgDutSafe ? true : false;
    }
  }

  void readPmuVForce(const PinML & pins, FloatM1D & forceM1D)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter forceM1DItr(forceM1D, pinItr);
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      *forceM1DItr = convertSignInt2Double(reg.read(PMU_FV_REF), PMU_FV_REF_VAL_LSB, PMU_FV_REF_VAL);
    }
  }

  void readPmuIForce(const PinML & pins, FloatM1D & forceM1D, double range)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter forceM1DItr(forceM1D, pinItr);
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      double iRangeLsb(getILsbWeight(PMU_FI_REF_VAL_LSB, range));
      *forceM1DItr = convertSignInt2Double(reg.read(PMU_FI_REF), iRangeLsb, PMU_FI_REF_VAL);
    }
  }

  void displayDutConnect(const PinML & pins)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      unsigned const dutCon(reg.read(DUT_CONNECT));
      if (isDebug()) {
        if ((dutCon >> DUT_CONNECT_DRV_CON_OFFSET) == DUT_CONNECT_DRV_CON_RESET)
          std::cout << "  DUT_CONNECT: DRV_CON = Off" << std::endl;
        else
          std::cout << "  DUT_CONNECT: DRV_CON = On" << std::endl;

        if ((dutCon >> DUT_CONNECT_VCOM_MODE_OFFSET) == DUT_CONNECT_VCOM_MODE_RESET)
          std::cout << "  DUT_CONNECT: VCOM_MODE = Off" << std::endl;
        else
          std::cout << "  DUT_CONNECT: VCOM_MODE = On" << std::endl;

        if ((dutCon >> DUT_CONNECT_PMU_CON_OFFSET) == DUT_CONNECT_PMU_CON_RESET)
          std::cout << "  DUT_CONNECT: PMU_CON = Off" << std::endl;
        else
          std::cout << "  DUT_CONNECT: PMU_CON = On" << std::endl;

        if ((dutCon >> DUT_CONNECT_DUT_SAFE_OFFSET) == DUT_CONNECT_DUT_SAFE_RESET)
          std::cout << "  DUT_CONNECT: DUT_SAFE = Off" << std::endl;
        else
          std::cout << "  DUT_CONNECT: DUT_SAFE = On" << std::endl;
      }
    }
  }

} // BasicConnectState functions

TEST(BasicConnectState)
{
  // run on HW only
  if (IsSim())
    return;

  std::cout << std::endl << "----------------------------------------" << std::endl;
  std::cout              << "Testing BasicConnectState               " << std::endl;
  std::cout              << "----------------------------------------" << std::endl;

  OpVar op_var = OpVar::Find("En_BasicConnectStateTest");
  if (op_var.Valid()) {
    const Expression expr = op_var.GetContent();
    if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
      cout << " ** Test is bypassed **" << endl;
      return;
    }
  }

  // ========= LoadBoard Check =========
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (!checkForMainStreet(hwc)) { // If mainstreet is present, loadboard is available.
    OpVar op_var2 = OpVar::Find("En_Loadboard");
    if (op_var2.Valid()) {
      const Expression expr = op_var2.GetContent();
      if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
        cout << " ** Test is ** Skipped == Loadboard required **" << endl;
        return;
      }
    }
  }
  // ========= LoadBoard Check =========

  Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb", EV_LOADBOARD);
  CHECK(lb != NULL);
  if (lb != NULL) {
    EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
    CHECK(LoadedSites.GetLargestSite() == SITE_3);
  }

  UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
  CHECK(baseSetup.Valid());

  PinML AllPins("AllPins");
  PinML All_TX("All_TX");
  PinML All_RX("All_RX");
    
  CHECK(AllPins.Valid());
  CHECK(All_TX.Valid());
  CHECK(All_RX.Valid());

  Core::Resource allPinsRsrc("HSI2x");
  CHECK(!allPinsRsrc.empty());


  // ===========

  enum { groupSize = 2, testSize = 21 };

  enum {
    NONE       = 0x00, // both PMU and DCL disconnected
    PMU_FV     = 0x01, // PMU force voltage
    PMU_FI     = 0x02, // PMU force current
    DUT_SAFE   = 0x04, // DUT Safe
  };

  const char* testPinGroups[groupSize] = { "port1_T1p + port1_T2p", "port2_T1p + port2_T2p" };
  const char* refPinGroups[groupSize]  = { "port1_R1p + port1_R2p", "port2_R1p + port2_R2p" };

  double const resolution(200e-3); // 200 mV
  double const iForce(5e-3);
  double const vForceDutSafe(0.39); // 0.39 V / 100 KOhm = 3.9 uA for Dut Safe
  double const iMeasDutSafe(3.9e-6);
  double const iRange(25e-3);
  double const iRangeDutSafe(IRANGE_4p096uA);
  double const vClamp(3.0);
  double const pmuVForce(2.5);
  double const pmuIForce(10e-3);
  double const vDelta(0.2);
  double const iDelta(2e-3);
  double const defaultVoltage(0.0);
  double const defaultCurrent(0.0);

  struct TestState {
    int    state;
    double forceVal;   // force voltage or current
    double preExpect;  // pre expect voltage or current
    double postExpect; // post expect voltage or current
  } testStates[testSize] {
    {NONE,               defaultVoltage,      vClamp,                 vClamp                 },
    {PMU_FV,             pmuVForce,           vClamp,                 pmuVForce              },
    {PMU_FV,             pmuVForce+vDelta,    pmuVForce+vDelta,       pmuVForce+vDelta       },
    {NONE,               defaultVoltage,      defaultVoltage,         vClamp                 },
    {PMU_FI,             pmuIForce,           vClamp,                -pmuIForce              },
    {PMU_FI,             pmuIForce+iDelta,   -(pmuIForce+iDelta),    -(pmuIForce+iDelta)     },
    {NONE,               defaultVoltage,      defaultVoltage,         vClamp                 },
    {PMU_FV,             pmuVForce,           vClamp,                 pmuVForce              },
    {PMU_FV,             pmuVForce+vDelta,    pmuVForce+vDelta,       pmuVForce+vDelta       },
    {NONE,               defaultVoltage,      defaultVoltage,         vClamp                 },
    {PMU_FV,             pmuVForce,           vClamp,                 pmuVForce              },
    {NONE,               defaultVoltage,      defaultVoltage,         vClamp                 },
    {PMU_FV,             pmuVForce,           vClamp,                 pmuVForce              },
    {NONE,               defaultVoltage,      defaultVoltage,         vClamp                 },
    {DUT_SAFE,           defaultVoltage,      vClamp,                 iMeasDutSafe           },
    {NONE,               defaultVoltage,      vClamp,                 vClamp                 },
    {PMU_FV,             pmuVForce,           vClamp,                 pmuVForce              },
    {PMU_FV,             pmuVForce+vDelta,    pmuVForce+vDelta,       pmuVForce+vDelta       },
    {NONE,               defaultVoltage,      defaultVoltage,         vClamp                 },
    {DUT_SAFE|PMU_FV,    pmuVForce,           vClamp,                 pmuVForce              },
    {NONE,               defaultVoltage,      defaultVoltage,         vClamp                 },
  };

  for (int groupIdx = 0; groupIdx < groupSize; ++groupIdx) {
    PinML const testPins(testPinGroups[groupIdx]);
    PinML const refPins(refPinGroups[groupIdx]);
    FloatM1D result;
    const int numPins(testPins.GetNumPins());
    VIConnectPathM1D connectPathM1D(numPins);
    VIConnectModeM1D connectModeM1D(numPins);
    BoolM1D pmuDbgDutConM1D(numPins);
    FloatM1D forceM1D(numPins);
    ConnectStateM1D connectStateM1D(numPins);
    SerdesCommonModeM1D vcomModeM1D(numPins);
    SerdesLoadModeM1D ldModeM1D(numPins);
    BoolM1D dutSafeM1D(numPins);
    BoolM1D dbgDutSafeM1D(numPins);

    VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL);
    SERDES.Connect(testPins, SERDES_DCL_DC_TO_DUT);
    readPmuConnect(testPins, connectPathM1D, connectModeM1D, pmuDbgDutConM1D);
    CHECK_EQUAL(VI_TO_DUT, connectPathM1D);
    CHECK_EQUAL(VI_MODE_LOCAL, connectModeM1D);
    CHECK_EQUAL(TRUE, pmuDbgDutConM1D);

    readDclConnectState(testPins, connectStateM1D);
    CHECK_EQUAL(CONNECT_ON, connectStateM1D);

    setDUTSafeMode(testPins, false);
    readDUTSafeMode(testPins, dutSafeM1D, dbgDutSafeM1D);
    CHECK_EQUAL(false, dutSafeM1D);
    CHECK_EQUAL(false, dbgDutSafeM1D);

    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
    readPmuConnectPath(testPins, connectPathM1D);
    CHECK_EQUAL(VI_DISCONNECTED, connectPathM1D);
    readDclConnectState(testPins, connectStateM1D);
    CHECK_EQUAL(CONNECT_OFF, connectStateM1D);
    setDUTSafeMode(testPins, true);
    readDUTSafeMode(testPins, dutSafeM1D, dbgDutSafeM1D);
    CHECK_EQUAL(true, dutSafeM1D);
    CHECK_EQUAL(true, dbgDutSafeM1D);

    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
    readDUTSafeMode(testPins, dutSafeM1D, dbgDutSafeM1D);
    CHECK_EQUAL(false, dutSafeM1D);
    CHECK_EQUAL(false, dbgDutSafeM1D);

    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
    readDUTSafeMode(testPins, dutSafeM1D, dbgDutSafeM1D);
    CHECK_EQUAL(true, dutSafeM1D);
    CHECK_EQUAL(true, dbgDutSafeM1D);

    VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL);
    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
    readDUTSafeMode(testPins, dutSafeM1D, dbgDutSafeM1D);
    CHECK_EQUAL(true, dutSafeM1D);
    CHECK_EQUAL(false, dbgDutSafeM1D);

    VI.Disconnect(testPins);
    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
    readDUTSafeMode(testPins, dutSafeM1D, dbgDutSafeM1D);
    CHECK_EQUAL(true, dutSafeM1D);
    CHECK_EQUAL(true, dbgDutSafeM1D);

    SERDES.Connect(testPins, SERDES_DCL_TO_DUT);
    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
    readDUTSafeMode(testPins, dutSafeM1D, dbgDutSafeM1D);
    CHECK_EQUAL(true, dutSafeM1D);
    CHECK_EQUAL(false, dbgDutSafeM1D);

    SERDES.Disconnect(testPins, SERDES_DCL_TO_DUT);
    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
    readDUTSafeMode(testPins, dutSafeM1D, dbgDutSafeM1D);
    CHECK_EQUAL(true, dutSafeM1D);
    CHECK_EQUAL(true, dbgDutSafeM1D);

    VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL);
    SERDES.Connect(testPins, SERDES_DCL_TO_DUT);
    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
    readDUTSafeMode(testPins, dutSafeM1D, dbgDutSafeM1D);
    CHECK_EQUAL(true, dutSafeM1D);
    CHECK_EQUAL(false, dbgDutSafeM1D);

    VI.Disconnect(testPins);
    SERDES.Disconnect(testPins, SERDES_DCL_TO_DUT);
    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
    readDUTSafeMode(testPins, dutSafeM1D, dbgDutSafeM1D);
    CHECK_EQUAL(true, dutSafeM1D);
    CHECK_EQUAL(true, dbgDutSafeM1D);

    // Initialize ref (or measure) pins
    VI.Initialize(refPins);
    VI.Disconnect(refPins);
    VI.ConnectDZ(refPins, VI_MODE_LOCAL);
    VI.Gate(refPins, VI_GATE_ON);
    VI.Connect(refPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.InitializeMeasure(refPins);
    VI.Force(refPins, VI_FORCE_I, iForce, iRange, vClamp, -1.5);
    if (isDebug())
      std::cout << "  refPins, ForceI = " << VI.GetForceI(refPins) << std::endl;
    VI.ClearMeasurements(refPins);
    VI.SetMeasureMethod(MEASURE_SERIAL);

    // Initialize to force 0V and 0A for test pins
    SERDES.Disconnect(testPins, SERDES_DCL_TO_DUT);

    VI.Initialize(testPins);
    VI.Force(testPins, VI_FORCE_V, defaultVoltage, 3.5, 25.0e-3);
    if (isDebug())
      std::cout << "  testPins, ForceV = " << VI.GetForceV(testPins) << std::endl;
    VI.Force(testPins, VI_FORCE_I, defaultCurrent, 25.0e-3, 3.65, -1.5);
    if (isDebug())
      std::cout << "  testPins, ForceI = " << VI.GetForceI(testPins) << std::endl;
    VI.Disconnect(testPins);
    VI.ConnectDZ(testPins, VI_MODE_LOCAL);
    VI.Gate(testPins, VI_GATE_ON);

    int prevState(NONE);
    int prevPrevState(NONE);
	//double prevExpect(vClamp);

    readVcomMode(testPins, vcomModeM1D);

    for (int testIdx = 0; testIdx < testSize; ++testIdx) {
      TestState const &testState(testStates[testIdx]);
      int state(testState.state);
      double const forceVal(testState.forceVal);
      double const preExpect(testState.preExpect);
      double const postExpect(testState.postExpect);

      // I. Test set up state
      if (state == NONE) { // both PMU and DCL disconnect
        if (isDebug()) 
          std::cout << std::endl << "STATE (pre): PMU = off, DCL = off" << std::endl;

        if ((prevPrevState & PMU_FV) == PMU_FV) {
          VI.ForceV(testPins, forceVal);
          if (isDebug())
            std::cout << "  testPins, ForceV = " << VI.GetForceV(testPins) << std::endl;
          delayMgr.Wait(0.005);
          CHECK_CLOSE(forceVal, VI.GetForceV(testPins), 1e-9);
          readPmuVForce(testPins, forceM1D);
          CHECK_CLOSE(forceVal, forceM1D, 0.01);
        }

        if ((prevState & PMU_FV) == PMU_FV) {
          VI.ForceV(testPins, forceVal);
          if (isDebug())
            std::cout << "  testPins, ForceV = " << VI.GetForceV(testPins) << std::endl;
          delayMgr.Wait(0.005);
          CHECK_CLOSE(forceVal, VI.GetForceV(testPins), 1e-9);
          readPmuVForce(testPins, forceM1D);
          CHECK_CLOSE(forceVal, forceM1D, 0.01);
        }
        if ((prevState & PMU_FI) == PMU_FI) {
          VI.Force(testPins, VI_FORCE_I, defaultCurrent, 25.0e-3, 3.65, -1.5);
          if (isDebug())
            std::cout << "  testPins, ForceI = " << VI.GetForceI(testPins) << std::endl;
          VI.ForceV(testPins, forceVal);
          if (isDebug())
            std::cout << "  testPins, ForceV = " << VI.GetForceV(testPins) << std::endl;
          delayMgr.Wait(0.005);
          CHECK_CLOSE(forceVal, VI.GetForceI(testPins), 0.01); // cannot force exactly 0.0 A for MP1
          readPmuIForce(testPins, forceM1D, IRANGE_25mA);
          CHECK_CLOSE(forceVal, forceM1D, 0.01);
        }
      } // both PMU and DCL disconnect

      if ((state & DUT_SAFE) == DUT_SAFE) {
        if (isDebug())
          std::cout << "STATE (pre): DUT_SAVE = on" << std::endl;
      } else {
        setDUTSafeMode(testPins, false);
      }

      if ((state & PMU_FV) == PMU_FV) {
        if (isDebug())
          std::cout << "STATE (pre): PMU = FV" << std::endl;
        VI.ForceV(testPins, forceVal);
        if (isDebug())
          std::cout << "  testPins, ForceV = " << VI.GetForceV(testPins) << std::endl;
        delayMgr.Wait(0.005);
        CHECK_CLOSE(forceVal, VI.GetForceV(testPins), 1e-9);
        readPmuVForce(testPins, forceM1D);
        CHECK_CLOSE(forceVal, forceM1D, 0.01);
      }

      if ((state & PMU_FI) == PMU_FI) {
        if (isDebug())
          std::cout << "STATE (pre): PMU = FI" << std::endl;
        VI.ForceI (testPins, forceVal);
        if (isDebug())
          std::cout << "  testPins, ForceI = " << VI.GetForceI(testPins) << std::endl;
        delayMgr.Wait(0.005);
        CHECK_CLOSE(forceVal, VI.GetForceI(testPins), 0.01); // cannot force exactly 0.0 A for MP1
        readPmuIForce(testPins, forceM1D, IRANGE_25mA);
        CHECK_CLOSE(forceVal, forceM1D, 0.01);
      }

      if (isDebug())
        displayDutConnect(testPins);

      // do the current or voltage measure on the ref pins and compare the results with expect values
      if ((state & PMU_FI) == PMU_FI) {
        if ((prevState & PMU_FI) == PMU_FI) {
          VI.Force(refPins, VI_FORCE_V, defaultVoltage, 3.5, 30.0e-3);
          if (isDebug())
            std::cout << "  refPins, ForceV = " << VI.GetForceV(refPins) << std::endl;
          delayMgr.Wait(0.005);
          VI.StartMeasure(refPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, IRANGE_25mA, 256, 10e-6);
          if (isDebug())
            std::cout << "  refPins, MeasType = " << VI.GetMeasureType(refPins) << std::endl;
        } else {
          VI.Force(refPins, VI_FORCE_I, iForce, iRange, vClamp, -1.5);
          if (isDebug())
            std::cout << "  refPins, ForceI = " << VI.GetForceI(refPins) << std::endl;
          delayMgr.Wait(0.005);
          VI.StartMeasure(refPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 3.5, 256, 10e-6);
          if (isDebug())
            std::cout << "  refPins, MeasType = " << VI.GetMeasureType(refPins) << std::endl;
        }
      } else {
        VI.Force(refPins, VI_FORCE_I, iForce, iRange, vClamp, -1.5);
        if (isDebug())
          std::cout << "  refPins, ForceI = " << VI.GetForceI(refPins) << std::endl;
        delayMgr.Wait(0.005);
        VI.StartMeasure(refPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 3.5, 256, 10e-6);
        if (isDebug())
          std::cout << "  refPins, MeasType = " << VI.GetMeasureType(refPins) << std::endl;
      }

      VI.ReadMeasureAverage(refPins, result, preExpect);
      if (isDebug()) {
        std::cout << "  expect = " << preExpect << ", result = " << result << std::endl;
        std::cout << "  testPins = " << testPins << std::endl;
        std::cout << "  refPins  = " << refPins << std::endl;
        for (int i = 0; i < numPins; ++i) {
          std::cout << "  expect = " << preExpect
                    << ", meas = " <<  result[SITE_1][i] << std::endl;
        }
        if (isDebug()) {
          std::cout << "  GetConnectPath: " << VI.GetConnectPath(testPins) << std::endl;
          readPmuConnectPath(testPins, connectPathM1D);
          std::cout << "  readPmuConnectPath: " << connectPathM1D << std::endl;
          std::cout << "  testPins, ForceV = " << VI.GetForceV(testPins) << std::endl;
          std::cout << "  testPins, FirceI = " << VI.GetForceI(testPins) << std::endl;
          std::cout << "  testPins, ForceType = " << VI.GetForceType(testPins) << std::endl;
          std::cout << "  testPins, MeasureType = " << VI.GetMeasureType(testPins) << std::endl;
        }
      }
      CHECK_CLOSE(preExpect, result, resolution);

      // II. Test final state (Connect or Disconnect)
      if (state == NONE) { // both PMU and DCL disconnect
        if (isDebug())
          std::cout << "STATE (post): PMU = off, DCL = off" << std::endl;
        SERDES.Disconnect(testPins, SERDES_DCL_TO_DUT);
        CHECK_EQUAL(CONNECT_OFF, SERDES.GetConnectState(testPins, SERDES_DCL_TO_DUT));
        readDclConnectState(testPins, connectStateM1D);
        CHECK_EQUAL(CONNECT_OFF, connectStateM1D);

        VI.Disconnect(testPins);
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(testPins));
        readPmuConnect(testPins, connectPathM1D, connectModeM1D, pmuDbgDutConM1D);
        CHECK_EQUAL(VI_DISCONNECTED, connectPathM1D);
        CHECK_EQUAL(VI_MODE_LOCAL, connectModeM1D);
        CHECK_EQUAL(FALSE, pmuDbgDutConM1D);
      }

      if ((state & DUT_SAFE) == DUT_SAFE) {
        if (isDebug())
          std::cout << "STATE (post): DUT_SAFE = on" << std::endl;
        setDUTSafeMode(testPins, true);
      } else {
        if ((prevState & DUT_SAFE) == DUT_SAFE) {
          setDUTSafeMode(testPins, false);
        }
      }

      if ((state & PMU_FV) == PMU_FV) {
        if (isDebug())
          std::cout << "STATE (post): PMU = FV" << std::endl;
        VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL);
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(testPins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(testPins));
        readPmuConnect(testPins, connectPathM1D, connectModeM1D, pmuDbgDutConM1D);
        CHECK_EQUAL(VI_TO_DUT, connectPathM1D);
        CHECK_EQUAL(VI_MODE_LOCAL, connectModeM1D);
        CHECK_EQUAL(TRUE, pmuDbgDutConM1D);
      }

      if ((state & PMU_FI) == PMU_FI) {
        if (isDebug())
          std::cout << "STATE (post): PMU = FI" << std::endl;
        VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL);
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(testPins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(testPins));
        readPmuConnect(testPins, connectPathM1D, connectModeM1D, pmuDbgDutConM1D);
        CHECK_EQUAL(VI_TO_DUT, connectPathM1D);
        CHECK_EQUAL(VI_MODE_LOCAL, connectModeM1D);
        CHECK_EQUAL(TRUE, pmuDbgDutConM1D);
      }

      //displayDutConnect(testPins);

      // do the current or voltage measure on the ref pins and compare the results with expect values
      if ((state & PMU_FI) == PMU_FI) {
        VI.Force(refPins, VI_FORCE_V, defaultVoltage, 3.5, 30.0e-3);
        if (isDebug())
          std::cout << "  refPins, ForceV = " << VI.GetForceV(refPins) << std::endl;
        delayMgr.Wait(0.005);
        VI.StartMeasure(refPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, IRANGE_25mA, 256, 10e-6);
        if (isDebug())
          std::cout << "  refPins, MeasType = " << VI.GetMeasureType(refPins) << std::endl;
      } else {
        if (state == DUT_SAFE)
          VI.Force(refPins, VI_FORCE_V, vForceDutSafe, 3.5, 30.0e-3);
        else
          VI.Force(refPins, VI_FORCE_I, iForce, iRange, vClamp, -1.5);
        if (isDebug())
          std::cout << "  refPins, ForceI = " << VI.GetForceI(refPins) << std::endl;
        delayMgr.Wait(0.005);
        if (state == DUT_SAFE)
          VI.StartMeasure(refPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, IRANGE_4p096uA, 256, 10e-6);
        else
          VI.StartMeasure(refPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 3.5, 256, 10e-6);
        if (isDebug())
          std::cout << "  refPins, MeasType = " << VI.GetMeasureType(refPins) << std::endl;
      }

      VI.ReadMeasureAverage(refPins, result, postExpect);
      if (isDebug()) {
        std::cout << "  expect = " << postExpect << ", result = " << result << std::endl;
        std::cout << "  testPins = " << testPins << std::endl;
        std::cout << "  refPins  = " << refPins << std::endl;
        for (int i = 0; i < numPins; ++i) {
          std::cout << "  expect = " << postExpect
                    << ", meas = " <<  result[SITE_1][i] << std::endl;
        }
      }
      Breakpoint("Post Test");
      CHECK_CLOSE(postExpect, result, resolution);

      prevPrevState = prevState;
      prevState = state;
 //     prevExpect = postExpect;
    } // for testIdx
  } // for groupIdx

  // Cleanup
  SERDES.Disconnect(AllPins, SERDES_DCL_TO_DUT);
  VI.Initialize(AllPins);
}
#endif

namespace { // SerdesConnect1 functions
  static bool CheckConnectByEyeMeasure(
    const PinML &txPins,
    const PinML &rxPins,
    UnsignedM2D &failData,
    TXSeqMode TXAction,
    ValidateEyeMeasMode validateMode = ValidateEyeMeasMode_FirstOrSecondPass,
    std::string header = "")
  {
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

    // have a hi level eye measure, lo level eye measure, and a middle  eye measure.
    enum { BitSize32 = 32 };

    PinML pins("AllPins");
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
        
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    bool doLoadBoardInvert = true;
    StringS rxName("Rx_Dataset");
    StringS txName("Tx_Dataset");
    StringS patName("PRBS15");
    StringS txInst("COUNT 64, RPT INF");
    StringS rxInst("TRACK OFF, COUNT 4124");
    StringS rxSeqName("Rx_SEQ");
    StringS txSeqName("Tx_SEQ");

    if (TXAction == TXStartSeq || TXAction == TXStartStopSeq) {
      DatasetStruct txDataset("Drive", "", patName, txInst); 
      SERDES.DefineDataset(txName, txPins, txDataset);
      SERDES.DefineSequence(txSeqName, txPins, SERDES_DISPARITY_NONE, BitSize32);
      SERDES.AddDataset(txSeqName, txName); 
      SERDES.EndSequence(txSeqName);
    }

    DatasetStruct rxDataset("Compare", "", patName, rxInst); 
    SERDES.DefineDataset(rxName, rxPins, rxDataset);
    SERDES.DefineSequence(rxSeqName, rxPins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset(rxSeqName, rxName); 
    SERDES.EndSequence(rxSeqName);

    // Setup for Eye Measure 2-points.
    FloatM1D timeData(2, 0.40);
    timeData.SetValue(1, 0.60);
    FloatM1D levelData(2, 0.0);  
    SERDES.SetupEyeMeasure(rxPins, timeData, levelData);

    if (TXAction == TXStartSeq || TXAction == TXStartStopSeq) {
      SERDES.Select(txSeqName);
    }
    SERDES.Select(rxSeqName);
    SERDES.Prepare();

    if (TXAction == TXStartSeq || TXAction == TXStartStopSeq) {
      SERDES.Start(txSeqName, false);
      TMResultM txlowaitStatus = SERDES.WaitForSequenceResult(txSeqName, TM_PASS); 
    }
       
    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, doLoadBoardInvert);

    SERDES.Start(rxSeqName, false);
    TMResultM waitStatus = SERDES.WaitForSequenceResult(rxSeqName, TM_PASS);    
    TMResultM result = SERDES.ReadEyeMeasureResult(rxPins, failData);

    SerdesStatusM1D expReadStatus(rxPins.GetNumPins(), (validateMode==ValidateEyeMeasMode_AllFail) ? SERDES_STATUS_SYNC_KEY_TIMEOUT : SERDES_STATUS_IDLE);
    SerdesStatusM1D readStatus = SERDES.ReadStatus(rxPins, expReadStatus);

    bool resultValidate(ValidateEyeMeasureResult(rxPins, failData, validateMode));
    PrintEyeMeasureResultWithStatus(rxPins, failData, readStatus, header+" ("+GetValidateEyeMeasModeName(validateMode)+")");
    if (!IsSim()) {
      CHECK(resultValidate);
    }
    if (!IsSim() && (validateMode==ValidateEyeMeasMode_AllFail)) {
      CHECK(CheckReadStatus (rxPins, readStatus, expReadStatus));
    }

    if (RunTime.BreakpointActive("AfterTest")){
      RunTime.Breakpoint ("AfterTest", header.c_str());
    }

    // cleanup
    SERDES.Stop(rxSeqName);
    SERDES.DeleteSequence(rxSeqName);
    if (TXAction == TXStopSeq || TXAction == TXStartStopSeq) {
      // stop tx if we don't want to keep it running.
      SERDES.Stop(txSeqName);
      SERDES.DeleteSequence(txSeqName);
      SERDES.DeleteAllWaveforms();
    }
    SERDES.SetupEyeMeasure(rxPins, UTL_VOID, UTL_VOID);
    return true;
  }

  static void SetDUTSafeMode(PinML &pins, bool value)
  {
    if (pins.Valid()) {
      LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
      LTXC::Core::Register &reg(hwc.getRegister());
      utl_IPinML iPins = UTL_GetInternalPinML(pins);
      const LTXC::Core::Resource& allRsrcs = iPins.GetFilteredTesterBusResource();
      unsigned int data = DUT_CONNECT_DUT_SAFE_WE;
      if (value) {
        data |= DUT_CONNECT_DUT_SAFE;
      }
      for (LTXC::Core::SegmentRsrcIter segItr(allRsrcs); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        reg.write(DUT_CONNECT, data);
      }
    }
  }
} // connect functions

#if 1
TEST(SerdesConnect1)
{
  std::cout << std::endl << "----------------------------------------" << std::endl;
  std::cout              << "Testing SerdesConnect1                        " << std::endl;
  std::cout              << "----------------------------------------" << std::endl;

  OpVar op_var = OpVar::Find("En_SerdesConnect1Test");
  if (op_var.Valid()) {
    const Expression expr = op_var.GetContent();
    if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
      cout << " ** Test is bypassed **" << endl;
      return;
    }
  }

  // ========= LoadBoard Check =========
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (!checkForMainStreet(hwc)) { // If mainstreet is present, loadboard is available.
    OpVar op_var2 = OpVar::Find("En_Loadboard");
    if (op_var2.Valid()) {
      const Expression expr = op_var2.GetContent();
      if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
        cout << " ** Test is ** Skipped == Loadboard required **" << endl;
        return;
      }
    }
  }
  // ========= LoadBoard Check =========

  Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb", EV_LOADBOARD);
  CHECK(lb != NULL);
  if (lb != NULL) {
    EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
    CHECK(LoadedSites.GetLargestSite() == SITE_3);
  }

  UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
  CHECK(baseSetup.Valid());

  PinML AllPins("AllPins");
  PinML All_TX("All_TX");
  PinML All_TXp("All_TXp");
  PinML All_TXn("All_TXn");
  PinML All_RX("All_RX");
  PinML All_RXp("All_RXp");
  PinML All_RXn("All_RXn");

  CHECK(AllPins.Valid());
  CHECK(All_TX.Valid());
  CHECK(All_TXp.Valid());
  CHECK(All_TXn.Valid());
  CHECK(All_RX.Valid());
  CHECK(All_RXp.Valid());
  CHECK(All_RXn.Valid());

  Core::Resource allPinsRsrc("HSI2x");
  CHECK(!allPinsRsrc.empty());

  // Connect the serdes pins.
  // 800mV vswing will give an eye of about +-300mV
  // Setting the Hi measure at +500mV should miss the eye but catch drive high.
  // Setting the Lo measure at -500mV should miss the eye but catch drive low.
  UnsignedM2D failData;
  double vswing(0.8);
  double vod(0.02); // 0V sometimes gives false strobe sync when TX is disconnected, changed to 20mV as per suggestion from Howard.
  SERDES.DeleteAllWaveforms();
  SERDES.Disconnect(AllPins, SERDES_DCL_TO_DUT);
  SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);
  SERDES.SetDriveMode(All_TX, SERDES_DRV_MODE_PAT);
  SERDES.SetVswing(All_TX, vswing);
  SERDES.SetCompareMode(All_RX, SERDES_CMP_MODE_PATTERN);
  SERDES.SetVod(All_RX, vod);
  SERDES.SetEqualization(All_RX, 0);
  std::string testNo("TestNo");

  // initialize DUT safe
  SetDUTSafeMode(AllPins, false);

  testNo  = "Test Connect with eye-meas";
  DLOG.Text((testNo + " ...").c_str());
  SERDES.SetDriveMode(All_TX, SERDES_DRV_MODE_PAT);
  // Run the same pattern on TX and RX and we should get a valid ey-measure.
  CheckConnectByEyeMeasure(All_TXp, All_RXp, failData, TXStartSeq, ValidateEyeMeasMode_FirstOrSecondPass, "Connect");

  // Now disconnect TX Pins and verify TX pins go to HKA.
  // Keep the TX running (should be HKA) and 
  // RX should run the same pattern as previously and now 
  // eye-measure should fail.
  testNo  = "Test Disconnect with eye-meas";
  DLOG.Text((testNo + " ...").c_str());
  SERDES.Disconnect(All_TX, SERDES_DCL_TO_DUT);
  CheckConnectByEyeMeasure(All_TXp, All_RXp, failData, TXStopSeq, ValidateEyeMeasMode_AllFail, "DisConnect"); 

  testNo  = "Test Connect again with eye-meas";
  DLOG.Text((testNo + " ...").c_str());
  SERDES.Connect(All_TX, SERDES_DCL_TO_DUT);    
  CheckConnectByEyeMeasure(All_TXp, All_RXp, failData, TXStartStopSeq, ValidateEyeMeasMode_FirstOrSecondPass, "Connect");

  Core::Resource connectedRsrc(UTL_GetInternalPinML(All_TX).GetFilteredTesterBusResource());
  Core::Register &reg(hwc.getRegister());

  testNo  = "Verify Dut Safe mode for TX before calling SetDutSafeMode()";
  DLOG.Text((testNo + " ...").c_str());
  reg.setResource(connectedRsrc);
  uint32_t rdValue = (reg.read(DUT_CONNECT) & DUT_CONNECT_DUT_SAFE) >> DUT_CONNECT_DUT_SAFE_OFFSET;
  CHECK_EQUAL(0, rdValue);

  testNo  = "Enable DutSafe mode for TX";
  DLOG.Text((testNo + " ...").c_str());
  SetDUTSafeMode(All_TX, true);

  testNo  = "Test Dut Safe mode after calling SetDutSafeMode() (TX pins are still connected)";
  DLOG.Text((testNo + " ...").c_str());
  reg.setResource(connectedRsrc);
  rdValue = (reg.read(DUT_CONNECT) & DUT_CONNECT_DUT_SAFE) >> DUT_CONNECT_DUT_SAFE_OFFSET;
  CHECK_EQUAL(1, rdValue);
  // since All_TX is still connected, even though DutSafe mode is enabled, functionally it is No-op
  CheckConnectByEyeMeasure(All_TXp, All_RXp, failData, TXStartStopSeq, ValidateEyeMeasMode_FirstOrSecondPass, "Connect");

  testNo  = "Disconnect All_TX and All_RX";
  DLOG.Text((testNo + " ...").c_str());
  SERDES.Disconnect(All_TX, SERDES_DCL_TO_DUT);
  SERDES.Disconnect(All_RX, SERDES_DCL_TO_DUT);

  testNo  = "Test Dut Safe mode after calling SetDutSafeMode() (TX pins are disconnected)";
  DLOG.Text((testNo + " ...").c_str());
  // since All_TX is disconnected, resources should be in DutSafe condition
  {
    TMResultM test_result = TM_NOTEST;
    TMResultM local_result = TM_NOTEST;

    VI.Connect(All_RX, VI_TO_DUT, VI_MODE_LOCAL);
           
    VI.SetMeasureIRange(All_RX, 4e-5); // 40uA range
    FloatS forceV(2.0); forceV.SetUnits("V");
    VI.ForceV(All_RX, forceV);
    VI.SetMeasureSamples(All_RX, 100);

    FloatM1D measIp(All_RXp.GetNumPins(), 0);
    FloatM1D expIp_Hi(All_RXp.GetNumPins(), 0);
    FloatM1D expIp_Lo(All_RXp.GetNumPins(), 0);

    FloatM1D measIn(All_RXn.GetNumPins(), 0);
    FloatM1D expIn_Hi(All_RXn.GetNumPins(), 0);
    FloatM1D expIn_Lo(All_RXn.GetNumPins(), 0);

    double tolerance(5e-6); // 5uA;
    expIp_Hi = forceV.GetScalarValue()/200e3 + tolerance; expIp_Lo = forceV.GetScalarValue()/200e3 - tolerance;
    expIn_Hi = forceV.GetScalarValue()/200e3 + tolerance; expIn_Lo = forceV.GetScalarValue()/200e3 - tolerance;

    VI.MeasureIAverage(All_RXp, measIp,  measIp);
    VI.MeasureIAverage(All_RXn, measIn,  measIn);

    std::stringstream ss;
    ss << "MeasureI [forceV=" << forceV << "] ";

    local_result = DLOG.Value(All_RXp, measIp, expIp_Lo, expIp_Hi, "A", ss.str().c_str(), UTL_VOID, UTL_VOID, 1000, ER_PASS, true);
    test_result = DLOG.AccumulateResults(test_result, local_result);

    local_result = DLOG.Value(All_RXn, measIn, expIn_Lo, expIn_Hi, "A", ss.str().c_str(), UTL_VOID, UTL_VOID, 1001, ER_PASS, true);
    test_result = DLOG.AccumulateResults(test_result, local_result);

    if (!IsSim())
      CHECK(test_result != TM_FAIL);

    VI.Disconnect(All_RX);
  } // Dut Safe

  // Disable DutSafe mode for TX
  SetDUTSafeMode(All_TX, false);

  SERDES.Disconnect(AllPins, SERDES_DCL_TO_DUT);
  VI.Initialize(AllPins);
}
#endif

namespace { // SerdesConnect2 functions
  TMResultM CheckConnectByPmu(
    const PinML &txPinsP,
    const PinML &txPinsN,
    SerdesConnectPathS txConnectPath,
    StringS &patName, 
    const PinML &rxPinsP,
    const PinML &rxPinsN,
    SerdesConnectPathS rxConnectPath,
    bool doEye,
    std::string header = "")
  {
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

    TMResultM test_result = TM_NOTEST;
    TMResultM local_result = TM_NOTEST;

    PinML pins("AllPins");
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());        
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    PinML txPins(txPinsP + txPinsN);
    PinML rxPins(rxPinsP + rxPinsN);
    CHECK(txPins.Valid());
    CHECK(rxPins.Valid());

    SERDES.Disconnect(txPins, SERDES_DCL_TO_DUT);
    SERDES.Disconnect(rxPins, SERDES_DCL_TO_DUT);

    if (header == "Test_T07") {
      SERDES.Connect(rxPins, rxConnectPath); // tx open
    }
    else if (header == "Test_R04") {
      SERDES.Connect(txPins, txConnectPath); // rx open
    }
    else {
      SERDES.Connect(txPins, txConnectPath);
      SERDES.Connect(rxPins, rxConnectPath);
    }

    SERDES.SetVswing(txPins, 0.8); // 800mV

    bool doLoadBoardInvert = false;
    enum { BitSize32 = 32 };
    StringS txName("Tx_Dataset");
    StringS txInst("COUNT 64, RPT INF");
    StringS txSeqName("Tx_SEQ");
    StringS rxName("Rx_Dataset");
    StringS rxInst("COUNT 4124");
    if (doEye) {
      rxInst = "TRACK OFF, COUNT 4124";
    }
    StringS rxSeqName("Rx_SEQ");
    UnsignedM2D failData;

    DatasetStruct txDataset("Drive", "", patName, txInst); 
    SERDES.DefineDataset(txName, txPinsP, txDataset);
    SERDES.DefineSequence(txSeqName, txPinsP, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset(txSeqName, txName); 
    SERDES.EndSequence(txSeqName);

    DatasetStruct rxDataset("Compare", "", patName, rxInst); 
    SERDES.DefineDataset(rxName, rxPinsP, rxDataset);
    SERDES.DefineSequence(rxSeqName, rxPinsP, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset(rxSeqName, rxName); 
    SERDES.EndSequence(rxSeqName);

    SERDES.Select(txSeqName);
    SERDES.Select(rxSeqName);
    SERDES.Prepare();

    if (header != "Test_T07") {
      SERDES.Start(txSeqName, false);
      TMResultM txWaitStatus = SERDES.WaitForSequenceResult(txSeqName, TM_PASS); 
           
      // ========= Handle LoadBoard inversions (old fingerboard) =========
      setupLbrdInvert(hwc, allPinsRsrc, doLoadBoardInvert);
    }

    if (doEye) {
      // Setup for Eye Measure 2-points.	
      FloatM1D timeData(2, 0.40);
      timeData.SetValue(1, 0.60);
      FloatM1D levelData(2, 0.00);  
      SERDES.SetupEyeMeasure(rxPins, timeData, levelData);
    }

    if (header != "Test_R04") {
      SERDES.Start(rxSeqName, false);
      TMResultM rxWaitStatus = SERDES.WaitForSequenceResult(rxSeqName, TM_PASS);    
    }

    SerdesStatusM1D expReadStatus(rxPinsP.GetNumPins(), SERDES_STATUS_IDLE);
    SerdesStatusM1D readStatus = SERDES.ReadStatus(rxPinsP, expReadStatus);

    if (doEye) {
      TMResultM result = SERDES.ReadEyeMeasureResult(rxPinsP, failData);
      ValidateEyeMeasMode validateMode = ValidateEyeMeasMode_FirstOrSecondPass;
      if (header == "Test_T07" || header == "Test_R04")
        validateMode = ValidateEyeMeasMode_AllFail;
      bool resultValidate(ValidateEyeMeasureResult(rxPinsP, failData, validateMode));
      PrintEyeMeasureResultWithStatus(rxPinsP, failData, readStatus, (header+" - Connect("+GetValidateEyeMeasModeName(validateMode)+")"));
      if (!IsSim()) {
        CHECK(resultValidate);
      }
    }

    if (RunTime.BreakpointActive("AfterTest")){
      RunTime.Breakpoint ("AfterTest", (header + " --- Connect AfterEye").c_str());
    }
    SERDES.Stop(rxSeqName);
    SERDES.SetupEyeMeasure(rxPins, UTL_VOID, UTL_VOID);
    //SERDES.Disconnect(txPinsN, txConnectPath);

    if (header == "Test_T04") {
      SERDES.SetVswing(txPins, 0.02);
    }

    // VI measure
    VI.Connect(rxPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ForceI(rxPins, -0.0001, 0.0001);
    VI.SetClampsV(rxPins, 1, 0); 
    VI.SetMeasureSamples(rxPins, 100);

    FloatM1D measVp(rxPinsP.GetNumPins(), 0);
    FloatM1D expVp_Hi(rxPinsP.GetNumPins(), 0);
    FloatM1D expVp_Lo(rxPinsP.GetNumPins(), 0);

    FloatM1D measVn(rxPinsN.GetNumPins(), 0);
    FloatM1D expVn_Hi(rxPinsN.GetNumPins(), 0);
    FloatM1D expVn_Lo(rxPinsN.GetNumPins(), 0);

    double tolerance(0.100); 
    if (header == "Test_T01" || header == "Test_R01") {
      expVp_Hi = 0.85 + tolerance; expVp_Lo = 0.85 - tolerance;
      expVn_Hi = 0.45 + tolerance; expVn_Lo = 0.45 - tolerance;
    }
    else if (header == "Test_T02") {
      expVp_Hi = 0.45 + tolerance; expVp_Lo = 0.45 - tolerance;
      expVn_Hi = 0.85 + tolerance; expVn_Lo = 0.85 - tolerance;
    }
    else if (header == "Test_T04" ) {
      tolerance = 0.200; 
      //TIME.Wait(0.010); // 10ms
      expVp_Hi = 0.00 + tolerance; expVp_Lo = 0.00 - tolerance;
      expVn_Hi = 0.00 + tolerance; expVn_Lo = 0.00 - tolerance;
    }
    else if (header == "Test_R02" ) {
      expVp_Hi = 1.05 + tolerance; expVp_Lo = 1.05 - tolerance;
      expVn_Hi = 0.25 + tolerance; expVn_Lo = 0.25 - tolerance;
    }
    else {
      expVp_Hi = 0.65 + tolerance; expVp_Lo = 0.65 - tolerance;
      expVn_Hi = 0.65 + tolerance; expVn_Lo = 0.65 - tolerance;
    }

    VI.MeasureVAverage(rxPinsP, measVp,  measVp);
    VI.MeasureVAverage(rxPinsN, measVn,  measVn);

    for (int idx = 0; idx < measVp.GetSize(); idx++)
    {
      local_result = DLOG.Value(rxPinsP, measVp[idx], expVp_Lo[idx], expVp_Hi[idx], "V", "MeasureV ", UTL_VOID, UTL_VOID, 1000, ER_PASS, true);
      test_result = DLOG.AccumulateResults(test_result, local_result);
    }

    for (int idx = 0; idx < measVp.GetSize(); idx++)
    {
      local_result = DLOG.Value(rxPinsN, measVn[idx], expVn_Lo[idx], expVn_Hi[idx], "V", "MeasureV ", UTL_VOID, UTL_VOID, 1001, ER_PASS, true);
      test_result = DLOG.AccumulateResults(test_result, local_result);
    }

    if (RunTime.BreakpointActive("AfterTest")){
      RunTime.Breakpoint ("AfterTest", (header + " --- Connect AfterVI").c_str());
    }
    VI.Disconnect(rxPins);

    // cleanup
    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms();
    return test_result;
  }
}

#if 1
TEST(SerdesConnect2)
{
  std::cout << std::endl << "----------------------------------------" << std::endl;
  std::cout              << "Testing SerdesConnect2                        " << std::endl;
  std::cout              << "----------------------------------------" << std::endl;

  OpVar op_var = OpVar::Find("En_SerdesConnect2Test");
  if (op_var.Valid()) {
    const Expression expr = op_var.GetContent();
    if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
      cout << " ** Test is bypassed **" << endl;
      return;
    }
  }

  // ========= LoadBoard Check =========
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (!checkForMainStreet(hwc)) { // If mainstreet is present, loadboard is available.
    OpVar op_var2 = OpVar::Find("En_Loadboard");
    if (op_var2.Valid()) {
      const Expression expr = op_var2.GetContent();
      if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
        cout << " ** Test is ** Skipped == Loadboard required **" << endl;
        return;
      }
    }
  }
  // ========= LoadBoard Check =========

  Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb", EV_LOADBOARD);
  CHECK(lb != NULL);
  if (lb != NULL) {
    EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
    CHECK(LoadedSites.GetLargestSite() == SITE_3);
  }

  UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
  CHECK(baseSetup.Valid());

  PinML AllPins("AllPins");
  PinML All_TX("All_TX");
  PinML All_RX("All_RX");
  PinML txPinsP("port1_T2p");
  PinML txPinsN("port1_T2n");
  PinML rxPinsP("port1_R2p");
  PinML rxPinsN("port1_R2n");
    
  CHECK(AllPins.Valid());
  CHECK(All_TX.Valid());
  CHECK(All_RX.Valid());
  CHECK(txPinsP.Valid());
  CHECK(txPinsN.Valid());
  CHECK(rxPinsP.Valid());
  CHECK(rxPinsN.Valid());

  Core::Resource allPinsRsrc("HSI2x");
  CHECK(!allPinsRsrc.empty());

  double vswing(0.8);
  double vod(0.0);
  SERDES.DeleteAllSequences ();
  SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);
  SERDES.SetDriveMode(All_TX, SERDES_DRV_MODE_PAT);
  SERDES.SetCommonMode(All_TX, SERDES_COM_MODE_OFF);
  SERDES.SetVswing(All_TX, vswing);
  SERDES.SetVod(All_RX, vod);
  SERDES.SetEqualization(All_RX, 0);
  SERDES.SetCompareMode(All_RX, SERDES_CMP_MODE_PATTERN);

  // Checking Tx (Native Tx Vcom=650mV, Native Rx Vcom=650mV)
  // Vswing = 800 mV
  // Common Mode = OFF
  // ForceI = -100uA
  // VClamps = 0V

  //=======================================================================================================================
  // No  || Test Desciption            || Conclusion || TX Coupling || RX Coupling || Pattern || VM RX_P || VM RX_N || Eye     
  //=======================================================================================================================
  // T01 || Validate TX DC             ||            || DC          || DC          || Force 1 ||  850mV  || 450mV   || 
  //     || connection with PMU        ||            ||             ||             ||         ||         ||         ||  
  //     || using steady logic state   ||            ||             ||             ||         ||         ||         ||  
  //=======================================================================================================================
  // T02 || Validate TX DC             ||            || DC          || DC          || Force 0 ||  450mV  || 850mV   || 
  //     || connection with PMU        ||            ||             ||             ||         ||         ||         ||  
  //     || using steady logic state   ||            ||             ||             ||         ||         ||         ||
  //=======================================================================================================================
  // T03 || Validate TX DC             || DC has     || DC          || DC          || Toggle  ||  650mV  || 650mV   || Pass
  //     || connection with eye        || been       ||             ||             ||         ||         ||         ||  
  //     || and PMU measurement        || tested     ||             ||             ||         ||         ||         ||
  //=======================================================================================================================
  // T04 || AC connection on both TX   ||            || AC          || AC          || Toggle  ||    0mV  ||   0mV   || Pass
  //     || and RX shoould expect 0V   ||            ||             ||             ||         ||         ||         ||  
  //     || meas on both P and N       ||            ||             ||             ||         ||         ||         ||
  //=======================================================================================================================
  // T05 || The change from prev test  || AC has     || DC          || AC          || Toggle  ||  650mV  || 650mV   || Pass
  //     || should re-introduce native || been       ||             ||             ||         ||         ||         ||  
  //     || Vcom from TX.Measuring its || tested     ||             ||             ||         ||         ||         ||
  //     || Vcom validates that prev   ||            ||             ||             ||         ||         ||         ||
  //     || test was truly AC          ||            ||             ||             ||         ||         ||         ||        
  //=======================================================================================================================
  // T06 || Switched AC/DC on TX and   ||            || AC          || DC          || Toggle  ||  650mV  || 650mV   || Pass
  //     || RX connections; check for  ||            ||             ||             ||         ||         ||         ||  
  //     || valid eye                  ||            ||             ||             ||         ||         ||         ||
  //=======================================================================================================================
  // T07 || Eye should fail. PMU will  ||            || Open        || DC          || Toggle  ||  650mV  || 650mV   || Fail
  //     || still measure 650 as the   ||            ||             ||             ||         ||         ||         ||  
  //     || RX is still DC connected   ||            ||             ||             ||         ||         ||         ||
  //=======================================================================================================================
  // R01 || Same as T01                ||            || DC          || DC          || Force 1 ||  850mV  || 450mV   || 
  //=======================================================================================================================
  // R02 || Changing RX from DC to AC  || Change     || DC          || AC          || Force 1 || 1050mV  || 250mV   || 
  //     || should remove the RX bias  || from       ||             ||             ||         ||         ||         ||  
  //     || which will be reflected in || DC to AC   ||             ||             ||         ||         ||         ||
  //     || PMU measurement            || works      ||             ||             ||         ||         ||         ||        
  //=======================================================================================================================
  // R03 || Ensure eye passes. (Needed ||            || DC          || AC          || Toggle  ||  650mV  || 650mV   || Pass
  //     || for next following test)   ||            ||             ||             ||         ||         ||         ||  
  //=======================================================================================================================
  // R04 || Ensure eye fails and PMU   || RX from    || DC          || Open        || Toggle  ||  650mV  || 650mV   || 
  //     || measurement remains same   || connect to ||             ||             ||         ||         ||         ||  
  //     ||                            || OPEN works ||             ||             ||         ||         ||         ||        
  //=======================================================================================================================
 
  StringS patName("PatName");
  std::string testNo("TestNo");

  testNo  = "Test_T01";
  DLOG.Text((testNo + " ...").c_str());
  patName = "ALL_ONE";
  TMResultM result_T01 = CheckConnectByPmu(txPinsP, txPinsN, SERDES_DCL_DC_TO_DUT, patName, rxPinsP, rxPinsN, SERDES_DCL_DC_TO_DUT, false, testNo);
  if (!IsSim())
    CHECK(result_T01 != TM_FAIL);

  testNo = "Test_T02";
  DLOG.Text((testNo + " ...").c_str());
  patName = "ALL_ZERO";
  TMResultM result_T02 = CheckConnectByPmu(txPinsP, txPinsN, SERDES_DCL_DC_TO_DUT, patName, rxPinsP, rxPinsN, SERDES_DCL_DC_TO_DUT, false, testNo);
  if (!IsSim())
    CHECK(result_T02 != TM_FAIL);

  testNo = "Test_T03";
  DLOG.Text((testNo + " ...").c_str());
  patName = "TOGGLE";
  TMResultM result_T03 = CheckConnectByPmu(txPinsP, txPinsN, SERDES_DCL_DC_TO_DUT, patName, rxPinsP, rxPinsN, SERDES_DCL_DC_TO_DUT, true, testNo);
  if (!IsSim())
    CHECK(result_T03 != TM_FAIL);

  testNo = "Test_T04";
  DLOG.Text((testNo + " ...").c_str());
  patName = "TOGGLE";
  TMResultM result_T04 = CheckConnectByPmu(txPinsP, txPinsN, SERDES_DCL_AC_TO_DUT, patName, rxPinsP, rxPinsN, SERDES_DCL_AC_TO_DUT, true, testNo);
  if (!IsSim())
    CHECK(result_T04 != TM_FAIL);

  testNo = "Test_T05";
  DLOG.Text((testNo + " ...").c_str());
  patName = "TOGGLE";
  TMResultM result_T05 = CheckConnectByPmu(txPinsP, txPinsN, SERDES_DCL_DC_TO_DUT, patName, rxPinsP, rxPinsN, SERDES_DCL_AC_TO_DUT, true, testNo);
  if (!IsSim())
    CHECK(result_T05 != TM_FAIL);

  testNo = "Test_T06";
  DLOG.Text((testNo + " ...").c_str());
  patName = "TOGGLE";
  TMResultM result_T06 = CheckConnectByPmu(txPinsP, txPinsN, SERDES_DCL_AC_TO_DUT, patName, rxPinsP, rxPinsN, SERDES_DCL_DC_TO_DUT, true, testNo);
  if (!IsSim())
    CHECK(result_T06 != TM_FAIL);

  testNo = "Test_T07";
  DLOG.Text((testNo + " ...").c_str());
  patName = "TOGGLE";
  TMResultM result_T07 = CheckConnectByPmu(txPinsP, txPinsN, SERDES_DCL_DC_TO_DUT, patName, rxPinsP, rxPinsN, SERDES_DCL_DC_TO_DUT, true, testNo);
  if (!IsSim())
    CHECK(result_T07 != TM_FAIL);

  testNo = "Test_R01";
  DLOG.Text((testNo + " ...").c_str());
  patName = "ALL_ONE";
  TMResultM result_R01 = CheckConnectByPmu(txPinsP, txPinsN, SERDES_DCL_DC_TO_DUT, patName, rxPinsP, rxPinsN, SERDES_DCL_DC_TO_DUT, false, testNo);
  if (!IsSim())
    CHECK(result_R01 != TM_FAIL);

  testNo = "Test_R02";
  DLOG.Text((testNo + " ...").c_str());
  patName = "ALL_ONE";
  TMResultM result_R02 = CheckConnectByPmu(txPinsP, txPinsN, SERDES_DCL_DC_TO_DUT, patName, rxPinsP, rxPinsN, SERDES_DCL_AC_TO_DUT, false, testNo);
  if (!IsSim())
    CHECK(result_R02 != TM_FAIL);

  testNo = "Test_R03";
  DLOG.Text((testNo + " ...").c_str());
  patName = "TOGGLE";
  TMResultM result_R03 = CheckConnectByPmu(txPinsP, txPinsN, SERDES_DCL_DC_TO_DUT, patName, rxPinsP, rxPinsN, SERDES_DCL_AC_TO_DUT, true, testNo);
  if (!IsSim())
    CHECK(result_R03 != TM_FAIL);

  testNo = "Test_R04";
  DLOG.Text((testNo + " ...").c_str());
  patName = "TOGGLE";
  TMResultM result_R04 = CheckConnectByPmu(txPinsP, txPinsN, SERDES_DCL_DC_TO_DUT, patName, rxPinsP, rxPinsN, SERDES_DCL_AC_TO_DUT, false, testNo);
  if (!IsSim())
    CHECK(result_R04 != TM_FAIL);

  SERDES.Disconnect(AllPins, SERDES_DCL_TO_DUT);
  // reset VI setup
  VI.Initialize(rxPinsP);
  VI.Initialize(rxPinsN);
}
#endif

