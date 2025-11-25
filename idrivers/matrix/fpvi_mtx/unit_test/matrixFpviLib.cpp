/*************************************************************************\
* (c) Copyright 2022-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "UnisonDriver.h"
#include "config/phx_fpvi/FPVIGlobals.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SitelessHwResource.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "unit_test/LtxUtso.h"
#include "unit_test/UnitTestDebug.h"
#include "XDB/Phoenix/derived/registers/PHX_FPVI.h"
#include <iomanip>

using namespace LTXC;
using namespace LTXC::UT_DEBUG;

#undef PrintTestName // use newer macro taking in bool
#define PrintTestName(doNotSkipFlag) \
  LTXC::UT_DEBUG::PrologueEpilogue prologueEpilogue(__FILE__, __LINE__, __CLASS_NAME__, doNotSkipFlag); \
  if (!prologueEpilogue.mEnabled) return; 

namespace {
  /* verbose levels:
     0 - test names
     1 - fail + all of above
     2 - subtest names + all of above
     3 - subtest3 names + cout objects + all of above
     4 - all calls + P/F + all of above
     5 - expected vs actual + all of above
  */

  // false = skip test      true = run test
  bool IsTestDefaultsPostLoadAndProgramStart(true);
  bool IsTestNegativeUnsupported(true);
  bool IsTestLeafConnection(true);
  bool IsTestPairConnection(true);
  bool IsTestViConnect(true);
  bool IsTestViStackGang(true);
  bool IsTestDefaultsEndOfTestAndPowerCycled(true);

  PinML const viPins("viPins");
  PinML const altPins("altPins");
  PinML const allViPins("allViPins");

  void Breakpoint(const char* BPName, const char *udata = "") {
    if (RunTime.BreakpointActive(BPName)) {
      StringS UserStr = "At Breakpoint: ";
      UserStr += BPName;
      if ((udata != 0) && (udata[0] != 0)) {
        UserStr += " - ";
        UserStr += udata;
      }
      RunTime.Breakpoint(BPName, UserStr);
    }
  }

  //-----------------------------------------------------------------------------
  // Support functions
  //-----------------------------------------------------------------------------
  bool isVerbose = false; // for debug verbose mode
  UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();

#ifdef UNUSED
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

  /**
   * Debug tool to print out the cached/physical matrix (reg.read())
   * relay connections. Need a HWContext, and is typically called as such:
   *
   * Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
   * printMtxSetting(hwc, allPins, "MATRIX.Connect() Leaf FORCE_ONLY");
   **/
  void printMtxSetting(Core::HWContext &hwc, const PinML &pins, const char *what) {
    utl_IPinML ipins(UTL_GetInternalPinML(pins));
    const Core::Resource &ipinRsrc(ipins.GetFilteredTesterBusResource());
    std::cout<<"\nMtxSetup for: "<<what<<" : "<<ipinRsrc<<std::endl;
    Core::Register &reg(hwc.getRegister());
    for(Core::SlotRsrcIter sItr(ipinRsrc); !sItr.atEnd(); ++sItr) {
      Core::RegisterBus *rbus(sItr.getInstrument().getBus().findRegisterBus("MatrixBus"));
      if (!rbus) {
        std::cout<<" No Matrix for slot:"<<sItr.getSlotId()<<std::endl;
        continue;
      }
      Core::SitelessHwResource mtxRsrcs(rbus->getRsrcId());
      unsigned int aval(0);
      for(Core::RsrcItemIter rItr(mtxRsrcs); !rItr.atEnd(); ++rItr) {
        reg.setResource(*rItr);
        unsigned int rval(reg.read(PHX_FPVI::SPIBUS::SMTX::RLY));
        aval |= rval;
        if (rval != 0)
          std::cout<<" "<<findMtxRlyName(*rItr)<<"  RLY="<<std::hex<<rval<<std::dec<<std::endl;
      }
      if (aval == 0)
        std::cout<<" No Matrix programming for slot:"<<sItr.getSlotId()<<std::endl;
    }
    std::cout<<std::endl;
  }

  std::string itos(int x) {
    std::stringstream s;
    s<<x;
    return s.str();
  }

  /**
   * Debug tool to print out each of the cached MATRIX port conections of the MATRIX GDT
   * UTL_MATRIX_RELAY_STATE_STRUCT RelaysId. The helper is typically called as such:
   * 
   * MATRIX_CONNECT_MODE cMode(MATRIX_MODE_FORCE_ONLY);
   * MatrixGDTRelayID2D mtxRelaysSupp(allPins.GetNumPins(), MATRIX_GDT_RELAY_ID_MAX, MATRIX_GDT_RELAY_ID_NONE);
   * UTL_MATRIX_RELAY_STATE_STRUCT relaysSupported(mtxRelaysSupp, cMode);
   * mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYOPEN, allPins, relaysSupported);
   * printGdtRelayState(allPins, "Relays Closed after pinDisConnect", relaysSupported.RelaysId);
   **/
  void printGdtRelayState(const PinML &pins, const char *what, const MatrixGDTRelayID2D &rlyState) {
    utl_IPinML ipins(UTL_GetInternalPinML(pins));
    std::cout<<"\nFPVI Matrix "<<what<<" : "<<ipins.GetFilteredTesterBusResource()<<std::endl;
    for(utl_IPinMLIter piter(ipins.Begin()); !piter.End(); ++piter) {
      std::string cstate;
      const char *sep("=");
      for (int i(0); i<MATRIX_GDT_RELAY_ID_MAX; ++i) {
        int val(rlyState[piter->GetSite()][piter->GetPinIndex()][i]);
        if(val != MATRIX_GDT_RELAY_ID_NONE) {
          switch(val) {
          case MATRIX_GDT_RELAY_ID_A_DZ: cstate += sep; cstate += "DZA"; break;
          case MATRIX_GDT_RELAY_ID_B_DZ: cstate += sep; cstate += "DZB"; break;
          case MATRIX_GDT_RELAY_ID_C_DZ: cstate += sep; cstate += "DZC"; break;
          case MATRIX_GDT_RELAY_ID_D_DZ: cstate += sep; cstate += "DZD"; break;

          case MATRIX_GDT_RELAY_ID_A_HF:    cstate += sep; cstate += "HFA";  break;
          case MATRIX_GDT_RELAY_ID_B_HF:    cstate += sep; cstate += "HFB";  break;
          case MATRIX_GDT_RELAY_ID_C_HF:    cstate += sep; cstate += "HFC";  break;
          case MATRIX_GDT_RELAY_ID_D_HF:    cstate += sep; cstate += "HFD";  break;
          case MATRIX_GDT_RELAY_ID_ALTA_HF: cstate += sep; cstate += "HFaA"; break;
          case MATRIX_GDT_RELAY_ID_ALTB_HF: cstate += sep; cstate += "HFaB"; break;
          case MATRIX_GDT_RELAY_ID_X_HF:    cstate += sep; cstate += "HFX";  break;
          case MATRIX_GDT_RELAY_ID_Y_HF:    cstate += sep; cstate += "HFY";  break;

          case MATRIX_GDT_RELAY_ID_A_LF:    cstate += sep; cstate += "LFA";  break;
          case MATRIX_GDT_RELAY_ID_B_LF:    cstate += sep; cstate += "LFB";  break;
          case MATRIX_GDT_RELAY_ID_C_LF:    cstate += sep; cstate += "LFC";  break;
          case MATRIX_GDT_RELAY_ID_D_LF:    cstate += sep; cstate += "LFD";  break;
          case MATRIX_GDT_RELAY_ID_ALTA_LF: cstate += sep; cstate += "LFaA"; break;
          case MATRIX_GDT_RELAY_ID_ALTB_LF: cstate += sep; cstate += "LFaB"; break;
          case MATRIX_GDT_RELAY_ID_X_LF:    cstate += sep; cstate += "LFX";  break;
          case MATRIX_GDT_RELAY_ID_Y_LF:    cstate += sep; cstate += "LFY";  break;

          case MATRIX_GDT_RELAY_ID_A_HS:    cstate += sep; cstate += "HSA";  break;
          case MATRIX_GDT_RELAY_ID_B_HS:    cstate += sep; cstate += "HSB";  break;
          case MATRIX_GDT_RELAY_ID_C_HS:    cstate += sep; cstate += "HSC";  break;
          case MATRIX_GDT_RELAY_ID_D_HS:    cstate += sep; cstate += "HSD";  break;
          case MATRIX_GDT_RELAY_ID_ALTA_HS: cstate += sep; cstate += "HSaA"; break;
          case MATRIX_GDT_RELAY_ID_ALTB_HS: cstate += sep; cstate += "HSaB"; break;
          case MATRIX_GDT_RELAY_ID_X_HS:    cstate += sep; cstate += "HSX";  break;
          case MATRIX_GDT_RELAY_ID_Y_HS:    cstate += sep; cstate += "HSY";  break;

          case MATRIX_GDT_RELAY_ID_A_LS:    cstate += sep; cstate += "LSA";  break;
          case MATRIX_GDT_RELAY_ID_B_LS:    cstate += sep; cstate += "LSB";  break;
          case MATRIX_GDT_RELAY_ID_C_LS:    cstate += sep; cstate += "LSC";  break;
          case MATRIX_GDT_RELAY_ID_D_LS:    cstate += sep; cstate += "LSD";  break;
          case MATRIX_GDT_RELAY_ID_ALTA_LS: cstate += sep; cstate += "LSaA"; break;
          case MATRIX_GDT_RELAY_ID_ALTB_LS: cstate += sep; cstate += "LSaB"; break;
          case MATRIX_GDT_RELAY_ID_X_LS:    cstate += sep; cstate += "LSX";  break;
          case MATRIX_GDT_RELAY_ID_Y_LS:    cstate += sep; cstate += "LSY";  break;
          default: cstate += sep; cstate += ("["+itos(i)+"]UVal("+itos(val)+")"); break;
          }
          sep = ",";
        }
      }
      if (!cstate.empty())
        std::cout<<piter->GetTesterBusResourceItem().getName()<<cstate<<std::endl;
    }
  }
