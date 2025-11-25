//-----------------------------------------------------------------------------
// HSI2xHUTLIB.cpp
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
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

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

// For registers.
#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"
#include "support_lib/helios_sv3/helios.h"
#include "hsi2x_properties.h"
#include "support_lib/helios_sv3/manageHwRuntime.h" // First include to assure can compile standalone

using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace Cosmos;
using namespace std;

using Helios::SV3DResourceConverter;

namespace {
    static bool IsSim () {
        static bool is_sim = UTL_DRIVER_MANAGER::GetDriverManager() -> isSimulator();
        return is_sim;
    }

    inline unsigned int encodeDAC(double dac_value, double dac_lsb) {
        return (round(dac_value / dac_lsb));
    }

   static void PrintFloatM1D (const FloatM1D& Values, std::string  header = "")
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

#if 0
   // ---------------------------------------------------------------------------
   TMResultM AccumulateResults(TMResultM &test_result, TMResultM new_result) 
   {
        // accumulates non-passing site results from new_result into passing sites in test_result
        SiteIter site_iter = ActiveSites.Begin();
        for(site_iter.Begin(); !site_iter.End(); ++site_iter) {
            if (test_result[site_iter.GetValue()] == TM_PASS || test_result[site_iter.GetValue()] == TM_NOTEST) {
                switch (new_result[site_iter.GetValue()]) {
                    case TM_PASS:
                    case TM_FAIL:
                    case TM_PARAM_FAIL:
                    case TM_NOTEST:
                    case TM_REPAIRABLE:
                    case TM_TIMEOUT: { test_result[site_iter.GetValue()] = new_result[site_iter.GetValue()]; break; }
                    default: { break; }
                }
            }
        }
        return test_result;
    }
#endif

    ////////////////////////////////////////////////////////////////////////////////
    //
    bool checkRegister(PinML pinML, const char* regName, uint32_t regNo, uint32_t mask, uint32_t offset, UnsignedM1D expectedValues)
    {
        bool result = true;
    
        utl_IPinML pins = UTL_GetInternalPinML(pinML);
        LTXC::Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());  
        uint32_t numPins = pinML.GetNumPins();
    
        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
        {
            SITE siteNo = siteIter.GetValue();
    
            for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
            {
                const utl_PinSRec& pinSrec = pins.GetFilteredPinRec(siteNo, pinNo);
    
                if (pinSrec.Valid())
                {
                    bool pass;
                    reg.setResource(pinSrec.GetTesterBusResourceItem());
                    uint32_t value = (reg.read(regNo) & mask) >> offset;
                    uint32_t expectedValue = expectedValues[siteNo][pinSrec.GetPinIndex()];
    
                    pass = (value == expectedValue);
                    result &= pass;
                }
    
            }
        }
        return result;
    }
    
    ////////////////////////////////////////////////////////////////////////////////
    //
#if 0
    bool checkRegister(PinML pinML, const char* regName, uint32_t regNo, uint32_t mask, uint32_t offset, uint32_t expected)
    {
        return checkRegister(pinML, regName, regNo, mask, offset, UnsignedM1D(pinML.GetNumPins(), expected));
    }
