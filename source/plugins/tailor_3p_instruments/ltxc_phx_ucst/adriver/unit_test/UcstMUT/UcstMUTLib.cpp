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
#endif

#include "plugins/tailor_3p_instruments/ltxc_phx_ucst/support/config/UCSTBoardCalData.h"
#include "plugins/tailor_3p_instruments/ltxc_phx_ucst/adriver/include/Ucst.h"
#include "XDB/Phoenix/derived/registers/PHX_UCST.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
//#include "plugins/include/dev/PluginManager.h"
#include <support_lib/at1x/include/at1xUnitTestDebug.h>

//#define UCST_DEBUG

using namespace LTXC;

namespace {
    double const UCST_DAC_LEVEL_LSB(4.1 * 4.096 / 65536.0);
    double const UCST_DAC_LEVEL_DEF(UCST_DAC_LEVEL_LSB * static_cast<unsigned int>(6.0 / UCST_DAC_LEVEL_LSB + 0.5));
    static const char *hvGatePin="HvGate";

    // By default (or for SQA testing), two UCSTs are in the tester and this environment variable is not set.
    // For debugging with one UCST, need to do the following:
    // - Copy UcstMUT.una to UcstDbgMUT.una and change GX1 Slot34 to other available GX1 slot.
    // - Set this environment variable (setenv UCST_MUT_SKIP_HV_STATE_CHECK 1) to avoid HV State or trigger checking errors
    // - Load the UcstDbgMUT.una and run the MUT
    bool isSkipHvStateCheckEnv() {
        static bool skipHvStateCheck = !!::getenv("UCST_MUT_SKIP_HV_STATE_CHECK");
        return skipHvStateCheck;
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
    
    void DumpSamplesM1D(FloatM1D const &fresult1D) {
//        if (isDebug()) {
            for (int pdx(0); pdx < fresult1D.GetSize(); ++pdx)
                std::cout<<"pin"<<pdx+1<<": ("<<fresult1D[pdx]<<")"<<std::endl;
//        }
    }  

    void DumpUcstRegisters(std::string const &str) {
        if (isDebug()) {
            Core::TesterBusIf tbusIf;
            Core::TesterBus::ThreadInfo &tInfo(tbusIf.getThreadInfo());
            Core::HWContext &hwc(tInfo.getHWContext());
            Core::Register &reg(hwc.getRegister());

            static const Core::Resource allUcsts("IMAS_UCST");
            static std::string gxRegBusName("UCST_C0BusA");

            std::cout << "DumpUcstRegisters(" << str << ")" << std::endl;
            for (Core::SlotRsrcIter uItr(allUcsts); !uItr.atEnd(); ++uItr) {
                // get user GX resources associated with this ucst slot
                int const ucstSlotId(uItr.getSlotId());

                // get ucst instrument
                const Core::Instrument &instr(uItr.getInstrument());
                std::cout << "    ucstSlotId: " << ucstSlotId << std::endl;
                reg.setResource(uItr.getFirstResourceItem());
                using namespace PHX_UCST::SEG1;

                {
                    unsigned int COBT__EVNTO_CSR_value = reg.read(COBT::EVNTO_CSR);
                    std::cout << "        COBT::EVNTO_CSR:      0x" << std::hex << COBT__EVNTO_CSR_value << std::dec << std::endl;
                }

                {
                    unsigned int UCST_B__TH_FPGA_REV_value = reg.read(UCST_B::TH_FPGA_REV);
                    std::cout << "        UCST_B::TH_FPGA_REV:  0x" << std::hex << UCST_B__TH_FPGA_REV_value << std::dec << std::endl;

                    unsigned int UCST_B__TH_FPGA_DIAG_value = reg.read(UCST_B::TH_FPGA_DIAG);
                    std::cout << "        UCST_B::TH_FPGA_DIAG: 0x" << std::hex << UCST_B__TH_FPGA_DIAG_value << std::dec << std::endl;

                    unsigned int UCST_B__TH_EVRGEN_value = reg.read(UCST_B::TH_EVRGEN);
                    std::cout << "        UCST_B::TH_EVRGEN:    0x" << std::hex << UCST_B__TH_EVRGEN_value << std::dec << std::endl;

                    unsigned int UCST_B__TH_EVRDBG_value = reg.read(UCST_B::TH_EVRDBG);
                    std::cout << "        UCST_B::TH_EVRDBG:    0x" << std::hex << UCST_B__TH_EVRDBG_value << std::dec << std::endl;

                    unsigned int UCST_B__STATUS_value = reg.read(UCST_B::STATUS);
                    std::cout << "        UCST_B::STATUS:       0x" << std::hex << UCST_B__STATUS_value << std::dec << std::endl;

                    unsigned int UCST_B__EVNT_CSR_value = reg.read(UCST_B::EVNT_CSR);
                    std::cout << "        UCST_B::EVNT_CSR:     0x" << std::hex << UCST_B__EVNT_CSR_value << std::dec << std::endl;

                    unsigned int UCST_B__EVNT_CTRL_EN_value = reg.read(UCST_B::EVNT_CTRL_EN);
                    std::cout << "        UCST_B::EVNT_CTRL_EN: 0x" << std::hex << UCST_B__EVNT_CTRL_EN_value << std::dec << std::endl;

                    unsigned int UCST_B__DAC_SPI_value = reg.read(UCST_B::DAC_SPI);
                    std::cout << "        UCST_B::DAC_SPI:      0x" << std::hex << UCST_B__DAC_SPI_value << std::dec << std::endl;

                    unsigned int UCST_B__DISCONNECT_value = reg.read(UCST_B::DISCONNECT);
                    std::cout << "        UCST_B::DISCONNECT:   0x" << std::hex << UCST_B__DISCONNECT_value << std::dec << std::endl;
                }
            }
        }
    }
  
////////////////////////////////////////////////////////////////////////////////
// Check out the hv/st relays and hv/st mode of all UCST supported GX pins    //
// if expect is true, have enableHVPins to HVMode, trigger HV on, check:      //
//        1. only enableHvPins have HV_MODE on, the rest are in normal mode   //
//        2. only the enableHvPins has HV relay close, ST relay open          //
//           but the remaining GX pins has HV relay open, ST relay close      //
// if expect is false, have enableHVPins to HVmode, but HV trigger off, check://
//        1. only enableHvPins have HV_MODE on, the rest are in normal mode   //
//        2. all pins including enableHvPins has HV relay open, ST relay close//
//////////////////////////////////////////////////////////////////////////////// 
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
    //Breakpoint("AfterTest", "ConnectTrigger()");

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
        isPass = false;
    }