#endif

  // Debug tool to print all Mtx resources and the curent MATRIX.GetConnectState() for each when called.
#ifdef UNUSED
  void rsrcItemQuery(void) {
    const Core::InstrumentInfo &instrInfo(Core::Resource("pin1ah.site1").getFirstResourceItem().getInstrInfo());
    Core::Resource instrGrp(instrInfo.getManagedResources());
    std::cout<<"Matrix Connect stateScan: "<<instrInfo<<std::endl;
    for(Core::RsrcItemIter rItr(instrGrp); !rItr.atEnd(); ++rItr) {
      const utl_PinSRec &psrec(utl_PinSRec::Lookup(rItr.getResourceItem()));
      const PinM &pinM(UTL_GetPinMFromPgid(psrec.GetPgid()));
      ConnectStateM stateM = MATRIX.GetConnectState(pinM);
      std::cout << "  "<< (stateM == CONNECT_ON ? " ON" : "OFF")
                << " :: " << std::left << std::setw(20) << pinM.GetName() << std::right
                << " / " << rItr.getResourceItem() << std::endl;
    }
  }
#endif
}

TEST(TestDefaultsPostLoadAndProgramStart)
{
  PrintTestName(IsTestDefaultsPostLoadAndProgramStart);

  subTestHeader("UTL_DRIVER_EVENT_POST_LOAD", 3);
  // Verify default connect states after load
  VERBOSE(drvMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD));
  VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_FORCE_ONLY));
  VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_SENSE_ONLY));

  subTestHeader("UTL_DRIVER_EVENT_START", 3);
  // Change connect states and verify connect states change back to default values after UTL_DRIVER_EVENT_PROGRAM_START
  VERBOSE(MATRIX.Connect(viPins));
  VERBOSE_CHECK_EQUAL(viPins, CONNECT_ON, MATRIX.GetConnectState(viPins, MATRIX_MODE_FORCE_ONLY));
  VERBOSE_CHECK_EQUAL(viPins, CONNECT_ON, MATRIX.GetConnectState(viPins, MATRIX_MODE_SENSE_ONLY));

  VERBOSE(drvMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START));
  VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_FORCE_ONLY));
  VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_SENSE_ONLY));
}