#endif
    
    bool findSubstr(const char *s1, const char* s2) {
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

    bool checkForMainStreet(Core::HWContext &hwc) {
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

    Core::I2C_Bus *getConnectCheckFingerBoard(Core::HWContext &hwc, int slot) {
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
            if (mInstr &&
                (mInstr->getHwInterface().getProvider().getSlotId()/32 == slot/32)) {
                std::stringstream sName;
                sName<<"Slot"<<slot;
                Core::InstrumentModule *fbMod(mInstr->findModule("Finger"+sName.str()));
                if (fbMod &&
                    (fbMod->getId().partNum() == "974-1721")) {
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

    void setupLbrdInvert(Core::HWContext &hwc, const Core::Resource &rsrc, bool doInv) {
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

#if 0
    void setupDUTTrigger(Core::HWContext &hwc, const Core::Resource &rsrc, bool enableDUTTrig) {
        Core::Register &reg(hwc.getRegister());
        SV3DResourceConverter allLanes(rsrc);
        for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
            int slot = segLaneItr.getSlotId();
            Core::I2C_Bus *ibus(0);
            Core::SitelessHwResource lanes_dmdx(Core::Resource("PHX_MAINSTREET"));
            Core::SitelessHwResource lanes_dxv(Core::Resource("PHX_MAINSTREET_VTAP5"));
            Core::SitelessHwResource lanes;

            if (lanes_dmdx.any())
                lanes=lanes_dmdx;
            else if (lanes_dxv.any())
                lanes=lanes_dxv;

            if (lanes.any()) {
                Core::HWContext::ResourcePusher p1(hwc, lanes); // Trigger mainstreet to power on (if needed).
                lanes.getFirstResourceItem().getInstrument().fullReset(hwc);
            }
            for(Core::SlotRsrcIter sLaneItr(lanes); !sLaneItr.atEnd(); ++sLaneItr) {
                CommonSys::LoadBoard *mInstr = dynamic_cast<CommonSys::LoadBoard*>(&sLaneItr.getInstrument());
                if (mInstr &&
                    (mInstr->getHwInterface().getProvider().getSlotId()/32 == slot/32)) {
                    std::stringstream sName;
                    sName<<"Slot"<<slot;
                    Core::InstrumentModule *fbMod(mInstr->findModule("Finger"+sName.str()));
                    if (fbMod &&
                        (fbMod->getId().partNum() == "974-1721")) {
                        ibus = mInstr->getBus().findI2cBus(sName.str());
                        if (ibus) {
                            if (enableDUTTrig) {
                                std::cout << "setupDUTTrigger() - Enable slot=" << slot << std::endl;
                                Core::I2C_Gpio(*ibus, 48).setGpio(hwc, 0x25); // Enable PTRIG1
                                Core::I2C_Gpio(*ibus, 48).setGpio(hwc, 0x24); // Disable PTRIG1, Trigger works on Falling Edge
                            }
                            else {
                                std::cout << "setupDUTTrigger() - Disable slot=" << slot << std::endl;
                                Core::I2C_Gpio(*ibus, 48).setGpio(hwc, 0x24); // Set to default TxRx# loopback.
                            }
                        }
                    }
                    break;
                }
            }           
        }
    }
#endif


    struct EmphEqualizContainer {
        int preemphasis;
        int post1emphasis;
        int post2emphasis;
        int dcgain;
        int equalization;
    };

    //All channel emphasis and equalization come from those used in DCV programs
    //400Mbps
    EmphEqualizContainer allchanEmphEqualiz0_4GSetting[32] = 
    {
        {-4,  9, 0,  1,  10},
        {-4,  8, 0,  1,  10},
        {-4,  8, 0,  1,  10},
        {-4,  8, 0,  1,  12},
        {-4,  8, 0,  1,  10},
        {-4,  8, 0,  1,  10},
        {-4,  8, 0,  1,  8 },
        {-4,  8, 0,  1,  10},
        {-4,  8, 0,  1,  10},
        {-4,  8, 0,  1,  12},
        {-4,  8, 0,  1,  10},
        {-4, 10, 0,  1,  8 },
        {-3,  7, 0,  1,  12},
        {-4,  8, 0,  1,  12},
        {-4,  8, 0,  1,  6 },
        {-5, 12, 0,  1,  10},
        {-4,  8, 0,  1,  10},
        {-4,  8, 0,  0,  12},
        {-4,  8, 0,  1,  10},
        {-4,  8, 0,  0,  10},
        {-4,  8, 0,  0,  10},
        {-4,  7, 0,  0,  10},
        {-3,  7, 0,  1,  12},
        {-3,  8, 0,  1,  12},
        {-4,  8, 0,  2,  12},
        {-4,  8, 0,  0,  8 },
        {-5, 13, 0,  0,  8 },
        {-5, 13, 0,  1,  12},
        {-4,  8, 0,  1,  12},
        {-4,  9, 0,  1,  12},
        {-4,  9, 0,  0,  8 },
        {-5, 14, 0,  1,  12}
    };

    EmphEqualizContainer allchanEmphEqualiz4_0GSetting[32] = 
    {
        {-6,  17, 0,  1,  10},
        {-6,  16, 0,  1,  10},
        {-7,  19, 0,  1,  10},
        {-6,  16, 0,  1,  12},
        {-5,  13, 0,  1,  10},
        {-5,  11, 0,  1,  10},
        {-6,  16, 0,  1,  8 },
        {-6,  16, 0,  1,  10},
        {-5,  12, 0,  1,  10},
        {-5,  12, 0,  1,  12},
        {-7,  19, 0,  1,  10},
        {-8,  21, 0,  1,  8 },
        {-4,  10, 0,  1,  12},
        {-5,  12, 0,  1,  12},
        {-6,  16, 0,  1,  6 },
        {-6,  16, 0,  1,  10},
        {-6,  16, 0,  1,  10},
        {-6,  17, 0,  0,  12},
        {-6,  17, 0,  1,  10},
        {-5,  11, 0,  0,  10},
        {-6,  17, 0,  0,  10},
        {-5,  13, 0,  0,  10},
        {-5,  13, 0,  1,  12},
        {-6,  15, 0,  1,  12},
        {-6,  16, 0,  2,  12},
        {-6,  17, 0,  0,  8 },
        {-7,  19, 0,  0,  8 },
        {-7,  18, 0,  1,  12},
        {-7,  18, 0,  1,  12},
        {-7,  18, 0,  1,  12},
        {-6,  16, 0,  0,  8 },
        {-8,  22, 0,  1,  12}
    };

    EmphEqualizContainer allchanEmphEqualiz8_0GSetting[32] = 
    {
        {-4, 13, 0,  2,  4},
        {-4, 12, 0,  1,  4},
        {-4, 12, 0,  1,  4},
        {-4, 11, 0,  1,  4},
        {-4, 10, 0,  2,  5},
        {-4, 10, 0,  1,  4},
        {-4, 12, 0,  1,  3},
        {-4, 11, 0,  1,  3},
        {-4, 11, 0,  3,  5},
        {-4, 11, 0,  2,  3},
        {-4, 11, 0,  2,  4},
        {-4, 12, 0,  1,  3},
        {-3,  9, 0,  2,  4},
        {-4, 11, 0,  2,  3},
        {-4, 11, 0,  2,  3},
        {-5, 14, 0,  2,  4},
        {-4, 12, 0,  1,  3},
        {-4, 11, 0,  1,  3},
        {-4, 11, 0,  2,  4},
        {-4, 12, 0,  2,  3},
        {-4, 12, 0,  2,  4},
        {-3,  9, 0,  1,  3},
        {-3,  8, 0,  1,  3},
        {-4, 12, 0,  2,  4},
        {-4, 10, 0,  1,  3},
        {-4, 12, 0,  2,  3},
        {-5, 14, 0,  2,  3},
        {-5, 15, 0,  2,  5},
        {-4, 10, 0,  2,  3},
        {-4, 11, 0,  2,  3},
        {-4, 12, 0,  2,  3},
        {-5, 16, 0,  2,  3}
    };

    EmphEqualizContainer allchanEmphEqualiz12_8GSetting[32] = 
    {
        {-7, 23, 0,  1,  11},
        {-6, 20, 0,  1,  9 },
        {-8, 21, 0,  1,  9 },
        {-6, 19, 0,  1,  12},
        {-5, 16, 0,  1,  12},
        {-5, 15, 0,  1,  12},
        {-6, 20, 0,  1,  7 },
        {-6, 20, 0,  1,  7 },
        {-5, 16, 0,  1,  6 },
        {-5, 16, 0,  2,  12},
        {-8, 21, 0,  3,  13},
        {-8, 23, 0,  1,  6 },
        {-5, 15, 0,  1,  12},
        {-5, 15, 0,  1,  7 },
        {-6, 19, 0,  1,  6 },
        {-6, 19, 0,  2,  13},
        {-6, 17, 0,  1,  11},
        {-7, 20, 0,  2,  12},
        {-7, 19, 0,  1,  11},
        {-5, 16, 0,  1,  6 },
        {-7, 21, 0,  1,  8 },
        {-5, 16, 0,  2,  11},
        {-5, 16, 0,  2,  11},
        {-6, 16, 0,  2,  12},
        {-7, 20, 0,  1,  7 },
        {-7, 21, 0,  1,  6 },
        {-7, 22, 0,  2,  12},
        {-7, 23, 0,  2,  14},
        {-7, 20, 0,  3,  12},
        {-7, 21, 0,  2,  11},
        {-6, 21, 0,  1,  7 },
        {-8, 24, 0,  2,  12}
    };

    //Write Emphasis and Equalization and Swing based on frequency (only supports default loopback connections)
    void setupLaneCompensation(PinML txppins, double vswing, double dataRateMhz, bool debug=false)
    {
        EmphEqualizContainer *chanEmphEqualiz;
        
        if (10000 <= dataRateMhz) {
            chanEmphEqualiz = allchanEmphEqualiz12_8GSetting;
        } else if (6000 <= dataRateMhz ) {
            chanEmphEqualiz = allchanEmphEqualiz8_0GSetting;
        } else if (2000 <= dataRateMhz) {
            chanEmphEqualiz = allchanEmphEqualiz4_0GSetting;
        } else {
            chanEmphEqualiz = allchanEmphEqualiz0_4GSetting;
        }

        double stepPreEmph = 2.0 / 30.0;
        double stepPost1Emph = -1.0 / 31.0;
        double stepPost2Emph = 2.0 / 30.0;
        double stepDcGain = 0.95;
        double stepEqualiz = 0.065;
        double stepVswing = 0.02;

        // TX emphasis

        utl_IPinMLIter ipinTxItr;
        utl_IPinML iPinsTx = UTL_GetInternalPinML(txppins);

        FloatM1D preEmphM1D(txppins.GetNumPins(), HELIOS_EMPHASIS_DEFAULT);
        FloatM1D post1EmphM1D(txppins.GetNumPins(), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
        FloatM1D post2EmphM1D(txppins.GetNumPins(), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
        FloatM1D swingM1D(txppins.GetNumPins(), vswing);

        utl_IRWFloatM1DIter preEmphM1DIter(preEmphM1D, ipinTxItr);
        utl_IRWFloatM1DIter post1EmphM1DIter(post1EmphM1D, ipinTxItr);
        utl_IRWFloatM1DIter post2EmphM1DIter(post2EmphM1D, ipinTxItr);
        utl_IRWFloatM1DIter swingM1DIter(swingM1D, ipinTxItr);
        
        for (ipinTxItr = iPinsTx.Begin(); !ipinTxItr.End(); ++ipinTxItr) {

            Core::Resource rsrcPin(ipinTxItr->GetTesterBusResourceItem());
            int chan = rsrcPin.getInstrRelativeId()%32;

            int preemph = chanEmphEqualiz[chan].preemphasis;
            int post1emph = chanEmphEqualiz[chan].post1emphasis;
            int post2emph = chanEmphEqualiz[chan].post2emphasis;
    
            double adjVswing = vswing - (preemph * stepVswing) + (post1emph * stepVswing) - (post2emph * stepVswing);
    
            if (adjVswing > 1.0)
            {
                adjVswing = 1.0;
            }

            *preEmphM1DIter = preemph * stepPreEmph;
            *post1EmphM1DIter = post1emph * stepPost1Emph;
            *post2EmphM1DIter = post2emph * stepPost2Emph;
            *swingM1DIter = adjVswing;

        }

        SERDES.SetEmphasis(txppins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), preEmphM1D);
        SERDES.SetEmphasis(txppins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), post1EmphM1D);
        SERDES.SetEmphasis(txppins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), post2EmphM1D);
        SERDES.SetVswing(txppins, swingM1D);


        if(debug) {

            FloatM1D dbgPreEmphM1D = SERDES.GetEmphasis(txppins, (SERDES_EMPHASIS_PRE_TAP));
            FloatM1D dbgPost1EmphM1D = SERDES.GetEmphasis(txppins, (SERDES_EMPHASIS_POST_TAP1));
            FloatM1D dbgPost2EmphM1D = SERDES.GetEmphasis(txppins, (SERDES_EMPHASIS_POST_TAP2));
            FloatM1D dbgSwingM1D = SERDES.GetVswing(txppins);
    
            utl_IRWFloatM1DIter dbgPreEmphM1DIter(dbgPreEmphM1D, ipinTxItr);
            utl_IRWFloatM1DIter dbgPost1EmphM1DIter(dbgPost1EmphM1D, ipinTxItr);
            utl_IRWFloatM1DIter dbgPost2EmphM1DIter(dbgPost2EmphM1D, ipinTxItr);
            utl_IRWFloatM1DIter dbgSwingM1DIter(dbgSwingM1D, ipinTxItr);
    
            for (ipinTxItr = iPinsTx.Begin(); !ipinTxItr.End(); ++ipinTxItr) {
    
                Core::Resource rsrcPin(ipinTxItr->GetTesterBusResourceItem());
                int chan = rsrcPin.getInstrRelativeId()%32;
    
                std::cout << " SET: lane= " << chan
                    << " data rate(Mhz) = " << dataRateMhz
                    << " preEmph: " << *preEmphM1DIter
                    << " post1Emph: " << *post1EmphM1DIter
                    << " post2Emph: " << *post2EmphM1DIter
                    << " swing: " << *swingM1DIter
                    << std::endl;
    
                std::cout << "READ: lane= " << chan
                    << " data rate (Mhz) = " << dataRateMhz
                    << " preEmph: " << *dbgPreEmphM1DIter
                    << " post1Emph: " << *dbgPost1EmphM1DIter
                    << " post2Emph: " << *dbgPost2EmphM1DIter
                    << " swing: " << *dbgSwingM1DIter
                    << std::endl << std::endl;
    
            }
        }
    }

}


namespace { // Print funcitons

#if 0
    bool checkEqualRdArr_ByteRegister(const int val, const Core::SitelessHwResource &lanes, const Cosmos::ConstArrayOfInt &arr) 
    {
        if (IsSim() == false) {
        for(Core::RsrcItemIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
            int i(((laneItr.getInstrRelativeId() - Helios::MAX_DUTCHANNELS_PER_BOARD) % arr.size())^0x3);
            if (val != arr[i]) return false;
        }
        }
        return true;
    }
#endif

    bool checkEqualRdArr(const int val, const Core::SitelessHwResource &lanes, const Cosmos::ConstArrayOfInt &arr) 
    {
        if (IsSim() == false) {
        for(Core::RsrcItemIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
            int i((laneItr.getInstrRelativeId() - Helios::MAX_DUTCHANNELS_PER_BOARD) % arr.size());
            if (val != arr[i]) return false;
        }
        }
        return true;
    }

    bool checkEqualRdArr(int *expArr, const Core::SitelessHwResource &lanes, int *arr, int sz) 
    {
        if (IsSim() == false) {
        for(Core::RsrcItemIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
            int i((laneItr.getInstrRelativeId() - Helios::MAX_DUTCHANNELS_PER_BOARD) % sz);
            if (expArr[i] != arr[i]) return false;
        }
        }
        return true;
    }

    void printRdArr(const std::string &name, const Cosmos::ConstArrayOfInt &arr) {
        std::cout<<" RegData: "<<name<<std::hex;
        const char* sep =" = 0x";
        for(int i(0); i<arr.size(); ++i, sep=",")
            std::cout<<sep<<arr[i];
        std::cout<<std::dec<<std::endl;
    }

    void printRdArrDec(const std::string &name, const Cosmos::ConstArrayOfInt &arr) {
        std::cout<<" RegData: "<<name;
        const char* sep =" = ";
        for(int i(0); i<arr.size(); ++i, sep=",")
            std::cout<<sep<<arr[i];
        std::cout<<std::dec<<std::endl;
    }
}

// Constraints
const double VSWING_NORM ( 0.8 );

IntS1D          Max_ivalue, Min_ivalue;
UnsignedS1D     Max_uvalue, Min_uvalue;
FloatS1D        Max_fvalue, Min_fvalue;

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

namespace { // OnLoad functions
    static void CheckDefaultValues(const PinML &pins, const PinML &txpins)
    {
        IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

        LTXC::Helios::LevelConverter levelCvt;
        int expVswing = levelCvt.getHwVal(HELIOS_VSWING_DEFAULT);
        int expVod = levelCvt.getHwVal(HELIOS_VOD_DEFAULT);

        LTXC::Helios::EmphasisPreTapConverter preCvt;
        int preTapWeight = preCvt.getHwVal(HELIOS_EMPHASIS_DEFAULT);
        LTXC::Helios::EmphasisPostTap1Converter tap1Cvt;
        int postTap1Weight = tap1Cvt.getHwVal(HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
        LTXC::Helios::EmphasisPostTap2Converter tap2Cvt;
        int postTap2Weight = tap2Cvt.getHwVal(HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
        int expEmphasis = ( ((preTapWeight & 0xFF) << 24) | ((postTap1Weight & 0xFF) << 16) | ((postTap2Weight & 0xFF) << 8) );

        LTXC::Helios::EqualizationConverter equalCvt;
        int expEqual = equalCvt.getHwVal(HELIOS_EQUALIZATION_DEFAULT);
        LTXC::Helios::EqualizationDCGainConverter dcgainCvt;
        int expEqualDCGain = dcgainCvt.getHwVal(HELIOS_EQUALIZATION_DCGAIN_DEFAULT);

        Cosmos::ulong64 datarate = 0x000000012a05f200ULL; // 500.0 MHz
        LTXC::Helios::AmplitudeConverter djAmpCvt(datarate);
        int expDJAmp = djAmpCvt.getHwVal(HELIOS_JITTER_AMP_DEFAULT);
        LTXC::Helios::RandomConverter rjAmpCvt(datarate);
        int expRJAmp = rjAmpCvt.getHwVal(HELIOS_RAND_JITTER_DEFAULT);
        LTXC::Helios::FreqConverter freqCvt;
        int expJTFreq = freqCvt.getHwVal(HELIOS_JITTER_FREQ_DEFAULT);

        Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
        CHECK(!allPinsRsrc.empty());
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());

        Cosmos::ArrayOfInt rdArr(16); // 16 lanes per segment.  
        Cosmos::ArrayOfInt rdArr2(4); // Equalization is a byte register, read into a 4 word array.
        Sites originalSites(ActiveSites);
        RunTime.SetActiveSites(SITE_3); // SITE_3 = 8 Lanes
        SV3DResourceConverter allLanes(allPinsRsrc);
        for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
            const Core::SitelessHwResource &segLanes(*segLaneItr);
            reg.setResource(segLanes); // Read all lanes for each segment.

            {
                reg.dmaRead(HELIOS::SV3D::TX_VSWING,  rdArr);
                bool checkResult = checkEqualRdArr(expVswing, segLanes, rdArr);
                CHECK_EQUAL(true, checkResult);
                if (!checkResult) {
                    std::stringstream ss;
                    ss << segLaneItr.getRegisterBus().getName() << "-Vswing(ExpVal=" << expVswing << ")";
                    printRdArrDec(ss.str().c_str(), rdArr);            
                }
            }


            {
                reg.dmaRead(HELIOS::SV3D::TX_PREEMPH,  rdArr);
                bool checkResult = checkEqualRdArr(expEmphasis, segLanes, rdArr);
                CHECK_EQUAL(true, checkResult);
                if (!checkResult) {
                    std::stringstream ss;
                    ss << segLaneItr.getRegisterBus().getName() << "-Emphasis(ExpVal=0x" << hex << expEmphasis << ")";
                    printRdArr(ss.str().c_str(), rdArr);            
                }
            }



            {
                reg.dmaRead(HELIOS::SV3D::TX_JT_AMP,  rdArr);
                bool checkResult = checkEqualRdArr(expDJAmp, segLanes, rdArr);
                CHECK_EQUAL(true, checkResult);
                if (!checkResult) {
                    std::stringstream ss;
                    ss << segLaneItr.getRegisterBus().getName() << "-DJAmp(ExpVal=" << expDJAmp << ")";
                    printRdArrDec(ss.str().c_str(), rdArr);            
                }
            }

            {
                reg.dmaRead(HELIOS::SV3D::TX_JT_RAND,  rdArr);
                bool checkResult = checkEqualRdArr(expRJAmp, segLanes, rdArr);
                CHECK_EQUAL(true, checkResult);
                if (!checkResult) {
                    std::stringstream ss;
                    ss << segLaneItr.getRegisterBus().getName() << "-RJAmp(ExpVal=" << expRJAmp << ")";
                    printRdArrDec(ss.str().c_str(), rdArr);            
                }
            }

            {
                reg.dmaRead(HELIOS::SV3D::TX_JT_FREQ,  rdArr2); // Equalization is a group register, read into a 4 word array.
                bool checkResult = checkEqualRdArr(expJTFreq, segLanes, rdArr2);
                if (!IsSim() && !checkResult) {
                    CHECK_EQUAL(true, checkResult); // to log error
                    std::stringstream ss;
                    ss << segLaneItr.getRegisterBus().getName() << "-JitterFreq(ExpVal=" << expJTFreq << ")";
                    printRdArrDec(ss.str().c_str(), rdArr2);            
                }
            }
        } // for segLaneItr
        RunTime.SetActiveSites(originalSites);

        int expDutConnect = LTXC::PHX_HSI2x::SEG1::HS2::DUT_CONNECT_DRV_CON_RESET;
        int expVcom = (HELIOS_VCOM_DEFAULT/LTXC::PHX_HSI2x::SEG1::HS2::CM_DAC_REF_VAL_LSB);

        for(Core::SegmentRsrcIter segRsrcItr(allPinsRsrc); !segRsrcItr.atEnd(); ++segRsrcItr) {
            reg.setResource(*segRsrcItr);
            {
                unsigned int dutConnect = reg.read(LTXC::PHX_HSI2x::SEG1::HS2::DUT_CONNECT) & LTXC::PHX_HSI2x::SEG1::HS2::DUT_CONNECT_DRV_CON;
                CHECK_EQUAL(expDutConnect, dutConnect);
                if (expDutConnect != dutConnect) {
                    std::stringstream ss;
                    ss << segRsrcItr.getRegisterBus().getName() << "-dutConnect(ExpVal=" << expDutConnect << ", ActualVal=" << dutConnect << ")";
                }
            }

            {
                unsigned int vcom = reg.read(LTXC::PHX_HSI2x::SEG1::HS2::CM_DAC_REF) & LTXC::PHX_HSI2x::SEG1::HS2::CM_DAC_REF_VAL;
                CHECK_EQUAL(expVcom, vcom);
                if (expVcom != vcom) {
                    std::stringstream ss;
                    ss << segRsrcItr.getRegisterBus().getName() << "-Vcom(ExpVal=" << expVcom << ", ActualVal=" << vcom << ")";
                }
            }
        }
    }
} // Onload functions

void DoOnLoadTest(const PinML& All_TX, bool mode32ch)
{
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

    // This MUST be the first test executed for HSI2X.
    // It's to check the Status Register reads right after program Load before any driver calls to HSI2x

    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Performing OnLoad Test                  " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;
   
    OpVar op_var = OpVar::Find("En_OnLoadTest");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** Test is bypassed **" << endl;
            return;
        }
    }

    static bool runOnce (false);
    if (runOnce == true) return;

    runOnce = true;
    PinML All_pins(All_TX);
    CHECK(All_TX.Valid());
    CHECK(All_pins.Valid());

    TMResultM test_result = TM_NOTEST;
    TMResultM local_result = TM_NOTEST;

    DLOG.Text("Verify Default Values ...");
    CheckDefaultValues(All_pins, All_TX);

    DLOG.Text("Change Default Values ...");
    if (mode32ch)
    {
        PinML txPinGroup1("port1_T2p + port2_T1p");
        CHECK(txPinGroup1.Valid());

        SERDES.SetVswing(txPinGroup1, 0.2);
        SERDES.SetVcom(txPinGroup1, 0.4);
        SERDES.SetEmphasis(txPinGroup1, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), 0.555);
        SERDES.SetEmphasis(txPinGroup1, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), -0.625);
        SERDES.SetEmphasis(txPinGroup1, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), 0.75);
        SERDES.SetJitterMode(txPinGroup1, SERDES_JT_MODE_ON);
        SERDES.SetJitterAmplitude(txPinGroup1, 0.7);
        SERDES.SetJitterFrequency(txPinGroup1, 2000.0e3);
        SERDES.SetRandomJitterAmplitude(txPinGroup1, 0.5);
        SERDES.Connect(txPinGroup1, SerdesConnectPathS(SERDES_DCL_TO_DUT));
        SERDES.SetDriveMode(txPinGroup1, SERDES_DRV_MODE_HIGH);
        SERDES.SetCommonMode(txPinGroup1, SERDES_COM_MODE_ON);
    }

    DLOG.Text("Call SERDES.Initialize() ...");
    SERDES.Initialize(All_pins);

    DLOG.Text("Verify Default Values again ...");
    CheckDefaultValues(All_pins, All_TX);
}