    if (expect) {
#ifdef UCST_DEBUG
std::cout<<"enableHvPins="<<enableHvPins<<" GXRsrc="<<GXRsrc<<" allGXRsrc="<<allGXRsrc<<std::endl;
#endif
        Breakpoint("AfterTestRelay", "TestPattern() HV mode on");
    }
    
    DumpDebug1("ReadHvState");
    simResult = expect;
    UCST.ReadHvState(resultB, simResult);
    if (!isSkipHvStateCheckEnv() && simResult != resultB) {
        std::cout<<"ReadHvState expected " << simResult << " but was "<<resultB<<std::endl;
        isPass = false;
    }
    
    Core::TesterBusIf tbusIf;
    Core::TesterBus::ThreadInfo &tInfo(tbusIf.getThreadInfo());
    Core::HWContext &hwc(tInfo.getHWContext());
    Core::Register &reg(hwc.getRegister());
    
    for (Core::SlotRsrcIter sItr(allGXRsrc); !sItr.atEnd(); ++sItr) { // Cycle through all GX's that are connected to this UCST
        int slotId = sItr.getSlotId();
        int gxSlot(gxSlotIdx[slotId]);
        
        if (gxSlot < 0)   // || (slotId != 6 && slotId != 10))
            continue; // Not a UCST supported slot, skip it.//
//        std::cout<<__LINE__ <<"GX1 rsrc "<<(*sItr)<<", Slot"<<slotId<<std::endl;
            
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
            const unsigned int hvMode(reg.read(PHX_UCST::SPIBUS::UCST_C::HV_MODE_0 + (relativeChan / 2)));

            //////////////////////////////////////////////////////////////////////////////////
            // Verify that if expect is true then the specific pin will be in HV mode        //
            // and all other pins will be in normal mode                                     //     
            //////////////////////////////////////////////////////////////////////////////////
            
            if (rslt) // Hv state mode enable
            {  
                if (((hvMode >> (relativeChan % 8)) & 0x1) != 1) {
                    isPass = false;
                    std::cout << __LINE__ << " " << *iItr << " error, hvMode should be 1 for slot " << iItr.getSlotId() << " chan = " << (*iItr).getInstrRelativeId() << " relative chan = " << relativeChan <<": gxRegBusName="<<gxRegBusName << std::endl;
                }
            } else {
                if (((hvMode >> (relativeChan % 8)) & 0x1) != 0) {
                    isPass = false;
                    std::cout << __LINE__ << " " << *iItr << " error, hvMode should be 0 for slot " << iItr.getSlotId() << " chan = " << (*iItr).getInstrRelativeId() << " relative chan = " << relativeChan <<": gxRegBusName="<<gxRegBusName << std::endl;
                }        
            }
                     
            unsigned int rlyState = reg.read(PHX_UCST::SPIBUS::UCST_C::NODE_0_SW + (relativeChan / 2)); // Actually (relativeChan/8)*4. 8 bits/register, x4 offset per register
            
            //////////////////////////////////////////////////////////////////////////////////
            // Verify that selected channels with HVMode enable and on trigger then this    //
            // selected channels ST state are opened and HV state are closed while all      //     
            // remaining channels will have The ST relay closed and HV state relay opened.  //
            //////////////////////////////////////////////////////////////////////////////////
            if (!isSim()) {
                if (rslt && expect) {
                    if (!(rlyState & (0x1 << (relativeChan % 8))) || !(rlyState & (0x100 << (relativeChan % 8)))) {
                        isPass = false; // We expect the ST relay to be opened and HV closed
                        unsigned int expState = (0x100 << (relativeChan % 8))  | (0x1 << (relativeChan % 8));
                        std::cout << __LINE__ << " " << *iItr << " relay state for slot " << iItr.getSlotId() << " chan = " << (*iItr).getInstrRelativeId() << " relative chan = " << relativeChan <<": gxRegBusName="<<gxRegBusName << " not as expected, state=0x"
                                  << std::hex << rlyState << ", expected state = 0x" << expState << std::dec << std::endl;
                    }
                }
                else {
                    if ((rlyState & (0x100 << (relativeChan % 8))) || (rlyState & (0x1 << (relativeChan % 8)))) {
                        isPass = false; // We expect the HV relay to be open, ST closed
                        std::cout << __LINE__ << " " << *iItr << " relay state for slot " << iItr.getSlotId() << " chan = " << (*iItr).getInstrRelativeId() << " relative chan = " << relativeChan <<": gxRegBusName="<<gxRegBusName << " not as expected, state=0x"
                                  << std::hex << rlyState << ", expected state = 0x0" << std::dec << std::endl;
                    }
                }
            }
            //Breakpoint("AfterTestRelay", "AfterRead()");

        }
    }
    UCST.DisableHvMode(enableHvPins);    
    UCST.DisconnectTrigger();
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
// #ifdef UCST_DEBUG
// std::cout<<"enableHvPins="<<enableHvPins<<" GXRsrc="<<GXRsrc<<" allGXRsrc="<<allGXRsrc<<std::endl;
// #endif
            Breakpoint("AfterTestRelay", "TestPattern() HV mode on");
        }
 
        DumpDebug1("ReadHvState");
        simResult = hvTrigEnable;
        UCST.ReadHvState(resultB, simResult);
        if (!isSkipHvStateCheckEnv() && simResult != resultB) {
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
        const int numOfLoops((connect && hvTrigEnable) ? 2 : 1);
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
                }
            }
            if (connect && hvTrigEnable) {
                Breakpoint("DiscHvRly", "Before Disconnect()");
                UCST.Disconnect(discHvPins); // test the disconnect while the HV trigger is still on
                Breakpoint("DiscHvRly", "After Disconnect()");
                isConnect = false;
            }
        }
        if (connect && hvTrigEnable) // restore the connect mode
            UCST.Connect(discHvPins, connectModeSave);

        UCST.DisconnectTrigger();
        UCST.DisableHvMode(discHvPins);
        return isPass;
    }
}