TEST(TestNegativeUnsupported)
{
  PrintTestName(IsTestNegativeUnsupported);

  if(!isSim()) return;

  PinM const pinMvoid(UTL_VOID);
  PinM const pinMempty;
  PinML const pinMLvoid(UTL_VOID);
  PinML const pinMLempty;

  PinM const trigpin("trigpin");
  PinML const viPinsSub("viPins-pin4ch");

  subTestHeader("Invalid Parameters");
  subTestHeader("Connect(PinML, MatrixConnectModeM)", 3);
  VERBOSE(MATRIX.Connect(pinMLvoid, MATRIX_MODE_FORCE_ONLY)); // Noop
  VERBOSE(MATRIX.Connect(pinMLempty, MATRIX_MODE_FORCE_ONLY)); // Noop
  NEGATIVE(MATRIX.Connect(trigpin, MATRIX_MODE_FORCE_ONLY)); // No matrix driver support for hardware type
  NEGATIVE(MATRIX.Connect(viPins, MATRIX_MODE_LOSENSE_ONLY)); // Noop TODO dashboard item: ls_only is not supported

  subTestHeader("Connect(PinML, PinML, bool, MatrixConnectModeM)", 3);
  VERBOSE(MATRIX.Connect(pinMLvoid, pinMLvoid, false, MATRIX_MODE_FORCE_ONLY)); // Noop
  VERBOSE(MATRIX.Connect(pinMLempty, pinMLvoid, false, MATRIX_MODE_FORCE_ONLY)); // Noop
  NEGATIVE(MATRIX.Connect(viPins, pinMLvoid, false, MATRIX_MODE_FORCE_ONLY)); // Matrix Path connection PinML mismatch
  NEGATIVE(MATRIX.Connect(viPins, pinMLempty, false, MATRIX_MODE_FORCE_ONLY)); // Matrix connection mismatch in PinML dimensions
  NEGATIVE(MATRIX.Connect(PinML(trigpin), altPins, false, MATRIX_MODE_FORCE_ONLY)); // No matrix driver support for hardware type
  NEGATIVE(MATRIX.Connect(viPins, altPins, false, MATRIX_MODE_LOSENSE_ONLY)); // Noop TODO dashboard item: ls_only is not supported
  
  subTestHeader("Disconnect(PinML, bool, MatrixConnectModeM)", 3);
  VERBOSE(MATRIX.Disconnect(pinMLvoid, false, MATRIX_MODE_FORCE_ONLY)); // Noop
  VERBOSE(MATRIX.Disconnect(pinMLempty, false, MATRIX_MODE_FORCE_ONLY)); // Noop
  NEGATIVE(MATRIX.Disconnect(PinML(trigpin), false, MATRIX_MODE_FORCE_ONLY)); // No matrix driver support for hardware type
  NEGATIVE(MATRIX.Disconnect(viPins, false, MATRIX_MODE_LOSENSE_ONLY)); // Noop TODO dashboard item: ls_only is not supported
  
  subTestHeader("GetConnectState(PinM, MatrixConnectModeM)", 3);
  VERBOSE(MATRIX.GetConnectState(pinMvoid, MATRIX_MODE_FORCE_ONLY)); // Noop
  VERBOSE(MATRIX.GetConnectState(pinMempty, MATRIX_MODE_FORCE_ONLY)); // Noop
  NEGATIVE(MATRIX.GetConnectState(trigpin, MATRIX_MODE_FORCE_ONLY)); // No matrix driver support for hardware type
  NEGATIVE(MATRIX.GetConnectState(viPins[0], MATRIX_MODE_TRACKING)); // Noop TODO dashboard item: tracking is not supported
  NEGATIVE(MATRIX.GetConnectState(viPins[0], MATRIX_MODE_LOSENSE_ONLY)); // Noop TODO dashboard item: ls_only is not supported
  
  subTestHeader("GetConnectState(PinML, MatrixConnectModeM)", 3);
  VERBOSE(MATRIX.GetConnectState(pinMLvoid, MATRIX_MODE_FORCE_ONLY)); // Noop
  VERBOSE(MATRIX.GetConnectState(pinMLempty, MATRIX_MODE_FORCE_ONLY)); // Noop
  NEGATIVE(MATRIX.GetConnectState(PinML(trigpin), MATRIX_MODE_FORCE_ONLY)); // No matrix driver support for hardware type
  NEGATIVE(MATRIX.GetConnectState(viPins, MATRIX_MODE_TRACKING)); // Noop TODO dashboard item: tracking is not supported
  NEGATIVE(MATRIX.GetConnectState(viPins, MATRIX_MODE_LOSENSE_ONLY)); // Noop TODO dashboard item: ls_only is not supported
  
  subTestHeader("GetConnectState(PinM, PinM, MatrixConnectModeM)", 3);
  VERBOSE(MATRIX.GetConnectState(pinMvoid, pinMvoid, MATRIX_MODE_FORCE_ONLY)); // Noop
  VERBOSE(MATRIX.GetConnectState(pinMempty, pinMvoid, MATRIX_MODE_FORCE_ONLY)); // Noop
  NEGATIVE(MATRIX.GetConnectState(viPins[0], pinMvoid, MATRIX_MODE_FORCE_ONLY)); // Matrix path connection PinML mismatch
  NEGATIVE(MATRIX.GetConnectState(viPins[0], pinMempty, MATRIX_MODE_FORCE_ONLY)); // Matrix path connection PinML mismatch
  NEGATIVE(MATRIX.GetConnectState(trigpin, altPins[0], MATRIX_MODE_FORCE_ONLY)); // No matrix driver support for hardware type
  NEGATIVE(MATRIX.GetConnectState(viPins[0], altPins[0], MATRIX_MODE_TRACKING)); // Noop TODO dashboard item: tracking is not supported
  NEGATIVE(MATRIX.GetConnectState(viPins[0], altPins[0], MATRIX_MODE_LOSENSE_ONLY)); // Noop TODO dashboard item: ls_only is not supported
  
  subTestHeader("GetConnectState(PinML, PinML, MatrixConnectModeM)", 3);
  VERBOSE(MATRIX.GetConnectState(pinMLvoid, pinMLvoid, MATRIX_MODE_FORCE_ONLY)); // Noop
  VERBOSE(MATRIX.GetConnectState(pinMLempty, pinMLvoid, MATRIX_MODE_FORCE_ONLY)); // Noop
  NEGATIVE(MATRIX.GetConnectState(viPins, pinMLvoid, MATRIX_MODE_FORCE_ONLY)); // Matrix path connection PinML mismatch
  NEGATIVE(MATRIX.GetConnectState(viPins, pinMLempty, MATRIX_MODE_FORCE_ONLY)); // Matrix getConnectState mismatch in PinML dimensions
  NEGATIVE(MATRIX.GetConnectState(PinML(trigpin), altPins, MATRIX_MODE_FORCE_ONLY)); // No matrix driver support for hardware type
  NEGATIVE(MATRIX.GetConnectState(viPins, altPins, MATRIX_MODE_TRACKING)); // Noop TODO dashboard item: tracking is not supported
  NEGATIVE(MATRIX.GetConnectState(viPins, altPins, MATRIX_MODE_LOSENSE_ONLY)); // Noop TODO dashboard item: ls_only is not supported

  subTestHeader("Sequencer");
  {
    // read connect states before
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_SENSE_ONLY));

    // create a connect and disconnect recording
    VERBOSE(SEQ.BeginRecording("MatrixSequenceConnectLeaf")); // Noop
    VERBOSE(MATRIX.Connect(allViPins, MATRIX_MODE_TRACKING)); // Noop
    VERBOSE(SEQ.EndRecording()); // Noop

    VERBOSE(SEQ.BeginRecording("MatrixSequenceConnectPair")); // Noop
    VERBOSE(MATRIX.Connect(viPins, altPins, false, MATRIX_MODE_TRACKING)); // Noop
    VERBOSE(SEQ.EndRecording()); // Noop

    VERBOSE(SEQ.BeginRecording("MatrixSequenceDisconnect")); // Noop
    VERBOSE(MATRIX.Disconnect(allViPins, true)); // Noop
    VERBOSE(SEQ.EndRecording()); // Noop

    // connect leaf tracking
    VERBOSE(SEQ.SetTimeout(100_ms)); // Noop
    VERBOSE(SEQ.Start("MatrixSequenceConnectLeaf")); // Noop
    bool isTimout(false);
    VERBOSE(isTimout = SEQ.Wait()); // Noop
    if (isTimout)
      VERBOSE(SEQ.Stop()); // Noop

    // connect states still off after connecting
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_SENSE_ONLY));

    // connect pair tracking
    VERBOSE(SEQ.Start("MatrixSequenceConnectPair")); // Noop
    VERBOSE(isTimout = SEQ.Wait()); // Noop
    if (isTimout)
      VERBOSE(SEQ.Stop()); // Noop

    // connect states still off after connecting
    VERBOSE_CHECK_EQUAL(viPins, CONNECT_OFF, MATRIX.GetConnectState(viPins, altPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(viPins, CONNECT_OFF, MATRIX.GetConnectState(viPins, altPins, MATRIX_MODE_SENSE_ONLY));

    // disconnect
    VERBOSE(SEQ.Start("MatrixSequenceDisconnect")); // Noop
    VERBOSE(isTimout = SEQ.Wait()); // Noop
    if (isTimout)
      VERBOSE(SEQ.Stop()); // Noop

    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_SENSE_ONLY));
  }
}