void DoHWRegAccess(const PinML& pins)
{
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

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

namespace { // DataRate functions
    struct data_rate_T {
        int test_num;
        std::string name;
        std::string data_rate_str;
        Cosmos::long64 data_rate;
    };

    static struct data_rate_T data_rate_expect[] = {
        { 0, "port1_T1p.site1", "500.0Mbps",  0x000000012a05f200ULL },   // ivalue:  5,000,000,000 - fvalue:  500.0 MHz
        { 0, "port2_T1p.site1", "500.0Mbps",  0x000000012a05f200ULL },   // ivalue:  5,000,000,000 - fvalue:  500.0 MHz
        { 0, "port1_T1p.site2", "500.0Mbps",  0x000000012a05f200ULL },   // ivalue:  5,000,000,000 - fvalue:  500.0 MHz
        { 0, "port2_T1p.site2", "500.0Mbps",  0x000000012a05f200ULL },   // ivalue:  5,000,000,000 - fvalue:  500.0 MHz
        { 0, "port1_T1p.site3", "500.0Mbps",  0x000000012a05f200ULL },   // ivalue:  5,000,000,000 - fvalue:  500.0 MHz
        { 0, "port2_T1p.site3", "500.0Mbps",  0x000000012a05f200ULL },   // ivalue:  5,000,000,000 - fvalue:  500.0 MHz
        { 1, "port1_T1p.site1", "2.3456Gbps", 0x0000000576162800ULL },   // ivalue: 23,456,000,000 - fvalue: 2345.6 MHz
        { 1, "port2_T1p.site1", "2.3456Gbps", 0x0000000576162800ULL },   // ivalue: 23,456,000,000 - fvalue: 2345.6 MHz
        { 1, "port1_T1p.site2", "2.3456Gbps", 0x0000000576162800ULL },   // ivalue: 23,456,000,000 - fvalue: 2345.6 MHz
        { 1, "port2_T1p.site2", "2.3456Gbps", 0x0000000576162800ULL },   // ivalue: 23,456,000,000 - fvalue: 2345.6 MHz
        { 1, "port1_T1p.site3", "2.3456Gbps", 0x0000000576162800ULL },   // ivalue: 23,456,000,000 - fvalue: 2345.6 MHz
        { 1, "port2_T1p.site3", "2.3456Gbps", 0x0000000576162800ULL },   // ivalue: 23,456,000,000 - fvalue: 2345.6 MHz
    };

    static bool CheckDataRateValue (int test_num, std::string &name, Cosmos::long64 data_rate_value)
    {
        Cosmos::long64 data_mask(0xffffffffffffffffULL);
        if (IsSim())
            data_mask = 0xffffffff00000000ULL; // SimMode currently only returns upper 32bits.

        for (int ii = 0; ii < (sizeof(data_rate_expect) / sizeof(data_rate_expect[0])); ++ii) {
            if ((test_num == data_rate_expect[ii].test_num) && (name == data_rate_expect[ii].name)) {
                if (((data_rate_value ^ data_rate_expect[ii].data_rate) & data_mask) == 0) {
                    data_rate_value &= data_mask;
                    Cosmos::long64 expVal(data_rate_expect[ii].data_rate & data_mask);
                    std::cout << "    " << data_rate_expect[ii].data_rate_str << " DataRate test for test number: " << test_num 
                              << ", pin name: " << name
                              << ", data rate value read: " << data_rate_value
                              << " (0x" << std::hex << data_rate_value << ")"
                              << " matches the expected data rate of: " << std::dec << expVal
                              << " (0x" << std::hex << expVal << ")"
                              << std::dec << std::endl;
                    return true;
                }
                else {
                    data_rate_value &= data_mask;
                    Cosmos::long64 expVal(data_rate_expect[ii].data_rate & data_mask);
                    std::cout << "    " << data_rate_expect[ii].data_rate_str << " DataRate failure for test number: " << test_num 
                              << ", pin name: " << name
                              << ", data rate value of: " << data_rate_value
                              << " (0x" << std::hex << data_rate_value << ")"
                              << " does not match the expected data rate of: " << std::dec << expVal
                              << " (0x" << std::hex << expVal << ")"
                              << std::dec << std::endl;
                    return false;
                }
            }
        }
        data_rate_value &= data_mask;
        std::cout << "    DataRate failure for test number: " << test_num 
                  << ", pin name: " << name 
                  << ", data rate value of: " << data_rate_value
                  << " (0x" << std::hex << data_rate_value << ")"
                  << " entry was not found in the expected list." 
                  << std::dec << std::endl;

        return false;
    }
}

void DoDataRate(const PinML& All_TX)
{
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

    // Objects:  PatternSetup: PSetup1
    //           Adapterboard: my_lb

    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing DataRate                        " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_DataRateTest");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** Test is bypassed **" << endl;
            return;
        }
    }


    UnitTestSetupObjects setup_object1 ("PSetup1");
    CHECK(setup_object1.Valid());
     UTL::PatternSetup psetup1 ("PSetup1");
    CHECK(psetup1.Valid());

    SERDES.SetDriveMode(All_TX, SERDES_DRV_MODE_PAT); // force a waitForCommintDataRate to be called.

    // Perform the actual test
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    int num_rows = psetup1.GetNumberOfInstrumentRows();
    Core::Resource helios_pins("PHX_HSI2x");
    Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
    Cosmos::ArrayOfInt rdFineDelay(4); // 4 groups per segment.
    Cosmos::ArrayOfInt rdCoarseDelay(16); // 16 lanes per segment.

    bool result = true;
    for (int row = 0; row < num_rows; ++row) {
        InstrumentRowInfo instr_row = psetup1.GetInstrumentRowInfo(row);
        utl_IPinML ipins = UTL_GetInternalPinML(instr_row.InstrumentPins);
        ipins.FilterToTesterBusRsrc(helios_pins);
        SV3DResourceConverter allLanes(ipins.GetFilteredTesterBusResource());
        for (Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
            Core::SitelessHwResource segLanes(*segLaneItr);
            reg.setResource(segLanes);
            Cosmos::ulong64 data_rate_value = reg.read64 (HELIOS::SV3D::SYS_DATA_RATE);
            std::string name(rmgr.getResourceId(segLaneItr.getFirstResourceItem().getRsrcNum() - Helios::MAX_DUTCHANNELS_PER_BOARD).getName());
            result &= CheckDataRateValue (0, name, data_rate_value);

            reg.setResource(segLanes); // Read all lanes for each segment.
            reg.dmaRead(HELIOS::SV3D::TX_CRS_DELAY,  rdCoarseDelay);       
            bool checkResult(true);
            checkResult = checkEqualRdArr(LTXC::Helios::HELIOS_COARSE_DELAY_DEFAULT, segLanes, rdCoarseDelay);
            CHECK_EQUAL(true, checkResult);

            for (int ii=0; ii<4; ++ii) {
                reg.setResource(rmgr.getResourceId(segLaneItr.getRegisterBus().getBaseRsrc()+ii));
                rdFineDelay[ii] = reg.read(HELIOS::SV3D::TX_FIN_DELAY);        
            } 
            checkResult = checkEqualRdArr(LTXC::Helios::HELIOS_FINE_DELAY_DEFAULT, segLanes, rdFineDelay);
            CHECK_EQUAL(true, checkResult);
        }
    }
    CHECK (result == true);
}