TEST(GetActiResourceCheck)
{
    PrintTestName( );
    OpVar boolOpVar = OpVar::Find("UcstMimaTest");
    if (boolOpVar.Valid()) {
        const Expression expr = boolOpVar.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) {
            TestProg.SetActiveAdapterboard("my_mima_lb");
            // setenv to disable HV tests which required 2 ucsts
            setenv("UCST_MUT_SKIP_HV_STATE_CHECK", "1", 1);
        }
    }
        
    // Site 1 : Slot 6/10 checked on load. If 2 instruments don't exist, the program throws an error.
    // Site 2 : Slot 34 
    PinML Pins("HvGatePerSite");
    int modNum = SYS.GetIMAModuleNumber();
    if (!isSkipHvStateCheckEnv()) {
        if ( !ActiveSites.IsSiteEnabled(SITE_2) ) {
            StringS messages = "Required Slot 34, GX1 instrument. Please make sure all HW(GX1 Slot6/10/34) exist. ";
            ERR.ReportError(ERR_GENERIC_CRITICAL, messages, UTL_VOID, SITE_2, Pins);
        }
    }
}

// Test the default status values
// Defaults are tested after testprogram load and again after start-of-test
// CHECK_EQUAL() may be used as defaults are never rounded
TEST(Defaults)
{
    PrintTestName( );
    UCST.Initialize();
    
    DumpDebug1("ReadHvState");
    BoolS1D resultB(2, true);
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

TEST(UCSTPerHeadTriggerSetup)
{
    PrintTestName( );
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels1", "PatternSetup1");
    CHECK(setupObjects.Valid());

    StringS const burstOnName("PatBurstOnEvents");
    StringS const burstOffName("PatBurstOffEvents");

    PinML enableHvPins("P001");
    PinML checkPins("P001+HvGatePerSite");
    BoolM1D expVal(checkPins.GetNumPins(), false);

    UCST.Initialize();    
    UCST.SetHvMode(enableHvPins);    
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

    DumpUcstRegisters("--------1 initial --------");
    Breakpoint("AfterTest", "ConnectTrigger()");
    expVal = false; expVal.SetValue(1, true);
    if (!isSkipHvStateCheckEnv())
        CHECK_EQUAL(expVal, UCST.GetTrigger(checkPins));

    BoolS1D resultB(2, false);
    BoolS1D simResult(2, false);
    UCST.ReadHvState(resultB, simResult);
    
    // HvGate pin not enable yet (On pattern is not running), HV Gate state not on
    CHECK_EQUAL(simResult, resultB);
    Breakpoint("AfterTest", "ReadHvState() -1-");

    DIGITAL.Connect("HvGatePerSite", DIGITAL_DCL_TO_DUT);
    TMResultM results = DIGITAL.TestPattern(burstOnName, true, TM_PASS); // Expect HV mode on
    CHECK_EQUAL(TM_PASS, results);
    
    DumpUcstRegisters("--------2 After burstOnName --------");
    simResult = true;
    UCST.ReadHvState(resultB, simResult);
    if (!isSkipHvStateCheckEnv())
        CHECK_EQUAL(simResult, resultB);
    Breakpoint("AfterTest", "ReadHvState() -2-");
    
    results = DIGITAL.TestPattern(burstOffName, true, TM_PASS); // Expect HV mode off
    CHECK_EQUAL(TM_PASS, results);

    DumpUcstRegisters("--------3 After burstOffName --------");
    simResult = false;
    UCST.ReadHvState(resultB, simResult);
    CHECK_EQUAL(simResult, resultB);
    Breakpoint("AfterTest", "ReadHvState() -3-");
     
    UCST.DisconnectTrigger();
#ifdef UCST_DEBUG
    std::cout<<"\nPost event disconnect:"<<std::endl;
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
#endif
    Breakpoint("AfterTest", "DisconnectTrigger()");
    expVal = false;
    CHECK_EQUAL(expVal, UCST.GetTrigger(checkPins));

    simResult = false;
    UCST.DisableHvMode(enableHvPins);    
    UCST.ReadHvState(resultB, simResult);
    CHECK_EQUAL(simResult, resultB);
    Breakpoint("AfterTest", "ReadHvState() -4-");
    
    DIGITAL.Disconnect("HvGatePerSite", DIGITAL_DCL_TO_DUT);
}

TEST(UCSTMultipleTriggerSetup)
{
    PrintTestName( );
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels1", "PatternSetup1");
    CHECK(setupObjects.Valid());

    StringS const burstOnName("PatBurstOnEvents");
    StringS const burstOffName("PatBurstOffEvents");

    PinML checkPins("P001+HvGate+P013+HvGatePerSite");
    BoolM1D expVal(checkPins.GetNumPins(), false);
    PinM  hvGatePin("HvGate");
    PinM hvGatePerSitePin("HvGatePerSite");
    PinML enableHvPins("P001+P013");
    UCST.Initialize();
    CHECK_EQUAL(expVal, UCST.GetTrigger(checkPins));
    
    
    DIGITAL.Connect("HvGate", DIGITAL_DCL_TO_DUT);
    
#ifdef UCST_DEBUG
    std::cout<<"Pre event setup:"<<std::endl;
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
#endif
    
    UCST.ConnectTrigger(hvGatePin);
#ifdef UCST_DEBUG
    std::cout<<"\nPost event setup:"<<std::endl;
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
#endif
    expVal = false; expVal.SetValue(1, true);
    CHECK_EQUAL(expVal, UCST.GetTrigger(checkPins));

    UCST.SetHvLevel(7.0);
    UCST.SetHvMode(enableHvPins);
    UCST.ConnectTrigger(hvGatePin);
    Breakpoint("AfterTest", "ConnectTrigger()");

    BoolS1D resultB(2, false);
    BoolS1D simResult(2, false);
    UCST.ReadHvState(resultB, simResult);
    
    // HvGate pin not enable yet (On pattern is not running), HV Gate state not on
    CHECK_EQUAL(simResult, resultB);
    
    TMResultM results(TM_PASS);
             
    results = DIGITAL.TestPattern(burstOnName, true, TM_PASS); // Expect HV mode on
    CHECK_EQUAL(TM_PASS, results);
        
    simResult = true;
    UCST.ReadHvState(resultB, simResult);

    // HvGate pin is enable as On pattern is running), HV Gate state should be on
    if (!isSkipHvStateCheckEnv())
        CHECK_EQUAL(simResult, resultB);
    
    results = DIGITAL.TestPattern(burstOffName, true, TM_PASS); // Expect HV mode off
    CHECK_EQUAL(TM_PASS, results);

    simResult = false;
    UCST.ReadHvState(resultB, simResult);
    
    // HvGate pin is not on (Off pattern is running), HV Gate state should be false    
    CHECK_EQUAL(simResult, resultB);
    
    // Connect the same trigger gate pin again
    UCST.ConnectTrigger("HvGate");
#ifdef UCST_DEBUG
    std::cout<<"\nPost event setup:"<<std::endl;
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
#endif
    CHECK_EQUAL(expVal, UCST.GetTrigger(checkPins));

    DIGITAL.Disconnect("HvGate", DIGITAL_DCL_TO_DUT);

    DIGITAL.Connect("HvGatePerSite", DIGITAL_DCL_TO_DUT);

    // Connect a different trigger gate pin
    UCST.ConnectTrigger(hvGatePerSitePin);
#ifdef UCST_DEBUG
    std::cout<<"\nPost event setup:"<<std::endl;
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
#endif
    expVal = false; expVal.SetValue(3, true);
    if (!isSkipHvStateCheckEnv())
        CHECK_EQUAL(expVal, UCST.GetTrigger(checkPins));
    
    results = DIGITAL.TestPattern(burstOnName, true, TM_PASS); // Expect HV mode on
    CHECK_EQUAL(TM_PASS, results);
    
    simResult = true;
    UCST.ReadHvState(resultB, simResult);
    if (!isSkipHvStateCheckEnv())
        CHECK_EQUAL(simResult, resultB);
    
    results = DIGITAL.TestPattern(burstOffName, true, TM_PASS); // Expect HV mode off
    CHECK_EQUAL(TM_PASS, results);
     
    UCST.DisconnectTrigger();
#ifdef UCST_DEBUG
    std::cout<<"\nPost event disconnect:"<<std::endl;
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
#endif
    expVal = false;
    CHECK_EQUAL(expVal, UCST.GetTrigger(checkPins));
    simResult = false;
    UCST.DisableHvMode(enableHvPins);    
    UCST.ReadHvState(resultB, simResult);
    CHECK_EQUAL(simResult, resultB);
    
    DIGITAL.Disconnect("HvGatePerSite", DIGITAL_DCL_TO_DUT);
}

////////////////////////////////////////////////////////////////////////////////
TEST(TestHvRelays)
{
    PrintTestName( );
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels1", "PatternSetup1");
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
    PrintTestName( );
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels1", "PatternSetup1");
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
    PrintTestName( );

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
    SiteIter siteItr = ActiveSites.Begin();
    int startSite(*siteItr);   
    connectModeM1D[(SITE)startSite][1] = UCST_Connect_HvModeDisabled;
    UCST.Connect(pinsA, connectModeM1D);
    CHECK_EQUAL(connectModeM1D, UCST.GetConnectMode(pinsA));

    UCST.Initialize(); // restore default state
    DIGITAL.Disconnect(pinsAll, DIGITAL_DCL_TO_DUT);
}

TEST(TestPinMapUpdate)
{
    PrintTestName( );
    
    LTXC::Core::Instrument *instr(0);
    // Const is okay for unit test, would not be okay for driver code.
    // Corresponds to UCST in slot 18 of unison_config.
    int const MAX_SLOTS_PER_CRATE(32);
    int ucstSlot(18);
    int modNum = SYS.GetIMAModuleNumber();
    if (modNum == 1) // for module_1 use ucst slot 50
        ucstSlot += MAX_SLOTS_PER_CRATE;    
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
        double const r1 = calData.pathRes.getDefault((ucstSlot == 18) ? slot : slot - MAX_SLOTS_PER_CRATE, chan);  
        SITE site = (*iter).GetSite();
        PinM const pin = UTL_GetPinMFromPgid((*iter).GetPgid());
        FloatM const r2 = pin.GetPathResistance();
        CHECK_EQUAL(r1, r2[site]);
    }  // for iPins

}