TEST(TestLeafConnection)
{
  PrintTestName(IsTestLeafConnection);

  PinML const pin1al("pin1al");
  PinML const pin2("pin2ch");
  PinML const pin3("pin3bh");
  PinML const pin4("pin4ch");
  PinML const pin5al("pin5al");
  PinML const pins1_5("pin1al+pin5al");
  PinML const pins2_3_4("pin2ch+pin3bh+pin4ch");
  PinML const pins("pin1ah+pin1bl+pin2ch");
  PinML const otherPins("pin3bh+pin4ch+pin1altbh+pin1altal+pin2altah+pin3altbh+pin4altah");

  ConnectStateM1D stateM1D;
  ConnectStateM stateM;

  subTestHeader("Generic GDT Property");
  UTL_PROPERTY_MANAGER *mtxPM(UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("matrix"));
  typedef EnumS1D<MATRIX_GDT_RELAY_ID> MatrixGDTRelayIdS1D;

  MATRIX_CONNECT_MODE mtxModeForce(MATRIX_MODE_FORCE_ONLY);
  MATRIX_CONNECT_MODE mtxModeTracking(MATRIX_MODE_TRACKING);

  MatrixGDTRelayID2D mtxRelayStateM2D(allViPins.GetNumPins(), MATRIX_GDT_RELAY_ID_MAX, MATRIX_GDT_RELAY_ID_NONE);
  UTL_MATRIX_RELAY_STATE_STRUCT relaysClosed(mtxRelayStateM2D, mtxModeForce);
  {
    MatrixGDTRelayID2D mtxRelaysSupp(allViPins.GetNumPins(), MATRIX_GDT_RELAY_ID_MAX, MATRIX_GDT_RELAY_ID_NONE);
    UTL_MATRIX_RELAY_STATE_STRUCT relaysSupported(mtxRelaysSupp, mtxModeForce);
    VERBOSE(mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYOPEN, allViPins, relaysSupported));

    MatrixGDTRelayIdS1D expVal(MATRIX_GDT_RELAY_ID_MAX, MATRIX_GDT_RELAY_ID_NONE);
    expVal[MATRIX_GDT_RELAY_ID_A_HF   -1] = MATRIX_GDT_RELAY_ID_A_HF;
    expVal[MATRIX_GDT_RELAY_ID_B_HF   -1] = MATRIX_GDT_RELAY_ID_B_HF;
    expVal[MATRIX_GDT_RELAY_ID_C_HF   -1] = MATRIX_GDT_RELAY_ID_C_HF;
    expVal[MATRIX_GDT_RELAY_ID_D_HF   -1] = MATRIX_GDT_RELAY_ID_D_HF;
    expVal[MATRIX_GDT_RELAY_ID_ALTA_HF-1] = MATRIX_GDT_RELAY_ID_ALTA_HF;
    expVal[MATRIX_GDT_RELAY_ID_ALTB_HF-1] = MATRIX_GDT_RELAY_ID_ALTB_HF;
    expVal[MATRIX_GDT_RELAY_ID_A_LF   -1] = MATRIX_GDT_RELAY_ID_A_LF;
    expVal[MATRIX_GDT_RELAY_ID_B_LF   -1] = MATRIX_GDT_RELAY_ID_B_LF;
    expVal[MATRIX_GDT_RELAY_ID_C_LF   -1] = MATRIX_GDT_RELAY_ID_C_LF;
    expVal[MATRIX_GDT_RELAY_ID_D_LF   -1] = MATRIX_GDT_RELAY_ID_D_LF;
    expVal[MATRIX_GDT_RELAY_ID_ALTA_LF-1] = MATRIX_GDT_RELAY_ID_ALTA_LF;
    expVal[MATRIX_GDT_RELAY_ID_ALTB_LF-1] = MATRIX_GDT_RELAY_ID_ALTB_LF;
    expVal[MATRIX_GDT_RELAY_ID_A_HS   -1] = MATRIX_GDT_RELAY_ID_A_HS;
    expVal[MATRIX_GDT_RELAY_ID_B_HS   -1] = MATRIX_GDT_RELAY_ID_B_HS;
    expVal[MATRIX_GDT_RELAY_ID_C_HS   -1] = MATRIX_GDT_RELAY_ID_C_HS;
    expVal[MATRIX_GDT_RELAY_ID_D_HS   -1] = MATRIX_GDT_RELAY_ID_D_HS;
    expVal[MATRIX_GDT_RELAY_ID_ALTA_HS-1] = MATRIX_GDT_RELAY_ID_ALTA_HS;
    expVal[MATRIX_GDT_RELAY_ID_ALTB_HS-1] = MATRIX_GDT_RELAY_ID_ALTB_HS;
    expVal[MATRIX_GDT_RELAY_ID_A_LS   -1] = MATRIX_GDT_RELAY_ID_A_LS;
    expVal[MATRIX_GDT_RELAY_ID_B_LS   -1] = MATRIX_GDT_RELAY_ID_B_LS;
    expVal[MATRIX_GDT_RELAY_ID_C_LS   -1] = MATRIX_GDT_RELAY_ID_C_LS;
    expVal[MATRIX_GDT_RELAY_ID_D_LS   -1] = MATRIX_GDT_RELAY_ID_D_LS;
    expVal[MATRIX_GDT_RELAY_ID_ALTA_LS-1] = MATRIX_GDT_RELAY_ID_ALTA_LS;
    expVal[MATRIX_GDT_RELAY_ID_ALTB_LS-1] = MATRIX_GDT_RELAY_ID_ALTB_LS;
    MatrixGDTRelayID2D expSupport(allViPins.GetNumPins(), MATRIX_GDT_RELAY_ID_MAX);
    utl_IPinML ipins(UTL_GetInternalPinML(allViPins));
    for(utl_IPinMLIter piter(ipins.Begin()); !piter.End(); ++piter)
      expSupport[piter->GetSite()][piter->GetPinIndex()] = expVal;
    CHECK_EQUAL(expSupport, relaysSupported.RelaysId);
  }

  VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));
  VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));

  VERBOSE(mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allViPins, relaysClosed));
  CHECK_EQUAL(MATRIX_GDT_RELAY_ID_NONE, relaysClosed.RelaysId);

  Breakpoint("GDTConnect", "1. Beginning of test, relays open");

  // Connect both - Leaf method
  VERBOSE(MATRIX.Connect(pins, MATRIX_MODE_TRACKING));
  VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));
  VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));
  VERBOSE_CHECK_EQUAL(otherPins, CONNECT_OFF, MATRIX.GetConnectState(otherPins, MATRIX_MODE_FORCE_ONLY));
  VERBOSE_CHECK_EQUAL(otherPins, CONNECT_OFF, MATRIX.GetConnectState(otherPins, MATRIX_MODE_SENSE_ONLY));
  
  // Save relayClosed state for pins 1 & 2 for GDT check later
  VERBOSE(mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allViPins, relaysClosed));

  Breakpoint("GDTConnect", "2. Pins 1 & 2 connected with tracking");
  {
    MatrixGDTRelayID2D mtxOpenForce(pin2.GetNumPins(), MATRIX_GDT_RELAY_ID_MAX, MATRIX_GDT_RELAY_ID_NONE);
    mtxOpenForce[SITE_1][0][MATRIX_GDT_RELAY_ID_C_HS -1] = MATRIX_GDT_RELAY_ID_C_HS;
    mtxOpenForce[SITE_2][0][MATRIX_GDT_RELAY_ID_A_HF -1] = MATRIX_GDT_RELAY_ID_A_HF;
    UTL_MATRIX_RELAY_STATE_STRUCT rOpenForce(mtxOpenForce, mtxModeForce);

    MatrixGDTRelayID2D mtxCloseTracking(pin3.GetNumPins(), MATRIX_GDT_RELAY_ID_MAX, MATRIX_GDT_RELAY_ID_NONE);
    mtxCloseTracking[SITE_1][0][MATRIX_GDT_RELAY_ID_C_LS -1] = MATRIX_GDT_RELAY_ID_C_LS;
    mtxCloseTracking[SITE_2][0][MATRIX_GDT_RELAY_ID_B_HF -1] = MATRIX_GDT_RELAY_ID_B_HF;
    UTL_MATRIX_RELAY_STATE_STRUCT rCloseTracking(mtxCloseTracking, mtxModeTracking);

    MatrixGDTRelayID2D mtxCloseForce(pin4.GetNumPins(), MATRIX_GDT_RELAY_ID_MAX, MATRIX_GDT_RELAY_ID_NONE);
    mtxCloseForce[SITE_1][0][MATRIX_GDT_RELAY_ID_C_HF -1] = MATRIX_GDT_RELAY_ID_C_HF;
    mtxCloseForce[SITE_2][0][MATRIX_GDT_RELAY_ID_ALTB_LS -1] = MATRIX_GDT_RELAY_ID_ALTB_LS;
    UTL_MATRIX_RELAY_STATE_STRUCT rCloseForce(mtxCloseForce, mtxModeForce);

    VERBOSE(mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYOPEN,  pin2, rOpenForce));
    VERBOSE(mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYCLOSE, pin3, rCloseTracking));
    VERBOSE(mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYCLOSE, pin4, rCloseForce));

    MatrixGDTRelayID2D mtxStateA(allViPins.GetNumPins(), MATRIX_GDT_RELAY_ID_MAX, MATRIX_GDT_RELAY_ID_NONE);
    UTL_MATRIX_RELAY_STATE_STRUCT rlyAfterA(mtxStateA, mtxModeForce);
    VERBOSE(mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allViPins, rlyAfterA));

    MatrixGDTRelayID2D expState(relaysClosed.RelaysId);
    expState[SITE_1][2][MATRIX_GDT_RELAY_ID_C_HS -1] = MATRIX_GDT_RELAY_ID_NONE; // Site1-Pin2 HS opened
    expState[SITE_2][2][MATRIX_GDT_RELAY_ID_A_HF -1] = MATRIX_GDT_RELAY_ID_NONE; // Site2-Pin2 HF opened
    expState[SITE_1][3][MATRIX_GDT_RELAY_ID_C_LS -1] = MATRIX_GDT_RELAY_ID_C_LS; // Site1-Pin3 LS closed
    expState[SITE_2][3][MATRIX_GDT_RELAY_ID_B_HF -1] = MATRIX_GDT_RELAY_ID_B_HF; // Site2-Pin3 HF closed (tracking)
    expState[SITE_2][3][MATRIX_GDT_RELAY_ID_B_HS -1] = MATRIX_GDT_RELAY_ID_B_HS;
    expState[SITE_1][4][MATRIX_GDT_RELAY_ID_C_HF -1] = MATRIX_GDT_RELAY_ID_C_HF; // Site1-Pin4 HF closed
    expState[SITE_2][4][MATRIX_GDT_RELAY_ID_ALTB_LS -1] = MATRIX_GDT_RELAY_ID_ALTB_LS; // Site2-Pin4 LS closed (tracking)

    expState[SITE_1][5] = expState[SITE_1][1]; // pin1 / alt1H on same instr Channel, different ports.
    expState[SITE_2][5] = expState[SITE_2][1];
    expState[SITE_1][6] = expState[SITE_1][1]; // pin1 / alt1L on same instr Channel, different ports.
    expState[SITE_2][6] = expState[SITE_2][1];
    expState[SITE_1][7] = expState[SITE_1][2]; // pin2 / alt2 on same instr Channel, different ports.
    expState[SITE_2][7] = expState[SITE_2][2];
    expState[SITE_1][8] = expState[SITE_1][3]; // pin3 / alt3 on same instr Channel, different ports.
    expState[SITE_2][8] = expState[SITE_2][3];
    expState[SITE_1][9] = expState[SITE_1][4]; // pin4 / alt4 on same instr Channel, different ports.
    expState[SITE_2][9] = expState[SITE_2][4];
    CHECK_EQUAL(expState, rlyAfterA.RelaysId);

    Breakpoint("GDTConnect", "3. Individual control from GDT Open/Close");

    VERBOSE(mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYCLOSE, pin2, rOpenForce));
    VERBOSE(mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYOPEN,  pin3, rCloseTracking));
    VERBOSE(mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYOPEN,  pin4, rCloseForce));

    MatrixGDTRelayID2D mtxStateB(allViPins.GetNumPins(), MATRIX_GDT_RELAY_ID_MAX, MATRIX_GDT_RELAY_ID_NONE);
    UTL_MATRIX_RELAY_STATE_STRUCT rlyAfterB(mtxStateB, mtxModeForce);
    VERBOSE(mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allViPins, rlyAfterB));
    CHECK_EQUAL(relaysClosed.RelaysId, rlyAfterB.RelaysId);

    Breakpoint("GDTConnect", "4. Revert back to original pin 1 & 2 connection from breakpoint 2");

    VERBOSE(MATRIX.Disconnect(pins, false, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));

    VERBOSE(mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allViPins, relaysClosed));
    CHECK_EQUAL(MATRIX_GDT_RELAY_ID_NONE, relaysClosed.RelaysId);

    Breakpoint("GDTConnect", "5. All pins disconnected");
  }

  subTestHeader("Connect and Disconnect");
  {
    Breakpoint("LeafConnect", "1. All pins disconnected");

    // Connect tests
    // Connect Force only - Leaf method
    VERBOSE(MATRIX.Connect(pins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("LeafConnect", "2. Connect Pin 1 & 2 MATRIX_MODE_FORCE_ONLY");

    // Disconnect Force and Sense, Clean set to off
    VERBOSE(MATRIX.Disconnect(pins, false, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("LeafConnect", "3. Disconnect Pin 1 & 2 MATRIX_MODE_TRACKING, clean=false");

    // Connect Sense only - Leaf method
    VERBOSE(MATRIX.Connect(pins, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("LeafConnect", "4. Connect Pin 1 & 2 MATRIX_MODE_SENSE_ONLY");

    // Disconnect Force and Sense, Clean set to off
    VERBOSE(MATRIX.Disconnect(pins, false, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("LeafConnect", "5. Disconnect Pin 1 & 2 MATRIX_MODE_TRACKING, clean=false");

    // Connect Force and Sense - Leaf method
    VERBOSE(MATRIX.Connect(pins, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("LeafConnect", "6. Connect Pin 1 & 2 MATRIX_MODE_TRACKING");

    // Disconnect tests
    // Disconnect force only, Clean set to false
    VERBOSE(MATRIX.Disconnect(pins, false, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("LeafConnect", "7. Disconnect Pin 1 & 2 MATRIX_MODE_FORCE_ONLY, clean=false");

    // Connect Force and Sense - Leaf method
    VERBOSE(MATRIX.Connect(pins, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("LeafConnect", "8. Connect Pin 1 & 2 MATRIX_MODE_TRACKING");

    // Disconnect sense only, Clean set to false
    VERBOSE(MATRIX.Disconnect(pins, false, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("LeafConnect", "9. Disconnect Pin 1 & 2 MATRIX_MODE_SENSE_ONLY, clean=false");

    // Connect Force and Sense - Leaf method
    VERBOSE(MATRIX.Connect(pins, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("LeafConnect", "10. Connect Pin 1 & 2 MATRIX_MODE_TRACKING");

    // Disconnect Force and Sense, Clean set to true
    VERBOSE(MATRIX.Disconnect(pins, true, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("LeafConnect", "11. Disconnect Pin 1 & 2 MATRIX_MODE_TRACKING, clean=true");
  }

  subTestHeader("Connect Shared LF Force Relays - Ch1");
  {
    Sites savedSites = ActiveSites;
    Sites site1 = ActiveSites.Begin().GetValue();
    RunTime.SetActiveSites(site1);

    stateM1D = MATRIX.GetConnectState(pin1al, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1al, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin5al, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin5al, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins2_3_4, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins2_3_4, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

    MATRIX.Connect(pin1al, MATRIX_MODE_FORCE_ONLY);

    stateM1D = MATRIX.GetConnectState(pin1al, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1al, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin5al, MATRIX_MODE_FORCE_ONLY);
    //CHECK_EQUAL(CONNECT_ON, stateM1D); TODO uncomment when SPR190353 is fixed
    stateM1D = MATRIX.GetConnectState(pin5al, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins2_3_4, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins2_3_4, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

    MATRIX.Disconnect(pins1_5, true, MATRIX_MODE_TRACKING);
    stateM1D = MATRIX.GetConnectState(pin1al, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1al, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin5al, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin5al, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins2_3_4, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins2_3_4, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

    subTestHeader("Connect Shared LF Sense Relays - Ch5");

    stateM1D = MATRIX.GetConnectState(pin1al, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1al, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin5al, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin5al, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins2_3_4, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins2_3_4, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

    MATRIX.Connect(pin5al, MATRIX_MODE_SENSE_ONLY);

    stateM1D = MATRIX.GetConnectState(pin1al, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1al, MATRIX_MODE_SENSE_ONLY);
    //CHECK_EQUAL(CONNECT_ON, stateM1D); TODO uncomment when SPR190353 is fixed
    stateM1D = MATRIX.GetConnectState(pin5al, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin5al, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins2_3_4, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins2_3_4, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

    MATRIX.Disconnect(pins1_5, true, MATRIX_MODE_TRACKING);
    stateM1D = MATRIX.GetConnectState(pin1al, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1al, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin5al, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin5al, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins2_3_4, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins2_3_4, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

    subTestHeader("Connect Shared LF Tracking Relays - Ch5");

    stateM1D = MATRIX.GetConnectState(pin1al, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1al, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin5al, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin5al, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins2_3_4, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins2_3_4, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

    MATRIX.Connect(pin5al, MATRIX_MODE_TRACKING);

    stateM1D = MATRIX.GetConnectState(pin1al, MATRIX_MODE_FORCE_ONLY);
    //CHECK_EQUAL(CONNECT_ON, stateM1D); TODO uncomment when SPR190353 is fixed
    stateM1D = MATRIX.GetConnectState(pin1al, MATRIX_MODE_SENSE_ONLY);
    //CHECK_EQUAL(CONNECT_ON, stateM1D); TODO uncomment when SPR190353 is fixed
    stateM1D = MATRIX.GetConnectState(pin5al, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin5al, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins2_3_4, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins2_3_4, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

    MATRIX.Disconnect(pins1_5, true, MATRIX_MODE_TRACKING);
    stateM1D = MATRIX.GetConnectState(pin1al, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1al, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin5al, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin5al, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins2_3_4, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins2_3_4, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

    RunTime.SetActiveSites(savedSites);
  }
  // Restore default VI & MATRIX connect states
  VERBOSE(VI.Disconnect(allViPins, false));
  VERBOSE(MATRIX.Disconnect(allViPins, true, MATRIX_MODE_TRACKING));
}

TEST(TestPairConnection)
{
  PrintTestName(IsTestPairConnection);

  ConnectStateM1D stateM1D;
  ConnectStateM stateM;

  PinML const pin1ah("pin1ah");
  PinML const pin1bl("pin1bl");
  PinML const pin1al("pin1al");
  PinML const pin1altbh("pin1altbh");
  PinML const pin1altal("pin1altal");
  PinML const viPinsButpin1ah("viPins-pin1ah");
  PinML const altPinsButpin1altbh("altPins-pin1altbh");
  PinML const allViPinsButpin1ah("allViPins-pin1ah");

  subTestHeader("Connect Multiple Pins");
  {
    Breakpoint("PairConnect", "1. All pins disconnected");

    // Connect Force and Sense and test PinM and PinML versions - Pair method with Overlay
    VERBOSE(MATRIX.Connect(viPins, altPins, true, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(viPins, CONNECT_ON, MATRIX.GetConnectState(viPins, altPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(viPins, CONNECT_ON, MATRIX.GetConnectState(viPins, altPins, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(viPins[0], CONNECT_ON, MATRIX.GetConnectState(viPins[0], altPins[0], MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(viPins[0], CONNECT_ON, MATRIX.GetConnectState(viPins[0], altPins[0], MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(viPins, CONNECT_ON, MATRIX.GetConnectState(viPins, altPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(viPins, CONNECT_ON, MATRIX.GetConnectState(viPins, altPins, MATRIX_MODE_SENSE_ONLY));

    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_ON, MATRIX.GetConnectState(allViPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_ON, MATRIX.GetConnectState(allViPins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("PairConnect", "2. Connect Pin 1-4 to their Alt paths MATRIX_MODE_TRACKING, overlay=true");

    // Disconnect Force and Sense, Clean set to True
    VERBOSE(MATRIX.Disconnect(allViPins, true, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("PairConnect", "3. Disconnect Pin 1-4, clean=true");

    // Connect Force only - Pair method with Overlay
    VERBOSE(MATRIX.Connect(viPins, altPins, true, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(viPins, CONNECT_ON, MATRIX.GetConnectState(viPins, altPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(viPins, CONNECT_OFF, MATRIX.GetConnectState(viPins, altPins, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_ON, MATRIX.GetConnectState(allViPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("PairConnect", "4. Connect Pin 1-4 to their Alt paths MATRIX_MODE_FORCE_ONLY, overlay=true");

    // Disconnect Force and Sense, Clean set to True
    VERBOSE(MATRIX.Disconnect(allViPins, true, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("PairConnect", "5. Disconnect Pin 1-4, clean=true");

    // Connect Sense only - Pair method with Overlay
    VERBOSE(MATRIX.Connect(viPins, altPins, true, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(viPins, CONNECT_OFF, MATRIX.GetConnectState(viPins, altPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(viPins, CONNECT_ON, MATRIX.GetConnectState(viPins, altPins, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_ON, MATRIX.GetConnectState(allViPins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("PairConnect", "6. Connect Pin 1-4 to their Alt paths MATRIX_MODE_SENSE_ONLY, overlay=true");

    // Connect Force and Sense - Pair method with Overlay
    VERBOSE(MATRIX.Connect(viPins, altPins, true, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_ON, MATRIX.GetConnectState(allViPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_ON, MATRIX.GetConnectState(allViPins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("PairConnect", "7. Connect Pin 1-4 to their Alt paths MATRIX_MODE_TRACKING, overlay=true");
  }

  subTestHeader("Disconnect Multiple Pins");
  {
    // Disconnect sense for pin1ah only, Clean set to false
    VERBOSE(MATRIX.Disconnect(pin1ah, false, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(pin1ah, CONNECT_OFF, MATRIX.GetConnectState(pin1ah, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1ah, CONNECT_OFF, MATRIX.GetConnectState(pin1ah, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPinsButpin1ah, CONNECT_ON, MATRIX.GetConnectState(allViPinsButpin1ah, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPinsButpin1ah, CONNECT_ON, MATRIX.GetConnectState(allViPinsButpin1ah, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1ah, CONNECT_OFF, MATRIX.GetConnectState(pin1ah, pin1altbh, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1ah, CONNECT_OFF, MATRIX.GetConnectState(pin1ah, pin1altbh, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(viPinsButpin1ah, CONNECT_ON, MATRIX.GetConnectState(viPinsButpin1ah, altPinsButpin1altbh, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(viPinsButpin1ah, CONNECT_ON, MATRIX.GetConnectState(viPinsButpin1ah, altPinsButpin1altbh, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("PairConnect", "8. Disconnect Pin 1 MATRIX_MODE_TRACKING, clean=false");

    // Connect Force and Sense - Pair method with Overlay
    VERBOSE(MATRIX.Connect(viPins, altPins, true, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(viPins, CONNECT_ON, MATRIX.GetConnectState(viPins, altPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(viPins, CONNECT_ON, MATRIX.GetConnectState(viPins, altPins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("PairConnect", "9. Connect Pin 1-4 to their Alt paths MATRIX_MODE_TRACKING, overlay=true");

    // Disconnect Force for pin1ah only, Clean set to false
    VERBOSE(MATRIX.Disconnect(pin1ah, false, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1ah, CONNECT_OFF, MATRIX.GetConnectState(pin1ah, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1ah, CONNECT_ON, MATRIX.GetConnectState(pin1ah, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPinsButpin1ah, CONNECT_ON, MATRIX.GetConnectState(allViPinsButpin1ah, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPinsButpin1ah, CONNECT_ON, MATRIX.GetConnectState(allViPinsButpin1ah, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1ah, CONNECT_OFF, MATRIX.GetConnectState(pin1ah, pin1altbh, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1ah, CONNECT_ON, MATRIX.GetConnectState(pin1ah, pin1altbh, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(viPinsButpin1ah, CONNECT_ON, MATRIX.GetConnectState(viPinsButpin1ah, altPinsButpin1altbh, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(viPinsButpin1ah, CONNECT_ON, MATRIX.GetConnectState(viPinsButpin1ah, altPinsButpin1altbh, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("PairConnect", "10. Disconnect Pin 1 MATRIX_MODE_FORCE_ONLY, clean=false");

    // Connect Force and Sense - Pair method with Overlay
    VERBOSE(MATRIX.Connect(viPins, altPins, true, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(viPins, CONNECT_ON, MATRIX.GetConnectState(viPins, altPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(viPins, CONNECT_ON, MATRIX.GetConnectState(viPins, altPins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("PairConnect", "11. Connect Pin 1-4 to their Alt paths MATRIX_MODE_TRACKING, overlay=true");

    // Disconnect Sense for pin1ah only, Clean set to false
    VERBOSE(MATRIX.Disconnect(pin1ah, false, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1ah, CONNECT_ON, MATRIX.GetConnectState(pin1ah, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1ah, CONNECT_OFF, MATRIX.GetConnectState(pin1ah, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPinsButpin1ah, CONNECT_ON, MATRIX.GetConnectState(allViPinsButpin1ah, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPinsButpin1ah, CONNECT_ON, MATRIX.GetConnectState(allViPinsButpin1ah, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1ah, CONNECT_ON, MATRIX.GetConnectState(pin1ah, pin1altbh, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1ah, CONNECT_OFF, MATRIX.GetConnectState(pin1ah, pin1altbh, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(viPinsButpin1ah, CONNECT_ON, MATRIX.GetConnectState(viPinsButpin1ah, altPinsButpin1altbh, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(viPinsButpin1ah, CONNECT_ON, MATRIX.GetConnectState(viPinsButpin1ah, altPinsButpin1altbh, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("PairConnect", "12. Disconnect Pin 1 MATRIX_MODE_SENSE_ONLY, clean=false");

    // Disconnect Force and Sense, Clean set to True
    VERBOSE(MATRIX.Disconnect(allViPins, true, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("PairConnect", "13. Disconnect Pin 1-4, clean=true");
  }

  subTestHeader("Connect (Overlay = True)");
  {
    // Connect single pin in tracking mode - Path method
    VERBOSE(MATRIX.Connect(pin1bl, pin1al, true, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, pin1altal, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, pin1altal, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("PairConnect", "14. Connect Pin 1 MATRIX_MODE_TRACKING, overlay=true");

    // Connect new pin in tracking mode and verify previous one is still connected - Path method
    VERBOSE(MATRIX.Connect(pin1bl, pin1altal, true, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, pin1altal, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, pin1altal, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("PairConnect", "15. Connect Pin 1 to Alt path MATRIX_MODE_TRACKING, overlay=true");
    
    // Disconnect all pins
    VERBOSE(MATRIX.Disconnect(allViPins, true, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("PairConnect", "16. Disconnect Pin 1, clean=true");

    subTestHeader("Connect (Overlay = False)");
    // Connect single pin in tracking mode - Path method
    VERBOSE(MATRIX.Connect(pin1bl, pin1al, false, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, pin1altal, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, pin1altal, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("PairConnect", "17. Connect Pin 1 MATRIX_MODE_TRACKING, overlay=false");

    // Connect new pin in tracking mode and verify previous one is not connected - Path method
    VERBOSE(MATRIX.Connect(pin1bl, pin1altal, false, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, pin1altal, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, pin1altal, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("PairConnect", "18. Connect Pin 1 to Alt path MATRIX_MODE_TRACKING, overlay=false");
    
    // Disconnect all pins
    VERBOSE(MATRIX.Disconnect(allViPins, true, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("PairConnect", "19. Disconnect Pin 1, clean=true");
  }
  // Restore default VI & MATRIX connect states
  VERBOSE(VI.Disconnect(allViPins, false));
  VERBOSE(MATRIX.Disconnect(allViPins, true, MATRIX_MODE_TRACKING));
}

TEST(TestViConnect)
{
  PrintTestName(IsTestViConnect);

  PinML const pin1ah("pin1ah"); // H path Tracking to pin1al
  PinML const pin1bl("pin1bl"); // Unique port B LF connect
  PinML const pin1al("pin1al"); // Tracking match pin to pin1ah.
  PinML const pin1altal("pin1altal");
  PinML const pin1x("pin1ah+pin1bl"); // Split L+H connect
  PinML const pin2ch_pin4altah("pin2ch+pin4altah");
  PinML const pin1ah_pin3bh_pin4ch("pin1ah+pin3bh+pin4ch");

  ConnectStateM1D stateM1D;

  subTestHeader("VI Connect");
  {
    Breakpoint("VIConnect", "1. All pins disconnected");

    // Connect two pins with VI connect in remote mode
    VERBOSE(VI.Connect (pin2ch_pin4altah, VI_TO_DUT, VI_MODE_REMOTE));
    VERBOSE_CHECK_EQUAL(pin2ch_pin4altah, CONNECT_ON, MATRIX.GetConnectState(pin2ch_pin4altah, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin2ch_pin4altah, CONNECT_ON, MATRIX.GetConnectState(pin2ch_pin4altah, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1ah_pin3bh_pin4ch, CONNECT_OFF, MATRIX.GetConnectState(pin1ah_pin3bh_pin4ch, MATRIX_MODE_FORCE_ONLY)); // quick check VI.Connect doesn't affect other relays
    VERBOSE_CHECK_EQUAL(pin1ah_pin3bh_pin4ch, CONNECT_OFF, MATRIX.GetConnectState(pin1ah_pin3bh_pin4ch, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("VIConnect", "2. VI Connect Pin 2 & 4 VI_MODE_REMOTE");

    // Connect two pins with VI connect in local mode
    VERBOSE(VI.Connect (pin2ch_pin4altah, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE_CHECK_EQUAL(pin2ch_pin4altah, CONNECT_ON, MATRIX.GetConnectState(pin2ch_pin4altah, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin2ch_pin4altah, CONNECT_OFF, MATRIX.GetConnectState(pin2ch_pin4altah, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("VIConnect", "3. VI Connect Pin 2 & 4 VI_MODE_LOCAL");

    // Connect two pins with VI connect in VM mode
    VERBOSE(VI.Connect (pin2ch_pin4altah, VI_TO_DUT, VI_MODE_VM));
    VERBOSE_CHECK_EQUAL(pin2ch_pin4altah, CONNECT_OFF, MATRIX.GetConnectState(pin2ch_pin4altah, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin2ch_pin4altah, CONNECT_ON, MATRIX.GetConnectState(pin2ch_pin4altah, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("VIConnect", "4. VI Connect Pin 2 & 4 VI_MODE_VM");

    // Disconnect all pins
    VERBOSE(VI.Disconnect(allViPins, false));
    VERBOSE_CHECK_EQUAL(pin2ch_pin4altah, CONNECT_OFF, MATRIX.GetConnectState(pin2ch_pin4altah, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin2ch_pin4altah, CONNECT_OFF, MATRIX.GetConnectState(pin2ch_pin4altah, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("VIConnect", "5. VI Disconnect Pin 2 & 4, instrToMatrix=false");
  }

  subTestHeader("VI Connect Tracking");
  {
    // Setup with H/L paths to different ports.
    VERBOSE(VI.Connect (pin1x, VI_TO_DUT, VI_MODE_REMOTE));
    VERBOSE_CHECK_EQUAL(pin1x, CONNECT_ON, MATRIX.GetConnectState(pin1x, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1x, CONNECT_ON, MATRIX.GetConnectState(pin1x, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1al, CONNECT_OFF, MATRIX.GetConnectState(pin1al, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1al, CONNECT_OFF, MATRIX.GetConnectState(pin1al, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("VIConnect", "6. VI Connect Pin 1 A HF, Pin 1 B LF VI_MODE_REMOTE");

    // Setup with H/L paths to common ports.
    VERBOSE(VI.Connect (pin1ah, VI_TO_DUT, VI_MODE_REMOTE));
    VERBOSE_CHECK_EQUAL(pin1ah, CONNECT_ON, MATRIX.GetConnectState(pin1ah, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1ah, CONNECT_ON, MATRIX.GetConnectState(pin1ah, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1al, CONNECT_ON, MATRIX.GetConnectState(pin1al, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1al, CONNECT_ON, MATRIX.GetConnectState(pin1al, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("VIConnect", "7. VI Connect Pin 1 A HF VI_MODE_REMOTE");

    // Disconnect all pins
    VERBOSE(VI.Disconnect(allViPins, false));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("VIConnect", "8. VI Disconnect Pin 1, instrToMatrix=false");
  }

  subTestHeader("VI Connect After Overlay");
  {
    // Connect a pin with VI connect in remote mode
    VERBOSE(VI.Connect (pin1bl, VI_TO_DUT, VI_MODE_REMOTE));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("VIConnect", "9. VI Connect Pin 1 B LF VI_MODE_REMOTE");

    // Connect a pin with MATRIX connect to the previous pin with overlay
    VERBOSE(MATRIX.Connect(pin1bl, pin1al, true, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("VIConnect", "10. MATRIX Connect Pin 1 A LF MATRIX_MODE_TRACKING");
    
    // Connect a pin with VI connect to disconnect the MATRIX pin
    VERBOSE(VI.Connect(pin1bl, VI_TO_DUT, VI_MODE_REMOTE));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("VIConnect", "11. VI Connect Pin 1 B LF VI_MODE_REMOTE");

    // Disconnect all pins
    VERBOSE(VI.Disconnect(pin1bl, false));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("VIConnect", "12. VI Disconnect Pin 1, instrToMatrix=false");
  }

  subTestHeader("VI Connect After Overlay Separate Path");
  {
    // Connect a pin with VI connect in remote mode
    VERBOSE(VI.Connect (pin1bl, VI_TO_DUT, VI_MODE_REMOTE));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1altal, CONNECT_OFF, MATRIX.GetConnectState(pin1altal, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1altal, CONNECT_OFF, MATRIX.GetConnectState(pin1altal, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("VIConnect", "13. VI Connect Pin 1 B LF VI_MODE_REMOTE");

    // Connect a pin with MATRIX connect to the previous pin with overlay
    VERBOSE(MATRIX.Connect(pin1bl, pin1al, true, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1altal, CONNECT_OFF, MATRIX.GetConnectState(pin1altal, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1altal, CONNECT_OFF, MATRIX.GetConnectState(pin1altal, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("VIConnect", "14. MATRIX Connect Pin 1 A LF MATRIX_MODE_TRACKING");

    // Connect a new pin with VI connect to disconnect the MATRIX pin
    VERBOSE(VI.Connect (pin1altal, VI_TO_DUT, VI_MODE_REMOTE));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1altal, CONNECT_ON, MATRIX.GetConnectState(pin1altal, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1altal, CONNECT_ON, MATRIX.GetConnectState(pin1altal, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("VIConnect", "15. VI Connect Pin 1 AltA LF VI_MODE_REMOTE");

    // Disconnect all pins
    VERBOSE(VI.Disconnect(pin1altal, false));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("VIConnect", "16. VI Disconnect Pin 1, instrToMatrix=false");
  }

  subTestHeader("VI Disconnect (instrToMatrix = true)");
  {
    // Connect a pin with VI connect in remote mode
    VERBOSE(VI.Connect (pin1bl, VI_TO_DUT, VI_MODE_REMOTE));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("VIConnect", "17. VI Connect Pin 1 B LF VI_MODE_REMOTE");

    // Connect a pin with MATRIX connect to the previous pin with overlay
    VERBOSE(MATRIX.Connect(pin1bl, pin1al, true, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("VIConnect", "18. MATRIX Connect Pin 1 A LF MATRIX_MODE_TRACKING");

    // Disconnect the first pin with instrToMatrix=true
    VERBOSE(VI.Disconnect(pin1bl, true));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("VIConnect", "19. VI Disconnect Pin 1, instrToMatrix=true");

    // Disconnect all pins
    VERBOSE(VI.Disconnect(pin1bl, false));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("VIConnect", "20. VI Disconnect Pin 1, instrToMatrix=false");
  }

  subTestHeader("VI Disconnect (instrToMatrix = false)");
  {
    // Connect a pin with VI connect in remote mode
    VERBOSE(VI.Connect (pin1bl, VI_TO_DUT, VI_MODE_REMOTE));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("VIConnect", "21. VI Connect Pin 1 B LF VI_MODE_REMOTE");

    // Connect a pin with MATRIX connect to the previous pin with overlay
    VERBOSE(MATRIX.Connect(pin1bl, pin1al, true, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_ON, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("VIConnect", "22. MATRIX Connect Pin 1 A LF MATRIX_MODE_TRACKING");

    // Disconnect the first pin with instrToMatrix=false
    VERBOSE(VI.Disconnect(pin1bl, false));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(pin1bl, CONNECT_OFF, MATRIX.GetConnectState(pin1bl, pin1al, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("VIConnect", "23. VI Disconnect Pin 1, instrToMatrix=false");
  }
  // Restore default VI & MATRIX connect states
  VERBOSE(VI.Disconnect(allViPins, false));
  VERBOSE(MATRIX.Disconnect(allViPins, true, MATRIX_MODE_TRACKING));
}

TEST(TestViStackGang)
{
  PrintTestName(IsTestViStackGang);

  struct stackGangStruct {
    const char *configuration;
    int stackV;
    int gangI;
  };

  std::vector<stackGangStruct> const configTests {
    // configuration                        stackV  gangI
    { "Stack by 4, Gang by 1 - 240V @  5A", 240,    5},
    { "Stack by 3, Gang by 1 - 180V @  5A", 180,    5},
    { "Stack by 2, Gang by 1 - 120V @  5A", 120,    5},
    { "Stack by 2, Gang by 2 - 120V @ 10A", 120,   10},
    { "Stack by 1, Gang by 2 -  60V @ 10A",  60,   10},
    { "Stack by 1, Gang by 3 -  60V @ 15A",  60,   15},
    { "Stack by 1, Gang by 4 -  60V @ 20A",  60,   20},
  };

  PinML const masterPinML("pin1ah");
  PinML const unaffectedPinML("viPins-pin1ah");

  ConnectStateM1D stateM1D;

  for(auto configTest : configTests) {
    subTestHeader(configTest.configuration);

    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_SENSE_ONLY));

    VERBOSE(VI.SetConfigIndependent(allViPins));
    VERBOSE(VI.SetConfig(masterPinML, configTest.stackV, configTest.gangI));
    VERBOSE(VI.Connect (masterPinML, VI_TO_DUT, VI_MODE_REMOTE));

    VERBOSE_CHECK_EQUAL(masterPinML, CONNECT_ON, MATRIX.GetConnectState(masterPinML, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(masterPinML, CONNECT_ON, MATRIX.GetConnectState(masterPinML, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK_EQUAL(unaffectedPinML, CONNECT_OFF, MATRIX.GetConnectState(unaffectedPinML, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(unaffectedPinML, CONNECT_OFF, MATRIX.GetConnectState(unaffectedPinML, MATRIX_MODE_SENSE_ONLY));

    VERBOSE(VI.Disconnect(masterPinML));

    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_SENSE_ONLY));
  }
  VERBOSE(VI.SetConfigIndependent(allViPins));
}

TEST(TestDefaultsEndOfTestAndPowerCycled)
{
  PrintTestName(IsTestDefaultsEndOfTestAndPowerCycled);

  subTestHeader("UTL_DRIVER_EVENT_END_OF_TEST", 3);
  // Verify default connect states after load
  VERBOSE(drvMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST));
  VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_FORCE_ONLY));
  VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_SENSE_ONLY));

  subTestHeader("UTL_DRIVER_EVENT_POWER_CYCLED", 3);
  // Change connect states and verify connect states do not change after UTL_DRIVER_EVENT_PROGRAM_START
  VERBOSE(MATRIX.Connect(viPins));
  VERBOSE_CHECK_EQUAL(viPins, CONNECT_ON, MATRIX.GetConnectState(viPins, MATRIX_MODE_FORCE_ONLY));
  VERBOSE_CHECK_EQUAL(viPins, CONNECT_ON, MATRIX.GetConnectState(viPins, MATRIX_MODE_SENSE_ONLY));

  VERBOSE(drvMgr->ProcessEvent(UTL_DRIVER_EVENT_POWER_CYCLED));
  VERBOSE_CHECK_EQUAL(viPins, CONNECT_ON, MATRIX.GetConnectState(viPins, MATRIX_MODE_FORCE_ONLY));
  VERBOSE_CHECK_EQUAL(viPins, CONNECT_ON, MATRIX.GetConnectState(viPins, MATRIX_MODE_SENSE_ONLY));

  VERBOSE(MATRIX.Disconnect(viPins, true));
  VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_FORCE_ONLY));
  VERBOSE_CHECK_EQUAL(allViPins, CONNECT_OFF, MATRIX.GetConnectState(allViPins, MATRIX_MODE_SENSE_ONLY));
}