void DoDataRateCont(const PinML& All_TX)
{ 
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK
    // Objects:  PatternSetup: PSetup2
    //           Adapterboard: my_lb

    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing DataRate ( ...cont )            " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_DataRateTest");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** Test is bypassed **" << endl;
            return;
        }
    }


    // Establish a new PatternSetup ("Psetup2") with new data rate values 
    UnitTestSetupObjects setup_object2 ("PSetup2");
    CHECK(setup_object2.Valid());
    UTL::PatternSetup psetup2 ("PSetup2");
    CHECK(psetup2.Valid());

    SERDES.SetDriveMode(All_TX, SERDES_DRV_MODE_PAT); // force a waitForCommintDataRate to be called.

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    int num_rows = psetup2.GetNumberOfInstrumentRows();
    Core::Resource helios_pins("PHX_HSI2x");
    Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
    Cosmos::ArrayOfInt rdFineDelay(4); // 4 groups per segment.
    Cosmos::ArrayOfInt rdCoarseDelay(16); // 16 lanes per segment.

    // Perform the actual test
    bool result = true;
    for (int row = 0; row < num_rows; ++row) {
        InstrumentRowInfo instr_row = psetup2.GetInstrumentRowInfo(row);
        utl_IPinML ipins = UTL_GetInternalPinML(instr_row.InstrumentPins);
        ipins.FilterToTesterBusRsrc(helios_pins);
        SV3DResourceConverter allLanes(ipins.GetFilteredTesterBusResource());
        for (Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
            Core::SitelessHwResource segLanes(*segLaneItr);
            reg.setResource(segLanes);
            Cosmos::ulong64 data_rate_value = reg.read64 (HELIOS::SV3D::SYS_DATA_RATE);
            std::string name(rmgr.getResourceId(segLaneItr.getFirstResourceItem().getRsrcNum() - Helios::MAX_DUTCHANNELS_PER_BOARD).getName());
            result &= CheckDataRateValue (1, name, data_rate_value);
            reg.dmaRead(HELIOS::SV3D::TX_CRS_DELAY,  rdCoarseDelay);       
            bool checkResult(true);
            checkResult = checkEqualRdArr(LTXC::Helios::HELIOS_COARSE_DELAY_DEFAULT, segLanes, rdCoarseDelay);
            CHECK_EQUAL(true, checkResult);

            for (int ii=0; ii<4; ++ii) {
                reg.setResource(rmgr.getResourceId(segLaneItr.getRegisterBus().getBaseRsrc()+ii));
                rdFineDelay[ii] = reg.read(HELIOS::SV3D::TX_FIN_DELAY);        
            } 
            checkResult = checkEqualRdArr(LTXC::Helios::HELIOS_FINE_DELAY_DEFAULT, segLanes, rdFineDelay);
            CHECK_EQUAL(true, checkResult);
        }
    }
    CHECK (result == true);
}


void DoJitterAPIs(const PinML& pins, bool mode32ch)
{
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Jitter APIs                     " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_JitterAPITest");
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
    std::string setupName("GroupPrbsBasicSetup_16ch");
        if (mode32ch) {
        setupName = std::string("GroupPrbsBasicSetup_32ch");
        }
    UnitTestSetupObjects baseSetup (setupName.c_str());

    CHECK(baseSetup.Valid());
    UTL::PatternSetup groupSetup (setupName.c_str());
    CHECK(groupSetup.Valid());
    int num_rows = groupSetup.GetNumberOfInstrumentRows();
    CHECK(num_rows>=1);
    InstrumentRowInfo instr_row = groupSetup.GetInstrumentRowInfo(0);
    double freq = instr_row.UserValue.GetScalarValue();

    PinML AllGroupPins = pins;
    PinML AllGroup_TXp = pins;
    PinML jitGroup12_TXp("Pin1_1A_2D_TX_P");
    PinML jitGroup34_TXp("Pin5_3A_4C_TX_P");
    PinML jitGroup56_TXp;
    PinML jitGroup78_TXp;

    if (mode32ch) {
        jitGroup56_TXp = PinML("Pin9_5A_6D_TX_P");
        jitGroup78_TXp = PinML("Pin13_7A_8C_TX_P");
    }

    CHECK(AllGroupPins.Valid());
    CHECK(AllGroup_TXp.Valid());
    CHECK(jitGroup12_TXp.Valid());
    CHECK(jitGroup34_TXp.Valid());
    if (mode32ch) {
        CHECK(jitGroup56_TXp.Valid());
        CHECK(jitGroup78_TXp.Valid());
    }

    //  Turn off Jitter
    SERDES.SetJitterAmplitude(AllGroup_TXp, 0);
    SERDES.SetRandomJitterAmplitude(AllGroup_TXp, 0);  // test high limit
    SERDES.SetJitterFrequency(AllGroup_TXp, 100);  // 100Hz Freq
    SERDES.SetJitterMode(AllGroup_TXp, SERDES_JT_MODE_OFF);

    // PatternSetup established at top of test.

    // Connect the serdes pins.
    // 800mV vswing will give an eye of about +-300mV
    // Setting the Hi measure at +500mV should miss the eye but catch drive high.
    // Setting the Lo measure at -500mV should miss the eye but catch drive low.
    double vswing(0.8);
    double vod(0.0);
    SERDES.DeleteAllSequences ();
    SERDES.Connect(AllGroupPins, SERDES_DCL_TO_DUT);
    SERDES.SetDriveMode(AllGroup_TXp, SERDES_DRV_MODE_PAT);
    SERDES.SetVswing(AllGroup_TXp, vswing);
    //SERDES.SetEqualization(AllGroup_RXp, 0);
    SERDES.SetEmphasis(AllGroup_TXp, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(AllGroup_TXp, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    SERDES.SetEmphasis(AllGroup_TXp, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);

    std::cout << "Test No Jitter" << std::endl;
    SERDES.SetDriveMode(AllGroup_TXp, SERDES_DRV_MODE_PAT);
 
    // Now turn Deterministic Jitter (only) On
    std::cout << "Test Deterministic Jitter..." << std::endl;

    SERDES.SetJitterWaveform(AllGroup_TXp, SERDES_JT_SINE_WAVE);
    SERDES.SetJitterMode(AllGroup_TXp, SERDES_JT_MODE_ON, "DJ");

    std::cout << "DJ On, With Amp, With Freq" << std::endl;
    SERDES.SetJitterAmplitude(AllGroup_TXp, 0.7); // 70% jitter
    SERDES.SetJitterFrequency(AllGroup_TXp, 2000.0e3);  // 2MHz Freq

    // Now turn Random Jitter (only) On
    std::cout << "Test Random Jitter..." << std::endl;
    SERDES.SetJitterMode(AllGroup_TXp, SERDES_JT_MODE_ON, "RJ");
    std::cout << "Random Jitter On, With Amp" << std::endl;
    SERDES.SetRandomJitterAmplitude(AllGroup_TXp, 0.5); // 50% jitter;

    std::cout << "Random Jitter Off, With Amp, With Freq" << std::endl;
    SERDES.SetJitterMode(AllGroup_TXp, SERDES_JT_MODE_OFF, "RJ");

    // Now turn Deterministic and Random Jitter On
    std::cout << "Test Random & Deterministic Jitter together..." << std::endl;

    std::cout << "Jitter On, With Amp, With Freq" << std::endl;
    SERDES.SetJitterMode(AllGroup_TXp, SERDES_JT_MODE_ON);

    std::cout << "Jitter Off, With Amp, With Freq" << std::endl;
    SERDES.SetJitterMode(AllGroup_TXp, SERDES_JT_MODE_OFF);

    SERDES.SetJitterAmplitude(AllGroup_TXp, 0.7); // 70% jitter
    SERDES.SetJitterFrequency(AllGroup_TXp, 2000.0e3);  // 2MHz Freq
    SERDES.SetRandomJitterAmplitude(AllGroup_TXp, 0.5); // 50% jitter
    SERDES.SetJitterMode(AllGroup_TXp, SERDES_JT_MODE_OFF);

    if (mode32ch) {
        std::cout << "Test Group78 Jitter" << std::endl;
        SERDES.SetJitterMode(jitGroup56_TXp, SERDES_JT_MODE_OFF);
        SERDES.SetJitterMode(jitGroup78_TXp, SERDES_JT_MODE_ON, "DJ,RJ");
    }
    
   // Turn Jitter Off.
    SERDES.SetJitterAmplitude(AllGroup_TXp, 0);
    SERDES.SetRandomJitterAmplitude(AllGroup_TXp, 0); 
    SERDES.SetJitterFrequency(AllGroup_TXp, 100);  // 100Hz Freq
    SERDES.SetJitterMode(AllGroup_TXp, SERDES_JT_MODE_OFF);
    SERDES.Disconnect(AllGroupPins, SERDES_DCL_TO_DUT);
}

void DoDriveOffset(const PinML& pins, bool mode32ch)
{
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

    // Objects:  PatternSetup: GroupPrbsBasicSetup
    //           Adapterboard: JitterTestLB

    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Drive Offset                    " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_DriveOffsetTest");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** Test is bypassed **" << endl;
            return;
        }
    }

    // Forcing data rate change to check default values
    {
        UnitTestSetupObjects setup_object1 ("GroupDummySetup");
        CHECK(setup_object1.Valid());
    }
   
    std::string setupName("GroupPrbsBasicSetup_16ch");
        if (mode32ch) {
        setupName = std::string("GroupPrbsBasicSetup_32ch");
        }
    UnitTestSetupObjects baseSetup (setupName.c_str());

    CHECK(baseSetup.Valid());
    UTL::PatternSetup groupSetup (setupName.c_str());
    CHECK(baseSetup.Valid());
   
    PinML txpins = pins;

    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    CHECK(!allPinsRsrc.empty());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::ResourceManager &rmgr(Core::ResourceManager::Reference());

    // register readback
    Cosmos::ArrayOfInt rdFineDelay(4); // 4 groups per segment.
    Cosmos::ArrayOfInt rdCoarseDelay(16); // 16 lanes per segment.
    SV3DResourceConverter allLanes(allPinsRsrc);
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        const Core::Resource &segLanes(*segLaneItr);
        reg.setResource(segLanes); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::TX_CRS_DELAY,  rdCoarseDelay);       
        bool checkResult(true);
        checkResult = checkEqualRdArr(LTXC::Helios::HELIOS_COARSE_DELAY_DEFAULT, segLanes, rdCoarseDelay);
        CHECK_EQUAL(true, checkResult);
        if (! checkResult) {
            std::cout << "Expected CoarseDelay after Setup = " << (LTXC::Helios::HELIOS_COARSE_DELAY_DEFAULT) << std::endl;
            printRdArr("coarseDelay", rdCoarseDelay);
        }

        for (int ii=0; ii<4; ++ii) {
            reg.setResource(rmgr.getResourceId(segLaneItr.getRegisterBus().getBaseRsrc()+ii));
            rdFineDelay[ii] = reg.read(HELIOS::SV3D::TX_FIN_DELAY);        
        } 
        checkResult = checkEqualRdArr(LTXC::Helios::HELIOS_FINE_DELAY_DEFAULT, segLanes, rdFineDelay);
        CHECK_EQUAL(true, checkResult);
        if (! checkResult) {
            std::cout << "Expected FineDelay after Setup = " << (LTXC::Helios::HELIOS_FINE_DELAY_DEFAULT) << std::endl;
            printRdArr("fineDelay", rdFineDelay);
        }
    }


    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "AfterSetup");
    }

    // Set different Drive Offset values for each group
    PinML TXGroups_12("TXGroups_12_P"); // TX Group number 1 (for site 1) and 2 (for site 2)
    PinML TXGroups_34("TXGroups_34_P"); // TX Group number 3 (for site 1) and 4 (for site 2)

    PinML TXGroups_56;
    PinML TXGroups_78;
    if (mode32ch) {
        TXGroups_56 = PinML("TXGroups_56_P"); // TX Group number 5 (for site 1) and 6 (for site 2)
        TXGroups_78 = PinML("TXGroups_78_P"); // TX Group number 7 (for site 1) and 8 (for site 2)
    }

    FloatM1D ValueGrp_12 (TXGroups_12.GetNumPins(), 149.0e-9);
    SERDES.SetDriveOffset (TXGroups_12, ValueGrp_12);

    FloatM1D ValueGrp_34 (TXGroups_34.GetNumPins(), 130.0e-9);
    SERDES.SetDriveOffset (TXGroups_34, ValueGrp_34);

    if (mode32ch) {
        FloatM1D ValueGrp_56 (TXGroups_56.GetNumPins(), 111.0e-9);
        ValueGrp_56[SITE_2] = 137.0e-9;
        SERDES.SetDriveOffset (TXGroups_56, ValueGrp_56);
        
        FloatM1D ValueGrp_78 (TXGroups_78.GetNumPins(), 124.0e-9);
        SERDES.SetDriveOffset (TXGroups_78, ValueGrp_78);
    }

    Core::Resource testPinsRsrc(UTL_GetInternalPinML(TXGroups_12 + TXGroups_34 + TXGroups_56 + TXGroups_78).GetFilteredTesterBusResource());
    SV3DResourceConverter testLanes(testPinsRsrc);
    CHECK(!testPinsRsrc.empty());
    Core::HWContext::ResourcePusher p1(hwc, testPinsRsrc);

    int expCoarseDelayBusA [16] = {-662,-662,-662,768,768,-662,-662,-662,-480,-480,-480,-480,768,-480,-480,768};
    int expCoarseDelayBusB [16] = {-298,-298,298,-547,-298,-547,-547,-547,-422,-422,-422,-422,-422,768,-422,768};

    Cosmos::ArrayOfInt rdArr(16); // 16 lanes per segment.
    for(Core::SegmentRsrcIter segLaneItr(testLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        const Core::SitelessHwResource &segLanes(*segLaneItr);
        reg.setResource(segLanes); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::TX_CRS_DELAY,  rdArr);       
        bool checkResult(true);
        if ((segLaneItr.getRegisterBus().getName().find("BusA") != std::string::npos))
            checkResult = checkEqualRdArr(expCoarseDelayBusA, segLanes, (int *)rdArr.getBuffer(), 16);
        else
            checkResult = checkEqualRdArr(expCoarseDelayBusB, segLanes, (int *)rdArr.getBuffer(), 16);
        CHECK_EQUAL(true, checkResult);
    }

    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "BeforeEyeMeasureTest");
    }

    // Perform EyeMeasure test with different Drive Offset values for each group to
    // ensure that a eye mask test still passes

    SERDES.Connect(pins, SERDES_DCL_TO_DUT);
    SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
    SERDES.SetVswing(txpins, 0.5);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);

    // Sequence setup
    enum { BitSize32 = 32 };
    DatasetStruct TxToggle("Drive",   "", "TOGGLE", "COUNT 64, RPT INF");

    SERDES.DeleteAllWaveforms();
    SERDES.DeleteAllSequences();
    SERDES.DefineDataset("TX_DS", txpins, TxToggle);

    SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_NONE, BitSize32); 
    SERDES.AddDataset("TX_Sequence", "TX_DS"); 
    SERDES.EndSequence("TX_Sequence");

    SERDES.Select("TX_Sequence");
    SERDES.Prepare();


    SERDES.Start("TX_Sequence", false); // Start transmitter (immediate).
    TMResultM txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.
    
    CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);

    // Read Offset Values again
    for(Core::SegmentRsrcIter segLaneItr(testLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        const Core::SitelessHwResource &segLanes(*segLaneItr);
        reg.setResource(segLanes); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::TX_CRS_DELAY,  rdArr);       
        bool checkResult(true);
        if ((segLaneItr.getRegisterBus().getName().find("BusA") != std::string::npos))
            checkResult = checkEqualRdArr(expCoarseDelayBusA, segLanes, (int *)rdArr.getBuffer(), 16);
        else
            checkResult = checkEqualRdArr(expCoarseDelayBusB, segLanes, (int *)rdArr.getBuffer(), 16);
        CHECK_EQUAL(true, checkResult);
    }

    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "AfterEyeMeasureTest");
    }

    // Cleanup
    SERDES.DeleteAllWaveforms();
    SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
}


