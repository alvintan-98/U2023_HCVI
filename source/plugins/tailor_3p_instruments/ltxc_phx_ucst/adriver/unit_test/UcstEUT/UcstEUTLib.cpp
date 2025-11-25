/*************************************************************************\
* (c) Copyright 2015-2022, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif

#include "UnisonDriver.h"
#include "plugins/tailor_3p_instruments/ltxc_phx_ucst/support/config/UCSTBoardCalData.h"
#include "plugins/tailor_3p_instruments/ltxc_phx_ucst/adriver/include/Ucst.h"
#include "XDB/Phoenix/derived/registers/PHX_UCST.h"
#include "unit_test/LtxUtso.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
//#include "plugins/include/dev/PluginManager.h"

//#define UCST_DEBUG

using namespace LTXC;

namespace {
    double const UCST_DAC_LEVEL_LSB(4.1 * 4.096 / 65536.0);
    double const UCST_DAC_LEVEL_DEF(UCST_DAC_LEVEL_LSB * static_cast<unsigned int>(6.0 / UCST_DAC_LEVEL_LSB + 0.5));
    static const char *hvGatePin="HvGate";
    static const char *gxUcstPins="DataPins17";
    
    // return true if on simulator
    bool isSim() {
        static bool isSim = SYS.TesterSimulated();
        return isSim;
    }
    
    void Breakpoint(char const *BPName, char const *detail) {
        if (RunTime.BreakpointActive(BPName)) {
            StringS UserStr = "At Breakpoint: ";
            UserStr += BPName;
            UserStr += " :: ";
            UserStr += detail;
            RunTime.Breakpoint(BPName, UserStr);
        }
    }
    int isDebug() {
        static int debug = !!::getenv("UCST_DEBUG");
        return debug;
    }
    void DumpDebug0(std::string const &str) {
        if (isDebug()) {
            static char const padding[] = "********************";
            // : "----------");
            std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
        }
    }
    void DumpDebug1(std::string const &str) {
        if (isDebug()) {
            static char const padding[] = "----------";
            std::cout << padding << " " << str << padding << std::endl;
        }
    }

bool executeRly(bool expect, const PinML &enableHvPins) {
    ////////////////////////////////////////////////////////////////////////////
    int gxSlotIdx[] = {-1,-1,0,-1,-1,2,1,-1,-1,3,4,-1,-1,6,5,-1,-1,7,-1,-1}; // Translate physical slot to UCST slice index
    bool isPass(true);
    std::string gxRegBusName("UCST_C0BusA");
    ////////////////////////////////////////////////////////////////////////////
    StringS const burstOnName("PatBurstOnEvents");
    StringS const burstOffName("PatBurstOffEvents");

    PinML HvGate(hvGatePin);
    utl_IPinML iHvGate(UTL_GetInternalPinML(HvGate));
    const Core::Resource rsrcHvGate(iHvGate.GetFilteredTesterBusResource());
    utl_IPinML gxpins(UTL_GetInternalPinML(enableHvPins));
    const Core::Resource GXRsrc(gxpins.GetFilteredTesterBusResource());
    const Core::Resource allGXRsrc("IMA0_UCST_GX");
        
#ifdef UCST_DEBUG
std::cout<<"enableHvPins="<<enableHvPins<<" GXRsrc="<<GXRsrc<<" allGXRsrc="<<allGXRsrc<<std::endl;
#endif
    UCST.SetHvLevel(7.0);
    UCST.SetHvMode(enableHvPins); 
    UCST.ConnectTrigger(hvGatePin);
    Breakpoint("AfterTest", "ConnectTrigger()");

    DumpDebug1("ReadHvState");
    BoolS1D resultB(2, false);
    BoolS1D simResult(2, false);
    UCST.ReadHvState(resultB, simResult);
    if (resultB != false) {
        std::cout << "error, expect false" << std::endl;
        isPass = false;
    }
    TMResultM results(TM_PASS);
             
    if (expect) 
        results = DIGITAL.TestPattern(burstOnName, true, TM_PASS); // Expect HV mode on
    else
        results = DIGITAL.TestPattern(burstOffName, true, TM_PASS); // Expect HV mode off
    if (results != TM_PASS) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            cout << "Site " << *siteItr << " Pass/Fail status = "
                    << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                            : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                    : "TM_TIMEOUT"))
                    << ".  Expected = TM_PASS" << endl;
        }
    }
    
    DumpDebug1("ReadHvState");
    simResult = expect;
    UCST.ReadHvState(resultB, simResult);
    if (simResult != resultB) {
        std::cout<<"ReadHvState expected " << simResult << "but was "<<resultB<<std::endl;
        isPass = false;
    }
    
    Core::TesterBusIf tbusIf;
    Core::TesterBus::ThreadInfo &tInfo(tbusIf.getThreadInfo());
    Core::HWContext &hwc(tInfo.getHWContext());
    Core::Register &reg(hwc.getRegister());
    
    for (Core::SlotRsrcIter sItr(allGXRsrc); !sItr.atEnd(); ++sItr) { // Cycle through all GX's that are connected to this UCST
        int gxSlot(gxSlotIdx[sItr.getSlotId()]);
        if (gxSlot < 0)
            continue; // Not a UCST supported slot, skip it.
        gxRegBusName.replace(6, 1, 1, '0' + gxSlot);
        Core::Instrument *ucstInstr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((sItr.getSlotId()>=32) ? 50: 18));
        for (Core::RsrcItemIter iItr(*sItr); !iItr.atEnd(); ++iItr) {
            int instrHalf((*iItr).getInstrRelativeId() / 96); // Each UCST register bus handles 96 GX channels
            int relativeChan((*iItr).getInstrRelativeId() % 96);
            gxRegBusName.replace(10, 1, 1, (instrHalf) ? 'B' : 'A');
#ifdef UCST_DEBUG
std::cout<<"GX1 rsrc "<<(*iItr)<<", Slot"<<sItr.getSlotId()<<", instrRelId"<<((*iItr).getInstrRelativeId())<<": gxRegBusName="<<gxRegBusName<<std::endl;
#endif
            reg.setRegisterBus(ucstInstr->getRegisterBusByName(gxRegBusName));
            const bool rslt(iItr->hasIntersect(GXRsrc));
            const unsigned int hvMode = reg.read(PHX_UCST::SPIBUS::UCST_C::HV_MODE_0 + (relativeChan / 2));
            //////////////////////////////////////////////////////////////////////////////////
            // Verify that if expect is true then the specific pin will be in HV mode        //
            // and all other pins will be in normal mode                                     //     
            //////////////////////////////////////////////////////////////////////////////////
            
            if (rslt) // Hv state mode enable
            {  
                if (((hvMode >> (relativeChan % 8)) & 0x1) != 1) {
                    isPass = false;
                    std::cout << __LINE__ << " error, hvMode should be 1 for slot " << sItr.getSlotId() << " relative chan = " << relativeChan <<": gxRegBusName="<<gxRegBusName << std::endl;
                }
            } else {
                if (((hvMode >> (relativeChan % 8)) & 0x1) != 0) {
                    isPass = false;
                    std::cout << __LINE__ << " error, hvMode should be 0 for slot " << sItr.getSlotId() << " relative chan = " << relativeChan <<": gxRegBusName="<<gxRegBusName << std::endl;
                }        
            }
                     
            unsigned int rlyState = reg.read(PHX_UCST::SPIBUS::UCST_C::NODE_0_SW + (relativeChan / 2)); // Actually (relativeChan/8)*4. 8 bits/register, x4 offset per register
    
            //////////////////////////////////////////////////////////////////////////////////
            // Verify that selected channels with HVMode enable and on trigger then this    //
            // selected channels ST state are opened and HV state are closed while all      //     
            // remaining channels will have The ST relay closed and HV state relay openedd. //
            //////////////////////////////////////////////////////////////////////////////////
            if (rslt & expect) {
                if (!isSim()) {
                    if (!(rlyState & (0x1 << (relativeChan % 8))) || !(rlyState & (0x100 << (relativeChan % 8)))) {
                      isPass = false; // We expect the ST relay to be opened and HV closed
                      std::cout << __LINE__ << " " << *iItr << " relay state not as expected, state=0x"
                                << std::hex << rlyState << ", expected=0x" << (0x100 << (relativeChan % 8)) << std::dec << std::endl;
                    }
                }
            }
            else {
                if (!isSim()) {
                    if ((rlyState & (0x100 << (relativeChan % 8))) || (rlyState & (0x1 << (relativeChan % 8)))) {
                        isPass = false; // We expect the HV relay to be open, ST closed
                        std::cout << __LINE__ << " " << *iItr << " relay state not as expected, state=0x"
                              << std::hex << rlyState << ", expected=0x" << (0x1 << (relativeChan % 8)) << std::dec << std::endl;
                    }
                }            
            }
        }
    }

    UCST.DisconnectTrigger();
    UCST.DisableHvMode(enableHvPins);
    return isPass;
  }

    ///////////////////////////////////////////////////////////////////////////////////////////
    // Check out the disc relays, hv/st relays, and hv/st mode of all UCST                   //
    // supported GX pins.                                                                    //
    // I. if connect is true, discHvPins connected and HV mode enabled                       //
    //     A. if hvTrigEnable is true, HV trigger on, check the following:                   //
    //         1. all pins (including discHvPins) have DISC off                              //
    //         2. only discHvPins have HV_MODE on, the rest are in normal mode (HV_MODE off) //
    //         3. only the discHvPins have HV relay close and ST relay open                  //
    //            but the rest of GX pins have HV relay open, ST relay close                 //
    //     B. if hvTrigEnable is false, HV trigger off, check the following:                 //
    //         1. all pins (including discHvPins) have DISC off                              //
    //         2. only discHvPins have HV_MODE on                                            //
    //            but the rest of GX pins are in normal mode (HV_MODE off)                   //
    //         3. all pins (including discHvPins) have HV relay open and ST relay close      //
    // II. if connect is false, discHvPins disconnected and HV mode disabled                 //
    //     A. if hvTrigEnable is true, HV trigger on, check the following:                   //
    //         1. only discHvPins have DISC on but the rest of GX pins have DISC off         //
    //         2. all pins (including discHvPins) have HV_MODE off                           //
    //         3. only the discHvPins have both HV relay open and ST relay open,             //
    //            but the rest of GX pins have HV relay open and ST relay close              //
    //     B. if hvTrigEnable is false, HV trigger off, check the following:                 //
    //         1. only discHvPins have DISC on but the rest of GX pins have DISC off         //
    //         2. all pins (including discHvPins) have HV_MODE off                           //
    //         3. only the discHvPins have both HV relay open and ST relay open,             //
    //            but the rest of GX pins have HV relay open and ST relay close              //
    /////////////////////////////////////////////////////////////////////////////////////////// 
    bool executeDiscHvRly(bool connect, bool hvTrigEnable, const PinML &discHvPins)
    {
        ////////////////////////////////////////////////////////////////////////////
        // slot number:                                    1  1  1  1  1  1  1  1  1  1
        //                   0  1  2  3  4  5  6  7  8  9  0  1  2  3  4  5  6  7  8  9
        int gxSlotIdxs[] = {-1,-1, 0,-1,-1, 2, 1,-1,-1, 3, 4,-1,-1, 6, 5,-1,-1, 7,-1,-1}; // Translate physical slot to UCST slice index
        bool isPass(true);
        std::string gxRegBusName("UCST_C0BusA");
        ////////////////////////////////////////////////////////////////////////////
        StringS const burstOnName("PatBurstOnEvents");
        StringS const burstOffName("PatBurstOffEvents");

        PinML HvGate(hvGatePin);
        utl_IPinML iHvGate(UTL_GetInternalPinML(HvGate));
        const Core::Resource rsrcHvGate(iHvGate.GetFilteredTesterBusResource());
        utl_IPinML iDiscHvPins(UTL_GetInternalPinML(discHvPins));
        const Core::Resource discHvRsrc(iDiscHvPins.GetFilteredTesterBusResource());
        const Core::Resource allGXRsrc("IMA0_UCST_GX");
        
#ifdef UCST_DEBUG
std::cout<<"discHvPins="<<discHvPins<<" discHvRsrc="<<discHvRsrc<<" allGXRsrc="<<allGXRsrc<<std::endl;
#endif
        UCST.SetHvLevel(7.0);
        if (connect) {
            UCST.Connect(discHvPins, UCST_Connect_HvModeEnabled);
        } else {
            UCST.Disconnect(discHvPins);
        }
        UCST.ConnectTrigger(hvGatePin);
        Breakpoint("AfterTest", "ConnectTrigger()");

        DumpDebug1("ReadHvState");
        BoolS1D resultB(2, false);
        BoolS1D simResult(2, false);
        UCST.ReadHvState(resultB, simResult);
        if (resultB != false) {
            std::cout << "error, expect false" << std::endl;
            isPass = false;
        }
        TMResultM results(TM_PASS);

        if (hvTrigEnable) 
            results = DIGITAL.TestPattern(burstOnName, true, TM_PASS); // Expect HV mode on
        else
            results = DIGITAL.TestPattern(burstOffName, true, TM_PASS); // Expect HV mode off
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                    << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                        : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                    : "TM_TIMEOUT"))
                    << ".  Expected = TM_PASS" << endl;
            }
            isPass = false;
        }

        if (hvTrigEnable && connect) {
#ifdef UCST_DEBUG
std::cout<<"enableHvPins="<<enableHvPins<<" GXRsrc="<<GXRsrc<<" allGXRsrc="<<allGXRsrc<<std::endl;
#endif
            Breakpoint("AfterTestRelay", "TestPattern() HV mode on");
        }
 
        DumpDebug1("ReadHvState");
        simResult = hvTrigEnable;
        UCST.ReadHvState(resultB, simResult);
        if (simResult != resultB) {
            std::cout<<"ReadHvState expected " << simResult << " but was "<<resultB<<std::endl;
            isPass = false;
        }
    
        Core::TesterBusIf tbusIf;
        Core::TesterBus::ThreadInfo &tInfo(tbusIf.getThreadInfo());
        Core::HWContext &hwc(tInfo.getHWContext());
        Core::Register &reg(hwc.getRegister());
    
        const UCST_ConnectModeM1D connectModeSave(UCST.GetConnectMode(discHvPins)); // save the connect mode
        bool isConnect(connect);
        // when testing connect, do an extra loop to test disconnect while still in pattern execution with HV mode on
        const int numOfLoops(connect ? 2 : 1);
        for (int lIdx(0); lIdx < numOfLoops; ++lIdx) {
            for (Core::SlotRsrcIter sItr(allGXRsrc); !sItr.atEnd(); ++sItr) { // Cycle through all GX's that are connected to this UCST
                const int gxSlotNum(sItr.getSlotId());
                int gxSlotIdx(gxSlotIdxs[gxSlotNum]);
                if (gxSlotIdx < 0)
                    continue; // Not a UCST supported slot, skip it.
                gxRegBusName.replace(6, 1, 1, '0' + gxSlotIdx);
                Core::Instrument *ucstInstr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((sItr.getSlotId()>=32) ? 50: 18));
                for (Core::RsrcItemIter iItr(*sItr); !iItr.atEnd(); ++iItr) {
                    int instrHalf((*iItr).getInstrRelativeId() / 96); // Each UCST register bus handles 96 GX channels
                    int relativeChan((*iItr).getInstrRelativeId() % 96);
                    gxRegBusName.replace(10, 1, 1, (instrHalf) ? 'B' : 'A');
#ifdef UCST_DEBUG
std::cout<<"GX1 rsrc "<<(*iItr)<<", Slot"<<sItr.getSlotId()<<", instrRelId"<<((*iItr).getInstrRelativeId())<<": gxRegBusName="<<gxRegBusName<<std::endl;
#endif
                    reg.setRegisterBus(ucstInstr->getRegisterBusByName(gxRegBusName));
                    bool isDiscHvRsrc(iItr->hasIntersect(discHvRsrc));

                    const unsigned int disc(reg.read(PHX_UCST::SPIBUS::UCST_C::DISC_0 + (relativeChan / 2)));
                    const unsigned int hvMode(reg.read(PHX_UCST::SPIBUS::UCST_C::HV_MODE_0 + (relativeChan / 2)));
                    // Actually (relativeChan/8)*4. 8 bits/register, x4 offset per register
                    const unsigned int rlyState(reg.read(PHX_UCST::SPIBUS::UCST_C::NODE_0_SW + (relativeChan / 2)));
                    if (isConnect) {
                        if (hvTrigEnable) {
                            // I.A.1: all pins (including discHvPins) have DISC off
                            if (((disc >> (relativeChan % 8)) & 0x1) != 0) {
                                isPass = false;
                                std::cout << __LINE__ << " error, disc should be 0 for slot " << sItr.getSlotId() << " relative chan = " << relativeChan <<": gxRegBusName="<<gxRegBusName << std::endl;
                            }

                            // I.A.2: only discHvPins have HV_MODE on, the rest are in normal mode (ST_MODE off)
                            if (isDiscHvRsrc) {
                                // HV_Mode on
                                if (((hvMode >> (relativeChan % 8)) & 0x1) != 1) {
                                    isPass = false;
                                        std::cout << __LINE__ << " error, hvMode should be 1 for slot " << sItr.getSlotId() << " relative chan = " << relativeChan <<": gxRegBusName="<<gxRegBusName << std::endl;
                                }
                            } else {
                                // HV_MODE off
                                if (((hvMode >> (relativeChan % 8)) & 0x1) != 0) {
                                    isPass = false;
                                    std::cout << __LINE__ << " error, hvMode should be 0 for slot " << sItr.getSlotId() << " relative chan = " << relativeChan <<": gxRegBusName="<<gxRegBusName << std::endl;
                                }
                            }

                            // I.A.3: only the discHvPins have HV relay close and ST relay open
                            //        but the remaining GX pins have HV relay open, ST relay close
                            //        Note: this checking only hardware (not simulator)
                            if (!isSim()) {
                                if (isDiscHvRsrc) {
                                    // HV close (bit=1) && ST open (bit=1)
                                    if (!(rlyState & (0x1 << (relativeChan % 8))) || !(rlyState & (0x100 << (relativeChan % 8)))) {
                                        isPass = false; // We expect the ST relay to be opened and HV closed
                                        std::cout<<__LINE__<<" "<<(*iItr)<<" relay state not as expected, state=0x"<<std::hex<<rlyState<<", expected=0x"<<(0x100<<(relativeChan%8))<<std::dec<<", relativeChan="<< relativeChan<<", gxSlotNum="<< gxSlotNum<<", gxSlotIdx="<<gxSlotIdx<<std::endl;
                                    }
                                } else {
                                    // HV open (bit=0) && ST Close (bit=0)
                                    if ((rlyState & (0x100 << (relativeChan % 8))) || (rlyState & (0x1 << (relativeChan % 8)))) {
                                        isPass = false; // We expect the HV relay to be open, ST closed
                                        std::cout<<__LINE__<<" "<<(*iItr)<<" relay state not as expected, state=0x"<< std::hex<<rlyState<<", expected=0x"<<(0x1<<(relativeChan%8))<<std::dec<<", relativeChan="<< relativeChan<<", gxSlotNum="<<gxSlotNum<<", gxSlotIdx="<<gxSlotIdx<<std::endl;
                                    }
                                }
                            }
                        } else {
                            // I.B.1: all pins (including discHvPins) have DISC off
                            if (((disc >> (relativeChan % 8)) & 0x1) != 0) {
                                isPass = false;
                                std::cout << __LINE__ << " error, disc should be 0 for slot " << sItr.getSlotId() << " relative chan = " << relativeChan <<": gxRegBusName="<<gxRegBusName << std::endl;
                            }

                            // I.B.2: only discHvPins have HV_MODE on
                            //        the rest of GX pins are in normal mode (HV_MODE off)
                            if (isDiscHvRsrc) {
                                // HV_Mode on
                                if (((hvMode >> (relativeChan % 8)) & 0x1) != 1) {
                                    isPass = false;
                                        std::cout << __LINE__ << " error, hvMode should be 1 for slot " << sItr.getSlotId() << " relative chan = " << relativeChan <<": gxRegBusName="<<gxRegBusName << std::endl;
                                }
                            } else {
                                // HV_MODE off
                                if (((hvMode >> (relativeChan % 8)) & 0x1) != 0) {
                                    isPass = false;
                                    std::cout << __LINE__ << " error, hvMode should be 0 for slot " << sItr.getSlotId() << " relative chan = " << relativeChan <<": gxRegBusName="<<gxRegBusName << std::endl;
                                }
                            }

                            // I.B.3: all pins (including discHvPins) have HV relay open and ST relay close
                            //        Note: this checking only hardware (not simulator)
                            if (!isSim()) {
                                // HV open (bit=0) && ST Close (bit=0)
                                if ((rlyState & (0x100 << (relativeChan % 8))) || (rlyState & (0x1 << (relativeChan % 8)))) {
                                    isPass = false; // We expect the HV relay to be open, ST closed
                                    std::cout<<__LINE__<<" "<<(*iItr)<<" relay state not as expected, state=0x"<< std::hex<<rlyState<<", expected=0x"<<(0x1<<(relativeChan%8))<<std::dec<<", relativeChan="<< relativeChan<<", gxSlotNum="<<gxSlotNum<<", gxSlotIdx="<<gxSlotIdx<<std::endl;
                                }
                            }
                        }
                    } else {
                        // II.A.1 / II.B.1: only discHvPins have DISC on but the rest of GX pins have DISC off
                        if (isDiscHvRsrc) {
                            // DISC on
                            if (((disc >> (relativeChan % 8)) & 0x1) != 1) {
                                isPass = false;
                                std::cout << __LINE__ << " error, disc should be 1 for slot " << sItr.getSlotId() << " relative chan = " << relativeChan <<": gxRegBusName="<<gxRegBusName << std::endl;
                            }
                        } else {
                            // DISC off
                            if (((disc >> (relativeChan % 8)) & 0x1) != 0) {
                                isPass = false;
                                std::cout << __LINE__ << " error, disc should be 0 for slot " << sItr.getSlotId() << " relative chan = " << relativeChan <<": gxRegBusName="<<gxRegBusName << std::endl;
                            }
                        }

                        // II.A.2 / II.B.2: all pins (including discHvPins) have both HV_MODE off
                        if (((hvMode >> (relativeChan % 8)) & 0x1) != 0) {
                            isPass = false;
                            std::cout << __LINE__ << " error, hvMode should be 0 for slot " << sItr.getSlotId() << " relative chan = " << relativeChan <<": gxRegBusName="<<gxRegBusName << std::endl;
                        }

                        // II.A.3 / II.B.3: only the discHvPins have both HV relay open and ST relay open
                        //         but the remaining GX pins have HV relay open and ST relay close
                        //         Note: this checking only hardware (not simulator)
                        if (!isSim()) {
                            if (isDiscHvRsrc) {
                                // HV open (bit=0) && ST open (bit=1)
                                if ((rlyState & (0x100 << (relativeChan % 8))) || !(rlyState & (0x1 << (relativeChan % 8)))) {
                                    isPass = false; // We expect the HV relay to be open, ST closed
                                    std::cout<<__LINE__<<" "<<(*iItr)<<" relay state not as expected, state=0x"<<std::hex<<rlyState<<", expected=0x"<<(0x1<<(relativeChan % 8))<<std::dec<<", relativeChan="<<relativeChan<<", gxSlotNum="<<gxSlotNum<<", gxSlotIdx="<<gxSlotIdx<<std::endl;
                                }
                            } else {
                                // HV open (bit=0) && ST Close (bit=0)
                                if ((rlyState & (0x100 << (relativeChan % 8))) || (rlyState & (0x1 << (relativeChan % 8)))) {
                                    isPass = false; // We expect the HV relay to be open, ST closed
                                    std::cout<<__LINE__<<" "<<(*iItr)<<" relay state not as expected, state=0x"<< std::hex<<rlyState<<", expected=0x"<<(0x1<<(relativeChan%8))<<std::dec<<", relativeChan="<< relativeChan<<", gxSlotNum="<<gxSlotNum<<", gxSlotIdx="<<gxSlotIdx<<std::endl;
                                }
                            }
                        }
                    }

#if 0
                    // check disc 

                    if (isDiscHvRsrc) {
                        if (isConnect) {
                            if (((disc >> (relativeChan % 8)) & 0x1) != 0) {
                                isPass = false;
                                std::cout << __LINE__ << " error, disc should be 0 for slot " << sItr.getSlotId() << " relative chan = " << relativeChan <<": gxRegBusName="<<gxRegBusName << std::endl;
                            }
                        } else {
                            if (((disc >> (relativeChan % 8)) & 0x1) != 1) {
                                isPass = false;
                                std::cout << __LINE__ << " error, disc should be 1 for slot " << sItr.getSlotId() << " relative chan = " << relativeChan <<": gxRegBusName="<<gxRegBusName << std::endl;
                            }
                        }
                    } else {
                        if (((disc >> (relativeChan % 8)) & 0x1) != 0) {
                            isPass = false;
                            std::cout << __LINE__ << " error, disc should be 0 for slot " << sItr.getSlotId() << " relative chan = " << relativeChan <<": gxRegBusName="<<gxRegBusName << std::endl;
                        }
                    }

                    //////////////////////////////////////////////////////////////////////////////////
                    // Verify that if hvTrigEnable is true then the specific pin will be in HV mode        //
                    // and all other pins will be in normal mode                                     //     
                    //////////////////////////////////////////////////////////////////////////////////
            
                    if (isDiscHvRsrc && isConnect) // Hv state mode enable and connected
                    {
                        if (((hvMode >> (relativeChan % 8)) & 0x1) != 1) {
                            isPass = false;
                            std::cout << __LINE__ << " error, hvMode should be 1 for slot " << sItr.getSlotId() << " relative chan = " << relativeChan <<": gxRegBusName="<<gxRegBusName << std::endl;
                        }
                    } else {
                        if (((hvMode >> (relativeChan % 8)) & 0x1) != 0) {
                            isPass = false;
                            std::cout << __LINE__ << " error, hvMode should be 0 for slot " << sItr.getSlotId() << " relative chan = " << relativeChan <<": gxRegBusName="<<gxRegBusName << std::endl;
                        }        
                    }
                     
                    //////////////////////////////////////////////////////////////////////////////////
                    // Verify that selected channels with HVMode enable and on trigger then this    //
                    // selected channels ST state are opened and HV state are closed while all      //     
                    // remaining channels will have The ST relay closed and HV state relay openedd. //
                    //////////////////////////////////////////////////////////////////////////////////
                    if (!isSim()) {
                        if (isConnect) {
                            if (isDiscHvRsrc && hvTrigEnable) {
                                // HV close (bit=1) && ST open (bit=1)
                                if (!(rlyState & (0x1 << (relativeChan % 8))) || !(rlyState & (0x100 << (relativeChan % 8)))) {
                                    isPass = false; // We expect the ST relay to be opened and HV closed
                                    std::cout << __LINE__ << " " << *iItr << " relay state not as expected, state=0x"
                                        << std::hex << rlyState << ", expected=0x" << (0x100 << (relativeChan % 8)) << std::dec
                                        << ", relativeChan=" << relativeChan
                                        << ", gxSlotNum=" << gxSlotNum
                                        << ", gxSlotIdx=" << gxSlotIdx
                                        << std::endl;
                                }
                            }
                            else {
                                // HV open (bit=0) && ST Close (bit=0)
                                if ((rlyState & (0x100 << (relativeChan % 8))) || (rlyState & (0x1 << (relativeChan % 8)))) {
                                    isPass = false; // We expect the HV relay to be open, ST closed
                                    std::cout << __LINE__ << " " << *iItr << " relay state not as expected, state=0x"
                                        << std::hex << rlyState << ", expected=0x" << (0x1 << (relativeChan % 8)) << std::dec
                                        << ", relativeChan=" << relativeChan
                                        << ", gxSlotNum=" << gxSlotNum
                                        << ", gxSlotIdx=" << gxSlotIdx
                                        << std::endl;
                                }
                            }
                        }
                        else {
                            if (isDiscHvRsrc) {
                                // HV open (bit=0) && ST open (bit=1)
                                if ((rlyState & (0x100 << (relativeChan % 8))) || !(rlyState & (0x1 << (relativeChan % 8)))) {
                                    isPass = false; // We expect the HV relay to be open, ST closed
                                    std::cout << __LINE__ << " " << *iItr << " relay state not as expected, state=0x"
                                        << std::hex << rlyState << ", expected=0x" << (0x1 << (relativeChan % 8)) << std::dec
                                        << ", relativeChan=" << relativeChan
                                        << ", gxSlotNum=" << gxSlotNum
                                        << ", gxSlotIdx=" << gxSlotIdx
                                        << std::endl;
                                }
                            } else {
                                // HV open (bit=0) && ST close (bit=0)
                                if ((rlyState & (0x100 << (relativeChan % 8))) || (rlyState & (0x1 << (relativeChan % 8)))) {
                                    isPass = false; // We expect the HV relay to be open, ST closed
                                    std::cout << __LINE__ << " " << *iItr << " relay state not as expected, state=0x"
                                        << std::hex << rlyState << ", expected=0x" << (0x1 << (relativeChan % 8)) << std::dec
                                        << ", relativeChan=" << relativeChan
                                        << ", gxSlotNum=" << gxSlotNum
                                        << ", gxSlotIdx=" << gxSlotIdx
                                        << std::endl;
                                }
                            }
                        }
                    }
#endif
                }
            }
            if (connect) {
                UCST.Disconnect(discHvPins); // test the disconnect while the HV trigger is still on
                isConnect = false;
            }
        }
        if (connect) // restore the connect mode
            UCST.Connect(discHvPins, connectModeSave);

        UCST.DisconnectTrigger();
        UCST.DisableHvMode(discHvPins);
        return isPass;
    }
}

// Test the default status values
// Defaults are tested after testprogram load and again after start-of-test
// CHECK_EQUAL() may be used as defaults are never rounded
TEST(Defaults)
{
    std::cout << "======== Testing DefaultTests ==========" << std::endl;  
    UCST.Initialize();
    
    DumpDebug1("ReadHvState");
    BoolS1D resultB(2, true);
    UCST.ReadHvState(resultB, resultB);
    if (isSim()) CHECK_EQUAL(true, resultB);
    UCST.ReadHvState(resultB, UTL_VOID);
    CHECK_EQUAL(false, resultB);
      
    DumpDebug1("GetHvLevel");
    CHECK_EQUAL(UCST_DAC_LEVEL_DEF, UCST.GetHvLevel());
    // Register check
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    // 1 pin per slot so does not matter whether slotItr or pinItr
    unsigned int dacVal;
    Core::Resource allUcsts("IMAS_UCST");
    for (Core::SlotRsrcIter sItr(allUcsts); !sItr.atEnd(); ++sItr) {
        reg.setResource(sItr.getFirstResourceItem());
        dacVal = reg.read(PHX_UCST::SEG1::UCST_B::DAC_SPI);
        double levelVal = dacVal * UCST_DAC_LEVEL_LSB;
        CHECK_CLOSE(UCST_DAC_LEVEL_DEF, levelVal, 0.25);
    }

    
    PinML pinsGx("DataPins");
    CHECK(pinsGx.Valid());
    
    DumpDebug1("GetHvMode");
    CHECK_EQUAL(false, UCST.GetHvMode(pinsGx));

    DumpDebug1("GetConnectMode");
    CHECK_EQUAL(UCST_Connect_HvModeDisabled, UCST.GetConnectMode(pinsGx));
    
    // Register check for HV_MODE_x and HV_NODE_x
    ////////////////////////////////////////////////////////////////////////////
    int gxSlotIdx[] = {-1,-1,0,-1,-1,2,1,-1,-1,3,4,-1,-1,6,5,-1,-1,7,-1,-1}; // Translate physical slot to UCST slice index
    bool isPass(true);
    std::string gxRegBusName("UCST_C0BusA");    
    utl_IPinML gxpins(UTL_GetInternalPinML(pinsGx));
    const Core::Resource GXRsrc(gxpins.GetFilteredTesterBusResource());
    const Core::Resource allGXRsrc("IMA0_UCST_GX");    
    for (Core::SlotRsrcIter sItr(GXRsrc); !sItr.atEnd(); ++sItr) { // Cycle through all GX's that are connected to this UCST
        Core::Instrument *ucstInstr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((sItr.getSlotId()>=32) ? 50: 18));   
        for (Core::RsrcItemIter iItr(*sItr); !iItr.atEnd(); ++iItr) 
        {
            int instrHalf((*iItr).getInstrRelativeId() / 96); // Each UCST register bus handles 96 GX channels
            int relativeChan((*iItr).getInstrRelativeId() % 96);
            gxRegBusName.replace(10, 1, 1, (instrHalf) ? 'B' : 'A');
            reg.setRegisterBus(ucstInstr->getRegisterBusByName(gxRegBusName));
            bool rslt(iItr->hasIntersect(GXRsrc));
            unsigned int hvMode = reg.read(PHX_UCST::SPIBUS::UCST_C::HV_MODE_0 + (relativeChan / 2));
            //////////////////////////////////////////////////////////////////////////////////
            // Verify that if expect is true then the specific pin will be in HV mode        //
            // and all other pins will be in normal mode                                     //     
            //////////////////////////////////////////////////////////////////////////////////
            
            CHECK_EQUAL(0, (hvMode >> (relativeChan % 8)) & 0x1);
            unsigned int rlyState = reg.read(PHX_UCST::SPIBUS::UCST_C::NODE_0_SW + (relativeChan / 2)); 
            CHECK_EQUAL(0, (rlyState & (0x100 << (relativeChan % 8))));  // HV opened
            CHECK_EQUAL(0, (rlyState & (0x1 << (relativeChan % 8))));    // ST closed

            const unsigned int disc(reg.read(PHX_UCST::SPIBUS::UCST_C::DISC_0 + (relativeChan / 2)));
            CHECK_EQUAL(0, (disc >> (relativeChan % 8)) & 0x1);
        }
    }
}

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate UcstEUT.err gold file
//   UcstEUT.ut
TEST(NegativeTests)
{
    std::cout << "======== Testing NegativeTests ==========" << std::endl;
    DumpDebug1("SetHvLevel");
    UCST.SetHvLevel(5.0);
    UCST.SetHvLevel(17.0);
    PinM pin("HvGate+HvGatePerSite");
    UCST.ConnectTrigger(pin);
}


TEST(UCSTPerHeadTriggerSetup)
{
    std::cout << "======== Testing UCSTPerHeadTriggerSetup ==========" << std::endl;
    PinML checkPins("P001+HvGatePerSite");  
    BoolM1D expVal(checkPins.GetNumPins(), false);
    CHECK_EQUAL(expVal, UCST.GetTrigger(checkPins));
    
#ifdef UCST_DEBUG
    std::cout<<"Pre event setup:"<<std::endl;
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
#endif
    
    DumpDebug1("ConnectTrigger");
    UCST.ConnectTrigger("HvGatePerSite");
#ifdef UCST_DEBUG
    std::cout<<"\nPost event setup:"<<std::endl;
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
#endif
    expVal = false; expVal.SetValue(1, true);
    CHECK_EQUAL(expVal, UCST.GetTrigger(checkPins));
    
    DumpDebug1("DisconnectTrigger");
    UCST.DisconnectTrigger();

    expVal = false;    
    CHECK_EQUAL(expVal, UCST.GetTrigger(checkPins));
    
#ifdef UCST_DEBUG
    std::cout<<"\nPost event disconnect:"<<std::endl;
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
#endif
}

TEST(UCSTMultipleTriggerSetup)
{
    std::cout << "======== Testing UCSTMultipleTriggerSetup ==========" << std::endl;
    
    PinML checkPins("P001+HvGate+P013+HvGatePerSite");
    BoolM1D expVal(checkPins.GetNumPins(), false);
    DumpDebug0("UCSTMultipleTriggerSetup");
    
    CHECK_EQUAL(expVal, UCST.GetTrigger(checkPins));
    
#ifdef UCST_DEBUG
    std::cout<<"Pre event setup:"<<std::endl;
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
#endif
    
    DumpDebug1("ConnectTrigger");
    UCST.ConnectTrigger("HvGate");
#ifdef UCST_DEBUG
    std::cout<<"\nPost event setup:"<<std::endl;
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
#endif
    expVal = false; expVal.SetValue(1, true);
    CHECK_EQUAL(expVal, UCST.GetTrigger(checkPins));
    
    // Connect the same trigger gate pin again
    DumpDebug1("ConnectTrigger");
    UCST.ConnectTrigger("HvGate");
#ifdef UCST_DEBUG
    std::cout<<"\nPost event setup:"<<std::endl;
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
#endif
    CHECK_EQUAL(expVal, UCST.GetTrigger(checkPins));
    
    // Connect a different trigger gate pin
    DumpDebug1("ConnectTrigger");
    UCST.ConnectTrigger("HvGatePerSite");
#ifdef UCST_DEBUG
    std::cout<<"\nPost event setup:"<<std::endl;
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
#endif
    expVal = false; expVal.SetValue(3, true);
    CHECK_EQUAL(expVal, UCST.GetTrigger(checkPins));
    
    DumpDebug1("DisconnectTrigger");
    UCST.DisconnectTrigger();
#ifdef UCST_DEBUG
    std::cout<<"\nPost event disconnect:"<<std::endl;
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
#endif
    expVal = false;
    CHECK_EQUAL(expVal, UCST.GetTrigger(checkPins));

}


////////////////////////////////////////////////////////////////////////////////
TEST(TestHvRelays)
{
    std::cout << "======== Testing TestHvRelays ==========" << std::endl;
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels1", "MyPatternSetup");
    CHECK(setupObjects.Valid());
    PinML pinsToTest("EvenPins+OddPins");
    PinMLIter pItr = pinsToTest.Begin();
    int loop = 0;
    PinML HvGate(hvGatePin);
    PinML evenPins("EvenPins");  
    
    UCST.Initialize();
    DIGITAL.Connect(HvGate, DIGITAL_DCL_TO_DUT);    
    
    // validate HV_MODE, HV_NODE status for one single pin at a time
    for (; !pItr.End(); ++pItr) {
        CHECK(executeRly(true, *pItr));
        CHECK(executeRly(false, *pItr));
    }
    // validate a group
    CHECK(executeRly(true, evenPins));
    CHECK(executeRly(false, evenPins));
    
    DIGITAL.Disconnect(HvGate, DIGITAL_DCL_TO_DUT);    
  
}

TEST(TestDiscHvRelays)
{
    std::cout << "======== Testing TestDiscHvRelays ==========" << std::endl;
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels1", "MyPatternSetup");
    CHECK(setupObjects.Valid());
    PinML pinsToTest("EvenPins+OddPins");
    PinMLIter pItr = pinsToTest.Begin();
    int loop = 0;
    PinML HvGate(hvGatePin);
    PinML evenPins("EvenPins");  
    
    UCST.Initialize();
    DIGITAL.Connect(HvGate, DIGITAL_DCL_TO_DUT);    
    
    // validate HV_MODE, HV_NODE status for one single pin at a time
    for (; !pItr.End(); ++pItr) {
        CHECK(executeDiscHvRly(true,  true,  *pItr));
        CHECK(executeDiscHvRly(true,  false, *pItr));
        CHECK(executeDiscHvRly(false, true,  *pItr));
        CHECK(executeDiscHvRly(false, false, *pItr));
        // restore default state (connected and HV disabled) for this pin before the next loop
        CHECK(executeDiscHvRly(true,  false, *pItr));
    }
    // validate a group
    CHECK(executeDiscHvRly(true,  true,  evenPins));
    CHECK(executeDiscHvRly(true,  false, evenPins));
    CHECK(executeDiscHvRly(false, true,  evenPins));
    CHECK(executeDiscHvRly(false, false, evenPins));
    
    UCST.Initialize(); // restore default state
    DIGITAL.Disconnect(HvGate, DIGITAL_DCL_TO_DUT);    
}

TEST(TestConnectDisconnect)
{
    std::cout << "======== Testing ConnectDisconnect ==========" << std::endl;

    PinM  pin    ("P000");
    PinML pinsA  ("P000+P001+P002+P003+P004+P005+P006+P007");
    PinML pinsA1 ("P000+P001+P002+P003"); // first part of pinsA
    PinML pinsA2 ("P004+P005+P006+P007"); // second part of pinsA 
    PinML pinsB  ("P008+P009+P010+P011+P012+P013+P014+P015");
    PinML pinsB1 ("P008+P009+P010+P011"); // first part of pinsB
    PinML pinsB2 ("P012+P013+P014+P015"); // second part of pinsB
    PinML pinsC  (pinsA1+pinsB1); // first parts of pinsA and pinsB
    PinML pinsD  (pinsA2+pinsB2); // second parts of pinsA and pinsB
    PinML pinsAll(pinsA+pinsB);

    UCST.Initialize();
    DIGITAL.Connect(pinsAll, DIGITAL_DCL_TO_DUT);

    // set HV enable on pinsA but pinsB is unchanged (HV disabled)
    UCST.SetHvMode(pinsA);
    // pinsA is connected with HV enabled
    CHECK_EQUAL(UCST_Connect_HvModeEnabled, UCST.GetConnectMode(pinsA));
    CHECK_EQUAL(true, UCST.GetHvMode(pinsA));
    // pinsB is connected with HV disabled
    CHECK_EQUAL(UCST_Connect_HvModeDisabled, UCST.GetConnectMode(pinsB));
    CHECK_EQUAL(false, UCST.GetHvMode(pinsB));

    // disconnect pinsC (first parts of pinsA and pinsB)
    UCST.Disconnect(pinsC);
    // first parts of pinsA and pinsB are disconnected
    CHECK_EQUAL(UCST_Disconnected, UCST.GetConnectMode(pinsA1+pinsB1));
    CHECK_EQUAL(false, UCST.GetHvMode(pinsA1+pinsB1));
    // second part of pinsA is still connected with HV enabled
    CHECK_EQUAL(UCST_Connect_HvModeEnabled, UCST.GetConnectMode(pinsA2));
    CHECK_EQUAL(true, UCST.GetHvMode(pinsA2));
    // second part of pinsB is still connected with HV disabled
    CHECK_EQUAL(UCST_Connect_HvModeDisabled, UCST.GetConnectMode(pinsB2));
    CHECK_EQUAL(false, UCST.GetHvMode(pinsB2));

    // connect pinsC with HV disabled
    UCST.Connect(pinsC, UCST_Connect_HvModeDisabled);
    // first parts of pinsA and pinsB are connected with HV disabled
    CHECK_EQUAL(UCST_Connect_HvModeDisabled, UCST.GetConnectMode(pinsA1+pinsB1));
    CHECK_EQUAL(false, UCST.GetHvMode(pinsA1+pinsB1));
    // second part of pinsA is unchanged (connected with HV enabled)
    CHECK_EQUAL(UCST_Connect_HvModeEnabled, UCST.GetConnectMode(pinsA2));
    CHECK_EQUAL(true, UCST.GetHvMode(pinsA2));
    // second part of pinsB is unchanged (connected with HV disabled)
    CHECK_EQUAL(UCST_Connect_HvModeDisabled, UCST.GetConnectMode(pinsB2));
    CHECK_EQUAL(false, UCST.GetHvMode(pinsB2));

    // disconnect pinsD (second parts of pinsA and pinsB)
    UCST.Disconnect(pinsD);
    // first parts of pinsA and pinsB are unchanged (connected with HV disabled)
    CHECK_EQUAL(UCST_Connect_HvModeDisabled, UCST.GetConnectMode(pinsA1+pinsB1));
    CHECK_EQUAL(false, UCST.GetHvMode(pinsA1+pinsB1));
    // second parts of pinsA and pinsB are disconnected
    CHECK_EQUAL(UCST_Disconnected, UCST.GetConnectMode(pinsA2+pinsB2));
    CHECK_EQUAL(false, UCST.GetHvMode(pinsA2+pinsB2));

    // connect pinsD with HV enabled
    UCST.Connect(pinsD, UCST_Connect_HvModeEnabled);
    // first parts of pinsA and pinsB are unchanged (connected with HV disabled)
    CHECK_EQUAL(UCST_Connect_HvModeDisabled, UCST.GetConnectMode(pinsA1+pinsB1));
    CHECK_EQUAL(false, UCST.GetHvMode(pinsA1+pinsB1));
    // second parts of pinsA and pinsB are connected with HV enabled
    CHECK_EQUAL(UCST_Connect_HvModeEnabled, UCST.GetConnectMode(pinsA2+pinsB2));
    CHECK_EQUAL(true, UCST.GetHvMode(pinsA2+pinsB2));

    // disconnect all pins
    UCST.Connect(pinsAll, UCST_Disconnected);
    CHECK_EQUAL(UCST_Disconnected, UCST.GetConnectMode(pinsAll));
    CHECK_EQUAL(false, UCST.GetHvMode(pinsAll));

    // connect pinsA with HV disabled
    UCST.Connect(pinsA, UCST_Connect_HvModeDisabled);
    // connect pinsB with HV enabled
    UCST.Connect(pinsB, UCST_Connect_HvModeEnabled);
    // confirm pinsA is connected with HV disabled
    CHECK_EQUAL(UCST_Connect_HvModeDisabled, UCST.GetConnectMode(pinsA));
    CHECK_EQUAL(false, UCST.GetHvMode(pinsA));
    // confirm pinsB is connected with HV enabled
    CHECK_EQUAL(UCST_Connect_HvModeEnabled, UCST.GetConnectMode(pinsB));
    CHECK_EQUAL(true, UCST.GetHvMode(pinsB));

    // test with PinM
    CHECK_EQUAL(UCST_Connect_HvModeDisabled, UCST.GetConnectMode(pin));
    UCST.Connect(pin, UCST_Connect_HvModeEnabled);
    CHECK_EQUAL(UCST_Connect_HvModeEnabled, UCST.GetConnectMode(pin));

    // test different value per site
    UCST_ConnectModeM1D connectModeM1D(pinsA.GetNumPins(), UCST_Connect_HvModeEnabled);
    connectModeM1D[SITE_1][1] = UCST_Connect_HvModeDisabled;
    UCST.Connect(pinsA, connectModeM1D);
    CHECK_EQUAL(connectModeM1D, UCST.GetConnectMode(pinsA));

    UCST.Initialize(); // restore default state
    DIGITAL.Disconnect(pinsAll, DIGITAL_DCL_TO_DUT);
}

TEST(TestPinMapUpdate)
{
    std::cout << "======== Testing TestPinMapUpdate ==========" << std::endl;
    
    LTXC::Core::Instrument *instr(0);
    // Const is okay for unit test, would not be okay for driver code.
    // Corresponds to UCST in slot 18 of unison_config.
    int const ucstSlot = 18;
    instr = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(ucstSlot);
    CHECK(0 != instr);
    using namespace LTXC::TailorUcst;
    UCSTBoardCalData &calData(UCSTBoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::READONLY_CAL));
    
    // Check to see if the pin(s) have the expected path resistance value.
    PinML pinsToTest("DataPins");
    PinMLIter pItr = pinsToTest.Begin();
    utl_IPinML iPins = UTL_GetInternalPinML(pinsToTest);
    for (utl_IPinMLIter iter=iPins.Begin(); !iter.End(); ++iter) {
        int slot = (*iter).GetBoardSlot();
        int chan = (*iter).GetBoardChannel();
        double const r1 = calData.pathRes.getDefault(slot, chan);
        SITE site = (*iter).GetSite();
        PinM const pin = UTL_GetPinMFromPgid((*iter).GetPgid());
        FloatM const r2 = pin.GetPathResistance();
        CHECK_EQUAL(r1, r2[site]);
    }  // for iPins
}