/////////////////////////////////////////////////////////////////////////////////////
// - Perform ForceV on oddPins and then MeasureV on evenPins when HV disable to expect that
// measureV will be the same as forceV = 2V
// - Peform ForceI on evenPins, then measureV on evenPins to expect that the result
// when HV mode is disable will be different than after HV mode is enable 
/////////////////////////////////////////////////////////////////////////////////////
TEST(MeasureTestHVLevel)
{
    PrintTestName( );
    
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels1", "PatternSetup1");
    CHECK(setupObjects.Valid());
    
    StringS const burstOnName("PatBurstOnEvents");
    StringS const burstOffName("PatBurstOffEvents");
        
    PinML pins("P000+P001+P002+P003");
    PinML oddPins("P001+P003");
    PinML evenPins("P000+P002");
    PinM  hvGatePin("HvGate");

    // Old UCST (older than revision 10) and new UCST (revision 10 or newer)
    const Core::Resource allUcsts("IMAS_UCST");
    const std::string varNumStr(allUcsts.getFirstResourceItem().getInstrInfo().getId().variationId());
    const bool isNewUcst(std::stoi(varNumStr) >= 10);

    enum { numOfConnects = 3, numOfTestPoints = 3, numOfUcstRevs = 2 };
    const UCST_ConnectMode_ENUM connectModes[numOfConnects] = { UCST_Connect_HvModeDisabled, UCST_Disconnected, UCST_Connect_HvModeDisabled };
    double percent(0.045); // default to 4.5 % of expected value

    // The HV connect switch resistor value is 2.49K Ohms for the old UCST and 681 Ohms for the new UCST
    const double hvSwitchRes(isNewUcst ? 681.0 : 2.49e3);
    const double pathRes(isNewUcst ? 140 : 160.0); // path resistance is 160 Ohms for old UCST and 140 Ohms for new UCST
    // Since the new UCST has less HV switch resistance, need to force bigger negative current to avoid the voltage clamp (5.8V for GX1)
    const double iForce(isNewUcst ? -2e-3 : -1e-3);
    const double vForce(2.0);
    // the HV test point offset voltage is FI * (HV switch resistance + path resistance) = 2.65V for old UCST or 1.64V for new UCST
    const double hvTpOffset(iForce * (hvSwitchRes + pathRes));

    const double hvTestPoints[numOfUcstRevs][numOfTestPoints] = {
        { 6.5, 7.5, 7.0  }, // old UCST, vExpects: 3.85V, 4.85V, 4.35V
        { 6.4, 7.4, 6.9 }}; // new UCST, vExpects: 4.76V, 5.76V, 5.26V
    // When disconnecting both HV and ST switches on oddPins, the evenPins rail and hit the negative vclamp (-1.6V for GX1) 
    // The average voltage level of the old UCST and new UCST for disconnect is -1.76V
    const double vDisconnect(-1.76);
    FloatM1D simResult(evenPins.GetNumPins());
    FloatM1D resultM1D(evenPins.GetNumPins());
    FloatM1D simForce(evenPins.GetNumPins());
    double simForceTol(0.0);
    double simResultTol(0.0);

    DIGITAL.Connect(hvGatePin, DIGITAL_DCL_TO_DUT);    
    VI.InitializeMeasure(pins);
    VI.SetTimeout(1.0);
    VI.SetMeasureSamples(pins, 10);
    VI.ForceI(evenPins, iForce);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);    
    
    // Force oddPins to 2V, and measure force of evenpins will be 2.0V prior to enable trigger HV mode
    VI.ForceV(oddPins, vForce);
    
    for (int cIdx(0); cIdx < numOfConnects; ++cIdx) {
        const UCST_ConnectMode_ENUM connectMode(connectModes[cIdx]);
        UCST.Connect(oddPins, connectMode);
        std::cout << (connectMode == UCST_Disconnected ? "connectMode=Disconnected" : "connectMode=Connected") << std::endl;

        // Perform 3 test points to make sure that the output measure voltage will be different 
        // for each test point based on the calculation
        for (int testPoint = 0; testPoint < numOfTestPoints; ++testPoint)
        {
            const double hvTestPoint(hvTestPoints[isNewUcst][testPoint]);
            if (connectMode == UCST_Disconnected) {
                simForce  = vDisconnect;
                simResult = vDisconnect;
                resultM1D = vDisconnect;
                percent = 0.20; // use 20 % of expected value since vclamp is not accurate
                simForceTol = percent * fabs(vDisconnect);
                simResultTol = percent * fabs(vDisconnect);
            } else {
                simForce  = vForce;
                const double hvTestPointExp(hvTestPoint + hvTpOffset);
                simResult = hvTestPointExp;
                resultM1D = hvTestPointExp;
                percent = 0.045; // use 4.5 % of expected value to avoid overlapping limits between test points 
                simForceTol = percent * fabs(vForce);
                simResultTol = percent * fabs(hvTestPointExp);
            }

            // Enable HV mode on oddPins, with HV level set to each testpoint
            UCST.SetHvMode(oddPins);
            UCST.SetHvLevel(hvTestPoint);
            UCST.ConnectTrigger(hvGatePin);

            // Perform the measurement on evenPins without HV pin is triggering HI, and therefore, result 
            // should be 2V as forceV
            VI.StartMeasure(evenPins, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(evenPins, resultM1D, simForce);
            CHECK_CLOSE(simForce, resultM1D, simForceTol);
            DumpSamplesM1D(resultM1D);
            Breakpoint("MeasureTestHVLevel", "Before HV pin trigger on");
  
            // Now run pattern to enable HV mode
            TMResultM results = DIGITAL.TestPattern(burstOnName, true, TM_PASS); // Expect HV mode on if connected
            CHECK_EQUAL(TM_PASS, results);

            // perform measurement again on evenPins, the result should be = (hvTestPoint - hvTpOffset) if connected; otherwise 2V
            VI.StartMeasure(evenPins, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(evenPins, resultM1D, simResult);
            CHECK_CLOSE(simResult, resultM1D, simResultTol);
            DumpSamplesM1D(resultM1D);
            Breakpoint("MeasureTestHVLevel", "After HV pin trigger on");
        
            // and Hv state should be enable
            BoolS1D resultB(2, false);
            UCST.ReadHvState(resultB, UTL_VOID);
            if (!isSkipHvStateCheckEnv()) {
                CHECK_EQUAL(true, resultB);
                CHECK_EQUAL(true, UCST.GetTrigger(hvGatePin));
            }

            // run pattern with trigger hv off 
            results = DIGITAL.TestPattern(burstOffName, true, TM_PASS); // Expect HV mode off
            CHECK_EQUAL(TM_PASS, results);
        
            // then HV state should be disable
            UCST.ReadHvState(resultB, UTL_VOID);
            if (!isSkipHvStateCheckEnv()) {
                CHECK_EQUAL(false, resultB);
                CHECK_EQUAL(true, UCST.GetTrigger(hvGatePin));
            }
                
            // and the force measurement should be the same as original force V = 2V
            VI.StartMeasure(evenPins, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(evenPins, resultM1D, simForce);
            CHECK_CLOSE(simForce, resultM1D, simForceTol);
            DumpSamplesM1D(resultM1D);
            Breakpoint("MeasureTestHVLevel", "After HV pin trigger off");
        
            // disable the hv mode, and trigger pin
            UCST.DisableHvMode(oddPins);
            UCST.DisconnectTrigger();
            CHECK_EQUAL(false, UCST.GetTrigger(hvGatePin));
        }
    }
    DIGITAL.Disconnect(hvGatePin, DIGITAL_DCL_TO_DUT);
    VI.Disconnect(pins);
}


////////////////////////////////////////////////////////////////////////////////
// Perform functional test for a pattern burst with CMPH  are passing with the 
// default level setting on P001; however it will be failed when enable HV mode
// on the pin at HV level of 7V
////////////////////////////////////////////////////////////////////////////////
TEST(FunctionalTestHVLevel)
{
    PrintTestName( );
    PinML pins("P000+P001+P002+P003");
    PinML testPins("P001");
    
    DumpDebug0("UCSTTriggerSetup");
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels1", "PatternSetup2");
    CHECK(setupObjects.Valid());
    StringS const burstOnName("PatBurstOn");
    StringS const burstOffName("PatBurstOff");

    PinM  hvGatePin("HvGate");
    UCST.Initialize();
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT );

    enum { numOfConnects = 3 };
    const UCST_ConnectMode_ENUM connectModes[numOfConnects] = { UCST_Connect_HvModeDisabled, UCST_Disconnected, UCST_Connect_HvModeDisabled };

    for (int cIdx(0); cIdx < numOfConnects; ++cIdx) {
        const UCST_ConnectMode_ENUM connectMode(connectModes[cIdx]);
        UCST.Connect(testPins, connectMode);
        std::cout << (connectMode == UCST_Disconnected ? "connectMode=Disconnected" : "connectMode=Connected") << std::endl;

        // Peform pattern burst with HV trigger is off, test should pass for CMPH on P001 if connected; otherwise, fail
        TMResultM results = DIGITAL.TestPattern(burstOffName, true, TM_PASS);
        CHECK(results == (connectMode == UCST_Disconnected ? TM_FAIL : TM_PASS));
        Breakpoint("AfterFuncTest", "After TestPattern Off");
        DIGITAL.Connect(hvGatePin, DIGITAL_DCL_TO_DUT); 
  
        // Verify the hv state is off
        BoolS1D resultB(2, false);
        UCST.ReadHvState(resultB, UTL_VOID);
        if (!isSkipHvStateCheckEnv())
            CHECK_EQUAL(false, resultB);

        UCST.SetHvLevel(7.0);
        UCST.SetHvMode(testPins);
    
        // run pattern with trigger HV on, but did not connect trigger yet, expect test pass if connected; otherwise, fail
        results = DIGITAL.TestPattern(burstOnName, true, TM_PASS);
        CHECK(results == (connectMode == UCST_Disconnected ? TM_FAIL : TM_PASS));
        UnsignedM1D pinFailCounts(testPins.GetNumPins(), UnsignedM(0));
        DIGITAL.ReadCounter(testPins, DIGITAL_FAIL_COUNTER, pinFailCounts, UTL_VOID);
        CHECK_EQUAL((connectMode == UCST_Disconnected ? 6: 0), pinFailCounts);
        DumpSamplesM1D(pinFailCounts);
    
        UCST.ReadHvState(resultB, UTL_VOID);
        if (!isSkipHvStateCheckEnv())
            CHECK_EQUAL(false, resultB);
        Breakpoint("AfterFuncTest", "After TestPattern On, but hvmode off");
    
        // Now connect hvGate pin
        UCST.ConnectTrigger(hvGatePin);

        CHECK_EQUAL(true, UCST.GetTrigger(hvGatePin));
    
        // Connect trigger but pattern with trigger off so test still pass if connected; otherwise, fail
        results = DIGITAL.TestPattern(burstOffName, true, TM_PASS);
        CHECK(results == (connectMode == UCST_Disconnected ? TM_FAIL : TM_PASS));
        DIGITAL.ReadCounter(testPins, DIGITAL_FAIL_COUNTER, pinFailCounts, UTL_VOID);
        CHECK_EQUAL((connectMode == UCST_Disconnected ? 8 : 0), pinFailCounts); // TODO: need to understand why the fail count is 8 when disconnected
        DumpSamplesM1D(pinFailCounts);

        Breakpoint("AfterFuncTest", "After TestPattern Off");

        // Now, trigger is connected, and pattern burst with Trigger pin is on, expect test to fail on CMPH for P001
        // If connected, it is a normal fail. If disconnected both HV and ST modes, it is also a fail.
        results = DIGITAL.TestPattern(burstOnName, true, TM_FAIL);
        CHECK(results == TM_FAIL);
    
        DIGITAL.ReadCounter(testPins, DIGITAL_FAIL_COUNTER, pinFailCounts, UTL_VOID);
        CHECK_EQUAL(6, pinFailCounts);
        DumpSamplesM1D(pinFailCounts);
    
        UCST.ReadHvState(resultB, UTL_VOID);
        if (!isSkipHvStateCheckEnv())
            CHECK_EQUAL(true, resultB);
        Breakpoint("AfterFuncTest", "After TestPattern On, hvmode on");

        UCST.DisconnectTrigger();    
        UCST.DisableHvMode(testPins);    
        UCST.ReadHvState(resultB, UTL_VOID);
        if (!isSkipHvStateCheckEnv())
            CHECK_EQUAL(false, resultB);
    
        // after disable hvmode, disconnect trigger, the test should pass
        results = DIGITAL.TestPattern(burstOnName, true, TM_PASS);
        CHECK(results == (connectMode == UCST_Disconnected ? TM_FAIL : TM_PASS));
        DIGITAL.ReadCounter(testPins, DIGITAL_FAIL_COUNTER, pinFailCounts, UTL_VOID);
        CHECK_EQUAL((connectMode == UCST_Disconnected ? 6 : 0), pinFailCounts);
        DumpSamplesM1D(pinFailCounts);
    
        Breakpoint("AfterFuncTest", "After TestPattern On, hvmode off");
    }  
    DIGITAL.Disconnect(hvGatePin, DIGITAL_DCL_TO_DUT);           
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}