void DoVswing(const PinML& All_TX, bool mode32ch)
{ 
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Vswing settings                 " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_VswingTest");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** Test is bypassed **" << endl;
            return;
        }
    }

    std::string setupName("PrbsBasicSetup_16ch");
    std::string levels("Levels_16ch");
        if (mode32ch) {
        setupName = std::string("PrbsBasicSetup_32ch");
        levels = std::string("Levels_32ch");
        }
    UnitTestSetupObjects baseSetup (setupName.c_str(),levels.c_str());

    CHECK(baseSetup.Valid());

    PinML AllPins(All_TX);
    CHECK(AllPins.Valid());

    PinML txpins = All_TX;
    PinML pins(txpins);
    
    // Validate vswing from Level object
    CHECK_EQUAL(0.67, SERDES.GetVswing(pins));

    // scalar value
    SERDES.SetVswing(txpins, 0.6);
    CHECK_EQUAL(0.6, SERDES.GetVswing(pins));

    // set per-pin values
    FloatM1D Values(txpins.GetNumPins(), 0.53);
    Values.SetValue(2, FloatM(0.08));
    Values[SITE_1] = 0.2;
    Values[SITE_2][2] = 0.1;
    if (mode32ch)
        Values[SITE_2][6] = 0.35;
    Values[SITE_3] = 0.6;

    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT); 
    SERDES.SetVswing(txpins, Values);
    FloatM1D rValues = SERDES.GetVswing(txpins);
    PrintFloatM1D(Values, "expected values: ");
    PrintFloatM1D(rValues, "read values: ");
    CHECK_EQUAL(Values, rValues ); 

    // check Register Write
    LTXC::Helios::LevelConverter levelCvt;
    int expVal = levelCvt.getHwVal(0.6);

    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    CHECK(!allPinsRsrc.empty());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    Cosmos::ArrayOfInt rdArr(16); // 16 lanes per segment.  
    Sites originalSites(ActiveSites);
    RunTime.SetActiveSites(SITE_3);
    SV3DResourceConverter allLanes(allPinsRsrc);
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        const Core::SitelessHwResource &segLanes(*segLaneItr);
        reg.setResource(segLanes); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::TX_VSWING,  rdArr);
        bool checkResult = checkEqualRdArr(expVal, segLanes, rdArr); // SITE_3 = 8 Lanes
        CHECK_EQUAL(true, checkResult);
        if (!checkResult) {
            std::stringstream ss;
            ss << segLaneItr.getRegisterBus().getName() << "-Vswing(ExpVal=" << expVal << ")";
            printRdArrDec(ss.str().c_str(), rdArr);            
        } 
    }
    RunTime.SetActiveSites(originalSites);
    allLanes = SV3DResourceConverter(allPinsRsrc);
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        reg.setResource(*segLaneItr); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::TX_VSWING,  rdArr);
        printRdArrDec(segLaneItr.getRegisterBus().getName()+"-Vswing", rdArr);
    }
    SERDES.SetVswing(pins, VSWING_NORM);
    CHECK_EQUAL(VSWING_NORM, SERDES.GetVswing(pins));
}

void DoVcomVswing(const PinML& allPins, const PinML& allTXp, const PinML& allTXn, bool mode32ch)
{
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

    using namespace LTXC::PHX_HSI2x::SEG1::HS2;
     
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Vcom/VcomMode settings          " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_VcomTest");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** Test is bypassed **" << endl;
            return;
        }
    }

    std::string setupName("PrbsBasicSetup_16ch");
    std::string levels("Levels_16ch");
    if (mode32ch) {
        setupName = std::string("PrbsBasicSetup_32ch");
        levels = std::string("Levels_32ch");
        }
    UnitTestSetupObjects baseSetup (setupName.c_str(),levels.c_str());

    CHECK(baseSetup.Valid());
    PinML pins = allPins;

    // Verify vcom value from level object
    CHECK_EQUAL(0.5, SERDES.GetVcom(pins));

    // scalar value
    SERDES.SetVcom(pins, 0.67);
    
    CHECK_EQUAL(0.67, SERDES.GetVcom(pins));
    IntM1D IntM1DValues(pins.GetNumPins(), encodeDAC(0.67, CM_DAC_REF_VAL_LSB) & CM_DAC_REF_VAL);
    bool result = checkRegister(pins, "CM_DAC_REF", CM_DAC_REF, CM_DAC_REF_VAL, CM_DAC_REF_VAL_OFFSET, IntM1DValues);
    CHECK(result == true);     

    // non scalar check
    FloatM1D vcom(pins.GetNumPins(), 0.8);
    vcom[SITE_1] = 0.5;
    vcom[SITE_2] = 0.6;
    SERDES.SetVcom(pins, vcom);    
    FloatM1D getVcom = SERDES.GetVcom(pins);
    CHECK_CLOSE(vcom, getVcom, 10e-9);

    int vcomDAC = encodeDAC(0.8, CM_DAC_REF_VAL_LSB) & CM_DAC_REF_VAL;
    IntM1D vcomDACM1D(pins.GetNumPins(), vcomDAC);
    vcomDACM1D[SITE_1] = encodeDAC(0.5, CM_DAC_REF_VAL_LSB) & CM_DAC_REF_VAL;
    vcomDACM1D[SITE_2] = encodeDAC(0.6, CM_DAC_REF_VAL_LSB) & CM_DAC_REF_VAL;
    bool val = checkRegister(pins, "CM_DAC_REF", CM_DAC_REF, CM_DAC_REF_VAL, CM_DAC_REF_VAL_OFFSET, vcomDACM1D);
    CHECK (val == true );   
   
    SERDES.SetVcom(pins, HELIOS_VCOM_DEFAULT);
    CHECK_EQUAL(HELIOS_VCOM_DEFAULT, SERDES.GetVcom(pins));

    DLOG.Text("Perform vcom/vswing test using ppmu");
    {
        TMResultM test_result = TM_NOTEST;
        TMResultM local_result = TM_NOTEST;

        std::vector<double> testPoints;
        const double tpSwingHigh = 1.0;
        const double tpSwingLow = 0.04;
        const int numTestPoints = 10;

        PinML txpins = allPins;
        PinML allpins = allPins;
        PinML txppins = allTXp;
        PinML txnpins = allTXn;

        Core::Resource allPinsRsrc(UTL_GetInternalPinML(allpins).GetFilteredTesterBusResource());
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());

        bool doLoadBoardInvert = false;
        // ========= Handle LoadBoard inversions (old fingerboard) =========
        setupLbrdInvert(hwc, allPinsRsrc, doLoadBoardInvert);

        VI.Initialize(allpins);
        VI.Disconnect(allpins);

        SERDES.Disconnect(allpins, SERDES_DCL_TO_DUT);
        SERDES.Initialize(allpins);

        if (RunTime.BreakpointActive("AfterTest"))
            RunTime.Breakpoint ("AfterTest", "Before Loop");
        
        double stepTp = (tpSwingHigh - tpSwingLow)/ (numTestPoints - 1);
     
        for (int idx = 0; idx < numTestPoints; ++idx) 
        {
            double tp(tpSwingLow + idx * stepTp);
            testPoints.push_back(tp);
        }

        FloatS vcomVal = 0.65; vcomVal.SetUnits("V");

        for (int commonMode = 0; commonMode < 2; ++commonMode) // commonMode = 0: VCOM_OFF, commonMode = 1, VCOM_ON
        {
            if (commonMode == 0) 
                SERDES.SetCommonMode(txpins, SERDES_COM_MODE_OFF);
            else {
                SERDES.SetCommonMode(txpins, SERDES_COM_MODE_ON);
                vcomVal = 0.5;
            }
            SERDES.SetVcom(txpins, vcomVal);
            
            SERDES.Connect(txpins, SERDES_DCL_DC_TO_DUT);

            for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) 
            {
                FloatS tp = (commonMode == 0) ? testPoints[tpIdx] : (testPoints[tpIdx] / 2);  tp.SetUnits("V");
                //Set swing test point value
                SERDES.SetVswing(txpins, tp);

                for (int drvMode = 0; drvMode < 2; drvMode++) // drvMode = 0: DRV_MODE_HIGH, drvMode = 1, DRV_MODE_LOW
                {
                    if (drvMode == 0)
                        SERDES.SetDriveMode (txppins, SERDES_DRV_MODE::SERDES_DRV_MODE_HIGH);
                    else 
                        SERDES.SetDriveMode (txppins, SERDES_DRV_MODE::SERDES_DRV_MODE_LOW);                                

                    if (RunTime.BreakpointActive("AfterTest"))
                        RunTime.Breakpoint ("AfterTest", "After VIMeasure");
                    
                } // for drvMode

                double tolerance(tp.GetScalarValue()*0.10 + 0.04); // 10% +/-40mV

            } // for tpIdx

            SERDES.SetVswing (txpins, HELIOS_VSWING_DEFAULT);
            SERDES.SetCommonMode(txpins, SERDES_COM_MODE_OFF);
            SERDES.SetVcom(txpins, HELIOS_VCOM_DEFAULT);
            SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
            SERDES.Disconnect(txpins, SERDES_DCL_DC_TO_DUT);

        } // for commonMode
    }    
}

