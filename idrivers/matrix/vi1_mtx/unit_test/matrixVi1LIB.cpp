/*************************************************************************\
* (c) Copyright 2017-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This unit tests all the functionality of the MATRIX VI1 driver.

#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif

#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SitelessHwResource.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "XDB/Phoenix/derived/registers/PHX_VI1.h"

#define TEST_LoadBoardCheck
#if 0
#define TEST_CONNECT_STATE  // for investigating SPR 172910, run this TEST and none of the following tests
#else
#define TEST_SETUP
#define TEST_SYS
#define TEST_DEFAULTS
#define NEGATIVE_TESTS
#define TEST_LEAF_CONNECTION
#define TEST_PAIR_CONNECTION
#define TEST_OVERLAY_CONNECTIONS
#define TEST_PIN_QUERY
#define TEST_VI_CONNECT
#define TEST_VI_CONNECT_MATRIX
#endif

using namespace LTXC;

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  double gangMultiplier(1.0);
  double const ACC_LS(0.25); // 25%
  double const ACC_RS(0.15); // 15%
  double const DELAY_GATE_OFF(0.5 msec);

  // return true is on simulator
  bool isSim() {
    static bool isSim(LTXC::Core::TesterBusIf().isSimMode());
    return isSim;
  }
  bool isEut() {
    static bool isEut(isSim() && SYS.GetProgramFileName().Length() == 0);
    return isEut;
  }
  const bool isVTAP(Core::TesterBusIf().getSystemTypeName() == "VTAP");  // VTAP is the internal name for DxV systems
  const bool isPHX(!(LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))); // is tester type Phoenix

  int isDebug() {
    static int debug(0);
    static bool first(true);
    if ( first ) {
      first = false;
      char *tmp = getenv("VI1_DEBUG");
      if ( NULL != tmp ) {
        debug = ('\0' == *tmp) ? 1 : strtol(tmp, 0, 10);
      }
    }
    return debug;
  }

  void Breakpoint(const char* BPName, std::string const &udata = "") {
    if (RunTime.BreakpointActive(BPName)) {
      StringS UserStr = "At Breakpoint: ";
      UserStr += BPName;
      if (!udata.empty()) {
        UserStr += " - ";
        UserStr += udata.c_str();
      }
      RunTime.Breakpoint(BPName, UserStr);
    }
  }

  void testHeader(std::string const &str, bool isSkip = false) {
    static char const padding[] = "********************";
    // : "----------");
    std::cout << "\n" << padding << " ";
    if (isSkip)
      std::cout << "Skipping ";
    std::cout << str << " " << padding << std::endl;
  }

#define TestHeader(str, isSkip) \
  if (isSkip) {                 \
    testHeader(str, true);      \
    return;                     \
  }                             \
  testHeader(str);

  void subTestHeader(std::string const &str) {
    static char const padding[] = "----------";
    std::cout << padding << " " << str << " " << padding << std::endl;
  }

  void printDebugMeas(FloatM const &result, FloatM const &vForce, FloatM const &rExpected, FloatM const &rResolution) {
    std::cout<<"\t Current="<<std::setw(8)<<result<<" \t expected="<<vForce / rExpected
             <<"A\n\t Load   ="<<std::setw(8)<<vForce / result<<"ohm\t expected="<<rExpected<<"ohm +/-"<<rResolution<<std::endl;
  }

  void processEvent(UTL_DRIVER_EVENT event) {
    static UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
    dvrMgr->GetDriver("system_phx")->ProcessEvent(event);
    dvrMgr->GetDriver("vi1_mtx")   ->ProcessEvent(event);
    dvrMgr->GetDriver("vi1_tmu")   ->ProcessEvent(event);
    dvrMgr->GetDriver("vi1")       ->ProcessEvent(event);
  }

  bool findSubStr(const char *s1, const char *s2) {
    char c, match(*s2++);
    while ((c = *s1++) && (c != match));
    if (c != 0)
      while ((c = *s1++) && (match = *s2++) && (match == c));      
    return (match == 0) && (c != 0);
  }

  const std::string &findMtxRlyName(const Core::Resource &rsrc) {
    std::vector<const Core::ResourceId*> rIds;
    Core::ResourceManager::Reference().findIntersectingResources(rsrc, rIds);
    for(int i(0); i< rIds.size(); ++i)
      if (findSubStr(rIds[i]->getName().c_str(), ".MtxHw_C"))
        return rIds[i]->getName();
    return rsrc.getName();
  }

  void printMtxSetting(Core::HWContext &hwc, PinML const &pins, std::string const &what) {
    utl_IPinML ipins(UTL_GetInternalPinML(pins));
    const Core::Resource &ipinRsrc(ipins.GetFilteredTesterBusResource());
    std::cout<<"\n    MtxSetup for: "<<what<<" : "<<ipinRsrc;
    Core::Register &reg(hwc.getRegister());
    int  slotNum( -1 );
    for(Core::SlotRsrcIter sItr(ipinRsrc); !sItr.atEnd(); ++sItr) {
      Core::RegisterBus *rbus(sItr.getInstrument().getBus().findRegisterBus("MatrixBus"));
      if (!rbus) {
        std::cout<<" No Matrix for slot:"<<sItr.getSlotId()<<std::endl;
        continue;
      }
      if (sItr.getSlotId() != slotNum)
        std::cout << std::endl;
      slotNum = sItr.getSlotId();
      Core::SitelessHwResource mtxRsrcs(rbus->getRsrcId());
      unsigned int aval(0);
      for(Core::RsrcItemIter rItr(mtxRsrcs); !rItr.atEnd(); ++rItr) {
        reg.setResource(*rItr);
        unsigned int rval(reg.read(PHX_VI1x::SPIBUS::SMTX::RLY));
        aval |= rval;
        if (rval != 0) {
          std::cout << "\t  " << setfill(' ') << left << setw(20)<<findMtxRlyName(*rItr) << "\t RLY=0x" << std::hex 
                    << setfill('0') << setw(2) << rval << setfill(' ')<<setw(0) << right <<std::dec << "=";
          if (MATRIX_PATH_ALTB_HF & rval) std::cout << 'B';
          if (MATRIX_PATH_ALTA_HF & rval) std::cout << 'A';
          if (MATRIX_PATH_D_HF & rval) std::cout << 'd';
          if (MATRIX_PATH_C_HF & rval) std::cout << 'c';
          if (MATRIX_PATH_B_HF & rval) std::cout << 'b';
          if (MATRIX_PATH_A_HF & rval) std::cout << 'a';
          std::cout << std::endl;
        }
      }
      if (aval == 0)
        std::cout << "\t  ==>> No Matrix programming for slot: " << sItr.getSlotId() << " <<== " << std::endl;
    }
    std::cout<<std::endl;
  }

    // SPR174166 Workarounds for MATRIX.GetConnectState and mtxPM->ReadProperty
    // Read it 2 times and return the second read
    ConnectStateM MATRIX_GetConnectState(const PinM  &PinA,const PinM  &PinB, const MatrixConnectModeM &Mode = MATRIX_MODE_FORCE_ONLY)
    {
        MATRIX.GetConnectState(PinA,PinB,Mode);
        return MATRIX.GetConnectState(PinA,PinB,Mode);
    }

    ConnectStateM1D MATRIX_GetConnectState(const PinML &PinA,const PinML &PinB, const MatrixConnectModeM &Mode = MATRIX_MODE_FORCE_ONLY)
    {
        MATRIX.GetConnectState(PinA,PinB,Mode);
        return MATRIX.GetConnectState(PinA,PinB,Mode);
    }

    ConnectStateM MATRIX_GetConnectState(const PinM  &Pin, const MatrixConnectModeM &Mode = MATRIX_MODE_FORCE_ONLY)
    {
        MATRIX.GetConnectState(Pin,Mode);
        return MATRIX.GetConnectState(Pin,Mode);
    }

    ConnectStateM1D MATRIX_GetConnectState(const PinML &Pins, const MatrixConnectModeM &Mode = MATRIX_MODE_FORCE_ONLY)
    {
        MATRIX.GetConnectState(Pins,Mode);
        return MATRIX.GetConnectState(Pins,Mode);
    }

    void MATRIX_ReadProperty(UTL_PROPERTY_MANAGER *mtxPM, enum MATRIX_PR matrix_pr, const PinML &Pins, UTL::UTL_MATRIX_RELAY_STATE_STRUCT &relaysSupported)
    {
        mtxPM->ReadProperty(matrix_pr, Pins, relaysSupported);
        mtxPM->ReadProperty(matrix_pr, Pins, relaysSupported);
    }

}

//----------------------------------------------------------------------------

#ifdef TEST_LoadBoardCheck
// This must be the first test
TEST (LoadBoardCheck)
{
  testHeader("LoadBoardCheck");
  if ( isVTAP )
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1706, 0, 100))); // SQA DxV fixture
  else if ( isPHX )
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1505, 0, 100))); // CCTest load board
  else
    UT_LoadBoardInfo();  // print installed load board
}
#endif

//----------------------------------------------------------------------------

#ifdef TEST_CONNECT_STATE
// N.B. If this test is enabled, then
// [a] the DelayManager->WaitForSytem() call in /vobs/idrivers/matrix/apps/matrix.cpp GetConnectState() methods should be commented out
// [b] if the error bit was set (e1 == true), add code to clear it via a write to PHX_VI1x::SPIBUS::SMTX::STATUS
TEST( ConnectState )
{
  testHeader("ConnectState");

  static UTL_DELAY_MANAGER    *DelayManager = UTL_DELAY_MANAGER::GetDelayManager();

  bool b1(false), b2(false), b3(false), b4(false), e1(false);
  //int rval(0);
  utl_IPinML ipins(UTL_GetInternalPinML("pin1"));
  const Core::Resource &ipinRsrc(ipins.GetFilteredTesterBusResource());
  Core::SlotRsrcIter sItr(ipinRsrc); // only one slot
  Core::RegisterBus *rbus(sItr.getInstrument().getBus().findRegisterBus("MatrixBus"));
  Core::HwStatus::ItemPtr itemPtr = rbus->getStatusItem("MtxBusyDly");
  Core::HwStatus::ItemPtr itemPtrErr = rbus->getStatusItem("MtxERR");

  Core::RegisterBus *seg1(sItr.getInstrument().getBus().findRegisterBus("Seg1"));
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus(*seg1);

  PinML pins("pin1+pin2");
  PinML otherPins("pin3+pin4+alt1+alt2+alt3+alt4");
  PinML allPins(pins+otherPins);

  for(int i(1); i <= 10000; ++i) {

      b1 = itemPtr->isClear();
      MATRIX.Disconnect(allPins, true); // clean all
      b2 = itemPtr->isClear();
      DelayManager->WaitForSystem();
      b3 = itemPtr->isClear();
      //rval = reg.read(PHX_VI1x::SEG1::CPID::GPIO); // should take 900ns
      if(MATRIX.GetConnectState(allPins) != CONNECT_OFF) { 
          b4 = itemPtr->isClear();
          e1 = itemPtrErr->isSet();
          CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(allPins));
          //std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " rval 0x" << std::hex << rval << std::dec << " loop " << i << std::endl; // 7 fails
          std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " e1 " << e1 << " loop " << i << std::endl; // 7 fails
      }

      // Leaf method
      b1 = itemPtr->isClear();
      MATRIX.Connect(pins);  // Leaf close method
      b2 = itemPtr->isClear();
      DelayManager->WaitForSystem();
      b3 = itemPtr->isClear();
      //rval = reg.read(PHX_VI1x::SEG1::CPID::GPIO);
      if(MATRIX.GetConnectState(pins) != CONNECT_ON) {
          b4 = itemPtr->isClear();
          e1 = itemPtrErr->isSet();
          CHECK_EQUAL(CONNECT_ON, MATRIX.GetConnectState(pins));
          //std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " rval 0x" << std::hex << rval << std::dec << " loop " << i << std::endl; // 0 fails
          std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " e1 " << e1 << " loop " << i << std::endl; // 0 fails
      }

      if(MATRIX.GetConnectState(pins[0]) != CONNECT_ON) {
          b4 = itemPtr->isClear();
          e1 = itemPtrErr->isSet();
          CHECK_EQUAL(CONNECT_ON, MATRIX.GetConnectState(pins[0]));
          //std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " rval 0x" << std::hex << rval << std::dec << " loop " << i << std::endl; // 0 fails
          std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " e1 " << e1 << " loop " << i << std::endl; // 0 fails
      }
      
      if(MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY) != CONNECT_ON) {
          b4 = itemPtr->isClear();
          e1 = itemPtrErr->isSet();
          CHECK_EQUAL(CONNECT_ON, MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));
          //std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " rval 0x" << std::hex << rval << std::dec << " loop " << i << std::endl; // 0 fails
          std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " e1 " << e1 << " loop " << i << std::endl; // 0 fails
      }

      if(MATRIX.GetConnectState(pins[0], MATRIX_MODE_FORCE_ONLY) != CONNECT_ON) {
          b4 = itemPtr->isClear();
          e1 = itemPtrErr->isSet();
          CHECK_EQUAL(CONNECT_ON, MATRIX.GetConnectState(pins[0], MATRIX_MODE_FORCE_ONLY));
          //std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " rval 0x" << std::hex << rval << std::dec << " loop " << i << std::endl; // 0 fails
          std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " e1 " << e1 << " loop " << i << std::endl; // 0 fails
      }

      if(MATRIX.GetConnectState(otherPins) != CONNECT_OFF) {
          b4 = itemPtr->isClear();
          e1 = itemPtrErr->isSet();
          CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(otherPins));
          //std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " rval 0x" << std::hex << rval << std::dec << " loop " << i << std::endl; // 3 fails
          std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " e1 " << e1 << " loop " << i << std::endl; // 3 fails
      }

      if(MATRIX.GetConnectState(otherPins, MATRIX_MODE_SENSE_ONLY) != CONNECT_OFF)  {
          b4 = itemPtr->isClear();
          e1 = itemPtrErr->isSet();
          CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(otherPins, MATRIX_MODE_SENSE_ONLY));
          //std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " rval 0x" << std::hex << rval << std::dec << " loop " << i << std::endl; // 5 fails
          std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " e1 " << e1 << " loop " << i << std::endl; // 5 fails
      }
    
      b1 = itemPtr->isClear();
      MATRIX.Disconnect(pins, false);
      b2 = itemPtr->isClear();
      DelayManager->WaitForSystem();
      b3 = itemPtr->isClear();
      //rval = reg.read(PHX_VI1x::SEG1::CPID::GPIO);
      if(MATRIX.GetConnectState(pins) != CONNECT_OFF) {
          b4 = itemPtr->isClear();
          e1 = itemPtrErr->isSet();
          CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(pins));
          //std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4  << " rval 0x" << std::hex << rval << std::dec << " loop " << i << std::endl; // 4 fails
          std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " e1 " << e1 << " loop " << i << std::endl; // 4 fails
      }

      if(MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY) != CONNECT_OFF)  {
          b4 = itemPtr->isClear();
          e1 = itemPtrErr->isSet();
          CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));
          //std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4  << " rval 0x" << std::hex << rval << std::dec << " loop " << i << std::endl; // 13 fails
          std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " e1 " << e1 << " loop " << i << std::endl; // 13 fails
      }

      // Connect Sense only - Leaf method
      b1 = itemPtr->isClear();
      MATRIX.Connect(pins, MATRIX_MODE_SENSE_ONLY);  // Leaf close method
      b2 = itemPtr->isClear();
      DelayManager->WaitForSystem();
      b3 = itemPtr->isClear();
      //rval = reg.read(PHX_VI1x::SEG1::CPID::GPIO);
      if(MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY) != CONNECT_OFF) { // Force should be open 
          b4 = itemPtr->isClear();
          e1 = itemPtrErr->isSet();
          CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));
          //std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4  << " rval 0x" << std::hex << rval << std::dec << " loop " << i << std::endl; // 3 fails
          std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " e1 " << e1 << " loop " << i << std::endl; // 3 fails
      }
 
      if(MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY) != CONNECT_ON) { // Sense should be closed
          b4 = itemPtr->isClear();
          e1 = itemPtrErr->isSet();
          CHECK_EQUAL(CONNECT_ON, MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));
          //std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4  << " rval 0x" << std::hex << rval << std::dec << " loop " << i << std::endl; // 0 fails
          std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " e1 " << e1 << " loop " << i << std::endl; // 0 fails
      }
  
      b1 = itemPtr->isClear();
      MATRIX.Disconnect(pins, false);
      b2 = itemPtr->isClear();
      DelayManager->WaitForSystem();
      b3 = itemPtr->isClear();
      //rval = reg.read(PHX_VI1x::SEG1::CPID::GPIO);
      if(MATRIX.GetConnectState(pins) != CONNECT_OFF) {
          b4 = itemPtr->isClear();
          e1 = itemPtrErr->isSet();
          CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(pins));
          //std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4  << " rval 0x" << std::hex << rval << std::dec << " loop " << i << std::endl; // 4 fails
          std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " e1 " << e1 << " loop " << i << std::endl; // 4 fails
      }

      if(MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY) != CONNECT_OFF)  {
          b4 = itemPtr->isClear();
          e1 = itemPtrErr->isSet();
          CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));
          //std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4  << " rval 0x" << std::hex << rval << std::dec << " loop " << i << std::endl; // 17 fails
          std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " e1 " << e1 << " loop " << i << std::endl; // 17 fails
      }
      if(MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY) != CONNECT_OFF) { // Force should be open
          b4 = itemPtr->isClear();
          e1 = itemPtrErr->isSet();
          CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));
          //std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4  << " rval 0x" << std::hex << rval << std::dec << " loop " << i << std::endl; // 20 fails
          std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " e1 " << e1 << " loop " << i << std::endl; // 20 fails
      }
      if(MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY) != CONNECT_OFF) { // Sense should be open
          b4 = itemPtr->isClear();
          e1 = itemPtrErr->isSet();
          CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));
          //std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4  << " rval 0x" << std::hex << rval << std::dec << " loop " << i << std::endl; // 14 fails
          std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " e1 " << e1 << " loop " << i << std::endl; // 14 fails
      }

      b1 = itemPtr->isClear();
      MATRIX.Disconnect(pins, false);
      b2 = itemPtr->isClear();
      DelayManager->WaitForSystem();
      b3 = itemPtr->isClear();
      //rval = reg.read(PHX_VI1x::SEG1::CPID::GPIO);
      if(MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY) != CONNECT_OFF) { // Force should be open
          b4 = itemPtr->isClear();
          e1 = itemPtrErr->isSet();
          CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));
          //std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4  << " rval 0x" << std::hex << rval << std::dec << " loop " << i << std::endl; // 17 fails
          std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " e1 " << e1 << " loop " << i << std::endl; // 17 fails
      }
      if(MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY) != CONNECT_OFF) { // Sense should be open
          b4 = itemPtr->isClear();
          e1 = itemPtrErr->isSet();
          CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));
          //std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4  << " rval 0x" << std::hex << rval << std::dec << " loop " << i << std::endl; // 22 fails
          std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " e1 " << e1 << " loop " << i << std::endl; // 22 fails
      }

      // Connect Force only - Leaf method
      b1 = itemPtr->isClear();
      MATRIX.Connect(pins, MATRIX_MODE_FORCE_ONLY);
      b2 = itemPtr->isClear();
      DelayManager->WaitForSystem();
      b3 = itemPtr->isClear();
      //rval = reg.read(PHX_VI1x::SEG1::CPID::GPIO);
      if(MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY) != CONNECT_ON) {  // Force should be closed
          b4 = itemPtr->isClear();
          e1 = itemPtrErr->isSet();
          CHECK_EQUAL(CONNECT_ON, MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));
          //std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4  << " rval 0x" << std::hex << rval << std::dec << " loop " << i << std::endl; // 0 fails
          std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " e1 " << e1 << " loop " << i << std::endl; // 0 fails
      }
      if(MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY) != CONNECT_OFF) { // Sense should be open
          b4 = itemPtr->isClear();
          e1 = itemPtrErr->isSet();
          CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));
          //std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4  << " rval 0x" << std::hex << rval << std::dec << " loop " << i << std::endl; // 6 fails
          std::cout << "line " << __LINE__ << " b1 " << b1 << " b2 " << b2 << " b3 " << b3 << " b4 " << b4 << " e1 " << e1 << " loop " << i << std::endl; // 6 fails
      }
  }
}
#endif

//--------------------------------------------------------------------------------------

#ifdef TEST_SETUP
TEST( Setup )
{
  testHeader("Setup");
  // run both on simulator and tester
  Expression expr(Expression::Find("GangMultiplier"));
  if (!expr.Valid())
    std::cout << "\nTesting in non-ganged mode." << std::endl;
  else {
    // retrieve gangMultiplier
    gangMultiplier = expr.GetFloatValue().GetScalarValue();
    std::cout << "\nTesting in ";
    if (gangMultiplier < 2)
      std::cout << "non-ganged";
    else
      std::cout << "gang by " << static_cast<int>(gangMultiplier);
    std::cout << " mode." << std::endl;
  }
  Breakpoint("SetupGang");
}
#endif

#ifdef TEST_SYS
// Test the SYS API's that return information specific to this instrument
namespace {
  struct Test_SysInfo {
    int  slot;
    int  prefix;
    int  partNumber;
    int  variation;
  };
}

TEST( SYS )
{
  // run with non ganged and on simulator EUT only
  TestHeader("SYS", !isEut() || gangMultiplier != 1.0);

  // Test_SysInfo[] needs to match the unison_config PHX_VI1x content
  std::vector<Test_SysInfo> const values {
    {  2, 979, 1708, 0, },
    {  3, 979, 1708, 0, }
  };

  std::cout << "\t   SYS.GetHardwareType" << std::endl;
  for ( auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr ) {
    Test_SysInfo const &tsi(*itr);
    BoolS slotValid(false);
    StringS1D Info = SYS.GetHardwareType(tsi.slot, slotValid);
    CHECK_EQUAL(true, slotValid);
    if ( slotValid ) {
      CHECK_EQUAL(1, Info.GetSize());
      bool found_VI1(false);
      for ( RStringS1DIter instr = Info.Begin(); ! instr.End(); ++instr ) {
        if (isDebug())
          std::cout << "Slot: " << std::setw(2) << tsi.slot << ", Instrument: " << *instr << std::endl;
        if (*instr == "VI1")
          found_VI1 = true;
      }
      CHECK_EQUAL(true, found_VI1);
    }
  }

  std::cout << "\t   SYS.TesterBoardInfo" << std::endl;
  for ( auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr ) {
    Test_SysInfo const &tsi(*itr);
    BoolS slotValid(false);
    BoardInfoStruct Info = SYS.TesterBoardInfo(TESTHEAD_CRATE, tsi.slot, slotValid);
    CHECK_EQUAL(true, slotValid);
    if ( slotValid ) {
      if ( isDebug() ) {
        std::cout << "Slot: " << std::setw(2) << std::setfill(' ') << tsi.slot << ", Instrument: " << Info.PartName
                  << " " << std::setw(3) << Info.Prefix << "-" << std::setw(4) << Info.PartNumber << "-" << std::setw(2) << std::setfill('0') << Info.Variation << " Rev(" << Info.Revision
                  << "), Serial# : " << std::setw(8) << Info.SerialNumber << ", EEPROM Last Updated : \'" << Info.Date << "\'"
                  << std::endl;
      }
      CHECK_EQUAL("PHX_VI1x", Info.PartName);
      CHECK_EQUAL(tsi.prefix, Info.Prefix);
      CHECK_EQUAL(tsi.partNumber, Info.PartNumber);
      CHECK_EQUAL(tsi.variation, Info.Variation);
      // Skip checking of Info.Revision, it isn't available in simulation mode
      //CHECK(Info.SerialNumber == "0");
      CHECK_EQUAL("0", Info.SerialNumber );
      // Skip checking of Info.Date, it isn't available in simulation mode
    }
  }
}
#endif

// Test the default property values
#ifdef  TEST_DEFAULTS
TEST( Defaults )
{
  // run both on simulator and tester
  // run on tester to exercise init/sot/eot code accessing hw
  testHeader("Defaults");

  processEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD); // gcov

  PinML allPins("VI1Pins");
  allPins += "altPins";
  for (int cnt(0); cnt < 3; ++cnt) {
    switch (cnt) {
    case 0: processEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD); break;
    case 1: processEvent(UTL_DRIVER_EVENT_PROGRAM_START); break;
    case 2: processEvent(UTL_DRIVER_EVENT_END_OF_TEST); break;
    default: break;
    }
    CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(allPins, MATRIX_MODE_FORCE_ONLY));
    CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(allPins, MATRIX_MODE_SENSE_ONLY));
  }
  // perform all tests in sot state 
  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);
}
#endif

#ifdef  NEGATIVE_TESTS
// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// Running matrixVi1EUT.ut generate the error. Error gold file is copy of it.
// to generate EUT.err gold files
//   setenv LTX_UT_ERROR_HANDLER Learn
// These unsupported and invalid parameters APIs do not depend on gang thus just test them in unganged mode only.
TEST( NegativeTests )
{
  // run with non ganged and on simulator EUT only
  TestHeader("NegativeTests", !isEut() || gangMultiplier != 1.0);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  PinML pin12("pin1+pin2");
  PinML pin3("pin3");
  PinML pin5("pin5");
  PinML altPins("alt1+alt2");
  PinML matrixPins("altPins");
  PinML allPins(pin12+pin3+pin5+matrixPins);

  std::cout << "\n ********* Negative Testing" << std::endl;

  ConnectStateM1D stateM1D;
  ConnectStateM stateM;

  // Path method
  MATRIX.Connect(pin12, pin3, true);              //  mismatched pins
  MATRIX.Connect(pin3, pin12, false);             //  mismatched pins
  MATRIX.Connect(pin3, pin5, false);              //  mismatched boards
  stateM1D = MATRIX.GetConnectState(pin12, pin3); //  mismatched pins

  MATRIX.Connect(pin12, MATRIX_MODE_LOSENSE_ONLY);                    //  invalid mode
  stateM1D = MATRIX.GetConnectState(pin12, MATRIX_MODE_LOSENSE_ONLY); //  invalid mode
  MATRIX.Disconnect(pin12, false, MATRIX_MODE_LOSENSE_ONLY);          //  invalid mode
  stateM1D = MATRIX.GetConnectState(pin12, MATRIX_MODE_LOSENSE_ONLY); //  invalid mode
  MATRIX.Connect(pin12, matrixPins, true, MATRIX_MODE_LOSENSE_ONLY);  //  invalid mode

  MATRIX.Connect("pin1a", "alterr1", true); //  mismatched ports
  MATRIX.Connect("pin1c", "alterr2", true); //  mismatched boards
  MATRIX.Connect("pin1a+pin1c", "pin1b+pin1d", false); // already assigned channel

  //  do not allow Connect or Disconnect in a data sequence
  //
  SEQ.DeleteAll();
  SEQ.BeginRecording("HH_VI_Seq_NegativeTest");
  {
    MATRIX.Connect(pin12);  // Leaf close method
    MATRIX.Connect(pin12, MATRIX_MODE_SENSE_ONLY);  // Leaf close method
    MATRIX.Connect(pin12, altPins, true);
    MATRIX.Connect(pin12, altPins, false);
    MATRIX.Connect(pin12, altPins, true, MATRIX_MODE_FORCE_ONLY);
    MATRIX.Disconnect(pin12, false, MATRIX_MODE_FORCE_ONLY);
    MATRIX.Disconnect(allPins, false);
    MATRIX.Disconnect(allPins, true); // clean all
  }
  SEQ.EndRecording();
  SEQ.DeleteAll();
}
#endif

#ifdef  TEST_LEAF_CONNECTION
TEST( Leaf_Connection )
{
  // run both on simulator and tester
  testHeader("Test Leaf Connection");

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  PinML pins("pin1+pin2");
  PinML otherPins("pin3+pin4+alt1+alt2+alt3+alt4");
  PinML allPins(pins+otherPins);

  UTL_PROPERTY_MANAGER *mtxPM(UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("matrix"));
  typedef EnumS1D<MATRIX_GDT_RELAY_ID> MatrixGDTRelayIdS1D;
  MATRIX_CONNECT_MODE cMode(MATRIX_MODE_FORCE_ONLY);
  UTL::MatrixGDTRelayID2D mtxRelayStateM2D(allPins.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
  UTL::UTL_MATRIX_RELAY_STATE_STRUCT relaysClosed(mtxRelayStateM2D, cMode);
  {
    UTL::MatrixGDTRelayID2D mtxRelaysSupp(allPins.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
    UTL::UTL_MATRIX_RELAY_STATE_STRUCT relaysSupported(mtxRelaysSupp, cMode);
    MATRIX_ReadProperty(mtxPM, MATRIX_GDT_PR_RELAYOPEN, allPins, relaysSupported);

    MatrixGDTRelayIdS1D expVal(UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
    expVal[MATRIX_GDT_RELAY_ID_A_HF   -1] = MATRIX_GDT_RELAY_ID_A_HF;
    expVal[MATRIX_GDT_RELAY_ID_B_HF   -1] = MATRIX_GDT_RELAY_ID_B_HF;
    expVal[MATRIX_GDT_RELAY_ID_C_HF   -1] = MATRIX_GDT_RELAY_ID_C_HF;
    expVal[MATRIX_GDT_RELAY_ID_D_HF   -1] = MATRIX_GDT_RELAY_ID_D_HF;
    expVal[MATRIX_GDT_RELAY_ID_ALTA_HF-1] = MATRIX_GDT_RELAY_ID_ALTA_HF;

    expVal[MATRIX_GDT_RELAY_ID_A_HS   -1] = MATRIX_GDT_RELAY_ID_A_HS;
    expVal[MATRIX_GDT_RELAY_ID_B_HS   -1] = MATRIX_GDT_RELAY_ID_B_HS;
    expVal[MATRIX_GDT_RELAY_ID_C_HS   -1] = MATRIX_GDT_RELAY_ID_C_HS;
    expVal[MATRIX_GDT_RELAY_ID_D_HS   -1] = MATRIX_GDT_RELAY_ID_D_HS;
    expVal[MATRIX_GDT_RELAY_ID_ALTA_HS-1] = MATRIX_GDT_RELAY_ID_ALTA_HS;

    UTL::MatrixGDTRelayID2D expSupport(allPins.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX);
    utl_IPinML ipins(UTL_GetInternalPinML(allPins));
    for(utl_IPinMLIter piter(ipins.Begin()); !piter.End(); ++piter)
      expSupport[piter->GetSite()][piter->GetPinIndex()] = expVal;

    CHECK_EQUAL(expSupport, relaysSupported.RelaysId);
#if 0
    printGdtRelayState(allPins, "Relays Supported", relaysSupported.RelaysId);
    printGdtRelayState(allPins, "Relays Expected",  expSupport);
#endif
  }

  MATRIX.Disconnect(allPins, true); // clean all
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pins));
  MATRIX_ReadProperty(mtxPM, MATRIX_GDT_PR_RELAYCLOSE, allPins, relaysClosed);
  CHECK_EQUAL(UTL::MATRIX_GDT_RELAY_ID_NONE, mtxRelayStateM2D);
#if 0
  printGdtRelayState(allPins, "Relays Closed after init", relaysClosed.RelaysId);
  printMtxSetting(hwc, allPins, "Init setup");
#endif

  // Leaf method
  MATRIX.Connect(pins);  // Leaf close method
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins[0]));

  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins[0], MATRIX_MODE_FORCE_ONLY));
#if 0
  printMtxSetting(hwc, allPins, "Leaf tracking closed");
#endif

  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(otherPins));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(otherPins, MATRIX_MODE_SENSE_ONLY));
    
  MATRIX_ReadProperty(mtxPM, MATRIX_GDT_PR_RELAYCLOSE, allPins, relaysClosed);
#if 0
  printGdtRelayState(allPins, "Relays Closed after pinConnect", relaysClosed.RelaysId);
#endif
  Breakpoint("LeafConnect", "Step1: pin1&2 connected with tracking");

  {
    PinML pin2("pin2");
    UTL::MatrixGDTRelayID2D mtxOpen(pin2.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
    mtxOpen[SITE_1][0][MATRIX_GDT_RELAY_ID_B_HS -1] = MATRIX_GDT_RELAY_ID_B_HS;
    if ( ActiveSites.IsSiteEnabled( SITE_2 ) )
      mtxOpen[SITE_2][0][MATRIX_GDT_RELAY_ID_C_HF -1] = MATRIX_GDT_RELAY_ID_C_HF;
    mtxOpen[SITE_3][0][MATRIX_GDT_RELAY_ID_D_HS -1] = MATRIX_GDT_RELAY_ID_D_HS;
    if ( ActiveSites.IsSiteEnabled( SITE_4 ) )
      mtxOpen[SITE_4][0][MATRIX_GDT_RELAY_ID_A_HF -1] = MATRIX_GDT_RELAY_ID_A_HF;
    UTL::UTL_MATRIX_RELAY_STATE_STRUCT rOpen(mtxOpen, cMode);

    PinML pin3("pin3");
    MATRIX_CONNECT_MODE tMode(MATRIX_MODE_TRACKING);
    UTL::MatrixGDTRelayID2D mtxCloseT(pin3.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
    if ( ActiveSites.IsSiteEnabled( SITE_2 ) )
      mtxCloseT[SITE_2][0][MATRIX_GDT_RELAY_ID_D_HF -1] = MATRIX_GDT_RELAY_ID_D_HF;
    mtxCloseT[SITE_3][0][MATRIX_GDT_RELAY_ID_A_HF -1] = MATRIX_GDT_RELAY_ID_A_HF;
    UTL::UTL_MATRIX_RELAY_STATE_STRUCT rCloseT(mtxCloseT, tMode);

    PinML pin4("pin4");
    UTL::MatrixGDTRelayID2D mtxCloseI(pin4.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
    mtxCloseI[SITE_1][0][MATRIX_GDT_RELAY_ID_C_HF -1] = MATRIX_GDT_RELAY_ID_C_HF;
    if ( ActiveSites.IsSiteEnabled( SITE_2 ) )
      mtxCloseI[SITE_2][0][MATRIX_GDT_RELAY_ID_ALTA_HS -1] = MATRIX_GDT_RELAY_ID_ALTA_HS;
    UTL::UTL_MATRIX_RELAY_STATE_STRUCT rCloseI(mtxCloseI, cMode);

    mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYCLOSE, pin3, rCloseT);
    mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYCLOSE, pin4, rCloseI);
    mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYOPEN,  pin2, rOpen);

    UTL::MatrixGDTRelayID2D mtxState2(allPins.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
    UTL::UTL_MATRIX_RELAY_STATE_STRUCT rlyAfterA(mtxState2, cMode);
    MATRIX_ReadProperty(mtxPM, MATRIX_GDT_PR_RELAYCLOSE, allPins, rlyAfterA);

    UTL::MatrixGDTRelayID2D expState(relaysClosed.RelaysId);
    expState[SITE_1][1][MATRIX_GDT_RELAY_ID_B_HS -1] = MATRIX_GDT_RELAY_ID_NONE; // Site1-Pin2 HS opened
    if ( ActiveSites.IsSiteEnabled( SITE_2 ) )
      expState[SITE_2][1][MATRIX_GDT_RELAY_ID_C_HF -1] = MATRIX_GDT_RELAY_ID_NONE; // Site2-Pin2 HF opened
    expState[SITE_3][1][MATRIX_GDT_RELAY_ID_D_HS -1] = MATRIX_GDT_RELAY_ID_NONE; // Site3-Pin2 HS opened
    if ( ActiveSites.IsSiteEnabled( SITE_4 ) )
      expState[SITE_4][1][MATRIX_GDT_RELAY_ID_A_HF -1] = MATRIX_GDT_RELAY_ID_NONE; // Site4-Pin2 HF opened
    if ( ActiveSites.IsSiteEnabled( SITE_2 ) ) {
      expState[SITE_2][2][MATRIX_GDT_RELAY_ID_D_HF -1] = MATRIX_GDT_RELAY_ID_D_HF; // Site2-Pin3 HF closed (tracking)
      expState[SITE_2][2][MATRIX_GDT_RELAY_ID_D_HS -1] = MATRIX_GDT_RELAY_ID_D_HS; // Site2-Pin3 HS closed (tracking)
    }
    expState[SITE_3][2][MATRIX_GDT_RELAY_ID_A_HF -1] = MATRIX_GDT_RELAY_ID_A_HF; // Site2-Pin3 HF closed (tracking)
    expState[SITE_3][2][MATRIX_GDT_RELAY_ID_A_HS -1] = MATRIX_GDT_RELAY_ID_A_HS; // Site2-Pin3 HS closed (tracking)
    expState[SITE_1][3][MATRIX_GDT_RELAY_ID_C_HF -1] = MATRIX_GDT_RELAY_ID_C_HF; // Site1-Pin4 HF-C closed
    if ( ActiveSites.IsSiteEnabled( SITE_2 ) )
      expState[SITE_2][3][MATRIX_GDT_RELAY_ID_ALTA_HS-1] = MATRIX_GDT_RELAY_ID_ALTA_HS; // Site2-Pin3 HS closed

    expState[SITE_1][5] = expState[SITE_1][1]; // pin2 / alt2 on same instr Channel, different ports.
    if ( ActiveSites.IsSiteEnabled( SITE_2 ) )
      expState[SITE_2][5] = expState[SITE_2][1];
    expState[SITE_3][5] = expState[SITE_3][1];
    if ( ActiveSites.IsSiteEnabled( SITE_4 ) )
      expState[SITE_4][5] = expState[SITE_4][1];
    if ( ActiveSites.IsSiteEnabled( SITE_2 ) )
      expState[SITE_2][6] = expState[SITE_2][2]; // pin3 / alt3 on same instr Channel, different ports.
    expState[SITE_3][6] = expState[SITE_3][2]; // pin3 / alt3 on same instr Channel, different ports.
    expState[SITE_1][7] = expState[SITE_1][3]; // pin4 / alt4 on same instr Channel, different ports.
    if ( ActiveSites.IsSiteEnabled( SITE_2 ) )
      expState[SITE_2][7] = expState[SITE_2][3];
#if 0
    printGdtRelayState(allPins, "Relays After GDT update", rlyAfterA.RelaysId);
    printGdtRelayState(allPins, "Expected State         ", expState );
#endif
    CHECK_EQUAL(expState, rlyAfterA.RelaysId);

    Breakpoint("LeafConnect", "Step2: Individual control from GDT Open/Close");

    mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYOPEN,  pin3, rCloseT);
    mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYOPEN,  pin4, rCloseI);
    mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYCLOSE, pin2, rOpen);

    UTL::MatrixGDTRelayID2D mtxState3(allPins.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
    UTL::UTL_MATRIX_RELAY_STATE_STRUCT rlyAfterB(mtxState3, cMode);
    MATRIX_ReadProperty(mtxPM, MATRIX_GDT_PR_RELAYCLOSE, allPins, rlyAfterB);
#if 0
    printGdtRelayState(allPins, "Relays After GDT cleanup", rlyAfterB.RelaysId);
#endif
    CHECK_EQUAL(relaysClosed.RelaysId, rlyAfterB.RelaysId);
  }

  MATRIX.Disconnect(pins, false);
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pins));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));

  if ( isDebug() )
    printMtxSetting(hwc, allPins, "Leaf disconnect");
  MATRIX_ReadProperty(mtxPM, MATRIX_GDT_PR_RELAYCLOSE, allPins, relaysClosed);
#if 0
  printGdtRelayState(allPins, "Relays Closed after pinDisConnect", relaysClosed.RelaysId);
#endif
  CHECK_EQUAL(UTL::MATRIX_GDT_RELAY_ID_NONE, mtxRelayStateM2D);

  Breakpoint("LeafConnect", "Step3: All pins disconnected");

  // Connect Sense only - Leaf method
  MATRIX.Connect(pins, MATRIX_MODE_SENSE_ONLY);  // Leaf close method
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));  // Force should be open
  if ( isDebug() )
    printMtxSetting(hwc, allPins, "Leaf sense only");
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));  // Sense should be closed
  MATRIX_ReadProperty(mtxPM, MATRIX_GDT_PR_RELAYCLOSE, allPins, relaysClosed);
#if 0
  printGdtRelayState(allPins, "Relays Closed after pin SenseOnly", relaysClosed.RelaysId);
#endif
  Breakpoint("LeafConnect", "Step4: Pin1&2 Sense only");

  MATRIX.Disconnect(pins, false);
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pins));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));
  MATRIX_ReadProperty(mtxPM, MATRIX_GDT_PR_RELAYCLOSE, allPins, relaysClosed);
  CHECK_EQUAL(UTL::MATRIX_GDT_RELAY_ID_NONE, mtxRelayStateM2D);
  Breakpoint("LeafConnect", "Step5: All pins disconnected");

  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));  // Force should be open
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));  // Sense should be open
#if 0
  printMtxSetting(hwc, allPins, "Leaf sense only");
#endif
  Breakpoint("LeafConnect", "Step6: Pin1&2 LoSense only");

  MATRIX.Disconnect(pins, false);
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));  // Force should be open
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));  // Sense should be open

  // Connect Force only - Leaf method
  MATRIX.Connect(pins, MATRIX_MODE_FORCE_ONLY);
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));  // Force should be closed
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pins, MATRIX_MODE_SENSE_ONLY)); // Sense should be open
  if ( isDebug() )
    printMtxSetting(hwc, allPins, "Leaf force only");
  MATRIX_ReadProperty(mtxPM, MATRIX_GDT_PR_RELAYCLOSE, allPins, relaysClosed);
#if 0
  printGdtRelayState(allPins, "Relays Closed after pin ForceOnly", relaysClosed.RelaysId);
#endif
  Breakpoint("LeafConnect", "Step7: Pin1&2 Force only");

  // Connect tracking - Leaf method
  MATRIX.Connect(pins, MATRIX_MODE_TRACKING);
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins, MATRIX_MODE_FORCE_ONLY)); // Force should be closed
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins, MATRIX_MODE_SENSE_ONLY)); // Sense should be closed
  if ( isDebug() )
    printMtxSetting(hwc, allPins, "Leaf Mode Tracking");
  Breakpoint("LeafConnect", "Step8a: Pin1&2 Tracking mode");

  // Disconnect force only
  MATRIX.Disconnect(pins, false, MATRIX_MODE_FORCE_ONLY);
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));  // Force should be open
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));   // Sense should be closed
  if ( isDebug() )
    printMtxSetting(hwc, allPins, "Leaf disconnect force only");
  Breakpoint("LeafConnect", "Step8b: Pin1&2 Force disconnected");

  // Connect tracking - Leaf method
  MATRIX.Connect(pins, MATRIX_MODE_TRACKING);
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins, MATRIX_MODE_FORCE_ONLY)); // Force should be closed
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins, MATRIX_MODE_SENSE_ONLY)); // Sense should be closed
  if ( isDebug() )
    printMtxSetting(hwc, allPins, "Leaf mode tracking");
  MATRIX_ReadProperty(mtxPM, MATRIX_GDT_PR_RELAYCLOSE, allPins, relaysClosed);
#if 0
  printGdtRelayState(allPins, "Relays Closed after pin ModeTracking", relaysClosed.RelaysId);
#endif
  Breakpoint("LeafConnect", "Step8c: Pin1&2 Force reconnected");

  // Disconnect sense only
  MATRIX.Disconnect(pins, false, MATRIX_MODE_SENSE_ONLY);
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));   // Force should be closed
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));  // Sense should be open
  if ( isDebug() )
    printMtxSetting(hwc, allPins, "Leaf disconnect sense only");
  Breakpoint("LeafConnect", "Step8d: Pin1&2 Sense disconnected");

  MATRIX.Connect(pins, MATRIX_MODE_TRACKING);
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins, MATRIX_MODE_FORCE_ONLY)); // Force should be closed
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins, MATRIX_MODE_SENSE_ONLY)); // Sense should be closed
  if ( isDebug() )
    printMtxSetting(hwc, allPins, "Leaf Mode Tracking");
  Breakpoint("LeafConnect", "Step8e: Pin1&2 Sense reconnected");

  // Disconnect both. 
  MATRIX.Disconnect(pins, false); // otherwise leaf open.
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));  // Force should be open
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));  // Sense should be open

  if ( isDebug() )
    printMtxSetting(hwc, allPins, "Leaf disconnect all");
  Breakpoint("LeafConnect", "Test done all pins disconnected");

}
#endif

#ifdef  TEST_PAIR_CONNECTION
TEST( Pair_Connection )
{
  // run both on simulator and tester
  testHeader("Test Pair Connection");

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  PinML pins("VI1Pins");
  PinML matrixPins("altPins");
  PinML ovPinA("pinm1");
  PinML ovPinB("pinm2");
  PinML allPins(pins+matrixPins+ovPinA+ovPinB);

  ConnectStateM1D stateM1D;
  ConnectStateM stateM;

  MATRIX.Disconnect(allPins, true); // clean all
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(allPins));
  Breakpoint("Pair_Connection", "Disconnect All" );

  // Path method
  MATRIX.Connect(pins, matrixPins, true);
  MATRIX.Connect(pins, matrixPins, false);
  MATRIX.Connect(ovPinA, ovPinB, true);
  MATRIX.Connect(pins, matrixPins, true);
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins, matrixPins));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins[0], matrixPins[0]));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins, matrixPins, MATRIX_MODE_FORCE_ONLY));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins, matrixPins, MATRIX_MODE_SENSE_ONLY));

  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins+matrixPins, MATRIX_MODE_FORCE_ONLY));   // Force should be closed
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins+matrixPins, MATRIX_MODE_SENSE_ONLY));  // Sense should be closed
  Breakpoint("Pair_Connection", "Connect All" );

  PinML pin1("pin1");
  PinML alt1("alt1");
  PinML opins("pin2+pin3+pin4");
  PinML oalts("pin2+pin3+pin4");
  PinML xPins(opins + oalts + alt1);
  // Open Force/Sense of Pin1.
  MATRIX.Disconnect(pin1, false);
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1, MATRIX_MODE_FORCE_ONLY));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1, MATRIX_MODE_SENSE_ONLY));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(xPins, MATRIX_MODE_FORCE_ONLY));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(xPins, MATRIX_MODE_SENSE_ONLY));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1, alt1, MATRIX_MODE_FORCE_ONLY));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(opins, oalts, MATRIX_MODE_FORCE_ONLY));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1, alt1, MATRIX_MODE_SENSE_ONLY));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(opins, oalts, MATRIX_MODE_SENSE_ONLY));
  Breakpoint("Pair_Connection", "Disconnect Pin1" );

  MATRIX.Connect(pins, matrixPins, true);
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins, matrixPins));
  Breakpoint("Pair_Connection", "Connect All" );

  // Only open the force side of Pin1.
  MATRIX.Disconnect(pin1, false, MATRIX_MODE_FORCE_ONLY);
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1, MATRIX_MODE_FORCE_ONLY));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(xPins, MATRIX_MODE_FORCE_ONLY));
  stateM1D = MATRIX_GetConnectState(allPins, MATRIX_MODE_SENSE_ONLY);
  ////  CHECK_EQUAL(CONNECT_ON, stateM1D);      //  FIXME
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1, alt1, MATRIX_MODE_FORCE_ONLY));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(opins, oalts, MATRIX_MODE_FORCE_ONLY));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins, matrixPins, MATRIX_MODE_SENSE_ONLY));
  Breakpoint("Pair_Connection", "Force Pin1 Disconnected" );

  MATRIX.Connect(pins, matrixPins, true);
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins, matrixPins));
  Breakpoint("Pair_Connection", "Connect All" );

  // Only open the sense side of Pin1.
  MATRIX.Disconnect(pin1, false, MATRIX_MODE_SENSE_ONLY);
  stateM1D = MATRIX_GetConnectState(allPins, MATRIX_MODE_FORCE_ONLY);
  ////  CHECK_EQUAL(CONNECT_ON, stateM1D);      //  FIXME
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1, MATRIX_MODE_SENSE_ONLY));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(xPins, MATRIX_MODE_SENSE_ONLY));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins, matrixPins, MATRIX_MODE_FORCE_ONLY));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1, alt1, MATRIX_MODE_SENSE_ONLY));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(opins, oalts, MATRIX_MODE_SENSE_ONLY));
  Breakpoint("Pair_Connection", "Sense Pin1 Disconnected" );
  if (isDebug())
    printMtxSetting(hwc, allPins, "Pair tracking closed");

  MATRIX.Disconnect(allPins, true); // clean all
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(allPins));
  Breakpoint("Pair_Connection", "Disconnect All" );

  MATRIX.Connect(pins, matrixPins, true, MATRIX_MODE_FORCE_ONLY);
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins, matrixPins));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins, matrixPins, MATRIX_MODE_FORCE_ONLY));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pins, matrixPins, MATRIX_MODE_SENSE_ONLY));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins+matrixPins, MATRIX_MODE_FORCE_ONLY));   // Force should be closed
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pins+matrixPins, MATRIX_MODE_SENSE_ONLY));  // Sense should be open
  if (isDebug())
    printMtxSetting(hwc, allPins, "Pair forceOnly closed");
  Breakpoint("Pair_Connection", "Connect Force Only" );

  MATRIX.Disconnect(allPins, true); // clean all
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(allPins));
  Breakpoint("Pair_Connection", "Disconnect All" );

  MATRIX.Connect(pins, matrixPins, true, MATRIX_MODE_SENSE_ONLY);
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pins, matrixPins, MATRIX_MODE_FORCE_ONLY));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins, matrixPins, MATRIX_MODE_SENSE_ONLY));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pins+matrixPins, MATRIX_MODE_FORCE_ONLY));   // Force should be open
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pins+matrixPins, MATRIX_MODE_SENSE_ONLY));  // Sense should be closed
  if (isDebug())
    printMtxSetting(hwc, allPins, "Pair senseOnly closed");
  Breakpoint("Pair_Connection", "Connect Sense Only" );

  MATRIX.Disconnect(allPins, true); // clean all
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(allPins));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pins, matrixPins, MATRIX_MODE_FORCE_ONLY));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pins, matrixPins, MATRIX_MODE_SENSE_ONLY));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pins+matrixPins, MATRIX_MODE_FORCE_ONLY)); // Force should be open
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pins+matrixPins, MATRIX_MODE_SENSE_ONLY)); // Sense should be closed
  if (isDebug())
    printMtxSetting(hwc, allPins, "Pair senseOnly closed");
  Breakpoint("Pair_Connection", "Disconnect All" );

  PinML pin1a("pin1a");
  PinML pin1b("pin1b");
  PinML pin1c("pin1c");
  PinML pin1d("pin1d");
  PinML allportpins("pin1a+pin1b+pin1c+pin1d");

  MATRIX.Disconnect(allPins, true); // clean all
  MATRIX.Connect(pin1a, pin1b, true );
  MATRIX.Connect(pin1a, pin1c, true );
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1b ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1c ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1d ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, alt1 ));
  if (isDebug())
    printMtxSetting(hwc, allPins, "Pair overlay test 1 ");
  Breakpoint("Pair_Connection", "Pair With Overlay Test 1" );

  MATRIX.Connect(pin1d, pin1b, true );
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1b ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1c ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1d ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, alt1 ));
  if (isDebug())
    printMtxSetting(hwc, allPins, "Pair overlay test 1a ");

  MATRIX.Connect(pin1b, alt1, true );
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1b ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1c ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1d ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, alt1 ));
  if (isDebug())
    printMtxSetting(hwc, allPins, "Pair overlay test 2 ");
  Breakpoint("Pair_Connection", "Pair With Overlay Test 2" );

  MATRIX.Disconnect(allPins, true); // clean all
  MATRIX.Connect(pin1a, pin1b, false );
  MATRIX.Connect(pin1a, pin1c, false );
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1b ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1c ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1d ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, alt1 ));
  if (isDebug())
    printMtxSetting(hwc, allPins, "Pair no overlay test");
  Breakpoint("Pair_Connection", "Pair With No Overlay Test" );

  //
  MATRIX.Disconnect(allPins, true); // clean all
  MATRIX.Connect(pin1a, pin1b, false );
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( alt1 ));

  MATRIX.Connect(pin1a, pin1c, false );
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( alt1 ));

  MATRIX.Connect(pin1a, pin1d, false );
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( alt1 ));

  MATRIX.Connect(pin1a, pin1c, true );
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( alt1 ));

  MATRIX.Connect(pin1a, alt1, false );
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( alt1 ));

  //
  MATRIX.Connect(pin1b, pin1a, false );
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( alt1 ));

  MATRIX.Connect(pin1b, pin1c, false );
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( alt1 ));

  MATRIX.Connect(alt1, pin1c, true );
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( alt1 ));

  MATRIX.Connect(pin1b, pin1d, false );
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( alt1 ));

  MATRIX.Connect(pin1b, alt1, false );
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( alt1 ));

  //
  MATRIX.Connect(pin1c, pin1a, false );
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( alt1 ));

  MATRIX.Connect(pin1c, pin1b, false );
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( alt1 ));

  MATRIX.Connect(pin1c, pin1d, true );
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( alt1 ));

  MATRIX.Connect(pin1c, pin1d, false );
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( alt1 ));

  MATRIX.Connect(pin1c, alt1, false );
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( alt1 ));

  //
  MATRIX.Connect(pin1d, pin1a, false );
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( alt1 ));

  MATRIX.Connect(pin1d, pin1b, false );
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( alt1 ));

  MATRIX.Connect(pin1d, pin1c, false );
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( alt1 ));

  MATRIX.Connect(pin1d, alt1, false );
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( alt1 ));

  MATRIX.Connect(pin1a, pin1b, true );
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( alt1 ));

  //
  MATRIX.Connect(alt1, pin1a, false );
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( alt1 ));

  MATRIX.Connect(alt1, pin1b, false );
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( alt1 ));

  MATRIX.Connect(alt1, pin1c, false );
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( alt1 ));

  MATRIX.Connect(alt1, pin1d, false );
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1a ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1b ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState( pin1c ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( pin1d ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState( alt1 ));

  //
  MATRIX.Disconnect(allPins, true); // clean all
}
#endif

#ifdef  TEST_OVERLAY_CONNECTIONS
TEST( Overlay_Connections )
{
  // run with non ganged and on simulator EUT only
  TestHeader("Overlay_Connections", !isEut() || gangMultiplier != 1.0);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  PinML pin1a("pin_a");      //  all port A
  PinML pin1b("pin_b");      //  all port B
  PinML pin1c("pin_c");      //  all port C
  PinML pin1d("pin_d");      //  all port D
  PinML alt1 ("alt1");      //  all port Alt
  PinML allPins("pin1a+pin1b+pin1c+pin1d+alt1");

  string  msgStr("Overlay Disconnect All ");
  MATRIX.Disconnect(allPins, true); // clean all
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(allPins));
  if ( isDebug() )
    printMtxSetting(hwc, allPins, msgStr);
  Breakpoint("Overlay_Connections", msgStr);

  // Path method
  msgStr =  "Overlay connect pin1a";
  MATRIX.Connect(pin1a);
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1c ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1d ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, alt1 ));
  if ( isDebug() )
    printMtxSetting(hwc, allPins, msgStr);
  Breakpoint("Overlay_Connections", msgStr);

  // Path method
  msgStr =  "Overlay connect pin1a to pin1b ";
  MATRIX.Connect(pin1a, pin1b, true );
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1b ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1c ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1d ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, alt1 ));
  if ( isDebug() )
    printMtxSetting(hwc, allPins, msgStr);
  Breakpoint("Overlay_Connections", msgStr);

  // Path method
  msgStr =  "Overlay connect pin1b to pin1c ";
  MATRIX.Connect(pin1b, pin1c, true );
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1b ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1c ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1d ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, alt1 ));
  if ( isDebug() )
    printMtxSetting(hwc, allPins, msgStr);
  Breakpoint("Overlay_Connections", msgStr);

  // Path method
  msgStr =  "Overlay connect pin1c to pin1d ";
  MATRIX.Connect(pin1c, pin1d, true );
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1b ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1c ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1d ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, alt1 ));
  if ( isDebug() )
    printMtxSetting(hwc, allPins, msgStr);
  Breakpoint("Overlay_Connections", msgStr);

  // Path method
  msgStr =  "Overlay connect pin1d to alt1 ";
  MATRIX.Connect(pin1d, alt1, true );
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1b ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1c ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1d ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, alt1 ));
  if ( isDebug() )
    printMtxSetting(hwc, allPins, msgStr);
  Breakpoint("Overlay_Connections", msgStr);

  msgStr =  "Overlay Disconnect All ";
  MATRIX.Disconnect(allPins, true); // clean all
  if ( isDebug() )
    printMtxSetting(hwc, allPins, msgStr);
  Breakpoint("Overlay_Connections", msgStr);

  // Path method
  msgStr =  "Overlay connect pin1a to pin1c force only ";
  MATRIX.Connect(pin1a, pin1c, true, MATRIX_MODE_FORCE_ONLY );
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1b, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1c, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1d, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, alt1, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1b, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1c, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1d, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, alt1, MATRIX_MODE_SENSE_ONLY ));
  if ( isDebug() )
    printMtxSetting(hwc, allPins, msgStr);
  Breakpoint("Overlay_Connections", msgStr);

  // Path method
  msgStr =  "Overlay connect pin1b to pin1d sense only ";
  MATRIX.Connect(pin1d, pin1b, true, MATRIX_MODE_SENSE_ONLY );
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1b, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1c, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1d, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, alt1, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1b, pin1d, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1b, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1c, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1d, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, alt1, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1b, pin1d, MATRIX_MODE_SENSE_ONLY ));
  if ( isDebug() )
    printMtxSetting(hwc, allPins, msgStr);
  Breakpoint("Overlay_Connections", msgStr);

  // Path method
  msgStr =  "Overlay connect pin1b to pin1d force only ";
  MATRIX.Connect(pin1b, pin1d, true, MATRIX_MODE_FORCE_ONLY );
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1b, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1c, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1d, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, alt1, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1b, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1c, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1d, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, alt1, MATRIX_MODE_SENSE_ONLY ));
  if ( isDebug() )
    printMtxSetting(hwc, allPins, msgStr);
  Breakpoint("Overlay_Connections", msgStr);

  // Path method
  msgStr =  "Overlay connect pin1c to pin1a sense only ";
  MATRIX.Connect(pin1c, pin1a, true, MATRIX_MODE_SENSE_ONLY );
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1b, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1c, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1d, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, alt1, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1b, pin1d, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1b, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1c, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1d, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, alt1, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1b, pin1d, MATRIX_MODE_SENSE_ONLY ));
  if ( isDebug() )
    printMtxSetting(hwc, allPins, msgStr);
  Breakpoint("Overlay_Connections", msgStr);

  // Path method
  msgStr =  "Overlay Disconnect pin1c sense only ";
  MATRIX.Disconnect(pin1c, false, MATRIX_MODE_SENSE_ONLY );
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1b, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1c, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1d, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, alt1, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1b, pin1d, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1b, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1c, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1d, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, alt1, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1b, pin1d, MATRIX_MODE_SENSE_ONLY ));
  if ( isDebug() )
    printMtxSetting(hwc, allPins, msgStr);
  Breakpoint("Overlay_Connections", msgStr);

  // Path method
  msgStr =  "Overlay Disconnect pin1d force only ";
  MATRIX.Disconnect(pin1d, false, MATRIX_MODE_FORCE_ONLY );
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1b, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1c, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1d, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, alt1, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1b, pin1d, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1b, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1c, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1d, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, alt1, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1b, pin1d, MATRIX_MODE_SENSE_ONLY ));
  if ( isDebug() )
    printMtxSetting(hwc, allPins, msgStr);
  Breakpoint("Overlay_Connections", msgStr);

  // Path method
  msgStr =  "Overlay Disconnect pin1b tracking ";
  MATRIX.Disconnect(pin1b, false, MATRIX_MODE_TRACKING );
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1b, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1c, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1d, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, alt1, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1b, pin1d, MATRIX_MODE_FORCE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1b, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, pin1c, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin1a, pin1d, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1a, alt1, MATRIX_MODE_SENSE_ONLY ));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin1b, pin1d, MATRIX_MODE_SENSE_ONLY ));
  if ( isDebug() )
    printMtxSetting(hwc, allPins, msgStr);
  Breakpoint("Overlay_Connections", msgStr);

  msgStr =  "Overlay Disconnect All ";
  MATRIX.Disconnect(allPins, true); // clean all
  if ( isDebug() )
    printMtxSetting(hwc, allPins, msgStr);
  Breakpoint("Overlay_Connections", msgStr);
}
#endif

#ifdef  TEST_PIN_QUERY
TEST( Test_RsrcItem_PinQuery )
{
  // run both on simulator and tester
  testHeader("Test_RsrcItem_PinQuery");

  const Core::InstrumentInfo &instrInfo(Core::Resource("pin1.site1").getFirstResourceItem().getInstrInfo());
  Core::Resource instrGrp(instrInfo.getManagedResources());
  std::cout<<"    Matrix Connect stateScan: "<<instrInfo<<std::endl;

  for(Core::RsrcItemIter rItr(instrGrp); !rItr.atEnd(); ++rItr) {
    const utl_PinSRec &psrec(utl_PinSRec::Lookup(rItr.getResourceItem()));
    const UTL::PinM &pinM(UTL_GetPinMFromPgid(psrec.GetPgid()));
    ConnectStateM stateM = MATRIX_GetConnectState(pinM);
    std::cout<<"\t "<<(stateM == CONNECT_ON ? " ON" : "OFF")
             <<" :: "<<setfill(' ')<<std::left<<std::setw(20)<<pinM.GetName()<<std::right
             <<" / "<<rItr.getResourceItem()<<std::endl;
  }
}
#endif

#ifdef  TEST_VI_CONNECT
TEST( Test_ViConnect )
{
  // run both on simulator and tester
  testHeader("Test_ViConnect");

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if ( 1 < isDebug() )
    hwc.enableLog();

  PinML allpins("VI1Pins+altPins");
  PinML pin2("pin2");

  MATRIX.Disconnect(allpins, true); // Open all.
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(allpins));
  if (isDebug())
    printMtxSetting(hwc, allpins, "AllDisconnect");

  VI.Connect (pin2, VI_TO_DUT, VI_MODE_REMOTE);
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin2, MATRIX_MODE_FORCE_ONLY));
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin2, MATRIX_MODE_SENSE_ONLY));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(PinML("pin1+pin3+pin4+altPins"), MATRIX_MODE_FORCE_ONLY));
  if (isDebug())
    printMtxSetting(hwc, allpins, "Pin2_Remote_Connected");
  Breakpoint("ViConnect", "Pin2_Remote_Connected");

  VI.Connect (pin2, VI_TO_DUT, VI_MODE_LOCAL);
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin2, MATRIX_MODE_FORCE_ONLY));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin2, MATRIX_MODE_SENSE_ONLY));
  if (isDebug())
    printMtxSetting(hwc, allpins, "Pin2_Local_Connected");

  MATRIX.Disconnect(allpins, true); // Open all.
  Breakpoint("ViConnect", "Matrix_Disconnect");

  VI.Connect (pin2, VI_TO_DUT, VI_MODE_LOCAL);
  // VI.ConnectDZ (pin2, VI_MODE_REMOTE);
  CHECK_EQUAL(CONNECT_ON, MATRIX_GetConnectState(pin2, MATRIX_MODE_FORCE_ONLY));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(pin2, MATRIX_MODE_SENSE_ONLY));
  if (isDebug())
    printMtxSetting(hwc, allpins, "Pin2_Local_Connected");
  Breakpoint("ViConnect", "Pin2_Local_Connected");

  MATRIX.Disconnect(allpins, true); // Open all.
  if (isDebug())
    printMtxSetting(hwc, allpins, "AllDisconnect3");
  Breakpoint("ViConnect", "AllDisconnected");

  if ( 1 < isDebug() )
    hwc.disableLog();
}
#endif

#ifdef  TEST_VI_CONNECT_MATRIX
namespace {
  struct Setup { // compiler in C6 (pre c++0x) does not support local type as template param
    std::string sense;
    VIConnectModeM viMode;
    MatrixConnectModeM mtxMode;
    double accuracy;
  };
}

TEST( Test_ViConnectMatrix )
{
  // run both on simulator and tester with non ganged mode
  TestHeader("Test_ViConnectMatrix", gangMultiplier != 1.0);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  // unganged tests bcd ports mux permutations only due to difficulties to choose proper channels/loads on port a.
  // TODO unganged test alt port (odd/even loopback on fb, thus not for ganged testing)
  // abcd ports mux permutations are tested in ganged HUT
  PinML allpins("pinm1+pinm2+pinm3");
  PinM  pinm1("pinm1");
  PinM  pinm2("pinm2");
  PinM  pinm3("pinm3");

  subTestHeader("Disconnect all");
  VI.Gate(allpins, VI_GATE_OFF_LOZ);
  MATRIX.Disconnect(allpins, true); // Open all.
  VI.Disconnect(allpins);
  if ( isDebug() )
    printMtxSetting(hwc, allpins, "AllDisconnect");
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY));
  CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY));

  enum {p1 = 0, p2, p3};
  FloatM vForceM(1.0);
  FloatM vRangeM(2.0);
  double iRange(0.3);
  FloatM iRangeM(iRange);
  FloatM1D iLoadM1D(allpins.GetNumPins(), 510.0);
  if (ActiveSites.IsSiteEnabled(SITE_1)) {
    iLoadM1D[SITE_1][p1] =   510.0; // pinm1
    iLoadM1D[SITE_1][p2] =    10.0; // pinm2
    iLoadM1D[SITE_1][p3] =    10.0; // pinm3
  }
  if (ActiveSites.IsSiteEnabled(SITE_2)) {
    iLoadM1D[SITE_2][p1] =   510.0; // pinm1
    iLoadM1D[SITE_2][p2] =    10.0; // pinm2
    iLoadM1D[SITE_2][p3] =    10.0; // pinm3
  }
  if (ActiveSites.IsSiteEnabled(SITE_3)) {
    iLoadM1D[SITE_3][p1] =   1.0e6; // pinm1
    iLoadM1D[SITE_3][p2] =   510.0; // pinm2
    iLoadM1D[SITE_3][p3] =   510.0; // pinm3
    vForceM [SITE_3]     =    15.0;
    vRangeM [SITE_3]     =    20.0;
    iRangeM [SITE_3]     =  3.0e-3;
  }
  if (ActiveSites.IsSiteEnabled(SITE_4)) {
    iLoadM1D[SITE_4][p1] =   1.0e6; // pinm1
    iLoadM1D[SITE_4][p2] =   510.0; // pinm2
    iLoadM1D[SITE_4][p3] =   510.0; // pinm3
    vForceM [SITE_4]     =    15.0;
    vRangeM [SITE_4]     =    20.0;
    iRangeM [SITE_4]     =  3.0e-3;
  }
  FloatM result;

  VI.SetClampsI(pinm1, iRange);
  VI.SetMeasureIRange(pinm1, iRange);
  VI.SetMeasureSamples(pinm1, 20);
  VI.SetMeasureDelay(pinm1, 100e-6);
  VI.SetMeasureFilter(pinm1, VI_FILTER_LOW_PASS, 5000.0);
  VI.ForceV(pinm1, vForceM, vRangeM);

  // Test SPR172070: multisite, return proper cache values
  if (isSim()) {
    subTestHeader("SPR172070");
    VI.Connect(pinm1, VI_TO_DUT, VI_MODE_REMOTE);
    ConnectStateM1D connectM1Dexp(allpins.GetNumPins(), CONNECT_OFF);
    connectM1Dexp.SetValue(p1, CONNECT_ON);
    if (isDebug())
      printMtxSetting(hwc, allpins, "SPR172070");
    CHECK_EQUAL(connectM1Dexp,  MATRIX_GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY));
    CHECK_EQUAL(connectM1Dexp,  MATRIX_GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY));

    VI.Disconnect(pinm1);
  }

  if (isDebug())
    std::cout<<"Loads="<<iLoadM1D<<std::endl;

  double const R_LOCAL_SENSE(1.1); // There is an extra 1.10 Ohm resistance in the local Sense mode (from the Remote sense).

  ConnectStateM1D connectM1DOff(allpins.GetNumPins(), CONNECT_OFF);
  std::vector<Setup> const setup = {{"Remote Sense", VI_MODE_REMOTE, MATRIX_MODE_TRACKING  , ACC_RS},
                                    {" Local Sense", VI_MODE_LOCAL , MATRIX_MODE_FORCE_ONLY, ACC_LS}};
  for (auto itr(setup.begin()), iEnd(setup.end()); itr != iEnd; ++itr) {
    auto const &setup(*itr);
    std::string hdr("  3c_13b   " + setup.sense);
    subTestHeader(hdr);
    FloatM rExpected(iLoadM1D[p1]);
    if (setup.viMode == VI_MODE_LOCAL) 
      rExpected+=R_LOCAL_SENSE;

    FloatM miExp(vForceM / rExpected);
    FloatM ciExp(miExp * 1.3);
    VI.SetClampsI(pinm1, ciExp);
    VI.SetMeasureIRange(pinm1, ciExp); // set ci = mi + 30% to ensure mi and ci are in same rangei
    VI.Connect(pinm1, VI_TO_DUT, setup.viMode);
    VI.Gate(pinm1, VI_GATE_ON);
    ConnectStateM1D connectM1Dexp(allpins.GetNumPins(), CONNECT_OFF);
    ConnectStateM1D &connectSM1Dexp((setup.viMode == VI_MODE_REMOTE) ? connectM1Dexp : connectM1DOff);
    connectM1Dexp.SetValue(p1, CONNECT_ON);
    if (isDebug())
      printMtxSetting(hwc, allpins, hdr);
    CHECK_EQUAL(connectM1Dexp,  MATRIX_GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY));
    CHECK_EQUAL(connectSM1Dexp,  MATRIX_GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("ViConnectMatrix", hdr);
    TIME.Wait(1 msec);
    VI.MeasureIAverage(pinm1, result, miExp); // SPR172261. HACK: bad 1st sample (per pin) at first run (after load), not time dependent
    VI.MeasureIAverage(pinm1, result, miExp);
    FloatM rResolution(rExpected * setup.accuracy);
    printDebugMeas(result, vForceM, rExpected, rResolution);
    CHECK_CLOSE(rExpected, vForceM / result, rResolution);

    hdr = " 3bc_13bd  " + setup.sense;
    subTestHeader(hdr);
    VI.Gate(pinm1, VI_GATE_OFF_LOZ);
    TIME.Wait(DELAY_GATE_OFF);
    rExpected = 1.0 / ((1.0 / iLoadM1D[p1]) + (1.0 / iLoadM1D[p2]));
    if (setup.viMode == VI_MODE_LOCAL) 
      rExpected+=R_LOCAL_SENSE;

    miExp = vForceM / rExpected;
    ciExp = miExp * 1.3;
    VI.SetClampsI(pinm1, ciExp);
    VI.SetMeasureIRange(pinm1, ciExp); // set ci = mi + 30% to ensure mi and ci are in same rangei
    MATRIX.Connect(pinm2, pinm1, true, setup.mtxMode);
    VI.Gate(pinm1, VI_GATE_ON);
    connectM1Dexp.SetValue(p2, CONNECT_ON);
    if (isDebug())
      printMtxSetting(hwc, allpins, hdr);
    CHECK_EQUAL(connectM1Dexp, MATRIX_GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY));
    CHECK_EQUAL(connectSM1Dexp, MATRIX_GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("ViConnectMatrix", hdr);
    TIME.Wait(1 msec);
    VI.MeasureIAverage(pinm1, result, miExp);
    rResolution = rExpected * setup.accuracy;
    printDebugMeas(result, vForceM, rExpected, rResolution);
    CHECK_CLOSE(rExpected, vForceM / result, rResolution);

    hdr = "3bcd_13bcd " + setup.sense;
    subTestHeader(hdr);
    VI.Gate(pinm1, VI_GATE_OFF_LOZ);
    TIME.Wait(DELAY_GATE_OFF);
    rExpected = 1.0 / ((1.0 / iLoadM1D[p1]) + (1.0 / iLoadM1D[p2]) + (1.0 / iLoadM1D[p3]));
    if (setup.viMode == VI_MODE_LOCAL) 
      rExpected+=R_LOCAL_SENSE;

    miExp = vForceM / rExpected;
    ciExp = miExp * 1.3;
    VI.SetClampsI(pinm1, ciExp);
    VI.SetMeasureIRange(pinm1, ciExp); // set ci = mi + 30% to ensure mi and ci are in same rangei
    MATRIX.Connect(pinm1, pinm3, true, setup.mtxMode);
    VI.Gate(pinm1, VI_GATE_ON);
    connectM1Dexp.SetValue(p3, CONNECT_ON);
    if (isDebug())
      printMtxSetting(hwc, allpins, hdr);
    CHECK_EQUAL(connectM1Dexp, MATRIX_GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY));
    CHECK_EQUAL(connectSM1Dexp, MATRIX_GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("ViConnectMatrix", hdr);
    TIME.Wait(1 msec);
    VI.MeasureIAverage(pinm1, result, miExp);
    rResolution = rExpected * setup.accuracy;
    printDebugMeas(result, vForceM, rExpected, rResolution);
    CHECK_CLOSE(rExpected, vForceM / result, rResolution);

    hdr = " 3cd_13bc  " + setup.sense;
    subTestHeader(hdr);
    VI.Gate(pinm1, VI_GATE_OFF_LOZ);
    TIME.Wait(DELAY_GATE_OFF);
    rExpected = 1.0 / ((1.0 / iLoadM1D[p1]) + (1.0 / iLoadM1D[p3]));
    if (setup.viMode == VI_MODE_LOCAL) 
      rExpected+=R_LOCAL_SENSE;

    miExp = vForceM / rExpected;
    ciExp = miExp * 1.3;
    VI.SetClampsI(pinm1, ciExp);
    VI.SetMeasureIRange(pinm1, ciExp); // set ci = mi + 30% to ensure mi and ci are in same rangei
    MATRIX.Disconnect(pinm2, false, setup.mtxMode); // Open pinm2 (pinm3 still overlayed on pinm1)
    VI.Gate(pinm1, VI_GATE_ON);
    connectM1Dexp.SetValue(p2, CONNECT_OFF);
    if (isDebug())
      printMtxSetting(hwc, allpins, hdr);
    CHECK_EQUAL(connectM1Dexp, MATRIX_GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY));
    CHECK_EQUAL(connectSM1Dexp, MATRIX_GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("ViConnectMatrix", hdr);
    TIME.Wait(1 msec);
    VI.MeasureIAverage(pinm1, result, miExp);
    rResolution = rExpected * setup.accuracy;
    printDebugMeas(result, vForceM, rExpected, rResolution);
    CHECK_CLOSE(rExpected, vForceM / result, rResolution);

    hdr = " 3bd_13cd  " + setup.sense;
    subTestHeader(hdr);
    VI.Gate(pinm1, VI_GATE_OFF_LOZ);
    TIME.Wait(DELAY_GATE_OFF);
    rExpected = 1.0 / ((1.0 / iLoadM1D[p2]) + (1.0 / iLoadM1D[p3]));
    if (setup.viMode == VI_MODE_LOCAL) 
      rExpected+=R_LOCAL_SENSE;

    miExp = vForceM / rExpected;
    ciExp = miExp * 1.3;
    VI.SetClampsI(pinm1, ciExp);
    VI.SetMeasureIRange(pinm1, ciExp); // set ci = mi + 30% to ensure mi and ci are in same rangei
    MATRIX.Connect(pinm3, pinm2, false, setup.mtxMode); // overlay pinm2 and pinm3; Open pinm1
    VI.Gate(pinm1, VI_GATE_ON);
    connectM1Dexp.SetValue(p1, CONNECT_OFF);
    connectM1Dexp.SetValue(p2, CONNECT_ON);
    if (isDebug())
      printMtxSetting(hwc, allpins, hdr);
    CHECK_EQUAL(connectM1Dexp, MATRIX_GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY));
    CHECK_EQUAL(connectSM1Dexp, MATRIX_GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("ViConnectMatrix", hdr);
    TIME.Wait(1 msec);
    VI.MeasureIAverage(pinm1, result, miExp);
    rResolution = rExpected * setup.accuracy;
    printDebugMeas(result, vForceM, rExpected, rResolution);
    CHECK_CLOSE(rExpected, vForceM / result, rResolution);

    hdr = "Disconnect " + setup.sense;
    subTestHeader(hdr);
    VI.Gate(pinm1, VI_GATE_OFF_LOZ);
    TIME.Wait(DELAY_GATE_OFF);
    MATRIX.Disconnect(allpins, true);
    if (isDebug())
      printMtxSetting(hwc, allpins, hdr);
    CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY));
    CHECK_EQUAL(CONNECT_OFF, MATRIX_GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("ViConnectMatrix", hdr);
  }

  VI.ForceV(allpins, 0.0);
  VI.Disconnect(allpins);
}
#endif