void DoEmphasis(const PinML& allPins, bool mode32ch)
{ 
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Emphasis settings               " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_EmphasisTest");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** Test is bypassed **" << endl;
            return;
        }
    }

    std::string setupName("PrbsBasicSetup_16ch");
    if (mode32ch)
        setupName = std::string("PrbsBasicSetup_32ch");
    UnitTestSetupObjects baseSetup (setupName.c_str());
    CHECK(baseSetup.Valid());

    PinML txpins = allPins;
    PinML pins(txpins);

    // set using SetEmphasis(pins, value, control )
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), 0.555);
    CHECK_EQUAL(0.555, SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP))); 

    // check POST_TAP1
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), -0.625);
    CHECK_EQUAL(-0.625, SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1))); 

    // check POST_TAP2
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), 0.75);
    CHECK_EQUAL(0.75, SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2)));

    // set per-pin values using SetEmphasis(pin, value)
    FloatM1D Values2(txpins.GetNumPins(), 0.0);
    if (mode32ch)
        Values2.SetValue(5, FloatM(0.678));
    Values2[SITE_1] = 0.25;
    if (mode32ch)
        Values2[SITE_3][6] = 0.10;
    Values2[SITE_2][2] = HELIOS_EMPHASIS_MAX;
    if (mode32ch)
        Values2[SITE_2][5] = 0.15;
    Values2[SITE_2][1] = 0.03;
    SERDES.SetEmphasis(txpins, Values2);
    CHECK_EQUAL(Values2, SERDES.GetEmphasis(txpins));    
    CHECK_EQUAL(Values2, SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP)));  

    // set per-pin values using SetEmphasis(pin, value, control)
    SerdesEmphasisControlM EmphasisControl2 = SERDES_EMPHASIS_POST_TAP2;
    EmphasisControl2[SITE_1]= SERDES_EMPHASIS_PRE_TAP;
    EmphasisControl2[SITE_3]= SERDES_EMPHASIS_POST_TAP1;

    FloatM1D Values3(txpins.GetNumPins(),0.51);
    if (mode32ch)
        Values3.SetValue(5, FloatM(0.85));
    Values3[SITE_1] = 0.875;
    if (mode32ch)
        Values3[SITE_2][6] = 0.93;
    Values3[SITE_2][2] = HELIOS_EMPHASIS_POST_TAP2_MAX;
    if (mode32ch)
        Values3[SITE_3][4] = -0.33;
    Values3[SITE_3] = -0.18;
    Values3[SITE_3][2] = HELIOS_EMPHASIS_POST_TAP1_MAX;
    FloatM1D readback;

    SERDES.SetEmphasis(txpins, EmphasisControl2, Values3);
    readback = SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP));
    CHECK_EQUAL(Values3[SITE_1], readback[SITE_1]);

    readback = SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1));
    CHECK_EQUAL(Values3[SITE_3], readback[SITE_3]);

    readback = SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2));
    CHECK_EQUAL(Values3[SITE_2], readback[SITE_2]);

    // check Register Write
    LTXC::Helios::EmphasisPreTapConverter preCvt;
    int preTapWeight = preCvt.getHwVal(0.875);

    LTXC::Helios::EmphasisPostTap1Converter tap1Cvt;
    int postTap1Weight = tap1Cvt.getHwVal(-0.625);

    LTXC::Helios::EmphasisPostTap2Converter tap2Cvt;
    int postTap2Weight = tap2Cvt.getHwVal(0.75);

    int expVal = ( ((preTapWeight & 0xFF) << 24) | ((postTap1Weight & 0xFF) << 16) | ((postTap2Weight & 0xFF) << 8) );

    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    CHECK(!allPinsRsrc.empty());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    Sites originalSites(ActiveSites);
    RunTime.SetActiveSites(SITE_1);
    Cosmos::ArrayOfInt rdArr(16); // 16 lanes per segment.
    SV3DResourceConverter allLanes(allPinsRsrc);
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        const Core::SitelessHwResource &segLanes(*segLaneItr);
        reg.setResource(segLanes); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::TX_PREEMPH,  rdArr);
        bool checkResult = checkEqualRdArr(expVal, segLanes, rdArr); // SITE_1 = 8 Lanes
        CHECK_EQUAL(true, checkResult);
        if (!checkResult) {
            std::stringstream ss;
            ss << segLaneItr.getRegisterBus().getName() << "-Emphasis(ExpVal=0x" << hex << expVal << ")";
            printRdArr(ss.str().c_str(), rdArr);            
        }
    }
    RunTime.SetActiveSites(originalSites);
    allLanes = SV3DResourceConverter(allPinsRsrc);
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        reg.setResource(*segLaneItr); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::TX_PREEMPH,  rdArr);
        printRdArr(segLaneItr.getRegisterBus().getName()+"-Emphasis", rdArr);
    }

    SERDES.SetEmphasis(pins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    CHECK_EQUAL(HELIOS_EMPHASIS_DEFAULT, SERDES.GetEmphasis(pins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP))); 

    SERDES.SetEmphasis(pins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    CHECK_EQUAL(HELIOS_EMPHASIS_POST_TAP1_DEFAULT, SERDES.GetEmphasis(pins, SerdesEmphasisControlM(HELIOS_EMPHASIS_POST_TAP1_DEFAULT))); 

    SERDES.SetEmphasis(pins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
    CHECK_EQUAL(HELIOS_EMPHASIS_POST_TAP1_DEFAULT, SERDES.GetEmphasis(pins, SerdesEmphasisControlM(HELIOS_EMPHASIS_POST_TAP2_DEFAULT))); 
}


void DoSequence(const PinML& allPins, bool mode32ch)
{
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Sequence settings               " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_SequenceTest");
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

    // Init
    std::string setupName("PrbsBasicSetup_16ch");
    if (mode32ch)
        setupName = std::string("PrbsBasicSetup_32ch");
    UnitTestSetupObjects baseSetup (setupName.c_str());

    CHECK(baseSetup.Valid());

    PinML AllPins = allPins;
    CHECK(AllPins.Valid());
        
    PinML txpins = allPins;
    PinML pins(txpins);
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    CHECK(!allPinsRsrc.empty());

    SERDES.DeleteAllWaveforms();

    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);

    SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
    SERDES.SetVswing(txpins, VSWING_NORM);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);

    SerdesAlarmsM1D expAlarms(pins.GetNumPins(), SERDES_ALARM_NONE);
    SerdesAlarmsM1D initAlarms = SERDES.ReadAlarms(pins);
    CHECK_EQUAL(expAlarms, initAlarms);

    // Define Sequences
    DatasetStruct TxPrbs15("Drive", "", "PRBS15", "COUNT 64, RPT INF"); 
    SERDES.DefineDataset("TX_DS1", txpins[0], TxPrbs15);
    SERDES.DefineSequence("TX_Sequence1", txpins[0], SERDES_DISPARITY_NONE, 32);
    SERDES.AddDataset("TX_Sequence1", "TX_DS1"); 
    SERDES.EndSequence("TX_Sequence1");

    DatasetStruct TxPrbs7("Drive", "", "PRBS7", "COUNT 64, RPT INF"); 
    SERDES.DefineDataset("TX_DS2", txpins[1], TxPrbs7);
    SERDES.DefineSequence("TX_Sequence2", txpins[1], SERDES_DISPARITY_NONE, 32);
    SERDES.AddDataset("TX_Sequence2", "TX_DS2"); 
    SERDES.EndSequence("TX_Sequence2");

    StringS1D txSequenceNames = SERDES.GetSequenceNames(txpins[0]);
    CHECK_EQUAL(1, txSequenceNames.GetSize());

    txSequenceNames = SERDES.GetSequenceNames(txpins[1]);
    CHECK_EQUAL(1, txSequenceNames.GetSize());

    // Start all sequences
    SERDES.Select("TX_Sequence1");
    SERDES.Select("TX_Sequence2");
    SERDES.Prepare();

    SERDES.Start("TX_Sequence1", false);
    TMResultM txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence1", TM_PASS);
    CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);

    SERDES.Start("TX_Sequence2", false);
    txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence2", TM_PASS);
    CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);

    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, true);

    // Stop single sequence
    SERDES.Stop("TX_Sequence1");

    // Stop single sequence suppose to force the lanes into HOME_KEEP_ALIVE mode
    SerdesStatusM txStatus;
    SerdesStatusM expStatusHome(SERDES_STATUS_HOME_KEEP_ALIVE);
    txStatus = SERDES.ReadStatus(txpins[0], expStatusHome);
    CHECK_EQUAL(expStatusHome, txStatus);
    SerdesStatusM expStatusRunning(SERDES_STATUS_RUNNING);
    txStatus = SERDES.ReadStatus(txpins[1], expStatusRunning);
    CHECK_EQUAL(expStatusRunning, txStatus);
   
    UnsignedM2D failData;

    // Start again
    SERDES.Start("TX_Sequence1", false);
    txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence1", TM_PASS);
    CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);

    // Stop all sequences
    SERDES.StopAll();

    // StopAll suppose to force all lanes into HOME_KEEP_ALIVE mode
    txStatus = SERDES.ReadStatus(txpins[0], expStatusHome);
    CHECK_EQUAL(expStatusHome, txStatus);
    txStatus = SERDES.ReadStatus(txpins[1], expStatusHome);
    CHECK_EQUAL(expStatusHome, txStatus);


    // Start all sequences again
    SERDES.Start("TX_Sequence1", false);
    txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence1", TM_PASS);
    CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);

    SERDES.Start("TX_Sequence2", false);
    txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence2", TM_PASS);
    CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);

    // Delete single sequence
    SERDES.DeleteSequence("TX_Sequence1");

    txSequenceNames = SERDES.GetSequenceNames(txpins[0]);
    CHECK_EQUAL(0, txSequenceNames.GetSize());

    // Delete single sequence suppose to force the lanes into HOME_KEEP_ALIVE mode
    txStatus = SERDES.ReadStatus(txpins[0], expStatusHome);
    CHECK_EQUAL(expStatusHome, txStatus);
    txStatus = SERDES.ReadStatus(txpins[1], expStatusRunning);
    CHECK_EQUAL(expStatusRunning, txStatus);

    // Define Sequence again
    SERDES.DefineSequence("TX_Sequence1", txpins[0], SERDES_DISPARITY_NONE, 32);
    SERDES.AddDataset("TX_Sequence1", "TX_DS1"); 
    SERDES.EndSequence("TX_Sequence1");

    // Start again
    SERDES.Select("TX_Sequence1");
    SERDES.Prepare();  
    SERDES.Start("TX_Sequence1", false);
    txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence1", TM_PASS);
    CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);

    // Delete all sequences
    SERDES.DeleteAllSequences();

    txSequenceNames = SERDES.GetSequenceNames(txpins[0]);
    CHECK_EQUAL(0, txSequenceNames.GetSize());
    txSequenceNames = SERDES.GetSequenceNames(txpins[1]);
    CHECK_EQUAL(0, txSequenceNames.GetSize());

    // Delete all sequences suppose to force all lanes into HOME_KEEP_ALIVE mode
    txStatus = SERDES.ReadStatus(txpins[0], expStatusHome);
    CHECK_EQUAL(expStatusHome, txStatus);
    txStatus = SERDES.ReadStatus(txpins[1], expStatusHome);
    CHECK_EQUAL(expStatusHome, txStatus);


    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms();


    // Cleanup
    SERDES.DeleteAllWaveforms();
    SERDES.Disconnect(AllPins, SERDES_DCL_TO_DUT);
}

void DoDataset(const PinML& allPins, bool mode32ch)
{ 
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Dataset settings               " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_DatasetTest");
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

    std::string setupName("PrbsBasicSetup_16ch");
    if (mode32ch)
        setupName = std::string("PrbsBasicSetup_32ch");
    UnitTestSetupObjects baseSetup (setupName.c_str());
    CHECK(baseSetup.Valid());

    PinML AllPins(allPins);
    CHECK(AllPins.Valid());

    PinML txpins(allPins);
    PinML pins(txpins);
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    CHECK(!allPinsRsrc.empty());

    SERDES.DeleteAllWaveforms();

    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);

    SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
    SERDES.SetVswing(txpins, VSWING_NORM);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);

    SerdesAlarmsM1D expAlarms(pins.GetNumPins(), SERDES_ALARM_NONE);
    SerdesAlarmsM1D initAlarms = SERDES.ReadAlarms(pins);
    CHECK_EQUAL(expAlarms, initAlarms);

    // Define Sequences
    DatasetStruct TxStruct("Drive", "", "", "COUNT 1024, RPT INF"); 
    UnsignedM1D TxSymbolData(1, 0x02AA02AA);
    StringS1D TxSymbolInstr (pins.GetNumPins(), "");
    SERDES.DefineDataset("TX_DS", txpins, TxStruct, TxSymbolData, TxSymbolInstr);
    SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_NONE, 16);
    SERDES.AddDataset("TX_Sequence", "TX_DS"); 
    SERDES.EndSequence("TX_Sequence");


    // Start Sequences        
    SERDES.Select("TX_Sequence");      
    SERDES.Prepare();

    SERDES.Start("TX_Sequence", false); 
    TMResultM txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS);

    // setup loopback after starting TX.  Tx setup could clear out prior settings.

    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, false);
     

    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "Dataset");
    }

    // End
    SERDES.DeleteAllWaveforms();
    SERDES.Disconnect(AllPins, SERDES_DCL_TO_DUT);
}

void DoWavelet(const PinML& allPins, bool mode32ch)
{ 
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Wavelet settings               " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_WaveletTest");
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

    std::string setupName("PrbsBasicSetup_16ch");
    if (mode32ch)
        setupName = std::string("PrbsBasicSetup_32ch");
    UnitTestSetupObjects baseSetup (setupName.c_str());
    CHECK(baseSetup.Valid());

    PinML AllPins(allPins);
    CHECK(AllPins.Valid());

    PinML txpins(allPins);
    PinML pins(txpins);
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    CHECK(!allPinsRsrc.empty());

    SERDES.DeleteAllWaveforms();

    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);

    SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
    SERDES.SetVswing(txpins, VSWING_NORM);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);

    SerdesAlarmsM1D expAlarms(pins.GetNumPins(), SERDES_ALARM_NONE);
    SerdesAlarmsM1D initAlarms = SERDES.ReadAlarms(pins);
    CHECK_EQUAL(expAlarms, initAlarms);

    // Define Sequences
    UnsignedM1D userData(1024, 0x02AA02AA);
    SERDES.DefineSendWaveform("TX_Waveform", txpins, userData);
    SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_NONE, 16);
    SERDES.AddWavelet("TX_Sequence", "TX_Waveform", "RPT INF");
    SERDES.EndSequence("TX_Sequence");

    // Start Sequences        
    SERDES.Select("TX_Sequence");      
    SERDES.Prepare();

    SERDES.Start("TX_Sequence", false); 
    TMResultM txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS);

    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, false);
     
    // Check Result
    SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(pins);
    CHECK_EQUAL(expAlarms, tstAlarms);
    CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);
    
    // End
    SERDES.DeleteAllWaveforms();
    SERDES.Disconnect(AllPins, SERDES_DCL_TO_DUT);
}

namespace { // Fanout functions
    enum FanOutMode {
        FanOutMode_X1,
        FanOutMode_X2,
        FanOutMode_X4,
        FanOutMode_X8
    };


    static void doFanoutTest(const PinML &testTxPins1, const PinML &testTxPins2, 
                             const UnsignedS2D &symbolData1, const UnsignedS2D &symbolData2, FanOutMode fanOutMode)
    {
        IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

        PinML txpins = "Fanout_TXp";
        PinML pins(txpins);
        Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
        CHECK(!allPinsRsrc.empty());

        SERDES.DeleteAllWaveforms();

        SERDES.Connect("Fanout_All", SERDES_DCL_TO_DUT);

        //TODO: fix hard coded values
        double dataRate = 0.0;
        switch(fanOutMode){
            case FanOutMode_X1:
                dataRate = 1200.0;
                break;
            case FanOutMode_X2:
                dataRate = 3100.0;
                break;
            case FanOutMode_X4:
                dataRate = 6300.0;
                break;
            case FanOutMode_X8:
                dataRate = 9000.0;
                break;
        }

        setupLaneCompensation(txpins, VSWING_NORM, dataRate);


        TIME.Wait(0.005);
        SerdesAlarmsM1D expAlarms(pins.GetNumPins(), SERDES_ALARM_NONE);
        SerdesAlarmsM1D initAlarms = SERDES.ReadAlarms(pins);
        CHECK_EQUAL(expAlarms, initAlarms);

        // Define Sequences
        StringS1D SymbolInstr1 (testTxPins1.GetNumPins(), "");
        
        DatasetStruct TxStruct1("Drive", "", "", "COUNT 128, RPT INF"); 
        SERDES.DefineDataset("TX_DS1", testTxPins1, TxStruct1, symbolData1, SymbolInstr1);
        SERDES.DefineSequence("TX_Sequence1", testTxPins1, SERDES_DISPARITY_NONE, 20);
        SERDES.AddDataset("TX_Sequence1", "TX_DS1"); 
        SERDES.EndSequence("TX_Sequence1");

        StringS1D SymbolInstr2 (testTxPins2.GetNumPins(), "");

        DatasetStruct TxStruct2("Drive", "", "", "COUNT 128, RPT INF"); 
        SERDES.DefineDataset("TX_DS2", testTxPins2, TxStruct2, symbolData2, SymbolInstr2);
        SERDES.DefineSequence("TX_Sequence2", testTxPins2, SERDES_DISPARITY_NONE, 20);
        SERDES.AddDataset("TX_Sequence2", "TX_DS2"); 
        SERDES.EndSequence("TX_Sequence2");

        // Start Sequences        
        SERDES.Select("TX_Sequence1");
        SERDES.Select("TX_Sequence2");      
        SERDES.Prepare();

        // EyeMeasure setup
        FloatM1D timeData(2, 0.40);
        timeData.SetValue(1, 0.60);
        FloatM1D levelData(2, 0.0);

        // Test_1: Start Tx on primary channels and compare on primary & non-primary channels
        // starting TX on primary channels
        std::cout << "Test_1: Start Tx on PRIMARY channels" << std::endl;
        SERDES.Start("TX_Sequence1", false); 
        TMResultM txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence1", TM_PASS);
        CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);
        SerdesStatusM1D expReadStatus(testTxPins1.GetNumPins(), SERDES_STATUS_RUNNING);
        SerdesStatusM1D txReadStatus = SERDES.ReadStatus(testTxPins1, expReadStatus);
        CHECK_EQUAL(expReadStatus, txReadStatus);
        CheckReadStatus (testTxPins1, txReadStatus, expReadStatus);

        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", "TX_Sequence1");
        }
        SERDES.Stop("TX_Sequence1");     

        if (fanOutMode != FanOutMode_X1) {
            // Test_2: Start Tx on non-primary channels and compare on primary & non-primary channels

            // starting TX on non-primary channels
            std::cout << "Test_2: Start Tx on non-PRIMARY channels" << std::endl;
            SERDES.Start("TX_Sequence2", false); 
            TMResultM txWaitStatus2 = SERDES.WaitForSequenceResult("TX_Sequence2", TM_PASS);
            CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus2);
            SerdesStatusM1D expReadStatus(testTxPins2.GetNumPins(), SERDES_STATUS_RUNNING);
            SerdesStatusM1D txReadStatus = SERDES.ReadStatus(testTxPins2, expReadStatus);
            CHECK_EQUAL(expReadStatus, txReadStatus);
            CheckReadStatus (testTxPins2, txReadStatus, expReadStatus);
            SERDES.Stop("TX_Sequence2");     

        }
        // End
        SERDES.DeleteAllWaveforms();
        SERDES.SetVswing(txpins, VSWING_NORM);
        SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
        SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
        SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
        SERDES.Disconnect("Fanout_All", SERDES_DCL_TO_DUT);
    }
}

void DoFanoutX1Mode()
{
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Fanout X1Mode mappings          " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_FanoutTest");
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
    UnitTestSetupObjects baseSetup ("FanOutX1ModeSetup");
    CHECK(baseSetup.Valid());

    PinML testTxPins1 = "Pin_T2p + Pin_T3p + Pin_T6p + Pin_T11p + Pin_T12p + Pin_T18p + Pin_T23p + Pin_T29p + Pin_T31p";

    // dummy values so that we can use doFanoutTest()
    PinML testTxPins2 = "Pin_T2p + Pin_T3p + Pin_T6p + Pin_T11p + Pin_T12p + Pin_T18p + Pin_T23p + Pin_T29p + Pin_T31p";
    // dummy values so that we can use doFanoutTest()  

    // Define UserPattern
    UnsignedS2D SymbolData1(testTxPins1.GetNumPins(), 1);
    SymbolData1[0][0] = 0x5197a; // Tx2
    SymbolData1[1][0] = 0x5298a; // Tx3
    SymbolData1[2][0] = 0x5399a; // Tx6
    SymbolData1[3][0] = 0x549aa; // Tx11
    SymbolData1[4][0] = 0x559ba; // Tx12
    SymbolData1[5][0] = 0x569ca; // Tx18
    SymbolData1[6][0] = 0x579da; // Tx23
    SymbolData1[7][0] = 0x589ea; // Tx29
    SymbolData1[8][0] = 0x529ec; // Tx31

    // dummy values so that we can use doFanoutTest()  
    UnsignedS2D SymbolData2(testTxPins2.GetNumPins(), 1);
    SymbolData2[0][0] = 0x5197a; // Tx2
    SymbolData2[1][0] = 0x5298a; // Tx3
    SymbolData2[2][0] = 0x5399a; // Tx6
    SymbolData2[3][0] = 0x549aa; // Tx11
    SymbolData2[4][0] = 0x559ba; // Tx12
    SymbolData2[5][0] = 0x569ca; // Tx18
    SymbolData2[6][0] = 0x579da; // Tx23
    SymbolData2[7][0] = 0x589ea; // Tx29
    SymbolData2[8][0] = 0x529ec; // Tx31
    // dummy values so that we can use doFanoutTest()  

    doFanoutTest(testTxPins1, testTxPins2, SymbolData1, SymbolData2, FanOutMode_X1);
}

void DoFanoutX2Mode()
{
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Fanout X2Mode mappings          " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_FanoutTest");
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

    UnitTestSetupObjects baseSetup ("FanOutX2ModeSetup");
    CHECK(baseSetup.Valid());

    PinML testTxPins1  = "Pin_T2p + Pin_T9p + Pin_T21p + Pin_T26p"; // primary channels of each group
    PinML testTxPins2  = "Pin_T7p + Pin_T12p + Pin_T20p + Pin_T27p"; // non-primary channels of each group

    // Define UserPattern
    UnsignedS2D SymbolData1(testTxPins1.GetNumPins(), 1);
    SymbolData1[0][0] = 0x5197a; // Tx2  (e9a5985e)
    SymbolData1[1][0] = 0x5298a; // Tx9  (19a59451)
    SymbolData1[2][0] = 0x5399a; // Tx21 (99a59c59)
    SymbolData1[3][0] = 0x549aa; // Tx26 (59a59255)
    
    UnsignedS2D SymbolData2(testTxPins2.GetNumPins(), 1);
    SymbolData2[0][0] = 0x61955; // Tx6 
    SymbolData2[1][0] = 0x6296b; // Tx11
    SymbolData2[2][0] = 0x637c8; // Tx24
    SymbolData2[3][0] = 0x646cc; // Tx28

    doFanoutTest(testTxPins1, testTxPins2, SymbolData1, SymbolData2, FanOutMode_X2);
}

void DoFanoutX4Mode()
{
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Fanout X4Mode mappings          " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_FanoutTest");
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

    UnitTestSetupObjects baseSetup ("FanOutX4ModeSetup");
    CHECK(baseSetup.Valid());

    PinML testTxPins1  = "Pin_T2p + Pin_T3p + Pin_T17p + Pin_T21p"; // primary channels of each group
    PinML testTxPins2  = "Pin_T9p + Pin_T15p + Pin_T25p + Pin_T26p"; // non-primary channels of each group 

    // Define UserPattern
    UnsignedS2D SymbolData1(testTxPins1.GetNumPins(), 1);
    SymbolData1[0][0] = 0x5197a; // Tx2
    SymbolData1[1][0] = 0x5298b; // Tx3
    SymbolData1[2][0] = 0x5399a; // Tx17
    SymbolData1[3][0] = 0x549aa; // Tx21

    UnsignedS2D SymbolData2(testTxPins2.GetNumPins(), 1);
    SymbolData2[0][0] = 0x61955; // Tx6 
    SymbolData2[1][0] = 0x6325b; // Tx11
    SymbolData2[2][0] = 0x6987c; // Tx24
    SymbolData2[3][0] = 0x6486f; // Tx28

    doFanoutTest(testTxPins1, testTxPins2, SymbolData1, SymbolData2, FanOutMode_X4);
}

void DoFanoutX8Mode()
{
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Fanout X8Mode mappings          " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_FanoutTest");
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

    UnitTestSetupObjects baseSetup ("FanOutX8ModeSetup");
    CHECK(baseSetup.Valid());

    PinML testTxPins1  = "Pin_T2p + Pin_T3p"; // primary channels of each group
    PinML testTxPins2  = "Pin_T23p + Pin_T9p"; // non-primary channels of each group

    // Define UserPattern
    UnsignedS2D SymbolData1(testTxPins1.GetNumPins(), 1);
    SymbolData1[0][0] = 0x5197a; // Tx2
    SymbolData1[1][0] = 0x5298a; // Tx3

    UnsignedS2D SymbolData2(testTxPins2.GetNumPins(), 1);
    SymbolData2[0][0] = 0x692bb; // Tx2
    SymbolData2[1][0] = 0x6000c; // Tx3

    doFanoutTest(testTxPins1, testTxPins2, SymbolData1, SymbolData2, FanOutMode_X8);
}

void TestAPIsDefAdapter(const PinML& tx_pins, const PinML& allTXp, const PinML& allTXn, bool mode32ch)
{
    OpVar op_var = OpVar::Find("EnableAPITests");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << "TestAPIsDefAdapter is bypassed" << endl;
            return;
        }
    }

    DoOnLoadTest(tx_pins, mode32ch);
    DoHWRegAccess(tx_pins);
    DoDataRate(tx_pins);
    DoDataRateCont(tx_pins);
    DoVswing(allTXp, mode32ch);
    DoVcomVswing(tx_pins, allTXp, allTXn, mode32ch);
    DoEmphasis(allTXp, mode32ch);
    DoSequence(tx_pins, mode32ch);
    DoDataset(tx_pins, mode32ch);
    DoWavelet(tx_pins, mode32ch);
}

void TestApIsJitterAdapter(const PinML& tx_pins, bool mode32ch)
{
    OpVar op_var = OpVar::Find("EnableAPITests");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << "TestApIsJitterAdapter is bypassed" << endl;
            return;
        }
    }

    DoJitterAPIs(tx_pins, mode32ch);
    DoDriveOffset(tx_pins, mode32ch);

}



void TestApIsFanoutAdapter()
{
    OpVar op_var = OpVar::Find("EnableAPITests");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << "TestApIsFanoutAdapter is bypassed" << endl;
            return;
        }
    }

    DoFanoutX1Mode();
    DoFanoutX2Mode();
    DoFanoutX4Mode();
    DoFanoutX8Mode();
}


void MeasDataRateTT (int type, PinM TxPin)
{


    TMResultM test_result = TM_PASS;
    std::cout << "ModifyDataRateTT" << std::endl;

    SERDES.Connect (TxPin, SERDES_DCL_TO_DUT);
    Axis axis_data_rate = Axis::Find("Axis_DataRate"); if (axis_data_rate.Valid() == false) { std::cout << "Axis_DataRate object is not found" << std::endl; return; }
    Search walk_data_rate;
    walk_data_rate.SetAxis(axis_data_rate);   

    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;
    UnsignedM failCount;
    UnsignedM simFailCount;

    std::vector<int> freqValues = { 1900, 2500, 1900, 2500, 2500, 1900, 1900, 1900, 1600 };

    for (std::vector<int>::iterator viter = freqValues.begin(); viter != freqValues.end(); ++viter) {
        int step = *viter;
        walk_data_rate.ExecuteStep(step);
        TIME.StartTimer();
        SERDES.ReadCounter(TxPin, SERDES_FAIL_COUNTER, failCount, simFailCount);  // to flush our the data rate change
        double time = TIME.StopTimer();
        FloatM dataRateM = axis_data_rate.GetValue(step);
        double data_rate_value = double(dataRateM[first_active_site]);
        std::cout << "type = " << type << " step = " << step << " data-rate (Mbps): " << data_rate_value / 1000000 << ", test-time (ms): " << time * 1000 << std::endl;
    }
    
    walk_data_rate.Restore(false);
    SERDES.Disconnect (TxPin, SERDES_DCL_TO_DUT);
}




TEST(DataRateChangeTime)

{
    bool doSpeedCheck = true;

    OpVar op_var = OpVar::Find("EnableDataRateSpeedCheck");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << "MeasDataRateTT is bypassed" << endl;
            doSpeedCheck = false;
        }
    }



    int type = 9;

    {
        Loadboard* lb = (Loadboard *)TR_FindSymbol("Adapt_DefaultTxRx", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("Adapt_DefaultTxRx") );
            cout << " Set AdapterBoard Adapt_DefaultTxRx" << endl;

            type=9;
            Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());
            bool containsComboFw = rMngr.containsComboFirmware();
            std::cout << "###### Switching frimware, containsComboFw = " << containsComboFw << std::endl;
        }

        UnitTestSetupObjects baseSetup ("BasicTest", "PatSetup");
        CHECK(baseSetup.Valid());

        PinM pins("port2_T1n");
        std::cout << "Modify data rate in RXTX mode" << std::endl;
        MeasDataRateTT(type, pins);
        MeasDataRateTT(type, pins);
        MeasDataRateTT(type, pins);
        
    }


    {
        Loadboard* lb = (Loadboard *)TR_FindSymbol("Adapt_DefaultTx32", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("Adapt_DefaultTx32") );
            cout << " Set AdapterBoard Adapt_DefaultTx32" << endl;
            type++;

            Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());
            bool containsComboFw = rMngr.containsComboFirmware();
            std::cout << "###### Switching frimware, containsComboFw = " << containsComboFw << std::endl;

        }

        std::cout << "Test APIs for TX only 32ch mode" << std::endl;
        PinML tx_pins("All_TX");
        PinML txPPins("All_TXp");
        PinML txNPins("All_TXn");
        TestAPIsDefAdapter(tx_pins, txPPins, txNPins, true);

        if (doSpeedCheck) {
            UnitTestSetupObjects baseSetup ("BasicTest", "PatSetup");
            CHECK(baseSetup.Valid());
            
            
            PinM pins("port2_T1n");
            std::cout << "Modify data rate in 32ch mode" << std::endl;
            
            MeasDataRateTT(type, pins);
            MeasDataRateTT(type, pins);
            MeasDataRateTT(type, pins);
        }
        
    }

    {
        Loadboard* lb = (Loadboard *)TR_FindSymbol("Adapt_DefaultTx16", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("Adapt_DefaultTx16") );
            cout << " Set AdapterBoard Adapt_DefaultTx16" << endl;
            type++;

            Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());
            bool containsComboFw = rMngr.containsComboFirmware();
            std::cout << "###### Switching frimware, containsComboFw = " << containsComboFw << std::endl;

        }


        std::cout << "Test APIs for TX only 16ch mode" << std::endl;
        PinML tx_pins("port1_TX");
        PinML txPPins("port1_TXp");
        PinML txNPins("port1_TXn");
        TestAPIsDefAdapter(tx_pins, txPPins, txNPins, false);

        if (doSpeedCheck) {

            UnitTestSetupObjects baseSetup ("BasicTest", "PatSetup");
            CHECK(baseSetup.Valid());

            std::cout << "Modify data rate in 16ch mode" << std::endl;
            PinM pins("port1_T1p");
            MeasDataRateTT(type, pins);
            MeasDataRateTT(type, pins);
            MeasDataRateTT(type, pins);
        }
        
    }

    {
        Loadboard* lb = (Loadboard *)TR_FindSymbol("Adapt_DefaultTxRx", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("Adapt_DefaultTxRx") );
            cout << " Set AdapterBoard Adapt_DefaultTxRx" << endl;
            type=9;

            Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());
            bool containsComboFw = rMngr.containsComboFirmware();
            std::cout << "###### Switching frimware, containsComboFw = " << containsComboFw << std::endl;

        }

        UnitTestSetupObjects baseSetup ("BasicTest", "PatSetup");
        CHECK(baseSetup.Valid());
        
        if (doSpeedCheck) {
            PinM pins("port2_T3p");
            std::cout << "Modify data rate in RXTX mode" << std::endl;
            MeasDataRateTT(type, pins);
            MeasDataRateTT(type, pins);
            MeasDataRateTT(type, pins);
        }
        
    }

    {
        Loadboard* lb = (Loadboard *)TR_FindSymbol("JitterTestRxTxLB", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("JitterTestRxTxLB") );
            cout << " Set AdapterBoard JitterTestRxTxLB" << endl;
            type++;

            Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());
            bool containsComboFw = rMngr.containsComboFirmware();
            std::cout << "###### Switching frimware, containsComboFw = " << containsComboFw << std::endl;

        }


        // TXRX groups first 16 channels
        PinML pins("AllGroup_TXp_12_34");

        // test jitter APIs 16ch TX only
        TestApIsJitterAdapter(pins, false);


        
        std::cout << "Modify data rate in TxRx mode using adaoterboard JitterTestRxTxLB" << std::endl;

        if (doSpeedCheck) {

            UnitTestSetupObjects baseSetup ("BasicTest");
            CHECK(baseSetup.Valid());

            PinM pins("Pin1_1A_2D_TX_P");
            MeasDataRateTT(type, pins);
            MeasDataRateTT(type, pins);
            MeasDataRateTT(type, pins);
        }
        
    }


    {
        Loadboard* lb = (Loadboard *)TR_FindSymbol("JitterTestLBTX16", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("JitterTestLBTX16") );
            cout << " Set AdapterBoard JitterTestLBTX16" << endl;
            type++;

            Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());
            bool containsComboFw = rMngr.containsComboFirmware();
            std::cout << "###### Switching frimware, containsComboFw = " << containsComboFw << std::endl;

        }


        // TX groups first 16 channels
        PinML pins("AllGroup_TXp_12_34");

        // test jitter APIs 16ch TX only
        TestApIsJitterAdapter(pins, false);


        
        std::cout << "Modify data rate in 16ch mode using adaoterboard JitterTestLBTX16" << std::endl;

        if (doSpeedCheck) {

            UnitTestSetupObjects baseSetup ("BasicTest");
            CHECK(baseSetup.Valid());

            PinM pins("Pin1_1A_2D_TX_P");
            MeasDataRateTT(type, pins);
            MeasDataRateTT(type, pins);
            MeasDataRateTT(type, pins);
        }
        
    }

    {
        Loadboard* lb = (Loadboard *)TR_FindSymbol("JitterTestLBTX32", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("JitterTestLBTX32") );
            cout << " Set AdapterBoard JitterTestLBTX32" << endl;
            type++;

            Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());
            bool containsComboFw = rMngr.containsComboFirmware();
            std::cout << "###### Switching frimware, containsComboFw = " << containsComboFw << std::endl;

        }

        // TX groups 32 channels
        PinML pins("AllGroup_TXp");

        // test jitter APIs 32ch TX only
        TestApIsJitterAdapter(pins, true);

        std::cout << "Modify data rate in 32ch mode using adaoterboard JitterTestLBTX32" << std::endl;

        if (doSpeedCheck) {

            //            setupName = std::string("GroupPrbsBasicSetup_32ch");

            UnitTestSetupObjects baseSetup ("BasicTest");
            CHECK(baseSetup.Valid());

            PinM pins("Pin16_7D_8D_TX_P");
            MeasDataRateTT(type, pins);
            MeasDataRateTT(type, pins);
            MeasDataRateTT(type, pins);
        }
        
    }


    {
        Loadboard* lb = (Loadboard *)TR_FindSymbol("fanout_lb_TX32", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("fanout_lb_TX32") );
            cout << " Set AdapterBoard fanout_lb_TX32" << endl;
            type++;

            Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());
            bool containsComboFw = rMngr.containsComboFirmware();
            std::cout << "###### Switching frimware, containsComboFw = " << containsComboFw << std::endl;

        }


        std::cout << "Test Fanout APIs for TX only 32ch mode using adaoterboard fanout_lb_TX32" << std::endl;
        TestApIsFanoutAdapter();

        std::cout << "Modify data rate in 32ch mode" << std::endl;

        if (doSpeedCheck) {
            UnitTestSetupObjects baseSetup ("BasicTest");
            CHECK(baseSetup.Valid());


            PinM pins("Pin_T31p");
            MeasDataRateTT(type, pins);
            MeasDataRateTT(type, pins);
            MeasDataRateTT(type, pins);
        }
        
    }


    {
        // switch firmware back to rev9
        Loadboard* lb = (Loadboard *)TR_FindSymbol("Adapt_DefaultTxRx", EV_LOADBOARD);
        CHECK(lb != NULL);

        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("Adapt_DefaultTxRx") );
            cout << " Set AdapterBoard Adapt_DefaultTxRx" << endl;
            type=9;

            Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());
            bool containsComboFw = rMngr.containsComboFirmware();
            std::cout << "###### Switching frimware, containsComboFw = " << containsComboFw << std::endl;

        }

    }
}











