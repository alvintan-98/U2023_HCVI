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

    static bool IsExtendTest () {
        bool isExtend = false;
        OpVar op_var = OpVar::Find("En_ExtendTest");
        if (op_var.Valid())
            isExtend = op_var.GetContent().GetBoolValue()[ActiveSites.Begin().GetValue()];
        return isExtend; 
    }

    static double getDecimationLSB (double dataRate)
    {
        int dataRatio = 0;
        if      ((dataRate) > 6.400e9) dataRatio =  1;
        else if ((dataRate) > 3.200e9) dataRatio =  2;
        else if ((dataRate) > 1.600e9) dataRatio =  4;
        else if ((dataRate) > 0.800e9) dataRatio =  8;
        else                           dataRatio = 16;

        return (1 / (double)dataRate) / dataRatio;
    }

    inline unsigned int encodeDAC(double dac_value, double dac_lsb) {
        return (round(dac_value / dac_lsb));
    }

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
            std::cout << "PHX_MAINSTREET found!!! for slot = " << slot << std::endl;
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
//            if (mInstr) {
//                std::cout << "getConnectCheckFingerBoard() mInstr->getHwInterface().getProvider().getSlotId()/32 = " << mInstr->getHwInterface().getProvider().getSlotId()/32 << std::endl;
//                std::cout << "slot/32 = " << slot/32 << std::endl;
//            } else
//                std::cout << "getConnectCheckFingerBoard() mInstr is NULL " << std::endl; 
            if (mInstr &&
                (mInstr->getHwInterface().getProvider().getSlotId()/32 == slot/32)) {
                std::stringstream sName;
                sName<<"Slot"<<slot%32;
                Core::InstrumentModule *fbMod(mInstr->findModule("Finger"+sName.str()));
                std::cout << "fbMod = " << fbMod << std::endl;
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
                if (mInstr) {
                    std::cout << "Slot = " << slot << " mInstr->getHwInterface().getProvider().getSlotId() = " << mInstr->getHwInterface().getProvider().getSlotId() << std::endl;
                    std::cout << "Slot/32 = " << slot/32 << " mInstr->getHwInterface().getProvider().getSlotId()/32 = " << mInstr->getHwInterface().getProvider().getSlotId()/32 << std::endl;
                }

                if (mInstr &&
                    (mInstr->getHwInterface().getProvider().getSlotId()/32 == slot/32)) {
                    std::stringstream sName;
                    sName<<"Slot"<<slot%32;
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
    void setupLaneCompensation(PinML txppins, PinML rxppins, double vswing, double dataRateMhz, bool debug=false)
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

        // RX equalization

        utl_IPinMLIter ipinRxItr;
        utl_IPinML iPinsRx = UTL_GetInternalPinML(rxppins);

        FloatM1D dcGainM1D(rxppins.GetNumPins(), HELIOS_EQUALIZATION_DCGAIN_DEFAULT);
        FloatM1D equalizationM1D(rxppins.GetNumPins(), HELIOS_EQUALIZATION_DEFAULT);

        utl_IRWFloatM1DIter dcGainM1DIter(dcGainM1D, ipinRxItr);
        utl_IRWFloatM1DIter equalizationM1DIter(equalizationM1D, ipinRxItr);
        
        for (ipinRxItr = iPinsRx.Begin(); !ipinRxItr.End(); ++ipinRxItr) {

            Core::Resource rsrcPin(ipinRxItr->GetTesterBusResourceItem());
            int chan = rsrcPin.getInstrRelativeId()%32;

            *dcGainM1DIter = chanEmphEqualiz[chan].dcgain * stepDcGain + 1.0;
            *equalizationM1DIter = chanEmphEqualiz[chan].equalization * stepEqualiz;

        }

        SERDES.SetEqualization(rxppins, equalizationM1D, dcGainM1D);   // Equalization & gain

        if(debug) {

            FloatM1D dbgDcGainM1D(rxppins.GetNumPins(), 0.0);
            FloatM1D dbgEqualizationM1D = SERDES.GetEqualization(rxppins, dbgDcGainM1D);
    
            utl_IRWFloatM1DIter dbgDcGainM1DIter(dbgDcGainM1D, ipinRxItr);
            utl_IRWFloatM1DIter dbgEqualizationM1DIter(dbgEqualizationM1D, ipinRxItr);
    
    
            for (ipinRxItr = iPinsRx.Begin(); !ipinRxItr.End(); ++ipinRxItr) {
    
                Core::Resource rsrcPin(ipinRxItr->GetTesterBusResourceItem());
                int chan = rsrcPin.getInstrRelativeId()%32;
    
    
                std::cout << " SET: lane= " << chan
                        << " data rate(Mhz) = " << dataRateMhz
                        << " dcgain " << *dcGainM1DIter 
                        << " equaliz " << *equalizationM1DIter 
                        << std::endl; 
    
    
                std::cout << "READ: lane= " << chan
                        << " data rate(Mhz) = " << dataRateMhz
                        << " dcgain " << *dbgDcGainM1DIter 
                        << " equaliz " << *dbgEqualizationM1DIter 
                        << std::endl << std::endl; 
    
            }
        }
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

namespace { // Print funcitons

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

    static void PrintUnsignedM2D (PinML pins, const UnsignedM2D& Values, std::string  header = "", bool dlog= false,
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
                    std::cout << std::dec << std::endl;
                }
    }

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

namespace { // EyeMeasure functions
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

    static void PrintEyeMeasureResultWithStatus (PinML pins, const UnsignedM2D& Values, SerdesStatusM1D& Status, std::string header = "")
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


    static bool ValidateEyeMeasureResult (PinML pins, const UnsignedM2D& Values, ValidateEyeMeasMode validateMode = ValidateEyeMeasMode_FirstOrSecondPass)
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

    static bool Validate6PointEyeMeasureResult (PinML pins, UnsignedM2D& Values)
    {
        int numPoints = Values.GetSize(1);
        int numPins = Values.GetSize(2);
        std::cout << "Validate6PointEyeMeasureResult() numPins = " << numPins << " numPoints = " << numPoints << " GetNumPins() = " << pins.GetNumPins() << std::endl;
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
                    if ( ( (Values[(*siter)][pinIndex][0] > 0) && (Values[(*siter)][pinIndex][1] > 0) ) ||
                         (Values[(*siter)][pinIndex][2] == 0) || (Values[(*siter)][pinIndex][3] == 0) ||
                         (Values[(*siter)][pinIndex][4] == 0) || (Values[(*siter)][pinIndex][5] == 0) ) {
                         return false;
                    }
                }
            }       
        }
        return true;
    }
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
    static void CheckDefaultValues(const PinML &pins, const PinML &txpins, const PinML &rxpins)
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
        SITE firstSite = ActiveSites.Begin().GetValue();        
        RunTime.SetActiveSites((SITE)(firstSite+2)); // SITE_3 = 8 Lanes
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
                reg.dmaRead(HELIOS::SV3D::RX_CMP_THRESV,  rdArr);
                bool checkResult = checkEqualRdArr(expVod, segLanes, rdArr);
                CHECK_EQUAL(true, checkResult);
                if (!checkResult) {
                    std::stringstream ss;
                    ss << segLaneItr.getRegisterBus().getName() << "-Vod(ExpVal=" << expVod << ")";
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
                reg.dmaRead(HELIOS::SV3D::RX_EQ_CTRL, rdArr2); // Equalization is a byte register, read into a 4 word array.
                for(int i(0); i<rdArr.size(); ++i)
                    rdArr[i] = ((unsigned char*)rdArr2.getBuffer())[i];
                bool checkResult = checkEqualRdArr_ByteRegister(expEqual, segLanes, rdArr);
                CHECK_EQUAL(true, checkResult);
                if (!checkResult) {
                    std::stringstream ss;
                    ss << segLaneItr.getRegisterBus().getName() << "-Equalization(ExpVal=" << expEqual << ")";
                    printRdArr(ss.str().c_str(), rdArr);            
                }
            }

            {
                reg.dmaRead(HELIOS::SV3D::RX_EQ_DCGAIN, rdArr2); // Equalization DCGain is a byte register, read into a 4 word array.
                for(int i(0); i<rdArr.size(); ++i)
                    rdArr[i] = ((unsigned char*)rdArr2.getBuffer())[i];
                bool checkResult = checkEqualRdArr_ByteRegister(expEqualDCGain, segLanes, rdArr);
                CHECK_EQUAL(true, checkResult);
                if (!checkResult) {
                    std::stringstream ss;
                    ss << segLaneItr.getRegisterBus().getName() << "-EqualizationDCGain(ExpVal=" << expEqualDCGain << ")";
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

TEST(OnLoadTest)
{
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
    PinML All_TX ("All_TX");
    PinML All_RX ("All_RX");
    PinML pins("AllPins");

    CHECK(All_TX.Valid());
    CHECK(All_RX.Valid());
    CHECK(pins.Valid());

    TMResultM test_result = TM_NOTEST;
    TMResultM local_result = TM_NOTEST;

    DLOG.Text("Verify Default Values ...");
    CheckDefaultValues(pins, All_TX, All_RX);

    DLOG.Text("Change Default Values ...");
    {
        PinML txPinGroup1("port1_T2p + port2_T1p");
        CHECK(txPinGroup1.Valid());
        PinML rxPinGroup1("port1_R2p + port2_R1p");
        CHECK(rxPinGroup1.Valid());

        SERDES.SetVswing(txPinGroup1, 0.2);
        SERDES.SetVcom(txPinGroup1, 0.4);
        SERDES.SetVod(rxPinGroup1, 0.33);
        SERDES.SetEmphasis(txPinGroup1, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), 0.555);
        SERDES.SetEmphasis(txPinGroup1, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), -0.625);
        SERDES.SetEmphasis(txPinGroup1, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), 0.75);
        SERDES.SetEqualization(rxPinGroup1, 0.25, 1.35);
        SERDES.SetJitterMode(txPinGroup1, SERDES_JT_MODE_ON);
        SERDES.SetJitterAmplitude(txPinGroup1, 0.7);
        SERDES.SetJitterFrequency(txPinGroup1, 2000.0e3);
        SERDES.SetRandomJitterAmplitude(txPinGroup1, 0.5);
        SERDES.Connect(txPinGroup1, SerdesConnectPathS(SERDES_DCL_TO_DUT));
        SERDES.SetDriveMode(txPinGroup1, SERDES_DRV_MODE_HIGH);
        SERDES.SetCommonMode(txPinGroup1, SERDES_COM_MODE_ON);
        SERDES.SetCompareMode(rxPinGroup1, SERDES_CMP_MODE_OFF);
    }

    DLOG.Text("Call SERDES.Initialize() ...");
    SERDES.Initialize(pins);

    DLOG.Text("Verify Default Values again ...");
    CheckDefaultValues(pins, All_TX, All_RX);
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
        { 0, "port1_T1p.site4", "500.0Mbps",  0x000000012a05f200ULL },   // ivalue:  5,000,000,000 - fvalue:  500.0 MHz
        { 0, "port2_T1p.site4", "500.0Mbps",  0x000000012a05f200ULL },   // ivalue:  5,000,000,000 - fvalue:  500.0 MHz
        { 0, "port1_T1p.site5", "500.0Mbps",  0x000000012a05f200ULL },   // ivalue:  5,000,000,000 - fvalue:  500.0 MHz
        { 0, "port2_T1p.site5", "500.0Mbps",  0x000000012a05f200ULL },   // ivalue:  5,000,000,000 - fvalue:  500.0 MHz
        { 0, "port1_T1p.site6", "500.0Mbps",  0x000000012a05f200ULL },   // ivalue:  5,000,000,000 - fvalue:  500.0 MHz
        { 0, "port2_T1p.site6", "500.0Mbps",  0x000000012a05f200ULL },   // ivalue:  5,000,000,000 - fvalue:  500.0 MHz
        { 1, "port1_T1p.site1", "2.3456Gbps", 0x0000000576162800ULL },   // ivalue: 23,456,000,000 - fvalue: 2345.6 MHz
        { 1, "port2_T1p.site1", "2.3456Gbps", 0x0000000576162800ULL },   // ivalue: 23,456,000,000 - fvalue: 2345.6 MHz
        { 1, "port1_T1p.site2", "2.3456Gbps", 0x0000000576162800ULL },   // ivalue: 23,456,000,000 - fvalue: 2345.6 MHz
        { 1, "port2_T1p.site2", "2.3456Gbps", 0x0000000576162800ULL },   // ivalue: 23,456,000,000 - fvalue: 2345.6 MHz
        { 1, "port1_T1p.site3", "2.3456Gbps", 0x0000000576162800ULL },   // ivalue: 23,456,000,000 - fvalue: 2345.6 MHz
        { 1, "port2_T1p.site3", "2.3456Gbps", 0x0000000576162800ULL },   // ivalue: 23,456,000,000 - fvalue: 2345.6 MHz
        { 1, "port1_T1p.site4", "2.3456Gbps", 0x0000000576162800ULL },   // ivalue: 23,456,000,000 - fvalue: 2345.6 MHz
        { 1, "port2_T1p.site4", "2.3456Gbps", 0x0000000576162800ULL },   // ivalue: 23,456,000,000 - fvalue: 2345.6 MHz
        { 1, "port1_T1p.site5", "2.3456Gbps", 0x0000000576162800ULL },   // ivalue: 23,456,000,000 - fvalue: 2345.6 MHz
        { 1, "port2_T1p.site5", "2.3456Gbps", 0x0000000576162800ULL },   // ivalue: 23,456,000,000 - fvalue: 2345.6 MHz
        { 1, "port1_T1p.site6", "2.3456Gbps", 0x0000000576162800ULL },   // ivalue: 23,456,000,000 - fvalue: 2345.6 MHz
        { 1, "port2_T1p.site6", "2.3456Gbps", 0x0000000576162800ULL },   // ivalue: 23,456,000,000 - fvalue: 2345.6 MHz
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

TEST(DataRate)
{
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

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    UnitTestSetupObjects setup_object1 ("PSetup1");
    CHECK(setup_object1.Valid());
    UTL::PatternSetup psetup1 ("PSetup1");
    CHECK(psetup1.Valid());

    PinML All_TX("All_TX");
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

TEST(DataRateCont)
{ 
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

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    // Establish a new PatternSetup ("Psetup2") with new data rate values 
    UnitTestSetupObjects setup_object2 ("PSetup2");
    CHECK(setup_object2.Valid());
    UTL::PatternSetup psetup2 ("PSetup2");
    CHECK(psetup2.Valid());

    PinML All_TX("All_TX");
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

static TMResultM EmptyCallBack()
{
    return TM_PASS;
}

// CommitDataRate() is split into two functions:
// CommitDataRate() - write registers and return immediately
// waitForCommitDataRate() - internal function that waits for Hw to complete commit process.
//                         - When user calls any API that access Hw, the internal function waitForCommitDataRate()
//                         - is called by Driver before accessing Hw
// This tests verifies that data rate commit is performed in the background and any remaining delay is borne by user APIs that follows CommitDataRate()
TEST(DataRateCont2)
{ 
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing commitDataRate                  " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_DataRateTest");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** Test is bypassed **" << endl;
            return;
        }
    }

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    CallbackFunction callback(EmptyCallBack);

    UnitTestSetupObjects setupObjects("PSetup3", "BasicSerdesTests" );
    CHECK(setupObjects.Valid());

    SERDES.Connect("AllPins", SERDES_DCL_TO_DUT);

    Axis axis_datarate = Axis::Find("Axis_DataRate");
    CHECK(axis_datarate.Valid());
    Search walk_datarates;
    walk_datarates.SetAxis(axis_datarate);
    int num_steps = walk_datarates.GetNumberOfSteps();

    std::stringstream ss;
    ss << "DataRate walk, Points = " << num_steps << " (" << axis_datarate.GetStartValue() << " to " << axis_datarate.GetStopValue() << ")\n";
    DLOG.Text(ss.str().c_str());


    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    PinML All_RX("All_RX");
    CHECK(All_RX.Valid());
    // Find (datarate Change + SetVod) time
    FloatS drChangeAndVodTime = 0;
    int numRpt = 5;
    for (int jj=0; jj<numRpt; ++jj) {
        for (int ii=0; ii<= num_steps; ++ii) {
            TIME.StartTimer();
            SearchErrorsS execute_result = walk_datarates.ExecuteStep(ii);
            SERDES.SetVod(All_RX, (HELIOS_VOD_MIN + 0.1*ii));
            FloatS stepTime = TIME.StopTimer();
            drChangeAndVodTime += stepTime;

            CHECK(execute_result == SEARCH_NO_ERRORS);
            FloatM dr_floatM = axis_datarate.GetValue(ii);
            double dr_value = double(dr_floatM[first_active_site]);
            std::stringstream ss;
            ss << "Loop Count:" << jj << ", DataRate walk step:" << ii << ", DataRate value: " << (dr_value * 1e-9) << "GHz" << ", stepTime: " << stepTime << " seconds" ;
            DLOG.Text (ss.str().c_str());
        } // num_steps
        walk_datarates.Restore(false);
    }
    drChangeAndVodTime = drChangeAndVodTime / ((num_steps+1) * numRpt); 

    TIME.Wait(0.010); // make sure Restore Data Rate is fully committed

    // Find (waitForCommitDataRate + SetVod) time 
    FloatS waitAndVodTime = 0;
    for (int ii=0; ii<= num_steps; ++ii) {
        SearchErrorsS execute_result = walk_datarates.ExecuteStep(ii);
        TIME.StartTimer();
        SERDES.SetVod(All_RX, (HELIOS_VOD_MIN + 0.1*ii));
        FloatS stepTime = TIME.StopTimer();
        waitAndVodTime += stepTime;

        CHECK(execute_result == SEARCH_NO_ERRORS);
        FloatM dr_floatM = axis_datarate.GetValue(ii);
        double dr_value = double(dr_floatM[first_active_site]);
        std::stringstream ss;
        ss << "DataRate walk step:" << ii << ", DataRate value: " << (dr_value * 1e-9) << "GHz, waitAndVodTime: " << stepTime;
        DLOG.Text (ss.str().c_str());
    } // num_steps
    walk_datarates.Restore(false);
    waitAndVodTime = waitAndVodTime / (num_steps+1); 

    TIME.Wait(0.010); // make sure Restore Data Rate is fully committed

    // Find SetVod time 
    FloatS vodTime = 0;
    for (int ii=0; ii<= num_steps; ++ii) {
        TIME.StartTimer();
        SERDES.SetVod(All_RX, (HELIOS_VOD_MIN + 0.1*ii));
        FloatS stepTime = TIME.StopTimer();
        vodTime += stepTime;

        std::stringstream ss;
        ss << "step:" << ii << ", vodTime: " << stepTime;
        DLOG.Text (ss.str().c_str());
    } // num_steps
    vodTime = vodTime / (num_steps+1); 

    FloatS fdrChangeTime = drChangeAndVodTime - vodTime;
    FloatS fcommitTime = drChangeAndVodTime - waitAndVodTime;
    FloatS fwaitTime = waitAndVodTime - vodTime;

    std::stringstream ss2;
    ss2 << "\n";
    ss2 << "drChangeAndVodTime: " << drChangeAndVodTime << ", waitAndVodTime: " << waitAndVodTime << ", vodTime: " << vodTime; 
    ss2 << "\n";
    ss2 << "drChangeTime: " << fdrChangeTime << ", commitTime: " << fcommitTime << ", waitTime: " << fwaitTime; 
    DLOG.Text(ss2.str().c_str());

    /* The difference is too small (few micro seconds) to debug further
    if (!IsSim()) {
        CHECK(drChangeAndVodTime > waitAndVodTime);
        CHECK(waitAndVodTime > vodTime);
        CHECK(fdrChangeTime > fwaitTime);
    }
    */
}

//----------------------------------------------------------------------------

namespace { // Connect functions
    static bool CheckConnectByEyeMeasure(const PinML &txPins, const PinML &rxPins, UnsignedM2D &failData, TXSeqMode TXAction, ValidateEyeMeasMode validateMode = ValidateEyeMeasMode_FirstOrSecondPass, std::string header = "")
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
            unsigned int data = LTXC::PHX_HSI2x::SEG1::HS2::DUT_CONNECT_DUT_SAFE_WE;
            if (value) {
                data |= LTXC::PHX_HSI2x::SEG1::HS2::DUT_CONNECT_DUT_SAFE;
            }
            for (LTXC::Core::SegmentRsrcIter segItr(allRsrcs); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr);
                reg.write(LTXC::PHX_HSI2x::SEG1::HS2::DUT_CONNECT, data);
            }
        }
    }
} // connect functions

TEST(ConnectStates)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Connect States                  " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_ConnectStateTest");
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

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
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

    // commenting out this awaiting solution for SPR175973
    if (0) { 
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
    }
    testNo  = "Test Connect again with eye-meas";
    DLOG.Text((testNo + " ...").c_str());
    SERDES.Connect(All_TX, SERDES_DCL_TO_DUT);    
    CheckConnectByEyeMeasure(All_TXp, All_RXp, failData, TXStartStopSeq, ValidateEyeMeasMode_FirstOrSecondPass, "Connect");

    Core::Resource connectedRsrc(UTL_GetInternalPinML(All_TX).GetFilteredTesterBusResource());
    Core::Register &reg(hwc.getRegister());

    // When HUT is run in ut environment, PROGRAM_START is called only during first run.  Therefore this check fails in second run.  
    // Restricting this test to first run until we find solution for this issue.
    static bool firstRun (true);
    if (firstRun) {
    testNo  = "Verify Dut Safe mode for TX before calling SetDutSafeMode()";
    DLOG.Text((testNo + " ...").c_str());
    reg.setResource(connectedRsrc);
    uint32_t rdValue = (reg.read(LTXC::PHX_HSI2x::SEG1::HS2::DUT_CONNECT) & LTXC::PHX_HSI2x::SEG1::HS2::DUT_CONNECT_DUT_SAFE) >> LTXC::PHX_HSI2x::SEG1::HS2::DUT_CONNECT_DUT_SAFE_OFFSET;
    CHECK_EQUAL(0, rdValue);
    }
    firstRun = false;

    testNo  = "Enable DutSafe mode for TX";
    DLOG.Text((testNo + " ...").c_str());
    SetDUTSafeMode(All_TX, true);

    testNo  = "Test Dut Safe mode after calling SetDutSafeMode() (TX pins are still connected)";
    DLOG.Text((testNo + " ...").c_str());
    reg.setResource(connectedRsrc);
    uint32_t rdValue = (reg.read(LTXC::PHX_HSI2x::SEG1::HS2::DUT_CONNECT) & LTXC::PHX_HSI2x::SEG1::HS2::DUT_CONNECT_DUT_SAFE) >> LTXC::PHX_HSI2x::SEG1::HS2::DUT_CONNECT_DUT_SAFE_OFFSET;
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
        test_result |= DLOG.AccumulateResults(test_result, local_result);

        local_result = DLOG.Value(All_RXn, measIn, expIn_Lo, expIn_Hi, "A", ss.str().c_str(), UTL_VOID, UTL_VOID, 1001, ER_PASS, true);
        test_result |= DLOG.AccumulateResults(test_result, local_result);

        if (!IsSim())
            CHECK(test_result != TM_FAIL);

        VI.Disconnect(All_RX);
    } // Dut Safe

    // Disable DutSafe mode for TX
    SetDUTSafeMode(All_TX, false);
    reg.setResource(connectedRsrc);
    rdValue = (reg.read(LTXC::PHX_HSI2x::SEG1::HS2::DUT_CONNECT) & LTXC::PHX_HSI2x::SEG1::HS2::DUT_CONNECT_DUT_SAFE) >> LTXC::PHX_HSI2x::SEG1::HS2::DUT_CONNECT_DUT_SAFE_OFFSET;
    CHECK_EQUAL(0, rdValue);

    SERDES.Disconnect(AllPins, SERDES_DCL_TO_DUT);
}

namespace { // Connect_2 functions
    TMResultM CheckConnectByPmu(const PinML &txPinsP, const PinML &txPinsN, SerdesConnectPathS txConnectPath, StringS &patName, 
                                const PinML &rxPinsP, const PinML &rxPinsN, SerdesConnectPathS rxConnectPath, bool doEye, std::string header = "")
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
        VI.SetClampsV(rxPins, 1, 0);
        VI.ForceI(rxPins, 0, 0.0001);
        VI.Connect(rxPins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.ForceI(rxPins, -0.0002);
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
            VI.ForceI(rxPins, -0.001, 0.001);
    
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
            test_result |= DLOG.AccumulateResults(test_result, local_result);
        }

        for (int idx = 0; idx < measVp.GetSize(); idx++)
        {
            local_result = DLOG.Value(rxPinsN, measVn[idx], expVn_Lo[idx], expVn_Hi[idx], "V", "MeasureV ", UTL_VOID, UTL_VOID, 1001, ER_PASS, true);
            test_result |= DLOG.AccumulateResults(test_result, local_result);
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

TEST(ConnectStates_2)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Connect States 2                " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_ConnectStateTest");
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

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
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
    // ForceI = -200uA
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

namespace {
    static bool CheckCompareByEyeMeasure(const PinML &txPins, const PinML &rxPins, TXSeqMode TXAction, bool induceFail, ValidateEyeMeasMode validateMode = ValidateEyeMeasMode_FirstOrSecondPass, std::string header = "")
    {
        IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

        // have a hi level eye measure, lo level eye measure, and a middle  eye measure.
        enum { BitSize32 = 32 };

        PinML pins("AllPins");
        Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

        StringS txName("Tx_Dataset");
        StringS txPatName("PRBS15");
        StringS txInst("COUNT 64, RPT INF");
        StringS txSeqName("Tx_SEQ");

        StringS rxName("Rx_Dataset");
        StringS rxPatName("PRBS15");
        if (induceFail)
            rxPatName = "TOGGLE"; // induce fails by starting different pattern
        StringS rxInst("COUNT 4124");
        StringS rxSeqName("Rx_SEQ");

        if ((TXAction == TXStartSeq) || (TXAction == TXStartStopSeq)) {
            DatasetStruct txDataset("Drive", "", txPatName, txInst); 
            SERDES.DefineDataset(txName, txPins, txDataset);
            SERDES.DefineSequence(txSeqName, txPins, SERDES_DISPARITY_NONE, BitSize32);
            SERDES.AddDataset(txSeqName, txName); 
            SERDES.EndSequence(txSeqName);
        }

        DatasetStruct rxDataset("Compare", "", rxPatName, rxInst);
        SERDES.DefineDataset(rxName, rxPins, rxDataset);
        SERDES.DefineSequence(rxSeqName, rxPins, SERDES_DISPARITY_NONE, BitSize32);
        SERDES.AddDataset(rxSeqName, rxName); 
        SERDES.EndSequence(rxSeqName);

        // Setup for Eye Measure 2-points.
        FloatM1D timeData(2, 0.40);
        timeData.SetValue(1, 0.60);
        FloatM1D levelData(2, 0.0);  
        SERDES.SetupEyeMeasure(rxPins, timeData, levelData);

        if (TXAction == TXStartSeq) {
            SERDES.Select(txSeqName);
        }
        SERDES.Select(rxSeqName);
        SERDES.Prepare();

        if ((TXAction == TXStartSeq) || (TXAction == TXStartStopSeq)) {
            SERDES.Start(txSeqName, false);
            TMResultM txlowaitStatus = SERDES.WaitForSequenceResult(txSeqName, TM_PASS); 
        }
       
        // ========= Handle LoadBoard inversions (old fingerboard) =========
        setupLbrdInvert(hwc, allPinsRsrc, true);

        SERDES.Start(rxSeqName, false);
        TMResultM waitStatus = SERDES.WaitForSequenceResult(rxSeqName, TM_PASS);
        UnsignedM2D failData;
        TMResultM result = SERDES.ReadEyeMeasureResult(rxPins, failData);
        SerdesStatusM1D expReadStatus(rxPins.GetNumPins(), SERDES_STATUS_IDLE);
        SerdesStatusM1D readStatus = SERDES.ReadStatus(rxPins, expReadStatus);

        bool resultValidate(ValidateEyeMeasureResult(rxPins, failData, validateMode));
        PrintEyeMeasureResultWithStatus(rxPins, failData, readStatus, header+" ("+GetValidateEyeMeasModeName(validateMode)+")");
        if (!IsSim()) {
            CHECK(resultValidate);
        }

        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", header.c_str());
        }

        // cleanup
        SERDES.Stop(rxSeqName);
        SERDES.DeleteSequence(rxSeqName);
        if ((TXAction == TXStopSeq) || (TXAction == TXStartStopSeq)) {
            // stop tx if we don't want to keep it running.
            SERDES.Stop(txSeqName);
            SERDES.DeleteSequence(txSeqName);
            SERDES.DeleteAllWaveforms();
        }
        return true;
    }

    static bool CheckLevelsByEyeMeasure(const PinML &txPins, const PinML &rxPins, const SERDES_DRV_MODE &drvMode, double loVal, double midVal, double hiVal, std::string header = "")
    {
        IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

        // have a hi level eye measure, lo level eye measure, and a middle  eye measure.
        enum { BitSize32 = 32 };
        double tval1(0.45);
        double tval2(0.55);
        UnsignedM2D failDataLo;
        UnsignedM2D failDataMid;
        UnsignedM2D failDataHi;

        PinML pins("AllPins");
        Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

        bool doLoadBoardInvert = true;
        StringS rxName("Rx_Dataset");
        StringS txName("Tx_Dataset");
        StringS patName("PRBS15");
        StringS txInst("COUNT 64, RPT INF");
        StringS rxInst("COUNT 4124");
        StringS rxSeqName("Rx_SEQ");
        StringS txSeqName("Tx_SEQ");
        switch (drvMode) {
        case SERDES_DRV_MODE_PAT:
            patName = "PRBS15";
            txInst = "COUNT 64,RPT INF";
            rxInst = "COUNT 4124";
            break;
        case SERDES_DRV_MODE_LOW:
            patName = "ALL_ZERO";
            txInst = "COUNT 64,RPT INF";
            rxInst = "COUNT 2048";
            break;
        case SERDES_DRV_MODE_HIGH:
            patName = "ALL_ONE";
            txInst = "COUNT 64,RPT INF";
            rxInst = "COUNT 2048";
            doLoadBoardInvert = false;
            break;
        default: // shouldn't get here.
            break;
        }
        // setup sequence to do eye measure on
        DatasetStruct txDataset("Drive", "", patName, txInst); 
        SERDES.DefineDataset(txName, txPins, txDataset);
        SERDES.DefineSequence(txSeqName, txPins, SERDES_DISPARITY_NONE, BitSize32);
        SERDES.AddDataset(txSeqName, txName); 
        SERDES.EndSequence(txSeqName);

        DatasetStruct rxDataset("Compare", "", patName, rxInst); 
        SERDES.DefineDataset(rxName, rxPins, rxDataset);
        SERDES.DefineSequence(rxSeqName, rxPins, SERDES_DISPARITY_NONE, BitSize32);
        SERDES.AddDataset(rxSeqName, rxName); 
        SERDES.EndSequence(rxSeqName);

        // setup eye measure for lo level
        FloatM1D loTimeData(2, tval1);
        loTimeData.SetValue(1, tval2);
        FloatM1D loLevelData(2, loVal);
        SERDES.SetupEyeMeasure(rxPins, loTimeData, loLevelData);

        if (drvMode == SERDES_DRV_MODE_PAT) {
         SERDES.Select(txSeqName);
        }
        SERDES.Select(rxSeqName);
        SERDES.Prepare();

        if (drvMode == SERDES_DRV_MODE_PAT) {
            SERDES.Start(txSeqName, false);
            TMResultM txlowaitStatus = SERDES.WaitForSequenceResult(txSeqName, TM_PASS); 
        }
      
        // ========= Handle LoadBoard inversions (old fingerboard) =========
        setupLbrdInvert(hwc, allPinsRsrc, doLoadBoardInvert);

        SERDES.Start(rxSeqName, false);
        TMResultM lowaitStatus = SERDES.WaitForSequenceResult(rxSeqName, TM_PASS);
        TMResultM loResult = SERDES.ReadEyeMeasureResult(rxPins, failDataLo);
        SerdesStatusM1D expLoReadStatus(rxPins.GetNumPins(), SERDES_STATUS_IDLE);
        SerdesStatusM1D loReadStatus = SERDES.ReadStatus(rxPins, expLoReadStatus);

        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", (header + "_LoLevel").c_str());
        }

        // setup eye measure for middle level
        FloatM1D midTimeData(2, tval1);
        midTimeData.SetValue(1, tval2);
        FloatM1D midLevelData(2, midVal);
        SERDES.SetupEyeMeasure(rxPins, midTimeData, midLevelData);

        // ========= Handle LoadBoard inversions (old fingerboard) =========
        setupLbrdInvert(hwc, allPinsRsrc, doLoadBoardInvert);

        SERDES.Start(rxSeqName, false);
        TMResultM midwaitStatus = SERDES.WaitForSequenceResult(rxSeqName, TM_PASS);    
        TMResultM midResult = SERDES.ReadEyeMeasureResult(rxPins, failDataMid);
        SerdesStatusM1D expMidReadStatus(rxPins.GetNumPins(), SERDES_STATUS_IDLE);
        SerdesStatusM1D midReadStatus = SERDES.ReadStatus(rxPins, expMidReadStatus);

        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", (header + "_MidLevel").c_str());
        }

        // setup eye measure for hi level
        FloatM1D hiTimeData(2, tval1);
        hiTimeData.SetValue(1, tval2);
        FloatM1D hiLevelData(2, hiVal);
        SERDES.SetupEyeMeasure(rxPins, hiTimeData, hiLevelData);

        // ========= Handle LoadBoard inversions (old fingerboard) =========
        setupLbrdInvert(hwc, allPinsRsrc, doLoadBoardInvert);

        SERDES.Start(rxSeqName, false);
        TMResultM hiwaitStatus = SERDES.WaitForSequenceResult(rxSeqName, TM_PASS);    
        TMResultM hiResult = SERDES.ReadEyeMeasureResult(rxPins, failDataHi);
        SerdesStatusM1D expHiReadStatus(rxPins.GetNumPins(), SERDES_STATUS_IDLE);
        SerdesStatusM1D hiReadStatus = SERDES.ReadStatus(rxPins, expHiReadStatus);

        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", (header + "_HiLevel").c_str());
        }

        // now check if results are correct for the drive mode
        // The API returns combined result (Pass/Fail) for all points for all pins.  Here we want to check error counts for each pin individually.
        // If at least one of first two points for each pin pass, we consider that to be validation of EyeMeasure.
        bool loValidateResult;
        bool midValidateResult;
        bool hiValidateResult;

        switch (drvMode) {
        case SERDES_DRV_MODE_PAT:
            loValidateResult = ValidateEyeMeasureResult(rxPins, failDataLo, ValidateEyeMeasMode_AllFail);
            PrintEyeMeasureResultWithStatus(rxPins, failDataLo, loReadStatus, header+"_LoLevel"+" ("+GetValidateEyeMeasModeName(ValidateEyeMeasMode_AllFail)+")");

            midValidateResult = ValidateEyeMeasureResult(rxPins, failDataMid, ValidateEyeMeasMode_FirstOrSecondPass);
            PrintEyeMeasureResultWithStatus(rxPins, failDataMid, midReadStatus, header+"_MidLevel"+" ("+GetValidateEyeMeasModeName(ValidateEyeMeasMode_FirstOrSecondPass)+")");

            hiValidateResult = ValidateEyeMeasureResult(rxPins, failDataHi, ValidateEyeMeasMode_AllFail);
            PrintEyeMeasureResultWithStatus(rxPins, failDataHi, hiReadStatus, header+"_HiLevel"+" ("+GetValidateEyeMeasModeName(ValidateEyeMeasMode_AllFail)+")");

            if (loValidateResult && midValidateResult && hiValidateResult) 
                std::cout << "   SERDES_DRV_MODE_PAT PASSED" << std::endl;
            else
                std::cout << "   SERDES_DRV_MODE_PAT FAILED" << std::endl;

            break;
        case SERDES_DRV_MODE_LOW:
            loValidateResult = ValidateEyeMeasureResult(rxPins, failDataLo, ValidateEyeMeasMode_AllFail);
            PrintEyeMeasureResultWithStatus(rxPins, failDataLo, loReadStatus, header+"_LoLevel"+" ("+GetValidateEyeMeasModeName(ValidateEyeMeasMode_AllFail)+")");

            midValidateResult = ValidateEyeMeasureResult(rxPins, failDataMid, ValidateEyeMeasMode_FirstOrSecondPass);
            PrintEyeMeasureResultWithStatus(rxPins, failDataMid, midReadStatus, header+"_MidLevel"+" ("+GetValidateEyeMeasModeName(ValidateEyeMeasMode_FirstOrSecondPass)+")");

            hiValidateResult = ValidateEyeMeasureResult(rxPins, failDataHi, ValidateEyeMeasMode_FirstOrSecondPass);
            PrintEyeMeasureResultWithStatus(rxPins, failDataHi, hiReadStatus, header+"_HiLevel"+" ("+GetValidateEyeMeasModeName(ValidateEyeMeasMode_FirstOrSecondPass)+")");

            if (loValidateResult && midValidateResult && hiValidateResult)
                std::cout << "   SERDES_DRV_MODE_LOW PASSED" << std::endl;
            else 
                std::cout << "   SERDES_DRV_MODE_LOW FAILED" << std::endl;

            break;
        case SERDES_DRV_MODE_HIGH:
            loValidateResult = ValidateEyeMeasureResult(rxPins, failDataLo, ValidateEyeMeasMode_FirstOrSecondPass);
            PrintEyeMeasureResultWithStatus(rxPins, failDataLo, loReadStatus, header+"_LoLevel"+" ("+GetValidateEyeMeasModeName(ValidateEyeMeasMode_FirstOrSecondPass)+")");

            midValidateResult = ValidateEyeMeasureResult(rxPins, failDataMid, ValidateEyeMeasMode_FirstOrSecondPass);
            PrintEyeMeasureResultWithStatus(rxPins, failDataMid, midReadStatus, header+"_MidLevel"+" ("+GetValidateEyeMeasModeName(ValidateEyeMeasMode_FirstOrSecondPass)+")");

            hiValidateResult = ValidateEyeMeasureResult(rxPins, failDataHi, ValidateEyeMeasMode_AllFail);
            PrintEyeMeasureResultWithStatus(rxPins, failDataHi, hiReadStatus, header+"_HiLevel"+" ("+GetValidateEyeMeasModeName(ValidateEyeMeasMode_AllFail)+")");

            if (loValidateResult && midValidateResult && hiValidateResult)
                std::cout << "   SERDES_DRV_MODE_HIGH PASSED" << std::endl;
            else 
                std::cout << "   SERDES_DRV_MODE_HIGH FAILED" << std::endl;

            break;
        default:
            CHECK(0);  // Give an error, shouldn't get here.
            break;
        }

        if (!IsSim()) {
            CHECK(loValidateResult);
            CHECK(midValidateResult);
            CHECK(hiValidateResult);
        }

        // cleanup
        SERDES.SetupEyeMeasure(rxPins, UTL_VOID, UTL_VOID);    
        SERDES.Stop(txSeqName);
        SERDES.Stop(rxSeqName);
        SERDES.DeleteAllWaveforms();
        return true;
    }

    static bool CheckMixedLevelsByEyeMeasure(const PinML &txPins, const PinML &rxPatPins, const PinML &rxLoPins, const PinML &rxHiPins, double midVal, std::string header = "")
    {
        IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

        // have a hi level eye measure, lo level eye measure, and a middle  eye measure.
        enum { BitSize32 = 32 };
        double tval1(0.45);
        double tval2(0.55);
        UnsignedM2D failDataPat;
        UnsignedM2D failDataLo;
        UnsignedM2D failDataHi;

        PinML pins("AllPins");
        Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

        StringS rxPatName("Rx_PatDataset");
        StringS rxLoName("Rx_LoDataset");
        StringS rxHiName("Rx_HiDataset");
        StringS txName("Tx_Dataset");
        StringS patName("PRBS15");
        StringS txInst("COUNT 64, RPT INF");
        StringS rxInst("COUNT 4124");
        StringS rxPatSeqName("Rx_PatSEQ");
        StringS rxLoSeqName("Rx_LoSEQ");
        StringS rxHiSeqName("Rx_HiSEQ");
        StringS txSeqName("Tx_SEQ");

        // setup sequence to do eye measure on
        DatasetStruct txDataset("Drive", "", patName, txInst); 
        SERDES.DefineDataset(txName, txPins, txDataset);
        SERDES.DefineSequence(txSeqName, txPins, SERDES_DISPARITY_NONE, BitSize32);
        SERDES.AddDataset(txSeqName, txName); 
        SERDES.EndSequence(txSeqName);

        DatasetStruct rxPatDataset("Compare", "", patName, rxInst); 
        SERDES.DefineDataset(rxPatName, rxPatPins, rxPatDataset);
        SERDES.DefineSequence(rxPatSeqName, rxPatPins, SERDES_DISPARITY_NONE, BitSize32);
        SERDES.AddDataset(rxPatSeqName, rxPatName); 
        SERDES.EndSequence(rxPatSeqName);

        DatasetStruct rxLoDataset("Compare", "", "ALL_ZERO", "COUNT 2048"); 
        SERDES.DefineDataset(rxLoName, rxLoPins, rxLoDataset);
        SERDES.DefineSequence(rxLoSeqName, rxLoPins, SERDES_DISPARITY_NONE, BitSize32);
        SERDES.AddDataset(rxLoSeqName, rxLoName); 
        SERDES.EndSequence(rxLoSeqName);

        DatasetStruct rxHiDataset("Compare", "", "ALL_ONE", "COUNT 2048"); 
        SERDES.DefineDataset(rxHiName, rxHiPins, rxHiDataset);
        SERDES.DefineSequence(rxHiSeqName, rxHiPins, SERDES_DISPARITY_NONE, BitSize32);
        SERDES.AddDataset(rxHiSeqName, rxHiName); 
        SERDES.EndSequence(rxHiSeqName);

        FloatM1D timeData(2, tval1);
        timeData.SetValue(1, tval2);
        FloatM1D levelData(2, midVal);

        // setup eye measure for PatPins
        SERDES.Select(txSeqName);
        SERDES.Select(rxPatSeqName);
        SERDES.Prepare();

        SERDES.Start(txSeqName, false);
        TMResultM txpatwaitStatus = SERDES.WaitForSequenceResult(txSeqName, TM_PASS); 

        // ========= Handle LoadBoard inversions (old fingerboard) =========
        setupLbrdInvert(hwc, allPinsRsrc, true);

        // setup eye measure for HiPins   
        // ========= Handle LoadBoard inversions (old fingerboard) =========
        setupLbrdInvert(hwc, allPinsRsrc, true);

        SERDES.SetupEyeMeasure(rxHiPins, timeData, levelData);
        SERDES.Start(rxHiSeqName, false);
        TMResultM hiwaitStatus = SERDES.WaitForSequenceResult(rxHiSeqName, TM_PASS);    
        TMResultM hiResult = SERDES.ReadEyeMeasureResult(rxHiPins, failDataHi);
        SerdesStatusM1D expHiReadStatus(rxHiPins.GetNumPins(), SERDES_STATUS_IDLE);
        SerdesStatusM1D hiReadStatus = SERDES.ReadStatus(rxHiPins, expHiReadStatus);
        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", (header + "_HiLevel").c_str());
        }


        SERDES.SetupEyeMeasure(rxPatPins, timeData, levelData);
        SERDES.Start(rxPatSeqName, false);
        TMResultM patwaitStatus = SERDES.WaitForSequenceResult(rxPatSeqName, TM_PASS);    
        TMResultM patResult = SERDES.ReadEyeMeasureResult(rxPatPins, failDataPat);
        SerdesStatusM1D expPatReadStatus(rxPatPins.GetNumPins(), SERDES_STATUS_IDLE);
        SerdesStatusM1D patReadStatus = SERDES.ReadStatus(rxPatPins, expPatReadStatus);
        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", (header + "_PatLevel").c_str());
        }

        // setup eye measure for LoPins
        // ========= Handle LoadBoard inversions (old fingerboard) =========
        setupLbrdInvert(hwc, allPinsRsrc, false);

        SERDES.SetupEyeMeasure(rxLoPins, timeData, levelData);
        SERDES.Start(rxLoSeqName, false);
        TMResultM lowaitStatus = SERDES.WaitForSequenceResult(rxLoSeqName, TM_PASS);    
        TMResultM loResult = SERDES.ReadEyeMeasureResult(rxLoPins, failDataLo);
        SerdesStatusM1D expLoReadStatus(rxLoPins.GetNumPins(), SERDES_STATUS_IDLE);
        SerdesStatusM1D loReadStatus = SERDES.ReadStatus(rxLoPins, expLoReadStatus);
        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", (header + "_LoLevel").c_str());
        }

        // now check if results are correct for the drive mode
        // The API returns combined result (Pass/Fail) for all points for all pins.  Here we want to check error counts for each pin individually.
        // If at least one of first two points for each pin pass, we consider that to be validation of EyeMeasure.
        bool patPass(ValidateEyeMeasureResult(rxPatPins, failDataPat, ValidateEyeMeasMode_FirstOrSecondPass));
        PrintEyeMeasureResultWithStatus(rxPatPins, failDataPat, patReadStatus, header+"_PatLevel"+" ("+GetValidateEyeMeasModeName(ValidateEyeMeasMode_FirstOrSecondPass)+")");

        if (patPass) 
            std::cout << "   SERDES_DRV_MODE_PAT PASSED" << std::endl;
        else
            std::cout << "   SERDES_DRV_MODE_PAT FAILED" << std::endl;
        CHECK(patPass);

        bool loPass(ValidateEyeMeasureResult(rxLoPins, failDataLo, ValidateEyeMeasMode_FirstOrSecondPass));
        PrintEyeMeasureResultWithStatus(rxLoPins, failDataLo, loReadStatus, header+"_LoLevel"+" ("+GetValidateEyeMeasModeName(ValidateEyeMeasMode_FirstOrSecondPass)+")");

        if (loPass) 
            std::cout << "   SERDES_DRV_MODE_LOW PASSED" << std::endl;
        else 
            std::cout << "   SERDES_DRV_MODE_LOW FAILED" << std::endl;
        CHECK(loPass);

        bool hiPass(ValidateEyeMeasureResult(rxHiPins, failDataHi, ValidateEyeMeasMode_FirstOrSecondPass));

        PrintEyeMeasureResultWithStatus(rxHiPins, failDataHi, hiReadStatus, header+"_HiLevel"+" ("+GetValidateEyeMeasModeName(ValidateEyeMeasMode_FirstOrSecondPass)+")");

        if (hiPass) 
            std::cout << "   SERDES_DRV_MODE_HIGH PASSED" << std::endl;
        else 
            std::cout << "   SERDES_DRV_MODE_HIGH FAILED" << std::endl;
        CHECK(hiPass);

        // cleanup
        PinML rxPins = rxPatPins + rxLoPins + rxHiPins;
        SERDES.SetupEyeMeasure(rxPins, UTL_VOID, UTL_VOID);    
        SERDES.Stop(txSeqName);
        SERDES.Stop(rxPatSeqName);
        SERDES.Stop(rxLoSeqName);
        SERDES.Stop(rxHiSeqName);
        SERDES.DeleteAllWaveforms();
        return true;
    }
}

TEST(PinModes)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing PinModes APIs                   " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_PinModesTest");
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

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }
   
    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());

    PinML AllPins("AllPins");
    PinML All_TX("All_TX");
    PinML All_RX("All_RX");
    PinML port1_T1("port1_T1p");
    PinML port1_R1("port1_R1p");
    PinML port1_lane1("port1_T1p + port1_T1n + port1_R1p + port1_R1n");
    PinML rxPatPins("All_RX - port1_R1p - port1_R1n - port1_R2p - port1_R2n");
    PinML txPatPins("All_TX - port1_T1p - port1_T1n - port1_T2p - port1_T2n");
    PinML rxLoPins("port1_R1p + port1_R1n");
    PinML rxHiPins("port1_R2p + port1_R2n");
    PinML txLoPins("port1_T1p + port1_T1n");
    PinML txHiPins("port1_T2p + port1_T2n");
    PinML rxCmpOnPins("All_RX - port1_R1p - port1_R1n");
    CHECK(AllPins.Valid());
    CHECK(All_TX.Valid());
    CHECK(All_RX.Valid());
    CHECK(port1_T1.Valid());
    CHECK(port1_R1.Valid());
    CHECK(port1_lane1.Valid());
    CHECK(rxPatPins.Valid());
    CHECK(txPatPins.Valid());
    CHECK(rxLoPins.Valid());
    CHECK(rxHiPins.Valid());
    CHECK(txLoPins.Valid());
    CHECK(txHiPins.Valid());
    CHECK(rxCmpOnPins.Valid());

    Core::Resource allPinsRsrc("HSI2x");
    CHECK(!allPinsRsrc.empty());
    

    // *******************************************************************
    // Test Drive Modes
    // *******************************************************************
    std::cout << "Test Drive Modes..." << std::endl;

    // 450mV vswing will give an eye of about +-225mV
    // Setting the Hi measure at +550mV should miss the eye but catch drive high.
    // Setting the Lo measure at -550mV should miss the eye but catch drive low.
    double vswing(0.450);
    double vod(0.0);
    double loval (-0.550);
    double hival (0.550);
    double midval(0.0);
    SERDES.DeleteAllSequences ();
    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);
    SERDES.SetDriveMode(All_TX, SERDES_DRV_MODE_PAT);
    SERDES.SetCompareMode(All_RX, SERDES_CMP_MODE_PATTERN);
    SERDES.SetVswing(All_TX, vswing);
    SERDES.SetVod(All_RX, vod);
    SERDES.SetEqualization(All_RX, 0);

    if (IsExtendTest()) {
        std::cout << "Test Drive Mode LOW" << std::endl;
        SERDES.SetDriveMode(All_TX,SERDES_DRV_MODE_LOW);
        CheckLevelsByEyeMeasure(All_TX, All_RX, SERDES_DRV_MODE_LOW, loval, midval, hival, "DriveModeLOW");

        std::cout << "Test Drive Mode HIGH" << std::endl;
        SERDES.SetDriveMode(All_TX,SERDES_DRV_MODE_HIGH);
        CheckLevelsByEyeMeasure(All_TX, All_RX, SERDES_DRV_MODE_HIGH, loval, midval, hival, "DriveModeHIGH");

        std::cout << "Test Drive Mode PAT" << std::endl;
        SERDES.SetDriveMode(All_TX,SERDES_DRV_MODE_PAT);
        CheckLevelsByEyeMeasure(All_TX, All_RX, SERDES_DRV_MODE_PAT, loval, midval, hival, "DriveModePAT");


    }


    std::cout << "Test Mixed Drive Modes" << std::endl;
    std::cout << "SetDriveMode(HIGH)" << std::endl;
    SERDES.SetDriveMode(txHiPins,SERDES_DRV_MODE_HIGH);
    std::cout << "SetDriveMode(PAT)" << std::endl;
    SERDES.SetDriveMode(All_TX,SERDES_DRV_MODE_PAT);
    std::cout << "SetDriveMode(LOW)" << std::endl;
    SERDES.SetDriveMode(txLoPins,SERDES_DRV_MODE_LOW);
    CheckMixedLevelsByEyeMeasure(txPatPins, rxPatPins, rxLoPins, rxHiPins, midval, "MixedDriveMode");

    std::cout << "Test Drive Mode PAT" << std::endl;
    SERDES.SetDriveMode(All_TX,SERDES_DRV_MODE_PAT);
    CheckLevelsByEyeMeasure(All_TX, All_RX, SERDES_DRV_MODE_PAT, loval, midval, hival, "DriveModePAT");

    std::cout << "Test Compare Modes..." << std::endl;
    SERDES.SetDriveMode(All_TX, SERDES_DRV_MODE_PAT);

    // Compare off pins return zero fails as a function of the HSI2x SW driver
    std::cout << "Test Compare Mode OFF" << std::endl;
    SERDES.SetCompareMode(All_RX, SERDES_CMP_MODE_OFF);
    CheckCompareByEyeMeasure(All_TX, All_RX, TXStartStopSeq, false/*induceFail*/, ValidateEyeMeasMode_AllPass, "CompareModeOFF");

    std::cout << "Test Compare Mode PAT" << std::endl;
    SERDES.SetCompareMode(All_RX, SERDES_CMP_MODE_PATTERN);
    CheckCompareByEyeMeasure(All_TX, All_RX, TXStartStopSeq, false/*induceFail*/, ValidateEyeMeasMode_FirstOrSecondPass, "CompareModePAT");

    std::cout << "Test Mixed Compare Modes" << std::endl;   
    SERDES.SetCompareMode(port1_R1, SERDES_CMP_MODE_OFF);

    std::cout << "Test Compare Mode PAT Pins" << std::endl;
    CheckCompareByEyeMeasure(All_TX, rxCmpOnPins, TXStartSeq, true/*induceFail*/, ValidateEyeMeasMode_AllFail, "CompareModePAT");

    std::cout << "Test Compare Mode OFF Pins" << std::endl;
    CheckCompareByEyeMeasure(All_TX, port1_R1, TXStopSeq, true/*induceFail*/, ValidateEyeMeasMode_AllPass, "CompareModeOFF");
  
    SERDES.SetCompareMode(All_RX, SERDES_CMP_MODE_PATTERN);
    SERDES.Disconnect("AllPins", SERDES_DCL_TO_DUT);
}

namespace {
    struct UiScanControl {
        int     posEye;
        int     negEye;
        int     eyeStep;
        int     negPhs;
        int     posPhs;
        int     phsStep;
        double  dataRate;
        double  uiSize;
    };

    char calcChar2(unsigned int fcnt) {
        if (fcnt ==   0) return '*';
        if (fcnt <=  20) return '.';
        if (fcnt <=  80) return '#';
        return ' ';
    }
    void DlogEyeScanResults2(const PinML &pins, int numLev, int numTim, const UTL_SERDES_EYE_MEASURE_RESULT_STRUCT &eyeRslt) {

        std::stringstream ss1;
        ss1 << "=========================================================================================================" << std::endl;

        utl_IPinML ipins(UTL_GetInternalPinML(pins));
        for(utl_IPinMLIter pinItr(ipins.Begin()); !pinItr.End(); ++pinItr) {
            std::stringstream ss2;
            ss2<<" "<<pinItr->GetTesterBusResourceItem()<<std::endl;
            int numLevelPoints = eyeRslt.levelTestPoint.GetSize(1);
            for(int ii(0), jj(0); jj<numLev; ++jj) {
                ss2<<"   Level: ";
                if (jj < eyeRslt.levelTestPoint.GetSize(1))
                    ss2<<std::setw(6)<<eyeRslt.levelTestPoint[pinItr->GetSite()][pinItr->GetPinIndex()][jj];
                else ss2<<-1.0;
                ss2<<" : ";
                int numTimePoints = eyeRslt.timeTestPoint.GetSize(1);
                for(int kk(0); kk<numTim; ++kk, ++ii)
                    if (ii < eyeRslt.failData.GetSize(1))
                        ss2<<calcChar2(eyeRslt.failData[pinItr->GetSite()][pinItr->GetPinIndex()][ii]);
                    else ss2<<'$';
                ss2<<" : "<<std::endl;
            }
           ss1 << ss2.str();
        }
        DLOG.Text(ss1.str().c_str());
    }

    static void GetEyeWidth(const PinML &rxPins, int phsPoint, int levelPoint, UiScanControl &scanControl, UnsignedM2D eyeData, FloatM1D &eyeWidth)
    {

        bool DlogVerbose(false);
        std::stringstream ss1;
        ss1 << "=========================================================================================================" << std::endl;

        int CONTINUE_POINTS_OF_EYE_LEFT(10);

        utl_IPinML irxPins  = UTL_GetInternalPinML(rxPins);
        for (utl_IPinMLIter pinItr=irxPins.Begin(); !pinItr.End(); ++pinItr) {
            int pinIndex(pinItr->GetPinIndex());
            SITE site(pinItr->GetSite());

            std::stringstream ss2;

            int search    = 0;
            int eye_start = -1; 
            int eye_end   = -1;
            bool valid    = true;

            // Find proper searching starting point
            for (int t = search; t < phsPoint; t++)
            {
                valid = true;
                for (int v = 0; v < levelPoint; v++)
                {
                    int const dataIdx(phsPoint * v + t);
                    unsigned int eyeVal(eyeData[site][pinIndex][dataIdx]);
                    ss2 << "1. begin"
                        << ": PinDataSize=" << eyeData.GetSize(2)
                        << ", pindex=" << pinIndex
                        << ", site=" << site
                        << ", MeasDataSize=" << eyeData.GetSize(1)
                        << ", phsPoint=" << phsPoint
                        << ", levelPoint=" << levelPoint
                        << ", search=" << search
                        << ", v=" << v
                        << ", t=" << t
                        << ", (phsPoint * v + t)=" << dataIdx
                        << ", eyeVal=" << eyeVal
                        << std::endl;
                    if (valid && (eyeVal == 0))
                    {
                        valid = false;
                        break;
                    }
                    ss2 << "1. end" << std::endl;
                }
                if (valid)
                {
                    search = t + 1;
                    break;
                }
            }

            if ((!valid) || (search >= phsPoint))
            {
                if (!IsSim())
                    ss2 << "*****There is no eye found." << std::endl;
                continue;
            }

            // Search for the eye start point
            for (int t = search; t < phsPoint; t++)
            {
                valid = false;
                for (int v = 0; v < levelPoint; v++)
                {
                    int const dataIdx(phsPoint * v + t);
                    unsigned int const eyeVal(eyeData[site][pinIndex][dataIdx]);
                    ss2 << "2. begin"
                        << ": PinDataSize=" << eyeData.GetSize(2)
                        << ", pindex=" << pinIndex
                        << ", MeasDataSize=" << eyeData.GetSize(1)
                        << ", phsPoint=" << phsPoint
                        << ", levelPoint=" << levelPoint
                        << ", search=" << search
                        << ", v=" << v
                        << ", t=" << t
                        << ", (phsPoint * v + t)=" << dataIdx
                        << ", eyeVal=" << eyeVal
                        << std::endl;
                    if (eyeVal == 0)
                    {
                        int const dataIdx1(phsPoint * v + (t + 1));
                        int const dataIdx2(phsPoint * v + (t + 2));
                        int const dataIdx3(phsPoint * v + (t + 3));
                        int const dataIdx4(phsPoint * v + (t + 4));

                        ss2 << "2.1. begin:"
                            << ": PinDataSize=" << eyeData.GetSize(2)
                            << ", pindex=" << pinIndex
                            << ", MeasDataSize=" << eyeData.GetSize(1)
                            << ", v=" << v
                            << ", t=" << t
                            << ", (phsPoint * v + (t + 1))=" << dataIdx1
                            << ", (phsPoint * v + (t + 2))=" << dataIdx2
                            << ", (phsPoint * v + (t + 3))=" << dataIdx3
                            << ", (phsPoint * v + (t + 4))=" << dataIdx4;
                        if (dataIdx1 < eyeData.GetSize(1))
                            ss2 << ", eyeVal1=" << eyeData[site][pinIndex][dataIdx1];
                        if (dataIdx2 < eyeData.GetSize(1))
                            ss2 << ", eyeVal2=" << eyeData[site][pinIndex][dataIdx2];
                        if (dataIdx3 < eyeData.GetSize(1))
                            ss2 << ", eyeVal3=" << eyeData[site][pinIndex][dataIdx3];
                        if (dataIdx4 < eyeData.GetSize(1))
                            ss2 << ", eyeVal4=" << eyeData[site][pinIndex][dataIdx4];
                        ss2 << std::endl;

                        valid = true;
                        for (int mp = 1; mp < CONTINUE_POINTS_OF_EYE_LEFT; mp++)
                        {
                            int dataIdx = phsPoint * v + (t + mp);
                            if (dataIdx >= eyeData.GetSize(1) || eyeData[site][pinIndex][dataIdx] != 0)
                            {
                                valid = false;
                                break;
                            }
                        }
                        if (valid == true)
                        {
                            break;
                        }

                        ss2 << "2.1. end" << std::endl;
                    }
                    ss2 << "2. end" << std::endl;
                }
                if (valid)
                {
                    eye_start = t;
                    search = t + 1;
                    break;
                }
            }
        
            if (eye_start == -1)
            {
                if (!IsSim())
                    ss2 << "*****There is no eye start found." << std::endl;

                continue;
            }

            // Search for the eye end point
            for (int t = search; t < phsPoint; t++)
            {
                valid = false;
                for (int v = 0; v < levelPoint; v++)
                {
                    int const dataIdx(phsPoint * v + t);
                    unsigned int const eyeVal(eyeData[site][pinIndex][dataIdx]);
                    ss2 << "3. begin"
                        << ": PinDataSize=" << eyeData.GetSize(2)
                        << ", pindex=" << pinIndex
                        << ", MeasDataSize=" << eyeData.GetSize(1)
                        << ", phsPoint=" << phsPoint
                        << ", levelPoint=" << levelPoint
                        << ", search=" << search
                        << ", v=" << v
                        << ", t=" << t
                        << ", (phsPoint * v + t)=" << dataIdx
                        << ", eyeVal=" << eyeVal
                        << std::endl;
                    if (eyeVal == 0)
                    {
                        valid = true;
                        break;
                    }
                    else
                    {
                        int const dataIdx1(phsPoint * v + (t + 1));
                        int const dataIdx2(phsPoint * v + (t + 2));
                        ss2 << "3.1. begin:"
                            << ": PinDataSize=" << eyeData.GetSize(2)
                            << ", pindex=" << pinIndex
                            << ", MeasDataSize=" << eyeData.GetSize(1)
                            << ", v=" << v
                            << ", t=" << t
                            << ", (phsPoint * v + (t + 1))=" << dataIdx1
                            << ", (phsPoint * v + (t + 2))=" << dataIdx2;
                        if (dataIdx1 < eyeData.GetSize(1))
                            ss2 << ", eyeVal1=" << eyeData[site][pinIndex][dataIdx1];
                        if (dataIdx2 < eyeData.GetSize(1))
                            ss2 << ", eyeVal2=" << eyeData[site][pinIndex][dataIdx2];
                        ss2 << std::endl;
                        if ((dataIdx1 < eyeData.GetSize(1) && eyeData[site][pinIndex][dataIdx1] == 0) ||
                            (dataIdx2 < eyeData.GetSize(1) && eyeData[site][pinIndex][dataIdx2] == 0))
                        {
                            valid = true;
                            break;
                        }
                        ss2 << "3.1. end" << std::endl;
                    }
                    ss2 << "3. end" << std::endl;
                }
                if (!valid)
                {
                    eye_end = t - 1;
                    break;
                }
            }

            if (eye_end == -1)
            {
                eye_end = eye_start;
                if (!IsSim())
                    ss2 << "*****There is no eye end found." << std::endl;
                continue;
            }

            eyeWidth[site][pinIndex] = (scanControl.phsStep * (eye_end - eye_start)) * 1.0e-15;
            
            if (DlogVerbose) 
                ss1 << ss2.str();

            if (!IsSim())
                ss1 << "eyeWidth[SITE_" << site << "][" << pinIndex << "] = " << Cosmos::SecondsValue(eyeWidth[site][pinIndex]) << std::endl;
        } 
        DLOG.Text(ss1.str().c_str());
    }

    static bool CheckJitterByEyeScan(const PinML &txPins, const PinML &rxPins, double freq, FloatM1D &eyeWidth, std::string header = "")
    {
        IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

        // have a hi level eye measure, lo level eye measure, and a middle  eye measure.
        enum { BitSize32 = 32 };

        PinML pins("AllGroupPins");
        Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

        StringS rxName("Rx_Dataset");
        StringS txName("Tx_Dataset");
        StringS patName("TOGGLE");
        StringS txInst("COUNT 64, RPT INF");
        StringS rxInst(" TRACK OFF, COUNT 4124");
        StringS rxSeqName("Rx_SEQ");
        StringS txSeqName("Tx_SEQ");

        DatasetStruct txDataset("Drive", "", patName, txInst); 
        SERDES.DefineDataset(txName, txPins, txDataset);
        SERDES.DefineSequence(txSeqName, txPins, SERDES_DISPARITY_NONE, BitSize32);
        SERDES.AddDataset(txSeqName, txName); 
        SERDES.EndSequence(txSeqName);

        DatasetStruct rxDataset("Compare", "", patName, rxInst); 
        SERDES.DefineDataset(rxName, rxPins, rxDataset);
        SERDES.DefineSequence(rxSeqName, rxPins, SERDES_DISPARITY_NONE, BitSize32);
        SERDES.AddDataset(rxSeqName, rxName); 
        SERDES.EndSequence(rxSeqName);

        // Level and Time Steps setup
        UiScanControl scanControl;
        scanControl.posEye  =  0;
        scanControl.negEye  =  0;
        scanControl.eyeStep =  1;
        scanControl.dataRate   = freq;
        scanControl.uiSize     = 1.0 / scanControl.dataRate;

        int numLevelSteps = (scanControl.posEye - scanControl.negEye) / (scanControl.eyeStep) + 1 ;
        double levelLo    = scanControl.negEye /1000000.0;
        double levelHi    = scanControl.posEye /1000000.0;

        int numTimeSteps(250);
        double timeLo(-0.25);
        double timeHi(+1.25);

        double  phsHigh   = scanControl.uiSize * timeHi;
        double  phsLow    = scanControl.uiSize * timeLo;
        scanControl.posPhs     = phsHigh / 1.0e-15;    
        scanControl.negPhs     = phsLow  / 1.0e-15;    
        scanControl.phsStep    = (phsHigh - phsLow) / 1.0e-15 / numTimeSteps;

        // EyeMeasure setup
        int numPins = rxPins.GetNumPins();
        UnsignedM1D num_time_steps(numPins, numTimeSteps);
        FloatM1D    startTime(numPins, timeLo);
        FloatM1D    stopTime (numPins, timeHi);

        UnsignedM1D num_level_steps(numPins, numLevelSteps);
        FloatM1D    startLevel(numPins, levelLo);
        FloatM1D    stopLevel (numPins, levelHi);

        SERDES.SetupEyeMeasure(rxPins, startTime, stopTime, num_time_steps, startLevel, stopLevel, num_level_steps);

        SERDES.Select(txSeqName);
        SERDES.Select(rxSeqName);
        SERDES.Prepare();

        SERDES.Start(txSeqName, false);
        TMResultM txlowaitStatus = SERDES.WaitForSequenceResult(txSeqName, TM_PASS); 
       
        // ========= Handle LoadBoard inversions (old fingerboard) =========
        setupLbrdInvert(hwc, allPinsRsrc, true);

        SERDES.Start(rxSeqName, false);
        TMResultM waitStatus = SERDES.WaitForSequenceResult(rxSeqName, TM_PASS);

        // EyeMeasure data readback
        UnsignedM1D numTimeReadback;
        UnsignedM1D numLevelReadback;
        FloatM2D timeDataReadback;
        FloatM2D levelDataReadback;
        TMResultM result = TM_FAIL;
        UnsignedM2D failData;
        UTL_SERDES_EYE_MEASURE_RESULT_STRUCT eyeMeasureStruct(UTL_SERDES_EYE_MEASURE_GET_SETUP_TASK, result, failData, timeDataReadback, numTimeReadback, levelDataReadback, numLevelReadback);

        // property read gives us the actual Level and Time points used during eye measure
        UTL_DRIVER_MANAGER *driverMgr = UTL_DRIVER_MANAGER::GetDriverManager();
        static UTL_PROPERTY_MANAGER *serdesPM = driverMgr -> GetPropertyManager("serdes");
        serdesPM->ReadProperty(UTL_SERDES_PR_EYE_MEASURE_READ_RESULT, rxPins, eyeMeasureStruct); 

        DlogEyeScanResults2(rxPins, numLevelSteps, numTimeSteps, eyeMeasureStruct);
        GetEyeWidth( rxPins, numTimeSteps, numLevelSteps, scanControl, failData, eyeWidth);

        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", header.c_str());
        }

        // cleanup
        SERDES.Stop(rxSeqName);
        SERDES.Stop(txSeqName);
        SERDES.DeleteAllWaveforms();
        SERDES.SetupEyeMeasure(rxPins, UTL_VOID, UTL_VOID);    
        return true;
    }

    static bool verifyJitterEyeScanResults(const PinML &rxPins, FloatM1D &eyeWidth_Ref, FloatM1D &eyeWidth_Meas, double eyeReduction, std::string header = "") 
    {
        bool result(true);
        std::stringstream ss;
        ss << "=========================================================================================================" << std::endl;
        ss << "Compare EyeWidth between Ref and " << header << " (Pin : No Jitter : " << header << " : delta), eyeReduction : " << eyeReduction*100 << "%" << std::endl;
        ss << "=========================================================================================================" << std::endl;
        utl_IPinML irxPins  = UTL_GetInternalPinML(rxPins);
        irxPins.DisableInvalidPins(); // remove NullPins
        double tolerance = 0.1;
        for (utl_IPinMLIter pinItr=irxPins.Begin(); !pinItr.End(); ++pinItr) 
        {
            int pinIndex(pinItr->GetPinIndex());
            SITE site(pinItr->GetSite());
            
            //double minLimit = eyeWidth_Ref[site][pinIndex] + tolerance;
            double delta = eyeWidth_Ref[site][pinIndex] - eyeWidth_Meas[site][pinIndex];

            ss << pinItr->GetTesterBusResourceItem() << " ";
            ss << std::setw(15) << Cosmos::SecondsValue(eyeWidth_Ref[site][pinIndex]) << " " << std::setw(15) << Cosmos::SecondsValue(eyeWidth_Meas[site][pinIndex]) << " " << std::setw(15) << Cosmos::SecondsValue(delta);
            if (eyeReduction == 0.0) {
                double minLimit = eyeWidth_Ref[site][pinIndex] -  eyeWidth_Ref[site][pinIndex] * tolerance;
                double maxLimit = eyeWidth_Ref[site][pinIndex] +  eyeWidth_Ref[site][pinIndex] * tolerance;
                if ((eyeWidth_Meas[site][pinIndex] < minLimit) ||( eyeWidth_Ref[site][pinIndex] > maxLimit)) {
                    result=false;
                    ss << std::setw(10) << " " << "FALSE";
                }
            }
            else {
                if (eyeWidth_Meas[site][pinIndex] > (eyeWidth_Ref[site][pinIndex] - eyeWidth_Ref[site][pinIndex] * eyeReduction)) {
                    result=false;
                    ss << std::setw(10) << " " << "FALSE";
                }
            }

            ss << std::endl;
        }  

        DLOG.Text(ss.str().c_str());
        return result;
    }

    static bool CheckJitterGroupByEyeMeasure(const PinML &txPins, const PinML &rxPins, 
                                             const PinML &groupRxPins, const PinML &noGroupRxPins, 
                                             ValidateEyeMeasMode groupValidateMode = ValidateEyeMeasMode_FirstOrSecondPass, 
                                             ValidateEyeMeasMode noGroupValidateMode = ValidateEyeMeasMode_FirstOrSecondPass, 
                                             std::string header = "")
    {
        IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

        enum { BitSize32 = 32 };

        PinML pins("AllGroupPins");
        Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

        StringS rxName("Rx_Dataset");
        StringS txName("Tx_Dataset");
        StringS patName("TOGGLE");
        StringS txInst("COUNT 64, RPT INF");
        StringS rxInst(" TRACK OFF, COUNT 4124");
        StringS rxSeqName("Rx_SEQ");
        StringS txSeqName("Tx_SEQ");

        DatasetStruct txDataset("Drive", "", patName, txInst); 
        SERDES.DefineDataset(txName, txPins, txDataset);
        SERDES.DefineSequence(txSeqName, txPins, SERDES_DISPARITY_NONE, BitSize32);
        SERDES.AddDataset(txSeqName, txName); 
        SERDES.EndSequence(txSeqName);

        DatasetStruct rxDataset("Compare", "", patName, rxInst); 
        SERDES.DefineDataset(rxName, rxPins, rxDataset);
        SERDES.DefineSequence(rxSeqName, rxPins, SERDES_DISPARITY_NONE, BitSize32);
        SERDES.AddDataset(rxSeqName, rxName); 
        SERDES.EndSequence(rxSeqName);

        // Setup for Eye Measure 6-points.
        FloatM1D timeData(6, 0.20);
        timeData.SetValue(1, 0.80);
        timeData.SetValue(2, 0.40);
        timeData.SetValue(3, 0.40);
        timeData.SetValue(4, 0.60);
        timeData.SetValue(5, 0.60);

        FloatM1D levelData(6, 0.0);  
        levelData.SetValue(1, 0.0);
        levelData.SetValue(2, 0.3);
        levelData.SetValue(3, -0.3);
        levelData.SetValue(4, 0.3);
        levelData.SetValue(5, -0.3);

        SERDES.SetupEyeMeasure(rxPins, timeData, levelData);

        SERDES.Select(txSeqName);
        SERDES.Select(rxSeqName);
        SERDES.Prepare();

        SERDES.Start(txSeqName, false);
        TMResultM txlowaitStatus = SERDES.WaitForSequenceResult(txSeqName, TM_PASS); 
       
        // ========= Handle LoadBoard inversions (old fingerboard) =========
        setupLbrdInvert(hwc, allPinsRsrc, true);

        SERDES.Start(rxSeqName, false);
        TMResultM waitStatus = SERDES.WaitForSequenceResult(rxSeqName, TM_PASS);

        UnsignedM2D failData;    
        bool resultValidate;
        TMResultM result;

        result = SERDES.ReadEyeMeasureResult(groupRxPins, failData);
        SerdesStatusM1D expGroupReadStatus(groupRxPins.GetNumPins(), SERDES_STATUS_IDLE);
        SerdesStatusM1D groupReadStatus = SERDES.ReadStatus(groupRxPins, expGroupReadStatus);
        resultValidate = ValidateEyeMeasureResult(groupRxPins, failData, groupValidateMode);
        PrintEyeMeasureResultWithStatus(groupRxPins, failData, groupReadStatus, header+" ("+GetValidateEyeMeasModeName(groupValidateMode)+")");
        if (!IsSim()) {
            CHECK(resultValidate);
        }

        result = SERDES.ReadEyeMeasureResult(noGroupRxPins, failData);
        SerdesStatusM1D expNoGroupReadStatus(noGroupRxPins.GetNumPins(), SERDES_STATUS_IDLE);
        SerdesStatusM1D noGroupReadStatus = SERDES.ReadStatus(noGroupRxPins, expNoGroupReadStatus);
        resultValidate = ValidateEyeMeasureResult(noGroupRxPins, failData, noGroupValidateMode);
        PrintEyeMeasureResultWithStatus(noGroupRxPins, failData, noGroupReadStatus, std::string("Other Pins")+"( "+GetValidateEyeMeasModeName(noGroupValidateMode)+")");
        if (!IsSim()) {
            CHECK(resultValidate);
        }

        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", header.c_str());
        }

        // cleanup
        SERDES.SetupEyeMeasure(rxPins, UTL_VOID, UTL_VOID);    
        SERDES.Stop(rxSeqName);
        SERDES.Stop(txSeqName);
        SERDES.DeleteAllWaveforms();
        return true;
    }
}

TEST(JitterAPIs)
{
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
    // ========= LoadBoard Check =========
    
    // Need the Loopback loadboard for this test.
    // The TX pins are sending Jitter out and the 
    // RX pins are receiving the signal and doing an eye measure.

    // Use a loadboard that is in Jitter Groups
    Loadboard* lb = (Loadboard *)TR_FindSymbol("JitterTestLB", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_4 : SITE_2);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    UnitTestSetupObjects baseSetup ("GroupPrbsBasicSetup");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup groupSetup ("GroupPrbsBasicSetup");
    CHECK(groupSetup.Valid());
    int num_rows = groupSetup.GetNumberOfInstrumentRows();
    CHECK(num_rows>=1);
    InstrumentRowInfo instr_row = groupSetup.GetInstrumentRowInfo(0);
    double freq = instr_row.UserValue.GetScalarValue();

    PinML AllGroupPins("AllGroupPins");
    PinML AllGroup_TXp("AllGroup_TXp");
    PinML AllGroup_RXp("AllGroup_RXp");
    PinML Group12_RXp("RXGroups_12_P");
    PinML Group34_RXp("RXGroups_34_P");
    PinML Group56_RXp("RXGroups_56_P");
    PinML Group78_RXp("RXGroups_78_P");
    PinML NoGroup12_RXp("RXGroups_34_P + RXGroups_56_P + RXGroups_78_P");
    PinML NoGroup34_RXp("RXGroups_12_P + RXGroups_56_P + RXGroups_78_P");
    PinML NoGroup56_RXp("RXGroups_12_P + RXGroups_34_P + RXGroups_78_P");
    PinML NoGroup78_RXp("RXGroups_12_P + RXGroups_34_P + RXGroups_56_P");
    PinML jitGroup12_TXp("Pin1_1A_2D_TX_P");
    PinML jitGroup34_TXp("Pin6_3B_4A_TX_P");
    PinML jitGroup56_TXp("Pin10_5B_6C_TX_P");
    PinML jitGroup78_TXp("Pin13_7A_8C_TX_P");

    CHECK(AllGroupPins.Valid());
    CHECK(AllGroup_TXp.Valid());
    CHECK(AllGroup_RXp.Valid());
    CHECK(Group12_RXp.Valid());
    CHECK(Group34_RXp.Valid());
    CHECK(Group56_RXp.Valid());
    CHECK(Group78_RXp.Valid());
    CHECK(NoGroup12_RXp.Valid());
    CHECK(NoGroup34_RXp.Valid());
    CHECK(NoGroup56_RXp.Valid());
    CHECK(NoGroup78_RXp.Valid());
    CHECK(jitGroup12_TXp.Valid());
    CHECK(jitGroup34_TXp.Valid());
    CHECK(jitGroup56_TXp.Valid());
    CHECK(jitGroup78_TXp.Valid());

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
    SERDES.SetVod(AllGroup_RXp, vod);
    //SERDES.SetEqualization(AllGroup_RXp, 0);
    SERDES.SetEmphasis(AllGroup_TXp, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(AllGroup_TXp, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    SERDES.SetEmphasis(AllGroup_TXp, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
    SERDES.SetEqualization(AllGroup_RXp, HELIOS_EQUALIZATION_DEFAULT, HELIOS_EQUALIZATION_DCGAIN_DEFAULT); 
    SERDES.SetupEyeMeasure(AllGroup_RXp, UTL_VOID, UTL_VOID);

    FloatM1D EyeWidth_NoJitter(AllGroup_RXp.GetNumPins(), 0.0);
    FloatM1D EyeWidth_withJitter(AllGroup_RXp.GetNumPins(), 0.0);
    double eyeReduction = 0.0; // tolerance is based on data rate of 1.2G
    std::cout << "Test No Jitter" << std::endl;
    SERDES.SetDriveMode(AllGroup_TXp, SERDES_DRV_MODE_PAT);
    SERDES.SetCompareMode(AllGroup_RXp, SERDES_CMP_MODE_PATTERN);
    CheckJitterByEyeScan(AllGroup_TXp, AllGroup_RXp, freq, EyeWidth_NoJitter, "NoJitter");
 
    // Now turn Deterministic Jitter (only) On
    std::cout << "Test Deterministic Jitter..." << std::endl;

    SERDES.SetJitterWaveform(AllGroup_TXp, SERDES_JT_SINE_WAVE);
    SERDES.SetJitterMode(AllGroup_TXp, SERDES_JT_MODE_ON, "DJ");
    if ( IsExtendTest() ) {
        std::cout << "DJ On, No Amp, No Freq" << std::endl;
        SERDES.SetJitterWaveform(AllGroup_TXp, SERDES_JT_SINE_WAVE);
        SERDES.SetJitterMode(AllGroup_TXp, SERDES_JT_MODE_ON, "DJ");
        CheckJitterByEyeScan(AllGroup_TXp, AllGroup_RXp, freq, EyeWidth_withJitter, "DJ_NoAmpNoFreq");
        eyeReduction = 0.0; // no reduction in eye expected
        CHECK_EQUAL(true, verifyJitterEyeScanResults(AllGroup_RXp, EyeWidth_NoJitter, EyeWidth_withJitter, eyeReduction, "DJ_NoAmpNoFreq"));
        EyeWidth_withJitter = 0.0;

        std::cout << "DJ On, No Amp, With Freq" << std::endl;
        SERDES.SetJitterAmplitude(AllGroup_TXp, 0.0); // 0% jitter
        SERDES.SetJitterFrequency(AllGroup_TXp, 2000.0e3);  // 2MHz Freq
        CheckJitterByEyeScan(AllGroup_TXp, AllGroup_RXp, freq, EyeWidth_withJitter, "DJ_NoAmpWithFreq");
        eyeReduction = 0.0; // no reduction in eye expected    
        CHECK_EQUAL(true, verifyJitterEyeScanResults(AllGroup_RXp, EyeWidth_NoJitter, EyeWidth_withJitter, eyeReduction, "DJ_NoAmpWithFreq"));
        EyeWidth_withJitter = 0.0;
    }

    std::cout << "DJ On, With Amp, With Freq" << std::endl;
    SERDES.SetJitterAmplitude(AllGroup_TXp, 0.7); // 70% jitter
    SERDES.SetJitterFrequency(AllGroup_TXp, 2000.0e3);  // 2MHz Freq
    CheckJitterByEyeScan(AllGroup_TXp, AllGroup_RXp, freq, EyeWidth_withJitter, "DJ_WithAmpWithFreq");
    eyeReduction = 0.3; // 30% eye reduction
    CHECK_EQUAL(true, verifyJitterEyeScanResults(AllGroup_RXp, EyeWidth_NoJitter, EyeWidth_withJitter, eyeReduction, "DJ_WithAmpWithFreq"));
    EyeWidth_withJitter = 0.0;

    std::cout << "DJ Off, With Amp, With Freq" << std::endl;
    SERDES.SetJitterMode(AllGroup_TXp, SERDES_JT_MODE_OFF, "DJ");
    CheckJitterByEyeScan(AllGroup_TXp, AllGroup_RXp, freq, EyeWidth_withJitter, "DJ_Off");
    eyeReduction = 0.0; // no reduction in eye expected
    CHECK_EQUAL(true, verifyJitterEyeScanResults(AllGroup_RXp, EyeWidth_NoJitter, EyeWidth_withJitter, eyeReduction, "DJ_Off"));
    EyeWidth_withJitter = 0.0;

    // Now turn Random Jitter (only) On
    std::cout << "Test Random Jitter..." << std::endl;
    SERDES.SetJitterMode(AllGroup_TXp, SERDES_JT_MODE_ON, "RJ");
    if ( IsExtendTest() ) {
        std::cout << "Random Jitter On, No Amp" << std::endl;
        SERDES.SetRandomJitterAmplitude(AllGroup_TXp, 0.0); // 0% jitter
        SERDES.SetJitterMode(AllGroup_TXp, SERDES_JT_MODE_ON, "RJ");
        CheckJitterByEyeScan(AllGroup_TXp, AllGroup_RXp, freq, EyeWidth_withJitter, "RJ_NoAmp");
        eyeReduction = 0.0; // no reduction in eye expected
        CHECK_EQUAL(true, verifyJitterEyeScanResults(AllGroup_RXp, EyeWidth_NoJitter, EyeWidth_withJitter, eyeReduction, "RJ_NoAmp"));
        EyeWidth_withJitter = 0.0;
    }
    std::cout << "Random Jitter On, With Amp" << std::endl;
    SERDES.SetRandomJitterAmplitude(AllGroup_TXp, 0.5); // 50% jitter;
    CheckJitterByEyeScan(AllGroup_TXp, AllGroup_RXp, freq, EyeWidth_withJitter, "RJ_WithAmp");
    eyeReduction = 0.25; // expect 25% eye reduction due to 50% RJ
    CHECK_EQUAL(true, verifyJitterEyeScanResults(AllGroup_RXp, EyeWidth_NoJitter, EyeWidth_withJitter, eyeReduction, "RJ_WithAmp"));
    EyeWidth_withJitter = 0.0;

    std::cout << "Random Jitter Off, With Amp, With Freq" << std::endl;
    SERDES.SetJitterMode(AllGroup_TXp, SERDES_JT_MODE_OFF, "RJ");
    CheckJitterByEyeScan(AllGroup_TXp, AllGroup_RXp, freq, EyeWidth_withJitter, "RJ_Off");
    eyeReduction = 0.0; // no reduction in eye expected
    CHECK_EQUAL(true, verifyJitterEyeScanResults(AllGroup_RXp, EyeWidth_NoJitter, EyeWidth_withJitter, eyeReduction, "RJ_Off"));
    EyeWidth_withJitter = 0.0;

    // Now turn Deterministic and Random Jitter On
    std::cout << "Test Random & Deterministic Jitter together..." << std::endl;

    std::cout << "Jitter On, With Amp, With Freq" << std::endl;
    SERDES.SetJitterMode(AllGroup_TXp, SERDES_JT_MODE_ON);
    CheckJitterByEyeScan(AllGroup_TXp, AllGroup_RXp, freq, EyeWidth_withJitter, "DJ/RJ_ON");
    eyeReduction = 0.30; // expect 30% eye reduction due to 70% DJ and 70% RJ
    CHECK_EQUAL(true, verifyJitterEyeScanResults(AllGroup_RXp, EyeWidth_NoJitter, EyeWidth_withJitter, eyeReduction, "DJ/RJ_ON"));
    EyeWidth_withJitter = 0.0;

    std::cout << "Jitter Off, With Amp, With Freq" << std::endl;
    SERDES.SetJitterMode(AllGroup_TXp, SERDES_JT_MODE_OFF);
    CheckJitterByEyeScan(AllGroup_TXp, AllGroup_RXp, freq, EyeWidth_withJitter, "DJ/RJ_OFF");
    eyeReduction = 0.0; // no reduction in eye expected
    CHECK_EQUAL(true, verifyJitterEyeScanResults(AllGroup_RXp, EyeWidth_NoJitter, EyeWidth_withJitter, eyeReduction, "DJ/RJ_OFF"));
    EyeWidth_withJitter = 0.0;

    SERDES.SetJitterAmplitude(AllGroup_TXp, 0.7); // 70% jitter
    SERDES.SetJitterFrequency(AllGroup_TXp, 2000.0e3);  // 2MHz Freq
    SERDES.SetRandomJitterAmplitude(AllGroup_TXp, 0.5); // 50% jitter
    SERDES.SetJitterMode(AllGroup_TXp, SERDES_JT_MODE_OFF);

    // Now test the lane swizzling per group using RJ and DJ
    // only set 1 channel in the group and the whole group should respond.
    std::cout << "Test Jitter Groups using DJRJ..." << std::endl;
    if ( IsExtendTest() ) {
        std::cout << "Test Group12 Jitter" << std::endl;
        SERDES.SetJitterMode(jitGroup12_TXp, SERDES_JT_MODE_ON, "DJ,RJ");
        CheckJitterGroupByEyeMeasure(AllGroup_TXp, AllGroup_RXp, Group12_RXp, NoGroup12_RXp, 
                                     ValidateEyeMeasMode_FirstOrSecondFail, ValidateEyeMeasMode_FirstOrSecondPass,
                                     "Group12_DJ/RJ_ON");

        std::cout << "Test Group34 Jitter" << std::endl;
        SERDES.SetJitterMode(jitGroup12_TXp, SERDES_JT_MODE_OFF);
        SERDES.SetJitterMode(jitGroup34_TXp, SERDES_JT_MODE_ON, "DJ,RJ");
        CheckJitterGroupByEyeMeasure(AllGroup_TXp, AllGroup_RXp, Group34_RXp, NoGroup34_RXp, 
                                     ValidateEyeMeasMode_FirstOrSecondFail, ValidateEyeMeasMode_FirstOrSecondPass,
                                     "Group34_DJ/RJ_ON");

        std::cout << "Test Group56 Jitter" << std::endl;
        SERDES.SetJitterMode(jitGroup34_TXp, SERDES_JT_MODE_OFF);
        SERDES.SetJitterMode(jitGroup56_TXp, SERDES_JT_MODE_ON, "DJ,RJ");
        CheckJitterGroupByEyeMeasure(AllGroup_TXp, AllGroup_RXp, Group56_RXp, NoGroup56_RXp, 
                                     ValidateEyeMeasMode_FirstOrSecondFail, ValidateEyeMeasMode_FirstOrSecondPass,
                                     "Group56_DJ/RJ_ON");
    }

    std::cout << "Test Group78 Jitter" << std::endl;
    SERDES.SetJitterMode(jitGroup56_TXp, SERDES_JT_MODE_OFF);
    SERDES.SetJitterMode(jitGroup78_TXp, SERDES_JT_MODE_ON, "DJ,RJ");
    CheckJitterGroupByEyeMeasure(AllGroup_TXp, AllGroup_RXp, Group78_RXp, NoGroup78_RXp, 
                                 ValidateEyeMeasMode_FirstOrSecondFail, ValidateEyeMeasMode_FirstOrSecondPass,
                                 "Group78_DJ/RJ_ON");

   // Turn Jitter Off.
    SERDES.SetJitterAmplitude(AllGroup_TXp, 0);
    SERDES.SetRandomJitterAmplitude(AllGroup_TXp, 0); 
    SERDES.SetJitterFrequency(AllGroup_TXp, 100);  // 100Hz Freq
    SERDES.SetJitterMode(AllGroup_TXp, SERDES_JT_MODE_OFF);
    SERDES.Disconnect(AllGroupPins, SERDES_DCL_TO_DUT);
}

TEST(DriveOffset)
{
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

    // Use a loadboard that is in Jitter Groups
    Loadboard* lb = (Loadboard *)TR_FindSymbol("JitterTestLB", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_4 : SITE_2);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    // Forcing data rate change to check default values
    {
        UnitTestSetupObjects setup_object1 ("GroupDummySetup");
        CHECK(setup_object1.Valid());
    }
   
    UnitTestSetupObjects setup_object1 ("GroupPrbsBasicSetup");
    CHECK(setup_object1.Valid());
   
    PinML txpins = "AllGroup_TXp";
    PinML rxpins = "AllGroup_RXp";
    PinML pins = "AllGroupPins";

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
    SITE firstSite = ActiveSites.Begin().GetValue();        

    // Set different Drive Offset values for each group
    PinML TXGroups_12("TXGroups_12_P"); // TX Group number 1 (for site 1) and 2 (for site 2)
    PinML TXGroups_34("TXGroups_34_P"); // TX Group number 3 (for site 1) and 4 (for site 2)
    PinML TXGroups_56("TXGroups_56_P"); // TX Group number 5 (for site 1) and 6 (for site 2)
    PinML TXGroups_78("TXGroups_78_P"); // TX Group number 7 (for site 1) and 8 (for site 2)

    FloatM1D ValueGrp_12 (TXGroups_12.GetNumPins(), 149.0e-9);
    SERDES.SetDriveOffset (TXGroups_12, ValueGrp_12);

    FloatM1D ValueGrp_34 (TXGroups_34.GetNumPins(), 130.0e-9);
    SERDES.SetDriveOffset (TXGroups_34, ValueGrp_34);

    FloatM1D ValueGrp_56 (TXGroups_56.GetNumPins(), 111.0e-9);
    ValueGrp_56[(SITE)(firstSite+1)] = 137.0e-9;
    SERDES.SetDriveOffset (TXGroups_56, ValueGrp_56);

    FloatM1D ValueGrp_78 (TXGroups_78.GetNumPins(), 124.0e-9);
    SERDES.SetDriveOffset (TXGroups_78, ValueGrp_78);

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
    SERDES.SetVod   (rxpins, HELIOS_VOD_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
    SERDES.SetEqualization(rxpins, HELIOS_EQUALIZATION_DEFAULT, HELIOS_EQUALIZATION_DCGAIN_DEFAULT);

    // Sequence setup
    enum { BitSize32 = 32 };
    DatasetStruct TxToggle("Drive",   "", "TOGGLE", "COUNT 64, RPT INF");
    DatasetStruct RxToggle("Compare", "", "TOGGLE", "COUNT 4096");

    SERDES.DeleteAllWaveforms();
    SERDES.DeleteAllSequences();
    SERDES.DefineDataset("TX_DS", txpins, TxToggle);
    SERDES.DefineDataset("RX_DS", rxpins, RxToggle);

    SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_NONE, BitSize32); 
    SERDES.AddDataset("TX_Sequence", "TX_DS"); 
    SERDES.EndSequence("TX_Sequence");

    SERDES.DefineSequence("RX_Sequence", rxpins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset("RX_Sequence", "RX_DS"); 
    SERDES.EndSequence("RX_Sequence");

    SERDES.Select("TX_Sequence");
    SERDES.Select("RX_Sequence");
    SERDES.Prepare();

    // EyeMeasure setup
    FloatM1D timeData(6, 0.45); // Time: A=45%, B=55%
    timeData.SetValue(1, 0.55);
    timeData.SetValue(2, 0.48);
    timeData.SetValue(3, 0.48);
    timeData.SetValue(4, 0.52);
    timeData.SetValue(5, 0.52);

    FloatM1D levelData(6, 0.0); // Level: A=0.0, B=0.0
    levelData.SetValue(2, 0.55);
    levelData.SetValue(3, -0.55);
    levelData.SetValue(4, 0.55);
    levelData.SetValue(5, -0.55);

    SERDES.SetupEyeMeasure(rxpins, timeData, levelData);
    SERDES.Start("TX_Sequence", false); // Start transmitter (immediate).
    TMResultM txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.
    CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);

    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, false);

    SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
    TMResultM rxWaitStatus = SERDES.WaitForSequenceResult("RX_Sequence", TM_PASS);
    CHECK(TMResultM(TM_TIMEOUT) != rxWaitStatus); // Result reflects EyeMeasureTest which may not pass always for all points
    
    // Check result
    UnsignedM2D failData;
    TMResultM result = SERDES.ReadEyeMeasureResult(rxpins, failData);
    bool eyeMeasureTestResult = Validate6PointEyeMeasureResult(rxpins, failData);

    if (!IsSim()) {
        CHECK_EQUAL(true, eyeMeasureTestResult);
        if (! eyeMeasureTestResult) {
            std::cout << "Expected ErrorCount: A/B = 0; (C,D,E,F) <> 0" << std::endl;
            PrintEyeMeasureResult(rxpins, failData, "EyeMeasureResult_6Points");
        }
    }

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
    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);
    SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
}


TEST(Vswing)
{ 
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

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup", "Levels1");
    CHECK(baseSetup.Valid());

    PinML AllPins("AllPins");
    CHECK(AllPins.Valid());

    PinML rxpins = "All_RX";
    PinML txpins = "All_TX";
    PinML pins(txpins+rxpins);
    
    // Validate vswing from Level object
    CHECK_EQUAL(0.67, SERDES.GetVswing(pins));

    // scalar value
    SERDES.SetVswing(txpins, 0.6);
    CHECK_EQUAL(0.6, SERDES.GetVswing(pins));

    SITE firstSite = ActiveSites.Begin().GetValue();        

    // set per-pin values
    txpins = "All_TXp";
    rxpins = "All_RXp";
    FloatM1D Values(txpins.GetNumPins(), 0.53);
    Values.SetValue(2, FloatM(0.08));
    Values[firstSite] = 0.2;
    Values[(SITE)(firstSite+1)][2] = 0.1;
    Values[(SITE)(firstSite+1)][6] = 0.35;
    Values[(SITE)(firstSite+2)] = 0.6;

    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT); 
    SERDES.SetVswing(txpins, Values);
    CHECK_EQUAL(Values, SERDES.GetVswing(txpins) ); 
    CHECK_EQUAL(Values, SERDES.GetVswing(rxpins) );

    // check Register Write
    LTXC::Helios::LevelConverter levelCvt;
    int expVal = levelCvt.getHwVal(0.6);

    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    CHECK(!allPinsRsrc.empty());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    Cosmos::ArrayOfInt rdArr(16); // 16 lanes per segment.  
    Sites originalSites(ActiveSites);

    RunTime.SetActiveSites((SITE)(firstSite+2));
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

TEST(VcomVswing)
{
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

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup", "Levels1");
    CHECK(baseSetup.Valid());
    PinML pins = "All_TXp";

    // Verify vcom value from level object
    CHECK_EQUAL(0.5, SERDES.GetVcom(pins));

    // scalar value
    SERDES.SetVcom(pins, 0.67);
    
    CHECK_EQUAL(0.67, SERDES.GetVcom(pins));
    IntM1D IntM1DValues(pins.GetNumPins(), encodeDAC(0.67, CM_DAC_REF_VAL_LSB) & CM_DAC_REF_VAL);
    bool result = checkRegister(pins, "CM_DAC_REF", CM_DAC_REF, CM_DAC_REF_VAL, CM_DAC_REF_VAL_OFFSET, IntM1DValues);
    CHECK(result == true);     

    // non scalar check
    SITE firstSite = ActiveSites.Begin().GetValue();     
    FloatM1D vcom(pins.GetNumPins(), 0.8);
    vcom[firstSite] = 0.5;
    vcom[(SITE)(firstSite+1)] = 0.6;
    SERDES.SetVcom(pins, vcom);    
    FloatM1D getVcom = SERDES.GetVcom(pins);
    CHECK_CLOSE(vcom, getVcom, 10e-9);

    int vcomDAC = encodeDAC(0.8, CM_DAC_REF_VAL_LSB) & CM_DAC_REF_VAL;
    IntM1D vcomDACM1D(pins.GetNumPins(), vcomDAC);
    vcomDACM1D[firstSite] = encodeDAC(0.5, CM_DAC_REF_VAL_LSB) & CM_DAC_REF_VAL;
    vcomDACM1D[(SITE)(firstSite+1)] = encodeDAC(0.6, CM_DAC_REF_VAL_LSB) & CM_DAC_REF_VAL;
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

        PinML txpins = "All_TX";
        PinML rxpins = "All_RX";
        PinML allpins("AllPins");
        PinML txppins("All_TXp");
        PinML txnpins("All_TXn");
        PinML rxppins("All_RXp");
        PinML rxnpins("All_RXn");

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
            else
                SERDES.SetCommonMode(txpins, SERDES_COM_MODE_ON);
                
            SERDES.SetVcom(txpins, vcomVal);
            
            //Force TxPins and Measure Rxpins with PPMUs
            VI.InitializeMeasure(rxpins);
            VI.ClearMeasurements(rxpins);
            VI.SetMeasureVRange (rxpins, 1.5);
            VI.SetMeasureSamples(rxpins, 100);
            VI.SetMeasureDelay(rxpins, 10e-9);
            SERDES.Connect(txpins, SERDES_DCL_DC_TO_DUT);
            SERDES.Connect(rxpins, SERDES_DCL_DC_TO_DUT);

            SERDES.Connect(rxpins, SERDES_DCL_DC_TO_DUT);
            for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) 
            {
                FloatS tp = (commonMode == 0) ? testPoints[tpIdx] : (testPoints[tpIdx] / 2);  tp.SetUnits("V");
                //Set swing test point value
                SERDES.SetVswing(txpins, tp);

                FloatM1D rxSwing(rxppins.GetNumPins(), 0);
                for (int drvMode = 0; drvMode < 2; drvMode++) // drvMode = 0: DRV_MODE_HIGH, drvMode = 1, DRV_MODE_LOW
                {
                    if (drvMode == 0)
                        SERDES.SetDriveMode (txppins, SERDES_DRV_MODE::SERDES_DRV_MODE_HIGH);
                    else 
                        SERDES.SetDriveMode (txppins, SERDES_DRV_MODE::SERDES_DRV_MODE_LOW);                                

                    VI.Connect(rxpins, VI_TO_DUT, VI_MODE_VM);
                    FloatM1D rxpSwingM1D (rxppins.GetNumPins(), tp.GetScalarValue());
                    FloatM1D rxnSwingM1D (rxnpins.GetNumPins(), tp.GetScalarValue());
                    VI.StartMeasure(rxpins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                    VI.ReadMeasureAverage (rxppins, rxpSwingM1D, rxpSwingM1D);
                    VI.ReadMeasureAverage (rxnpins, rxnSwingM1D, rxnSwingM1D);
                    rxSwing += ( (rxpSwingM1D - rxnSwingM1D)>0 ? (rxpSwingM1D - rxnSwingM1D) : (-1)*(rxpSwingM1D - rxnSwingM1D) );

                    std::stringstream ss1;
                    if (drvMode == 0)
                        ss1 << "rxpSwing [SERDES_DRV_MODE_HIGH, Vswing=" << tp << "]";
                    else 
                        ss1 << "rxpSwing [SERDES_DRV_MODE_LOW, Vswing=" << tp << "]";
                    local_result = DLOG.Value(rxppins, rxpSwingM1D, UTL_VOID, UTL_VOID, "V", ss1.str().c_str(), UTL_VOID, UTL_VOID, ((drvMode == 0)?(100+tpIdx):(300+tpIdx)), ER_PASS, true);
                    test_result |= DLOG.AccumulateResults(test_result, local_result);

                    std::stringstream ss2;
                    if (drvMode == 0)
                        ss2 << "rxnSwing [SERDES_DRV_MODE_HIGH, Vswing=" << tp << "]";
                    else 
                        ss2 << "rxnSwing [SERDES_DRV_MODE_LOW, Vswing=" << tp << "]";
                    local_result = DLOG.Value(rxnpins, rxnSwingM1D, UTL_VOID, UTL_VOID, "V", ss2.str().c_str(), UTL_VOID, UTL_VOID, ((drvMode == 0)?(200+tpIdx):(400+tpIdx)), ER_PASS, true);
                    test_result |= DLOG.AccumulateResults(test_result, local_result);

                    if (RunTime.BreakpointActive("AfterTest"))
                        RunTime.Breakpoint ("AfterTest", "After VIMeasure");
                    
                    VI.Disconnect(rxpins);
                } // for drvMode

                double tolerance(tp.GetScalarValue()*0.10 + 0.04); // 10% +/-40mV
                FloatM1D expLo(rxppins.GetNumPins(),  (tp.GetScalarValue()/3.75 - tolerance) ); // divide by 3.75 based on 50 Ohms drive and 100 Ohms differential termination 
                FloatM1D expHi(rxppins.GetNumPins(),  (tp.GetScalarValue()/3.75 + tolerance) ); // divide by 3.75 based on 50 Ohms drive and 100 Ohms differential termination 

                std::stringstream ss;
                if (commonMode == 0)
                    ss << "rxSwing [SERDES_COM_MODE_OFF, Vswing=" << tp << "]";
                else 
                    ss << "rxSwing [SERDES_COM_MODE_ON, Vswing=" << tp << ", Vcom=" << vcomVal << "]";
                local_result = DLOG.Value(rxppins, rxSwing/3.75, expLo, expHi, "V", ss.str().c_str(), UTL_VOID, UTL_VOID, 1000+tpIdx, ER_PASS, true);  // divide by 3.75 based on 50 Ohms drive and 100 Ohms differential termination 
                test_result |= DLOG.AccumulateResults(test_result, local_result);
            } // for tpIdx

            SERDES.SetVswing (txpins, HELIOS_VSWING_DEFAULT);
            SERDES.SetCommonMode(txpins, SERDES_COM_MODE_OFF);
            SERDES.SetVcom(txpins, HELIOS_VCOM_DEFAULT);
            SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
            SERDES.Disconnect(txpins, SERDES_DCL_DC_TO_DUT);
            SERDES.Disconnect(rxpins, SERDES_DCL_DC_TO_DUT);
            SERDES.Disconnect(rxpins, SERDES_DCL_DC_TO_DUT);
        } // for commonMode
        if (!IsSim())
            CHECK(test_result == TM_PASS);
    }    
}

TEST(Emphasis)
{ 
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

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());

    PinML rxpins = "All_RXp";
    PinML txpins = "All_TXp";
    PinML pins(txpins+rxpins);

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
    SITE firstSite = ActiveSites.Begin().GetValue();    
    FloatM1D Values2(txpins.GetNumPins(), 0.0);
    Values2.SetValue(5, FloatM(0.678));
    Values2[firstSite] = 0.25;
    Values2[(SITE)(firstSite+2)][6] = 0.10;
    Values2[(SITE)(firstSite+1)][2] = HELIOS_EMPHASIS_MAX;
    Values2[(SITE)(firstSite+1)][5] = 0.15;
    Values2[(SITE)(firstSite+1)][1] = 0.03;
    SERDES.SetEmphasis(txpins, Values2);
    CHECK_EQUAL(Values2, SERDES.GetEmphasis(txpins));    
    CHECK_EQUAL(Values2, SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP)));  

    // set per-pin values using SetEmphasis(pin, value, control)
    SerdesEmphasisControlM EmphasisControl2 = SERDES_EMPHASIS_POST_TAP2;
    EmphasisControl2[firstSite]= SERDES_EMPHASIS_PRE_TAP;
    EmphasisControl2[(SITE)(firstSite+2)]= SERDES_EMPHASIS_POST_TAP1;

    FloatM1D Values3(txpins.GetNumPins(),0.51);
    Values3.SetValue(5, FloatM(0.85));
    Values3[firstSite] = 0.875;
    Values3[(SITE)(firstSite+1)][6] = 0.93;
    Values3[(SITE)(firstSite+1)][2] = HELIOS_EMPHASIS_POST_TAP2_MAX;
    Values3[(SITE)(firstSite+2)][4] = -0.33;
    Values3[(SITE)(firstSite+2)] = -0.18;
    Values3[(SITE)(firstSite+2)][2] = HELIOS_EMPHASIS_POST_TAP1_MAX;
    FloatM1D readback;

    SERDES.SetEmphasis(txpins, EmphasisControl2, Values3);
    readback = SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP));
    CHECK_EQUAL(Values3[firstSite], readback[firstSite]);

    readback = SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1));
    CHECK_EQUAL(Values3[(SITE)(firstSite+2)], readback[(SITE)(firstSite+2)]);

    readback = SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2));
    CHECK_EQUAL(Values3[(SITE)(firstSite+1)], readback[(SITE)(firstSite+1)]);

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
    RunTime.SetActiveSites(firstSite);
    Cosmos::ArrayOfInt rdArr(16); // 16 lanes per segment.
    SV3DResourceConverter allLanes(allPinsRsrc);
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        const Core::SitelessHwResource &segLanes(*segLaneItr);
        reg.setResource(segLanes); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::TX_PREEMPH,  rdArr);
        bool checkResult = checkEqualRdArr(expVal, segLanes, rdArr); // firstSite = 8 Lanes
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

TEST(Equalization)
{ 
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Equalization settings           " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_EqualizationTest");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** Test is bypassed **" << endl;
            return;
        }
    }

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());

    PinML rxpins = "All_RXp";
    PinML txpins = "All_TXp";
    PinML pins(txpins+rxpins);

    // scalar value
    SERDES.SetEqualization(rxpins, 0.25);
    CHECK_EQUAL(0.25, SERDES.GetEqualization(rxpins));   

    SERDES.SetEqualization(rxpins, 0.25, 1.35);
    CHECK_EQUAL(0.25, SERDES.GetEqualization(rxpins)); 
    FloatM1D eqDCGain;  
    CHECK_EQUAL(0.25, SERDES.GetEqualization(rxpins, eqDCGain));   
    CHECK_EQUAL(1.35, eqDCGain);   

    // set per-pin values
    txpins = "All_TXp";
    rxpins = "All_RXp";
    SITE firstSite = ActiveSites.Begin().GetValue();
    FloatM1D Values(rxpins.GetNumPins(), 0.4);
    Values.SetValue(5, FloatM(0.678));
    Values[firstSite] = 0.625;
    Values[(SITE)(firstSite+1)][2] = 0.45;
    Values[(SITE)(firstSite+2)][6] = 0.99;
    SERDES.SetEqualization(rxpins, Values);
    CHECK_EQUAL(Values, SERDES.GetEqualization(rxpins) );
    CHECK_EQUAL(Values, SERDES.GetEqualization(txpins) );

    FloatM1D Values_2(rxpins.GetNumPins(), 1.2);
    Values_2.SetValue(5, FloatM(2.856));
    Values_2[firstSite] = 2.15;
    Values_2[(SITE)(firstSite+1)][2] = 3.12;
    Values_2[(SITE)(firstSite+2)][6] = 4.55;
    SERDES.SetEqualization(rxpins, Values, Values_2);
    CHECK_EQUAL(Values, SERDES.GetEqualization(rxpins, eqDCGain) );
    CHECK_EQUAL(Values_2, eqDCGain);
    CHECK_EQUAL(Values, SERDES.GetEqualization(txpins, eqDCGain) );
    CHECK_EQUAL(Values_2, eqDCGain);

    // check Register Write
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    CHECK(!allPinsRsrc.empty());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    // Check Equalization Value
    LTXC::Helios::EqualizationConverter equalCvt;
    int expVal = equalCvt.getHwVal(0.625);
    Sites originalSites(ActiveSites);
    RunTime.SetActiveSites(firstSite);
    Cosmos::ArrayOfInt chkArr(16); // 16 lanes per segment.
    Cosmos::ArrayOfInt rdArr(4); // Equalization is a byte register, read into a 4 word array.
    SV3DResourceConverter allLanes(allPinsRsrc);
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        const Core::SitelessHwResource &segLanes(*segLaneItr);
        reg.setResource(segLanes); // Read all lanes for each segment.
        bool checkResult = false;
        if ( UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator() ) {
            reg.dmaRead(HELIOS::SV3D::RX_EQ_CTRL, chkArr);
            checkResult = checkEqualRdArr(expVal, segLanes, chkArr);
         }
        else { // RX_EQ_CTRL is a byte register (simulator does not emulate byte register read)
            reg.dmaRead(HELIOS::SV3D::RX_EQ_CTRL, rdArr);
            for(int i(0); i<chkArr.size(); ++i)
                chkArr[i] = ((unsigned char*)rdArr.getBuffer())[i];
            checkResult = checkEqualRdArr_ByteRegister(expVal, segLanes, chkArr);
        }
        CHECK_EQUAL(true, checkResult);
        if (!checkResult) {
            std::stringstream ss;
            ss << segLaneItr.getRegisterBus().getName() << "-Equalization(ExpVal=" << expVal << ")";
            printRdArr(ss.str().c_str(), chkArr);            
        }
    }
    RunTime.SetActiveSites(originalSites);
    allLanes = SV3DResourceConverter(allPinsRsrc);
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        reg.setResource(*segLaneItr); // Read all lanes for each segment.
        if ( UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator() ) {
            reg.dmaRead(HELIOS::SV3D::RX_EQ_CTRL, chkArr);       
        }
        else { // RX_EQ_CTRL is a byte register (simulator does not emulate byte register read)
            reg.dmaRead(HELIOS::SV3D::RX_EQ_CTRL, rdArr);
            for(int i(0); i<chkArr.size(); ++i)
                chkArr[i] = ((unsigned char*)rdArr.getBuffer())[i];
        }
        printRdArr(segLaneItr.getRegisterBus().getName()+"-Equalization", chkArr);
    }

    // Check Equalization DCGain Value
    LTXC::Helios::EqualizationDCGainConverter dcgainCvt;
    expVal = dcgainCvt.getHwVal(2.15);
    RunTime.SetActiveSites(firstSite);
    allLanes = SV3DResourceConverter(allPinsRsrc);
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        const Core::SitelessHwResource &segLanes(*segLaneItr);
        reg.setResource(segLanes); // Read all lanes for each segment.
        bool checkResult = false;
        if ( UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator() ) {
            reg.dmaRead(HELIOS::SV3D::RX_EQ_DCGAIN, chkArr);
            checkResult = checkEqualRdArr(expVal, segLanes, chkArr);
        }
        else {  // RX_EQ_DCGAIN is a byte register (simulator does not emulate byte register read)
            reg.dmaRead(HELIOS::SV3D::RX_EQ_DCGAIN, rdArr);
            for(int i(0); i<chkArr.size(); ++i)
                chkArr[i] = ((unsigned char*)rdArr.getBuffer())[i];
            checkResult = checkEqualRdArr_ByteRegister(expVal, segLanes, chkArr);
        }
        CHECK_EQUAL(true, checkResult);
        if (!checkResult) {
            std::stringstream ss;
            ss << segLaneItr.getRegisterBus().getName() << "-EqualizationDCGain(ExpVal=" << expVal << ")";
            printRdArr(ss.str().c_str(), chkArr);            
        }
    }

    RunTime.SetActiveSites(originalSites);
    allLanes = SV3DResourceConverter(allPinsRsrc);
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        reg.setResource(*segLaneItr); // Read all lanes for each segment.
        if ( UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator() ) {
            reg.dmaRead(HELIOS::SV3D::RX_EQ_DCGAIN, chkArr);
        }
        else {  // RX_EQ_DCGAIN is a byte register (simulator does not emulate byte register read)
            reg.dmaRead(HELIOS::SV3D::RX_EQ_DCGAIN, rdArr);
            for(int i(0); i<chkArr.size(); ++i)
                chkArr[i] = ((unsigned char*)rdArr.getBuffer())[i];
        }
        printRdArr(segLaneItr.getRegisterBus().getName()+"-EqualizationDCGain", chkArr);
    }

    SERDES.SetEqualization(pins, HELIOS_EQUALIZATION_DEFAULT, HELIOS_EQUALIZATION_DCGAIN_DEFAULT);
    CHECK_EQUAL(HELIOS_EQUALIZATION_DEFAULT, SERDES.GetEqualization(pins, eqDCGain));   
    CHECK_EQUAL(HELIOS_EQUALIZATION_DCGAIN_DEFAULT, eqDCGain);   
}

TEST(Vod)
{ 
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Vod settings                    " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_VodTest");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** Test is bypassed **" << endl;
            return;
        }
    }

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());

    PinML rxpins = "All_RX";
    PinML txpins = "All_TX";
    PinML pins(txpins+rxpins);

    // scalar value
    SERDES.SetVod(rxpins, 0.3);
    CHECK_EQUAL(0.3, SERDES.GetVod(pins));

    // set per-pin values
    txpins = "All_TXp";
    rxpins = "All_RXp";
    SITE firstSite = ActiveSites.Begin().GetValue();
    FloatM1D Values(rxpins.GetNumPins(), 0.4);
    Values.SetValue(5, FloatM(0.08));
    Values[firstSite] = 0.2;
    Values[(SITE)(firstSite+1)][3] = 0.1;
    Values[(SITE)(firstSite+2)][7] = 0.35;
    
    SERDES.SetVod(rxpins, Values);
    CHECK_EQUAL(Values, SERDES.GetVod(rxpins) );

    // check Register Write
    LTXC::Helios::LevelConverter levelCvt;
    int expVal = levelCvt.getHwVal(0.2);

    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    CHECK(!allPinsRsrc.empty());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    Sites originalSites(ActiveSites);
    RunTime.SetActiveSites(firstSite);
    Cosmos::ArrayOfInt rdArr(16); // 16 lanes per segment.
    SV3DResourceConverter allLanes(allPinsRsrc);
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        const Core::SitelessHwResource &segLanes(*segLaneItr);
        reg.setResource(segLanes); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::RX_CMP_THRESV,  rdArr);
        bool checkResult = checkEqualRdArr(expVal, segLanes, rdArr); // firstSite = 8 Lanes
        CHECK_EQUAL(true, checkResult);
        if (!checkResult) {
            std::stringstream ss;
            ss << segLaneItr.getRegisterBus().getName() << "-Vod(ExpVal=" << expVal << ")";
            printRdArrDec(ss.str().c_str(), rdArr);            
        }
    }
    RunTime.SetActiveSites(originalSites);
    allLanes = SV3DResourceConverter(allPinsRsrc);
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        reg.setResource(*segLaneItr); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::RX_CMP_THRESV,  rdArr);
        printRdArrDec(segLaneItr.getRegisterBus().getName()+"-Vod", rdArr);
    }
    SERDES.SetVod(pins, HELIOS_VOD_DEFAULT);
    CHECK_EQUAL(HELIOS_VOD_DEFAULT, SERDES.GetVod(pins));
}

namespace {
    static bool checkHomeKeepAlive(const PinML &rxPins, UnsignedM2D &failData, const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
    {
        enum { BitSize32 = 32 };

        PinML pins("AllPins");
        Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

        StringS rxName("Rx_Dataset");
        StringS patName = "ALL_ZERO";
        StringS rxInst("COUNT 4124");
        StringS rxSeqName("Rx_SEQ");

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

        SERDES.Select(rxSeqName);
        SERDES.Prepare();
        
        // ========= Handle LoadBoard inversions (old fingerboard) =========
        setupLbrdInvert(hwc, allPinsRsrc, true);

        SERDES.Start(rxSeqName, false);
        TMResultM waitStatus = SERDES.WaitForSequenceResult(rxSeqName, TM_PASS); 
        CHECK(TMResultM(TM_TIMEOUT) != waitStatus);   
        TMResultM result = SERDES.ReadEyeMeasureResult(rxPins, failData);

        bool eyePass(ValidateEyeMeasureResult(rxPins, failData, ValidateEyeMeasMode_FirstOrSecondPass));


        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", "Check HomeKeepAlive");
        }

        // cleanup
        SERDES.Stop(rxSeqName);
        SERDES.DeleteSequence(rxSeqName);
        SERDES.SetupEyeMeasure(rxPins, UTL_VOID, UTL_VOID);
        return eyePass;
    }
}

TEST(Sequence)
{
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

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    // Init
    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());

    PinML AllPins("AllPins");
    CHECK(AllPins.Valid());
        
    PinML rxpins = "All_RX";
    PinML txpins = "All_TX";
    PinML pins(txpins+rxpins);
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    CHECK(!allPinsRsrc.empty());

    SERDES.DeleteAllWaveforms();
    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);

    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);

    SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
    SERDES.SetVswing(txpins, VSWING_NORM);
    SERDES.SetVod   (rxpins, HELIOS_VOD_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
    SERDES.SetEqualization(rxpins, HELIOS_EQUALIZATION_DEFAULT, HELIOS_EQUALIZATION_DCGAIN_DEFAULT);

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
    CHECK_EQUAL(true, checkHomeKeepAlive(rxpins[0], failData, m_details, testResults_));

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

    CHECK_EQUAL(true, checkHomeKeepAlive(rxpins[0], failData, m_details, testResults_));
    CHECK_EQUAL(true, checkHomeKeepAlive(rxpins[1], failData, m_details, testResults_));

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

    CHECK_EQUAL(true, checkHomeKeepAlive(rxpins[0], failData, m_details, testResults_));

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

    CHECK_EQUAL(true, checkHomeKeepAlive(rxpins[0], failData, m_details, testResults_));
    CHECK_EQUAL(true, checkHomeKeepAlive(rxpins[1], failData, m_details, testResults_));

    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms();

    CHECK_EQUAL(true, checkHomeKeepAlive(rxpins, failData, m_details, testResults_));
    CHECK_EQUAL(true, checkHomeKeepAlive(rxpins, failData, m_details, testResults_));

    // Cleanup
    SERDES.DeleteAllWaveforms();
    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);
    SERDES.Disconnect("AllPins", SERDES_DCL_TO_DUT);
}

TEST(Dataset)
{ 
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
    // ========= LoadBoard Check =========
        
    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());

    PinML AllPins("AllPins");
    CHECK(AllPins.Valid());

    PinML rxpins = "All_RX";
    PinML txpins = "All_TX";
    PinML pins(txpins+rxpins);
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    CHECK(!allPinsRsrc.empty());

    SERDES.DeleteAllWaveforms();
    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);

    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);

    SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
    SERDES.SetVswing(txpins, VSWING_NORM);
    SERDES.SetVod   (rxpins, HELIOS_VOD_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
    SERDES.SetEqualization(rxpins, HELIOS_EQUALIZATION_DEFAULT, HELIOS_EQUALIZATION_DCGAIN_DEFAULT);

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

    DatasetStruct RxStruct("Compare", "", "", "COUNT 4, RPT 256"); 
    UnsignedM1D RxSymbolData(1, 0x02AA02AA);
    StringS1D RxSymbolInstr (pins.GetNumPins(), "");
    SERDES.DefineDataset("RX_DS", rxpins, RxStruct, RxSymbolData, RxSymbolInstr);
    SERDES.DefineSequence("RX_Sequence", rxpins, SERDES_DISPARITY_NONE, 16);
    SERDES.AddDataset("RX_Sequence", "RX_DS"); 
    SERDES.EndSequence("RX_Sequence");

    // Start Sequences        
    SERDES.Select("TX_Sequence");      
    SERDES.Select("RX_Sequence");      
    SERDES.Prepare();

    SERDES.Start("TX_Sequence", false); 
    TMResultM txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS);

    // setup loopback after starting TX.  Tx setup could clear out prior settings.

    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, false);
     
    SERDES.Start("RX_Sequence", false);      
    TMResultM rxWaitStatus = SERDES.WaitForSequenceResult("RX_Sequence", TM_PASS);

    // Check Result
    SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(pins);
    CHECK_EQUAL(expAlarms, tstAlarms);
    CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);
    CHECK_EQUAL(TMResultM(TM_PASS), rxWaitStatus);

    UnsignedM1D errCount(rxpins.GetNumPins(), 0);
    SERDES.ReadCounter(rxpins, SERDES_FAIL_COUNTER, errCount, 0);
    CHECK_EQUAL(0, errCount); 

    SerdesStatusM1D expStatus(rxpins.GetNumPins(), SERDES_STATUS_IDLE);
    SerdesStatusM1D rxStatus = SERDES.ReadStatus(rxpins, expStatus);
    CHECK_EQUAL(expStatus, rxStatus);

    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "Dataset");
    }

    // End
    SERDES.DeleteAllWaveforms();
    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);
    SERDES.Disconnect("AllPins", SERDES_DCL_TO_DUT);
}

TEST(Wavelet)
{ 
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
    // ========= LoadBoard Check =========

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());

    PinML AllPins("AllPins");
    CHECK(AllPins.Valid());

    PinML rxpins = "All_RX";
    PinML txpins = "All_TX";
    PinML pins(txpins+rxpins);
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    CHECK(!allPinsRsrc.empty());

    SERDES.DeleteAllWaveforms();
    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);

    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);

    SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
    SERDES.SetVswing(txpins, VSWING_NORM);
    SERDES.SetVod   (rxpins, HELIOS_VOD_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
    SERDES.SetEqualization(rxpins, HELIOS_EQUALIZATION_DEFAULT, HELIOS_EQUALIZATION_DCGAIN_DEFAULT);

    SerdesAlarmsM1D expAlarms(pins.GetNumPins(), SERDES_ALARM_NONE);
    SerdesAlarmsM1D initAlarms = SERDES.ReadAlarms(pins);
    CHECK_EQUAL(expAlarms, initAlarms);

    // Define Sequences
    UnsignedM1D userData(1024, 0x02AA02AA);
    SERDES.DefineSendWaveform("TX_Waveform", txpins, userData);
    SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_NONE, 16);
    SERDES.AddWavelet("TX_Sequence", "TX_Waveform", "RPT INF");
    SERDES.EndSequence("TX_Sequence");

    DatasetStruct RxStruct("Compare", "", "", "COUNT 4, RPT 256"); 
    UnsignedM1D RxSymbolData(1, 0x02AA02AA);
    StringS1D RxSymbolInstr (pins.GetNumPins(), "");
    SERDES.DefineDataset("RX_DS", rxpins, RxStruct, RxSymbolData, RxSymbolInstr);
    SERDES.DefineSequence("RX_Sequence", rxpins, SERDES_DISPARITY_NONE, 16);
    SERDES.AddDataset("RX_Sequence", "RX_DS"); 
    SERDES.EndSequence("RX_Sequence");

    // Start Sequences        
    SERDES.Select("TX_Sequence");      
    SERDES.Select("RX_Sequence");      
    SERDES.Prepare();

    SERDES.Start("TX_Sequence", false); 
    TMResultM txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS);

    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, false);
     
    SERDES.Start("RX_Sequence", false);      
    TMResultM rxWaitStatus = SERDES.WaitForSequenceResult("RX_Sequence", TM_PASS);

    // Check Result
    SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(pins);
    CHECK_EQUAL(expAlarms, tstAlarms);
    CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);
    CHECK_EQUAL(TMResultM(TM_PASS), rxWaitStatus);
    
    UnsignedM1D errCount(rxpins.GetNumPins(), 0);
    SERDES.ReadCounter(rxpins, SERDES_FAIL_COUNTER, errCount, 0);
    CHECK_EQUAL(0, errCount); 

    SerdesStatusM1D expStatus(rxpins.GetNumPins(), SERDES_STATUS_IDLE);
    SerdesStatusM1D rxStatus = SERDES.ReadStatus(rxpins, expStatus);
    CHECK_EQUAL(expStatus, rxStatus);

    // End
    SERDES.DeleteAllWaveforms();
    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);
    SERDES.Disconnect("AllPins", SERDES_DCL_TO_DUT);
}

namespace { // Fanout functions
    enum FanOutMode {
        FanOutMode_X1,
        FanOutMode_X2,
        FanOutMode_X4,
        FanOutMode_X8
    };

    static void checkFanoutResult(const char *seqName, const PinML &rxPins, const PinML &pins, TM_RESULT expResult, FanOutMode expFanOutMode, bool eyeMeasure=false)
    {
        IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

        { // Print Reg Values
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
            Core::Register &reg(hwc.getRegister());

            SV3DResourceConverter rxLanes(UTL_GetInternalPinML(rxPins).GetFilteredTesterBusResource());
            for(Core::SlotRsrcIter slotLaneItr(rxLanes); !slotLaneItr.atEnd(); ++slotLaneItr) {
                reg.setResource(slotLaneItr.getFirstResourceItem());
                unsigned int fanOutMode = reg.read (HELIOS::SV3D::GBL_TX_FANOUT);
                std::cout << "SequenceName=" << seqName << ", Slot=" << slotLaneItr.getSlotId() << ", FanOutMode HW Value = " << fanOutMode << std::endl;
                CHECK_EQUAL(expFanOutMode, fanOutMode);
            }
        }
        TMResultM rxWaitStatus = SERDES.WaitForSequenceResult(seqName, expResult);
       
        // Check Result
        SerdesAlarmsM1D expAlarms(pins.GetNumPins(), SERDES_ALARM_NONE);
        SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(pins);
        CHECK_EQUAL(expAlarms, tstAlarms);
        if (!eyeMeasure) CHECK_EQUAL(TMResultM(expResult), rxWaitStatus);

        UnsignedM1D errCount(rxPins.GetNumPins(), 0);
        SERDES.ReadCounter(rxPins, SERDES_FAIL_COUNTER, errCount, 0);
        if (!eyeMeasure && (expResult == TM_PASS)) { CHECK_EQUAL(0, errCount); }
        if (!eyeMeasure && (expResult == TM_PASS) && (0 != errCount)) { PrintUnsignedM1D(errCount, "errorCount"); } 

        SerdesStatusM1D expReadStatus(rxPins.GetNumPins(), SERDES_STATUS_IDLE);
        if (expResult == TM_FAIL) { expReadStatus = SERDES_STATUS_SYNC_KEY_TIMEOUT; }

        for (int ii=0; ii<rxPins.GetNumPins(); ++ii)
            if (rxPins[ii].GetPinType() == "serdes_null")
                expReadStatus.SetValue(ii, SERDES_STATUS_NO_ERROR);

        SerdesStatusM1D rxReadStatus = SERDES.ReadStatus(rxPins, expReadStatus);
        if (!eyeMeasure) CHECK_EQUAL(expReadStatus, rxReadStatus);
        CheckReadStatus (rxPins, rxReadStatus, expReadStatus);

        if (eyeMeasure) {
            UnsignedM2D failData;
            TMResultM eyeResult = SERDES.ReadEyeMeasureResult(rxPins, failData);

            ValidateEyeMeasMode validateMode = ValidateEyeMeasMode_FirstOrSecondPass;
            if (expResult == TM_FAIL)
                validateMode = ValidateEyeMeasMode_AllFail;
            bool resultValidate(ValidateEyeMeasureResult(rxPins, failData, validateMode));
            PrintEyeMeasureResultWithStatus(rxPins, failData, rxReadStatus, GetValidateEyeMeasModeName(validateMode));
            if (!IsSim()) {
                CHECK(resultValidate);
            }
        }
    }

    static void doFanoutTest(const PinML &testTxPins1, const PinML &testRxPins11, const PinML &testRxPins12, 
                             const PinML &testTxPins2, const PinML &testRxPins21, const PinML &testRxPins22, 
                             const UnsignedS2D &symbolData1, const UnsignedS2D &symbolData2, FanOutMode fanOutMode)
    {
        IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

        PinML txpins = "Fanout_TXp";
        PinML rxpins = "Fanout_RXp";
        PinML pins(txpins+rxpins);
        Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
        CHECK(!allPinsRsrc.empty());

        SERDES.DeleteAllWaveforms();
        SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);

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

        setupLaneCompensation(txpins, rxpins, VSWING_NORM, dataRate);

        SERDES.SetVod   (rxpins, HELIOS_VOD_DEFAULT);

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

        DatasetStruct RxStruct11("Compare", "", "", "COUNT 1408"); 
        SERDES.DefineDataset("RX_DS11", testRxPins11, RxStruct11, symbolData1, SymbolInstr1);
        SERDES.DefineSequence("RX_Sequence11", testRxPins11, SERDES_DISPARITY_NONE, 20);
        SERDES.AddDataset("RX_Sequence11", "RX_DS11"); 
        SERDES.EndSequence("RX_Sequence11");

        DatasetStruct RxStruct12("Compare", "", "", "COUNT 1408"); 
        StringS1D RxSymbolInstr12 (testRxPins12.GetNumPins(), "");
        SERDES.DefineDataset("RX_DS12", testRxPins12, RxStruct12, symbolData1, SymbolInstr1);
        SERDES.DefineSequence("RX_Sequence12", testRxPins12, SERDES_DISPARITY_NONE, 20);
        SERDES.AddDataset("RX_Sequence12", "RX_DS12"); 
        SERDES.EndSequence("RX_Sequence12");

        StringS1D SymbolInstr2 (testTxPins2.GetNumPins(), "");

        DatasetStruct TxStruct2("Drive", "", "", "COUNT 128, RPT INF"); 
        SERDES.DefineDataset("TX_DS2", testTxPins2, TxStruct2, symbolData2, SymbolInstr2);
        SERDES.DefineSequence("TX_Sequence2", testTxPins2, SERDES_DISPARITY_NONE, 20);
        SERDES.AddDataset("TX_Sequence2", "TX_DS2"); 
        SERDES.EndSequence("TX_Sequence2");

        DatasetStruct RxStruct21("Compare", "", "", "COUNT 1408"); 
        SERDES.DefineDataset("RX_DS21", testRxPins21, RxStruct21, symbolData2, SymbolInstr2);
        SERDES.DefineSequence("RX_Sequence21", testRxPins21, SERDES_DISPARITY_NONE, 20);
        SERDES.AddDataset("RX_Sequence21", "RX_DS21"); 
        SERDES.EndSequence("RX_Sequence21");

        DatasetStruct RxStruct22("Compare", "", "", "COUNT 1408"); 
        SERDES.DefineDataset("RX_DS22", testRxPins22, RxStruct22, symbolData2, SymbolInstr2);
        SERDES.DefineSequence("RX_Sequence22", testRxPins22, SERDES_DISPARITY_NONE, 20);
        SERDES.AddDataset("RX_Sequence22", "RX_DS22"); 
        SERDES.EndSequence("RX_Sequence22");

        // Start Sequences        
        SERDES.Select("TX_Sequence1");
        SERDES.Select("RX_Sequence11");      
        SERDES.Select("RX_Sequence12");      
        SERDES.Select("TX_Sequence2");      
        SERDES.Select("RX_Sequence21");      
        SERDES.Select("RX_Sequence22");      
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

        // setup loopback after starting TX.  Tx setup could clear out prior settings.

        // ========= Handle LoadBoard inversions (old fingerboard) =========
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        setupLbrdInvert(hwc, allPinsRsrc, false);

        // compare on primary channels     
        std::cout << "Test_1a: Start Tx on PRIMARY channels and compare on PRIMARY channels" << std::endl;
        SERDES.Start("RX_Sequence11", false);     
        checkFanoutResult("RX_Sequence11", testRxPins11, pins, TM_PASS, fanOutMode);

        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", "Rx_Sequence11");
        }
        SERDES.Stop("RX_Sequence11"); 

        // compare on non-primary channels     
        std::cout << "Test_1b: Start Tx on PRIMARY channels and compare on non-PRIMARY channels" << std::endl;
        SERDES.Start("RX_Sequence12", false); 
        checkFanoutResult("RX_Sequence12", testRxPins12, pins, TM_FAIL, fanOutMode);

        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", "Rx_Sequence12");
        }
        SERDES.Stop("RX_Sequence12"); 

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

            // setup loopback after starting TX.  Tx setup could clear out prior settings.

            // ========= Handle LoadBoard inversions (old fingerboard) =========
            setupLbrdInvert(hwc, allPinsRsrc, false);

            // compare on primary channels     
            std::cout << "Test_2a: Start Tx on non-PRIMARY channels and compare on PRIMARY channels" << std::endl;

            SERDES.SetupEyeMeasure(testRxPins21, timeData, levelData);
            SERDES.Start("RX_Sequence21", false);     
            checkFanoutResult("RX_Sequence21", testRxPins21, pins, TM_FAIL, fanOutMode, true);

            if (RunTime.BreakpointActive("AfterTest")){
                RunTime.Breakpoint ("AfterTest", "Rx_Sequence21");
            }
            SERDES.Stop("RX_Sequence21");     
            SERDES.SetupEyeMeasure(testRxPins21, UTL_VOID, UTL_VOID);

            // compare on non-primary channels     
            std::cout << "Test_2b: Start Tx on non-PRIMARY channels and compare on non-PRIMARY channels" << std::endl;

            SERDES.SetupEyeMeasure(testRxPins22, timeData, levelData);
            SERDES.Start("RX_Sequence22", false); 
            checkFanoutResult("RX_Sequence22", testRxPins22, pins, TM_PASS, fanOutMode, true);

            if (RunTime.BreakpointActive("AfterTest")){
                RunTime.Breakpoint ("AfterTest", "Rx_Sequence22");
            }
            SERDES.Stop("RX_Sequence22");     
            SERDES.SetupEyeMeasure(testRxPins22, UTL_VOID, UTL_VOID);

            SERDES.Stop("TX_Sequence2");     

        }
        // End
        SERDES.DeleteAllWaveforms();
        SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);
        SERDES.SetVswing(txpins, VSWING_NORM);
        SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
        SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
        SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
        SERDES.SetEqualization(rxpins, HELIOS_EQUALIZATION_DEFAULT, HELIOS_EQUALIZATION_DCGAIN_DEFAULT);
        SERDES.Disconnect("Fanout_All", SERDES_DCL_TO_DUT);
    }
}

TEST(FanoutX1Mode)
{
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
    // ========= LoadBoard Check =========

    Loadboard* lb = (Loadboard *)TR_FindSymbol("fanout_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_2 : SITE_1);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }       

    UnitTestSetupObjects baseSetup ("FanOutX1ModeSetup");
    CHECK(baseSetup.Valid());

    PinML testTxPins1 = "Pin_T2p + Pin_T3p + Pin_T6p + Pin_T11p + Pin_T12p + Pin_T18p + Pin_T23p + Pin_T29p + Pin_T31p";
    PinML testRxPins11 = "Pin_R2p + Pin_R3p + Pin_R6p + Pin_R11p + Pin_R12p + Pin_R18p + Pin_R23p + Pin_R29p + Pin_R31p";
    PinML testRxPins12 = "Pin_R7p + Pin_R8p + Pin_R9p + Pin_R10p + Pin_R15p + Pin_R17p + Pin_R20p + Pin_R21p + Pin_R26p";

    // dummy values so that we can use doFanoutTest()
    PinML testTxPins2 = "Pin_T2p + Pin_T3p + Pin_T6p + Pin_T11p + Pin_T12p + Pin_T18p + Pin_T23p + Pin_T29p + Pin_T31p";
    PinML testRxPins21 = "Pin_R2p + Pin_R3p + Pin_R6p + Pin_R11p + Pin_R12p + Pin_R18p + Pin_R23p + Pin_R29p + Pin_R31p";
    PinML testRxPins22 = "Pin_R7p + Pin_R8p + Pin_R9p + Pin_R10p + Pin_R15p + Pin_R17p + Pin_R20p + Pin_R21p + Pin_R26p";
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

    doFanoutTest(testTxPins1, testRxPins11, testRxPins12, testTxPins2, testRxPins21, testRxPins22, SymbolData1, SymbolData2, FanOutMode_X1);
}

TEST(FanoutX2Mode)
{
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
    // ========= LoadBoard Check =========

    Loadboard* lb = (Loadboard *)TR_FindSymbol("fanout_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_2 : SITE_1);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }       

    UnitTestSetupObjects baseSetup ("FanOutX2ModeSetup");
    CHECK(baseSetup.Valid());

    PinML testTxPins1  = "Pin_T2p + Pin_T9p + Pin_T21p + Pin_T26p"; // primary channels of each group
    PinML testRxPins11 = "Pin_R2p + Pin_R9p + Pin_R21p + Pin_R26p"; // primary
    PinML testRxPins12 = "Pin_R6p + Pin_R11p + Pin_R24p + Pin_R28p"; // non-primary

    PinML testTxPins2  = "Pin_T7p + Pin_T12p + Pin_T20p + Pin_T27p"; // non-primary channels of each group
    PinML testRxPins21 = "Pin_R3p + Pin_R10p + Pin_R17p + Pin_R25p"; // primary
    PinML testRxPins22 = "Pin_R7p + Pin_R12p + Pin_R20p + Pin_R27p"; // non-primary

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

    doFanoutTest(testTxPins1, testRxPins11, testRxPins12, testTxPins2, testRxPins21, testRxPins22, SymbolData1, SymbolData2, FanOutMode_X2);
}

TEST(FanoutX4Mode)
{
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
    // ========= LoadBoard Check =========
        
    Loadboard* lb = (Loadboard *)TR_FindSymbol("fanout_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_2 : SITE_1);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    UnitTestSetupObjects baseSetup ("FanOutX4ModeSetup");
    CHECK(baseSetup.Valid());

    PinML testTxPins1  = "Pin_T2p + Pin_T3p + Pin_T17p + Pin_T21p"; // primary channels of each group
    PinML testRxPins11 = "Pin_R2p + Pin_R3p + Pin_R17p + Pin_R21p"; // primary
    PinML testRxPins12 = "Pin_R6p + Pin_R7p + Pin_R20p + Pin_R24p"; // non-primary
//    PinML testRxPins12 = "Pin_R6p + Pin_R15p + Pin_R20p + Pin_R24p"; // non-primary ch_15 does not work

    PinML testTxPins2  = "Pin_T9p + Pin_T15p + Pin_T25p + Pin_T26p"; // non-primary channels of each group 
    PinML testRxPins21 = "Pin_R1p + Pin_R3p + Pin_R17p + Pin_R18p"; // primary
    PinML testRxPins22 = "Pin_R9p + Pin_R15p + Pin_R25p + Pin_R26p"; // non-primary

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

    doFanoutTest(testTxPins1, testRxPins11, testRxPins12, testTxPins2, testRxPins21, testRxPins22, SymbolData1, SymbolData2, FanOutMode_X4);
}

TEST(FanoutX8Mode)
{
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
    // ========= LoadBoard Check =========        

    Loadboard* lb = (Loadboard *)TR_FindSymbol("fanout_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_2 : SITE_1);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    UnitTestSetupObjects baseSetup ("FanOutX8ModeSetup");
    CHECK(baseSetup.Valid());

    PinML testTxPins1  = "Pin_T2p + Pin_T3p"; // primary channels of each group
    PinML testRxPins11 = "Pin_R2p + Pin_R3p"; // primary
    PinML testRxPins12 = "Pin_R10p + Pin_R31p"; // non-primary

    PinML testTxPins2  = "Pin_T23p + Pin_T9p"; // non-primary channels of each group
    PinML testRxPins21 = "Pin_R3p + Pin_R1p"; // primary
    PinML testRxPins22 = "Pin_R23p + Pin_R9p"; // non-primary

/*  TB1 ch_23 issue
    PinML testTxPins2  = "Pin_T23p + Pin_T9p"; // non-primary channels of each group
    PinML testRxPins21 = "Pin_R3p + Pin_R1p"; // primary
    PinML testRxPins22 = "Pin_R23p + Pin_R9p"; // non-primary
*/

    // Define UserPattern
    UnsignedS2D SymbolData1(testTxPins1.GetNumPins(), 1);
    SymbolData1[0][0] = 0x5197a; // Tx2
    SymbolData1[1][0] = 0x5298a; // Tx3

    UnsignedS2D SymbolData2(testTxPins2.GetNumPins(), 1);
    SymbolData2[0][0] = 0x692bb; // Tx2
    SymbolData2[1][0] = 0x6000c; // Tx3

    doFanoutTest(testTxPins1, testRxPins11, testRxPins12, testTxPins2, testRxPins21, testRxPins22, SymbolData1, SymbolData2, FanOutMode_X8);
}

TEST(Sequence_sites)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Sequence Sites                  " << std::endl;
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

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24_shared", EV_LOADBOARD);

    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    UnitTestSetupObjects baseSetup ("SequenceSetup");
    CHECK(baseSetup.Valid());

    PinML AllPins("AllPins");
    CHECK(AllPins.Valid());

    PinML txpins = "All_TX";
    PinML rxpins = "All_RX";
    PinML pins(txpins+rxpins);
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    CHECK(!allPinsRsrc.empty());

    SERDES.DeleteAllWaveforms();
    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);

    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);

    SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
    SERDES.SetVswing(txpins, VSWING_NORM);
    SERDES.SetVod   (rxpins, HELIOS_VOD_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), -0.3);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
    SERDES.SetEqualization(rxpins, HELIOS_EQUALIZATION_DEFAULT, HELIOS_EQUALIZATION_DCGAIN_DEFAULT);

    SerdesAlarmsM1D expAlarms(pins.GetNumPins(), SERDES_ALARM_NONE);
    SerdesAlarmsM1D initAlarms = SERDES.ReadAlarms(pins);
    CHECK_EQUAL(expAlarms, initAlarms);

    // Define Sequences
    PinML testTxPins1  = "port1_T2p";
    PinML testRxPins1 = "port1_R2p";

    UnsignedS2D SymbolData1(testTxPins1.GetNumPins(), 1);
    SymbolData1[0][0] = 0x12345678;
    StringS1D SymbolInstr1 (testTxPins1.GetNumPins(), "");

    DatasetStruct TxStruct1("Drive", "", "", "COUNT 64, RPT INF"); 
    SERDES.DefineDataset("TX_DS1", testTxPins1, TxStruct1, SymbolData1, SymbolInstr1);
    SERDES.DefineSequence("TX_Sequence1", testTxPins1, SERDES_DISPARITY_NONE, 32);
    SERDES.AddDataset("TX_Sequence1", "TX_DS1"); 
    SERDES.EndSequence("TX_Sequence1");

    DatasetStruct RxStruct11("Compare", "", "", "TRACK ON, COUNT 512"); 
    SERDES.DefineDataset("RX_DS1", testRxPins1, RxStruct11, SymbolData1, SymbolInstr1);
    SERDES.DefineSequence("RX_Sequence1", testRxPins1, SERDES_DISPARITY_NONE, 32);
    SERDES.AddDataset("RX_Sequence1", "RX_DS1"); 
    SERDES.EndSequence("RX_Sequence1");

    PinML testTxPins2 = "port2_T4p + port1_T4p + port2_T1p"; // port2_T4p (normal); port1_T4p (shared); port2_T1p (null)
    PinML testRxPins2 = "port2_R4p + port1_R4p + port2_R1p";

    UnsignedS2D SymbolData2(testTxPins2.GetNumPins(), 1);
    SymbolData2[0][0] = 0x87654321;
    SymbolData2[1][0] = 0x11358654;

    StringS1D SymbolInstr2 (testTxPins2.GetNumPins(), "");

    DatasetStruct TxStruct2("Drive", "", "", "COUNT 64, RPT INF"); 
    SERDES.DefineDataset("TX_DS2", testTxPins2, TxStruct2, SymbolData2, SymbolInstr2);
    SERDES.DefineSequence("TX_Sequence2", testTxPins2, SERDES_DISPARITY_NONE, 32);
    SERDES.AddDataset("TX_Sequence2", "TX_DS2"); 
    SERDES.EndSequence("TX_Sequence2");

    DatasetStruct RxStruct2("Compare", "", "", "TRACK ON, COUNT 512"); 
    SERDES.DefineDataset("RX_DS2", testRxPins2, RxStruct2, SymbolData2, SymbolInstr2);
    SERDES.DefineSequence("RX_Sequence2", testRxPins2, SERDES_DISPARITY_NONE, 32);
    SERDES.AddDataset("RX_Sequence2", "RX_DS2"); 
    SERDES.EndSequence("RX_Sequence2");

    // Start Sequences        
    SERDES.Select("TX_Sequence1");
    SERDES.Select("RX_Sequence1");      
    SERDES.Select("TX_Sequence2");
    SERDES.Select("RX_Sequence2");      
    SERDES.Prepare();
    SITE maxSite((SYS.GetNumberOfIMAModules() > 1) ? SITE_6 : SITE_3);
    bool UseSecondSlot(maxSite == SITE_6 ? true : false);

    Sites origSites(ActiveSites);

    // Test_1: Start on all sites which includes primary channel of Fanout Group

    if (UseSecondSlot)
        RunTime.SetActiveSites(SITE_1+SITE_3+SITE_4+SITE_6);
    else
        RunTime.SetActiveSites(SITE_1+SITE_3);

    SERDES.Start("TX_Sequence1", false); 
    TMResultM txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence1", TM_PASS);
    CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);

    // setup loopback after starting TX.  Tx setup could clear out prior settings.

    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, false);

    // compare on primary channels     
    SERDES.Start("RX_Sequence1", false);     
    checkFanoutResult("RX_Sequence1", testRxPins1, pins, TM_PASS, FanOutMode_X4);

    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "Sites_1_3");
    }

    SERDES.Stop("RX_Sequence1");      
    SERDES.Stop("TX_Sequence1");

    // Test_2: Disable the site which has primary channel of Fanout Group & repeat the test

    if (UseSecondSlot)
        RunTime.SetActiveSites(SITE_2+SITE_3+SITE_5+SITE_6);
    else
        RunTime.SetActiveSites(SITE_2+SITE_3);

    SERDES.Start("TX_Sequence1", false); 
    txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence1", TM_PASS);
    CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);

    // setup loopback after starting TX.  Tx setup could clear out prior settings.

    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, false);

    // compare on primary channels     
    SERDES.Start("RX_Sequence1", false);     
    checkFanoutResult("RX_Sequence1", testRxPins1, pins, TM_PASS, FanOutMode_X4);

    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "Sites_2_3");
    }

    SERDES.Stop("RX_Sequence1");      
    SERDES.Stop("TX_Sequence1");

    // Test_3: Try shared pin (port1_T4p)
    
    if (LoadedSites.GetLargestSite() > SITE_3)
        RunTime.SetActiveSites(SITE_1+SITE_3+SITE_4+SITE_6);
    else
        RunTime.SetActiveSites(SITE_1+SITE_3);

    // EyeMeasure setup
    FloatM1D timeData(2, 0.40);
    timeData.SetValue(1, 0.60);
    FloatM1D levelData(2, 0.0);  
    SERDES.SetupEyeMeasure(testRxPins2, timeData, levelData);

    SERDES.Start("TX_Sequence2", false); 
    txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence2", TM_PASS);
    CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);

    // setup loopback after starting TX.  Tx setup could clear out prior settings.

    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, false);

    // compare on primary channels     
    SERDES.Start("RX_Sequence2", false);     
    checkFanoutResult("RX_Sequence2", testRxPins2, pins, TM_PASS, FanOutMode_X4, true);

    // check result
    UnsignedM2D failData;
    TMResultM result = SERDES.ReadEyeMeasureResult(testRxPins2, failData);
    //CHECK_EQUAL(TM_PASS, result);
    // The API returns combined result (Pass/Fail) for all points for all pins.  Here we want to check error counts for each pin individually.
    // If atlease one of first two points for each pin pass, we consider that to be validation of EyeMeasure.
    bool eyeMeasureTestResult = ValidateEyeMeasureResult(testRxPins2, failData);

    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "Sites_1_3_shared");
    }

    SERDES.Stop("RX_Sequence2");      
    SERDES.Stop("TX_Sequence2");

    RunTime.SetActiveSites(origSites); // Set back to all sites 

    // End
    SERDES.DeleteAllWaveforms();
    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);
    SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
}

TEST(BuiltInPatTest)
{
    std::cout << std::endl << "-----------------------------------------------" << std::endl;
    std::cout              << "Performing BuiltIn Pat Test (32Bit per Symbol) " << std::endl;
    std::cout              << "-----------------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_BuiltInPatTest");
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

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    Cosmos::CpuTickTime tagSetup0;
    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());
    Cosmos::CpuTickTime tagSetup1;

    PinML AllPins("AllPins");
    CHECK(AllPins.Valid());
        
    PinML txpins("All_TXp");
    PinML rxpins("All_RXp");
    PinML pins(txpins+rxpins);
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    CHECK(!allPinsRsrc.empty());
    Core::Register &reg(hwc.getRegister());

    std::vector<std::string> validBuiltIns; 
    std::vector<std::string> validBuiltIns_min = {"PRBS5_INV","PRBS7","TOGGLE","ALL_ONE","ALL_ZERO","K28_5"}; 
    std::vector<std::string> validBuiltIns_mid = {"PRBS5_INV","PRBS7","PRBS9_INV","PRBS11","PRBS13_INV","PRBS15","PRBS21_INV","PRBS23",
                                              "TOGGLE","ALL_ONE","ALL_ZERO","K28_5"}; 
    std::vector<std::string> validBuiltIns_ext = {"PRBS5","PRBS5_INV","PRBS7","PRBS7_INV","PRBS9","PRBS9_INV",
                                              "PRBS11","PRBS11_INV","PRBS13","PRBS13_INV","PRBS15","PRBS15_INV",
                                              "PRBS21","PRBS21_INV","PRBS23","PRBS23_INV",//"PRBS31","PRBS31_INV", PRBS31 will take 1hour as coded.
                                              "TOGGLE","ALL_ONE","ALL_ZERO","K28_5"}; 
        
    if ( IsExtendTest() ) validBuiltIns = validBuiltIns_ext;
    else  validBuiltIns = validBuiltIns_min;
    // This loop is added to test if burst is triggered when only Segment_2 pins are involved (SPR170499)
    for (int jj=0; jj < 3; ++jj) {

        if (jj==0) { // Segment_1 only
            txpins = "port1_T1p"; 
            rxpins = "port1_R1p";
            cout << "\n***** TEST_1: Segment_1 pins only, TxPins=" <<txpins<<": "<<UTL_GetInternalPinML(txpins).GetFilteredTesterBusResource()
                 << "\n                                   RxPins=" <<rxpins<<": "<<UTL_GetInternalPinML(rxpins).GetFilteredTesterBusResource()
                 <<std::endl;
        }
        else if (jj==1) { // Segment_2 only
            txpins = "port2_T1p"; 
            rxpins = "port2_R1p";
            cout << "\n***** TEST_2: Segment_2 pins only, TxPins=" <<txpins<<": "<<UTL_GetInternalPinML(txpins).GetFilteredTesterBusResource()
                 << "\n                                   RxPins=" <<rxpins<<": "<<UTL_GetInternalPinML(rxpins).GetFilteredTesterBusResource()
                 <<std::endl;
        }
        else {
            txpins = "All_TXp";
            rxpins = "All_RXp";
            cout << "\n***** TEST_3: Segment_1 and Segment_2 pins, TxPins=" <<txpins<<": "<<UTL_GetInternalPinML(txpins).GetFilteredTesterBusResource()
                 << "\n                                            RxPins=" <<rxpins<<": "<<UTL_GetInternalPinML(rxpins).GetFilteredTesterBusResource()
                 <<std::endl;
        }
        pins = (txpins + rxpins);
        allPinsRsrc = UTL_GetInternalPinML(pins).GetFilteredTesterBusResource();

        SERDES.DeleteAllWaveforms();
        SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);

        SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);

        SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
        SERDES.SetVswing(txpins, 0.6);
        SERDES.SetVod   (rxpins, HELIOS_VOD_DEFAULT);
        SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
        SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
        SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
        SERDES.SetCompareMode(rxpins, SERDES_CMP_MODE_PATTERN);
        SERDES.SetEqualization(rxpins, HELIOS_EQUALIZATION_DEFAULT, HELIOS_EQUALIZATION_DCGAIN_DEFAULT);

        SerdesAlarmsM1D expAlarms(pins.GetNumPins(), SERDES_ALARM_NONE);
        SerdesAlarmsM1D initAlarms = SERDES.ReadAlarms(pins);
        CHECK_EQUAL(expAlarms, initAlarms);

        for (int i = 0; i < validBuiltIns.size(); ++i) {
            const std::string &testPat(validBuiltIns[i]);
            Cosmos::CpuTickTime tagSeq0;
            int expSymCount; // Must match compare count value.
            if ( ( testPat.compare(0,4,"PRBS") == 0 ) && (testPat.compare(testPat.size()-4, 4, "_INV") == 0) ) {
                expSymCount = stoi(testPat.substr(4, testPat.size() - 4 - 4)); /* - _INV - PRBS */
                expSymCount = (2 << (expSymCount-1)) - 1;
            }
            else if ( ( testPat.compare(0,4,"PRBS") == 0 )) {
                expSymCount = stoi(testPat.substr(4, testPat.size() - 4));
                expSymCount = (2 << (expSymCount-1)) - 1;
            }
            else {
                expSymCount = 4124;
            }
            if ((expSymCount > 25000) && (jj != 2))
                continue; // only do long patterns on all pins.

            std::cout << "\nTesting " << testPat << "... SymCount=" << expSymCount << std::endl;

            StringS instructionString = "COUNT "+CONV.UnsignedToString(expSymCount) + ", RPT INF";
            DatasetStruct TxDS("Drive",   "", testPat.c_str(), instructionString);
            DatasetStruct RxDS("Compare", "", testPat.c_str(), "COUNT "+CONV.UnsignedToString(expSymCount));
            SERDES.DefineDataset("TX_DataSet", txpins, TxDS);
            SERDES.DefineDataset("RX_DataSet", rxpins, RxDS);

            enum { BitSize32 = 32 };
            SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_NONE, BitSize32); 
            SERDES.AddDataset("TX_Sequence", "TX_DataSet"); 
            SERDES.EndSequence("TX_Sequence");

            SERDES.DefineSequence("RX_Sequence", rxpins, SERDES_DISPARITY_NONE, BitSize32);
            SERDES.AddDataset("RX_Sequence", "RX_DataSet"); 
            SERDES.EndSequence("RX_Sequence");
            Cosmos::CpuTickTime tagSeq1;

            Cosmos::CpuTickTime tagLoad0;
            SERDES.Select("TX_Sequence");
            SERDES.Select("RX_Sequence");
            SERDES.Prepare();
            Cosmos::CpuTickTime tagLoad1;

            Cosmos::CpuTickTime tagTx0;
            SERDES.Start("TX_Sequence", false); // Start transmitter (immediate).
            TMResultM txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.
            Cosmos::CpuTickTime tagTx1;

            std::size_t found = testPat.find("INV");
            bool doLoadBoardInvert = (found!=std::string::npos || testPat == "ALL_ZERO" || testPat == "K28_5") ? false : true;
            // ========= Handle LoadBoard inversions (old fingerboard) =========
            setupLbrdInvert(hwc, allPinsRsrc, doLoadBoardInvert);

            unsigned int expTestCount(BitSize32 * expSymCount);
            UnsignedM1D expErrorCountM1D(rxpins.GetNumPins(), 0);
            UnsignedM1D errorCount(rxpins.GetNumPins(), 0);

            Cosmos::CpuTickTime tagRx0;
            SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
            TMResultM rxWaitStatus = SERDES.WaitForSequenceResult("RX_Sequence", TM_PASS); // Start reciever checking (immediate).
            Cosmos::CpuTickTime tagRx1;
            SERDES.ReadCounter(rxpins, SERDES_FAIL_COUNTER, errorCount, 0);
            Cosmos::CpuTickTime tagRx2;

            SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(pins);
            CHECK_EQUAL(expAlarms, tstAlarms);
            CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);
            CHECK_EQUAL(TMResultM(TM_PASS), rxWaitStatus);


            CHECK_EQUAL(expErrorCountM1D, errorCount); 
            if (expErrorCountM1D != errorCount) {
                PrintUnsignedM1D(errorCount, "Pattern pass condition err counts, expect 0");
            }
            std::cout<<"   Setup="<<Cosmos::SecondsValue(tagSetup1.time(tagSetup0))
                     <<" SeqDefine="<<Cosmos::SecondsValue(tagSeq1.time(tagSeq0))
                     <<" SeqLoad="<<Cosmos::SecondsValue(tagLoad1.time(tagLoad0))
                     <<" TxStart="<<Cosmos::SecondsValue(tagTx1.time(tagTx0))
                     <<" RxStart="<<Cosmos::SecondsValue(tagRx1.time(tagRx0))
                     <<" ReadErrC="<<Cosmos::SecondsValue(tagRx2.time(tagRx1))
                     <<std::endl;
            if (RunTime.BreakpointActive("AfterTest")){
                RunTime.Breakpoint ("AfterTest", "BuiltInPatTest");
            }

            UnsignedM2D eyeRslts;
            Cosmos::CpuTickTime tagE0;
            FloatM1D timeData(4, 0.55); // Time: C,D = 36%
            timeData.SetValue(0, 0.50); // Time: A = 35% should pass with 0V level.
            timeData.SetValue(1, 0.65); // Time: B = 65% should pass with 0V level.
            FloatM1D levelData(4, 0.0); // Level: A=0.0, B=0.0,  should pass all counts.
            levelData.SetValue(2,  0.55); // VThresh =  0.55V should fail all counts
            levelData.SetValue(3, -0.55); // VThresh = -0.55V should fail all counts
            SERDES.SetupEyeMeasure(rxpins, timeData, levelData);
            Cosmos::CpuTickTime tagE1;
            SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).

            rxWaitStatus = SERDES.WaitForSequenceResult("RX_Sequence", TM_FAIL); // Wait for test to complete.
            Cosmos::CpuTickTime tagE2;
            TMResultM eyeStat = SERDES.ReadEyeMeasureResult(rxpins, eyeRslts);
            Cosmos::CpuTickTime tagE3;
            std::cout<<"   4-Point Eye:"
                     <<" Setup="<<Cosmos::SecondsValue(tagE1.time(tagE0))
                     <<" Meas=" <<Cosmos::SecondsValue(tagE2.time(tagE1))
                     <<" Read=" <<Cosmos::SecondsValue(tagE3.time(tagE2))
                     <<std::endl;

            CHECK_EQUAL(TMResultM(TM_FAIL), rxWaitStatus);
            if (!IsSim()) {
                CHECK_EQUAL(TMResultM(TM_FAIL), eyeStat);
            }
            int mode(3);
            if (testPat == "ALL_ONE")  mode = 1;
            if (testPat == "ALL_ZERO") mode = 2;
            Cosmos::BitMask failPins;
            int pid(0);
            for(SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr)
                for(int pIdx(0); pIdx < rxpins.GetNumPins(); ++pIdx, ++pid) {
                    bool failed(false);
                    failed |= (eyeRslts[*sItr][pIdx][0] != 0);
                    failed |= (eyeRslts[*sItr][pIdx][1] != 0);
                    if (mode & 1) failed |= (eyeRslts[*sItr][pIdx][2] < expTestCount/20);
                    else          failed |= (eyeRslts[*sItr][pIdx][2] != 0);
                    if (mode & 2) failed |= (eyeRslts[*sItr][pIdx][3] < expTestCount/20);
                    else          failed |= (eyeRslts[*sItr][pIdx][3] != 0);
                    if (failed) failPins += pid;
                }
            if (!IsSim()) {
                CHECK(failPins.empty());
            }
            if (failPins.any()) {
                PrintUnsignedM2D(rxpins, eyeRslts, "Pass/Failing err counts, expect Non-Zero on points2&3.", false, failPins);
            }
            PrintEyeMeasureResult(rxpins, eyeRslts, testPat);
            
            SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);    
            SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
            rxWaitStatus = SERDES.WaitForSequenceResult("RX_Sequence", TM_PASS); // Wait for test to complete.
            SERDES.ReadCounter(rxpins, SERDES_FAIL_COUNTER, errorCount, 0);
            CHECK_EQUAL(TMResultM(TM_PASS), rxWaitStatus);
            CHECK_EQUAL(expErrorCountM1D, errorCount);
            if (expErrorCountM1D != errorCount) {
                PrintUnsignedM1D(errorCount, "Restored Pattern pass condition err counts, expect 0");
            }
            SERDES.DeleteAllWaveforms();
        }  // validBuiltIns

        // cleanup
        SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);
        SERDES.Disconnect("AllPins", SERDES_DCL_TO_DUT);
    }  // jj
}

TEST(StatusReg)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Status Register                 " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_StatusTest");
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
        
    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());

    PinML port1_T4 ("port1_T4p + port1_T4n");
    PinML port1_R4 ("port1_R4p + port1_R4n");
    PinML port1_T2 ("port1_T2p + port1_T2n");
    PinML port1_R2 ("port1_R2p + port1_R2n");
    PinML All_TX ("All_TX");
    PinML All_RX ("All_RX");
    PinML All_TX_NoT4("All_TX - port1_T4p - port1_T4n");
    PinML All_RX_NoR4("All_RX - port1_R4p - port1_R4n");
    PinML All_TX_NoT2_NoT4("All_TX - port1_T4p - port1_T4n - port1_T2p - port1_T2n");
    PinML All_RX_NoR2_NoR4("All_RX - port1_R4p - port1_R4n - port1_R2p - port1_R2n");
    PinML AllPins("AllPins");
    CHECK(port1_T4.Valid());
    CHECK(port1_R4.Valid());
    CHECK(port1_T2.Valid());
    CHECK(port1_R2.Valid());
    CHECK(All_TX.Valid());
    CHECK(All_RX.Valid());
    CHECK(All_TX_NoT4.Valid());
    CHECK(All_RX_NoR4.Valid());
    CHECK(All_TX_NoT2_NoT4.Valid());
    CHECK(All_RX_NoR2_NoR4.Valid());
    CHECK(AllPins.Valid());

    // No pins connected verify TX is HKA, RX is IDLE
    // Connect all the pins
    // Verify TX status is HKA
    // Verify RX status is Idle
    // Start TX pattern
    // Verify TX status is Running
    // Verify RX status is Idle
    // Disconnect TX verify HKA

    // Connect the serdes pins.
    // 800mV vswing will give an eye of about +-300mV
    // Setting the Hi measure at +500mV should miss the eye but catch drive high.
    // Setting the Lo measure at -500mV should miss the eye but catch drive low.
    SERDES.Initialize(AllPins);
    double vswing(0.80);
    double vod(0.0);
    SERDES.DeleteAllSequences ();
    SERDES.SetDriveMode(All_TX, SERDES_DRV_MODE_PAT);
    SERDES.SetVswing(All_TX, vswing);
    SERDES.SetVod(All_TX, vod);
    SERDES.SetEqualization(All_RX, 0);

    // Connect and run all lanes and then stop all lanes 
    // So all the status registers are in a known state.
    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);
    PinML txPins (All_TX);
    PinML rxPins (All_RX);

    // Common to TX and RX Sequence
    StringS patName("TOGGLE");
    UnsignedM2D failData;
    enum { BitSize32 = 32 };

    Core::Resource allPinsRsrc("HSI2x");
    Core::Register &reg(hwc.getRegister());

    // Setup TX Sequence
    StringS txName("Tx_Dataset");
    StringS txInst("COUNT 64, RPT INF");
    StringS txSeqName("Tx_SEQ");
    DatasetStruct txDataset("Drive", "", patName, txInst); 
    SERDES.DefineDataset(txName, txPins, txDataset);
    SERDES.DefineSequence(txSeqName, txPins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset(txSeqName, txName); 
    SERDES.EndSequence(txSeqName);

    // Setup RX Sequence
    StringS rxName("Rx_Dataset");
    StringS rxInst("COUNT 4124");
    StringS rxSeqName("Rx_SEQ");
    DatasetStruct rxDataset("Compare", "", patName, rxInst); 
    SERDES.DefineDataset(rxName, rxPins, rxDataset);
    SERDES.DefineSequence(rxSeqName, rxPins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset(rxSeqName, rxName); 
    SERDES.EndSequence(rxSeqName);

#if 0
    // Setup for Eye Measure 2-points.
    FloatM1D timeData(2, 0.40);
    timeData.SetValue(1, 0.60);

    FloatM1D levelData(2, 0.0);  

    SERDES.SetupEyeMeasure(rxPins, timeData, levelData);
#endif

    // prepare sequences
    SERDES.Select(txSeqName);
    SERDES.Select(rxSeqName);
    SERDES.Prepare();

    SERDES.Start(txSeqName, false); // start immdeiate

    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, true);

    SERDES.Start(rxSeqName, false);
    SERDES.WaitForSequenceResult(rxSeqName, TM_PASS);  

      bool result = false;
    std::cout  << "    Test All_TX Pattern(SERDES_STATUS_RUNNING)" << std::endl;
    SerdesStatusM1D tx_runAllStatus(All_TX.GetNumPins(), SERDES_STATUS_RUNNING);
    SerdesStatusM1D tx_actRunAllStatus (SERDES.ReadStatus(All_TX, UTL_VOID));
    if (!IsSim()) {
        result = CheckReadStatus (All_TX, tx_actRunAllStatus, tx_runAllStatus);
        CHECK(result);
    }

    std::cout  << "    Test All_RX Pattern(SERDES_STATUS_IDLE)" << std::endl;
    SerdesStatusM1D rx_runAllStatus(All_RX.GetNumPins(), SERDES_STATUS_IDLE);
    SerdesStatusM1D rx_actRunAllStatus (SERDES.ReadStatus(All_RX, UTL_VOID));
    if (!IsSim()) {
        result = CheckReadStatus (All_RX, rx_actRunAllStatus, rx_runAllStatus);
        CHECK(result);
    }

    if (RunTime.BreakpointActive("PreTest")){
        RunTime.Breakpoint ("PreTest", "StatusReg ALL_TX");
    }

    // Stop all Sequences
    SERDES.StopAll();
    SERDES.SetupEyeMeasure(rxPins, UTL_VOID, UTL_VOID);    
    SERDES.Stop(rxSeqName);
    SERDES.Stop(txSeqName);
    SERDES.DeleteSequence(rxSeqName);
    SERDES.DeleteSequence(txSeqName);

    std::cout  << "    Test All_TX Stopped(SERDES_STATUS_HOME_KEEP_ALIVE)" << std::endl;
    SerdesStatusM1D tx_stopAllStatus(All_TX.GetNumPins(), SERDES_STATUS_HOME_KEEP_ALIVE);
    SerdesStatusM1D tx_actStopAllStatus (SERDES.ReadStatus(All_TX, UTL_VOID));
    if (!IsSim()) {
        result = CheckReadStatus (All_TX, tx_actStopAllStatus, tx_stopAllStatus);
        CHECK(result);
    }

    std::cout  << "    Test All_RX Stopped(SERDES_STATUS_IDLE)" << std::endl;
    SerdesStatusM1D rx_stopAllStatus(All_RX.GetNumPins(), SERDES_STATUS_IDLE);
    SerdesStatusM1D rx_actStopAllStatus (SERDES.ReadStatus(All_RX, UTL_VOID));
    if (!IsSim()) {
        result = CheckReadStatus (All_RX, rx_actStopAllStatus, rx_stopAllStatus);
        CHECK(result);
    }

    // Create new Sequences With some missing TX lanes
    PinML txPins2 (All_TX_NoT4);
    PinML rxPins2 (All_RX);

    // Setup TX Sequence
    StringS txName2("Tx_Dataset");
    StringS txInst2("COUNT 64, RPT INF");
    StringS txSeqName2("Tx_SEQ");
    DatasetStruct txDataset2("Drive", "", patName, txInst2); 
    SERDES.DefineDataset(txName2, txPins2, txDataset2);
    SERDES.DefineSequence(txSeqName2, txPins2, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset(txSeqName2, txName2); 
    SERDES.EndSequence(txSeqName2);

    // Setup RX Sequence
    StringS rxName2("Rx_Dataset");
    StringS rxInst2("COUNT 4124");
    StringS rxSeqName2("Rx_SEQ");
    DatasetStruct rxDataset2("Compare", "", patName, rxInst2); 
    SERDES.DefineDataset(rxName2, rxPins2, rxDataset2);
    SERDES.DefineSequence(rxSeqName2, rxPins2, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset(rxSeqName2, rxName2); 
    SERDES.EndSequence(rxSeqName2);

    // prepare sequences
    SERDES.Select(txSeqName2);
    SERDES.Select(rxSeqName2);
    SERDES.Prepare();

    SERDES.Start(txSeqName2, false); // start immdeiate
    // SERDES.SetDriveMode(port1_T4, SERDES_DRV_MODE_LOW);

    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, true);

    SERDES.Start(rxSeqName2, false);
    SERDES.WaitForSequenceResult(rxSeqName2, TM_PASS);  

    std::cout  << "    Test All_TX_NoT4 Pattern(SERDES_STATUS_RUNNING)" << std::endl;
    SerdesStatusM1D tx_runStatus(All_TX_NoT4.GetNumPins(), SERDES_STATUS_RUNNING);
    SerdesStatusM1D tx_actRunStatus (SERDES.ReadStatus(All_TX_NoT4, UTL_VOID));
    if (!IsSim()) {
        result = CheckReadStatus (All_TX_NoT4, tx_actRunStatus, tx_runStatus);
        CHECK(result);
    }

    std::cout  << "    Test port1_T4 NoPattern(SERDES_STATUS_HOME_KEEP_ALIVE)" << std::endl;
    SerdesStatusM1D port1_T4_Status (port1_T4.GetNumPins(), SERDES_STATUS_HOME_KEEP_ALIVE);
    SerdesStatusM1D port1_T4_actStatus (SERDES.ReadStatus(port1_T4, UTL_VOID));
    if (!IsSim()) {
        result = CheckReadStatus (port1_T4, port1_T4_actStatus, port1_T4_Status);
        CHECK(result);
    }

    if (RunTime.BreakpointActive("PreTest")){
        RunTime.Breakpoint ("PreTest", "StatusReg port1_T4 HKA");
    }

    std::cout  << "    Test All_RX_NoR4 Pattern Complete(SERDES_STATUS_IDLE)" << std::endl;
    SerdesStatusM1D rx_runStatus(All_RX_NoR4.GetNumPins(), SERDES_STATUS_IDLE);
    SerdesStatusM1D rx_actRunStatus (SERDES.ReadStatus(All_RX_NoR4, UTL_VOID));
    if (!IsSim()) {
        result = CheckReadStatus (All_RX_NoR4, rx_actRunStatus, rx_runStatus);
        CHECK(result);
    }

    std::cout  << "    Test port1_R4 NoPattern(SERDES_STATUS_SYNC_KEY_TIMEOUT)" << std::endl;
    // These pins should timeout since they are set to start but no TX pattern to sync to.
    SerdesStatusM1D port1_R4_Status (port1_R4.GetNumPins(), SERDES_STATUS_SYNC_KEY_TIMEOUT);
    SerdesStatusM1D port1_R4_actStatus (SERDES.ReadStatus(port1_R4, UTL_VOID));
    if (!IsSim()) {
        result = CheckReadStatus (port1_R4, port1_R4_actStatus, port1_R4_Status);
        CHECK(result);
    }

    // Disocnnect port1_T2 and verify that lane goes to HKA
    // While the other TX lanes are still running.
    SERDES.Disconnect(port1_T2, SERDES_DCL_TO_DUT);

    std::cout  << "    Test All_TX_NoT2_NoT4 Pattern(SERDES_STATUS_RUNNING)" << std::endl;
    SerdesStatusM1D tx_NoT2runStatus(All_TX_NoT2_NoT4.GetNumPins(), SERDES_STATUS_RUNNING);
    SerdesStatusM1D tx_NoT2actRunStatus (SERDES.ReadStatus(All_TX_NoT2_NoT4, UTL_VOID));
    if (!IsSim()) {
        result = CheckReadStatus (All_TX_NoT2_NoT4, tx_NoT2actRunStatus, tx_NoT2runStatus);
        CHECK(result);
    }

    std::cout  << "    Test port1_T2 NoPattern(SERDES_STATUS_HOME_KEEP_ALIVE)" << std::endl;
    SerdesStatusM1D port1_T2_Status (port1_T2.GetNumPins(), SERDES_STATUS_HOME_KEEP_ALIVE);
    SerdesStatusM1D port1_T2_actStatus (SERDES.ReadStatus(port1_T2, UTL_VOID));
    if (!IsSim()) {
        result = CheckReadStatus (port1_T2, port1_T2_actStatus, port1_T2_Status);
        CHECK(result);
    }

    // Start Rx port1_R2 and verify that lane is not running

    // Stop Rx Sequences
    SERDES.Stop(rxSeqName2);
    SERDES.DeleteSequence(rxSeqName2);

    // Setup RX Sequence
    PinML rxPins3(port1_R2);
    StringS rxName3("Rx_Dataset");
    StringS rxInst3("COUNT 4124");
    StringS rxSeqName3("Rx_SEQ");
    DatasetStruct rxDataset3("Compare", "", patName, rxInst3); 
    SERDES.DefineDataset(rxName3, rxPins3, rxDataset3);
    SERDES.DefineSequence(rxSeqName3, rxPins3, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset(rxSeqName3, rxName3); 
    SERDES.EndSequence(rxSeqName3);

    // prepare sequences
    SERDES.Select(rxSeqName3);
    SERDES.Prepare();

    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, true);

    SERDES.Start(rxSeqName3, false);
    SERDES.WaitForSequenceResult(rxSeqName3, TM_PASS);  

    std::cout  << "    Test port1_R2 NoPattern(SERDES_STATUS_SYNC_KEY_TIMEOUT)" << std::endl;
    SerdesStatusM1D port1_R2_Status (port1_R2.GetNumPins(), SERDES_STATUS_SYNC_KEY_TIMEOUT);
    SerdesStatusM1D port1_R2_actStatus (SERDES.ReadStatus(port1_R2, UTL_VOID));
    if (!IsSim()) {
        result = CheckReadStatus (port1_R2, port1_R2_actStatus, port1_R2_Status);
        CHECK(result);
    }

    // Set drive mode to HIGH/LOW and verify SERDES_STATUS_HOME_KEEP_ALIVE
    std::cout  << "    Test All_TX DRIVE_HIGH(SERDES_STATUS_HOME_KEEP_ALIVE)" << std::endl;
    SERDES.SetDriveMode(All_TX, SERDES_DRV_MODE_HIGH);
    SerdesStatusM1D tx_DriveHiAllStatus(All_TX.GetNumPins(), SERDES_STATUS_HOME_KEEP_ALIVE);
    SerdesStatusM1D tx_actDriveHiAllStatus (SERDES.ReadStatus(All_TX, UTL_VOID));
    if (!IsSim()) {
        result = CheckReadStatus (All_TX, tx_actDriveHiAllStatus, tx_DriveHiAllStatus);
        CHECK(result);
    }

    std::cout  << "    Test All_TX DRIVE_LOW(SERDES_STATUS_HOME_KEEP_ALIVE)" << std::endl;
    SERDES.SetDriveMode(All_TX, SERDES_DRV_MODE_LOW);
    SerdesStatusM1D tx_DriveLoAllStatus(All_TX.GetNumPins(), SERDES_STATUS_HOME_KEEP_ALIVE);
    SerdesStatusM1D tx_actDriveLoAllStatus (SERDES.ReadStatus(All_TX, UTL_VOID));
    if (!IsSim()) {
        result = CheckReadStatus (All_TX, tx_actDriveLoAllStatus, tx_DriveLoAllStatus);
        CHECK(result);
    }

    SERDES.Disconnect(AllPins, SERDES_DCL_TO_DUT);

    std::cout  << "    Test All_TX Disconnect(SERDES_STATUS_HOME_KEEP_ALIVE)" << std::endl;
    SerdesStatusM1D tx_disconnectAllStatus(All_TX.GetNumPins(), SERDES_STATUS_HOME_KEEP_ALIVE);
    SerdesStatusM1D tx_actDisconnectAllStatus (SERDES.ReadStatus(All_TX, UTL_VOID));
    if (!IsSim()) {
        result = CheckReadStatus (All_TX, tx_actDisconnectAllStatus, tx_disconnectAllStatus);
        CHECK(result);
    }

    std::cout  << "    Test All_RX Disconnect(SERDES_STATUS_IDLE)" << std::endl;
    SerdesStatusM1D rx_disconnectAllStatus(All_RX.GetNumPins(), SERDES_STATUS_IDLE);
    SerdesStatusM1D rx_actDisconnectAllStatus (SERDES.ReadStatus(All_RX, UTL_VOID));
    if (!IsSim()) {
        result = CheckReadStatus (All_RX, rx_actDisconnectAllStatus, rx_disconnectAllStatus);
        CHECK(result);
    }

    //cleanup
    SERDES.StopAll();
    SERDES.Stop(rxSeqName);
    SERDES.Stop(txSeqName);
    SERDES.DeleteSequence(rxSeqName);
    SERDES.DeleteSequence(txSeqName);
}

namespace {
    bool checkTriggerConnectStates (UnitTest::TestResults& testResults_,
                                    const UnitTest::TestDetails& m_details,
                                    PinML pins, ConnectStateM1D values, ConnectStateM1D expectValues)
    {
        bool ret = true;
        for (int ii = 0; ii < pins.GetNumPins (); ii++) {
            SiteIter site_iter = ActiveSites.Begin ();
            for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
                if (values[ii][site_iter.GetValue ()] != expectValues[ii][site_iter.GetValue ()]) {
                    std::cout << "  Error Check Trigger Connect State for pin: " << pins[ii].GetName () << " = " << values[ii][site_iter.GetValue ()] << ", expected " << expectValues[ii][site_iter.GetValue ()] << std::endl;
                    ret = false;
                }
            } 
        } 
        return ret;
    }

    bool checkSyncRefValues (UnitTest::TestResults& testResults_,
                             const UnitTest::TestDetails& m_details,
                             PinML pins, StringS1D syncRefs, StringS1D expectSyncRefs)
    {
        // CHECK the Trigger Sync Ref
        bool ret = true;
        for (int ii = 0; ii < pins.GetNumPins (); ii++) {
            if (syncRefs[ii] != expectSyncRefs[ii]) {
                std::cout << "  Error Check Trigger Sync Ref for pin: " << pins[ii].GetName () << " = " << syncRefs[ii] << ", expected " << expectSyncRefs[ii] << std::endl;
                ret = false;
            }
        } 
        return ret;
    }
}

TEST(Triggers)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Triggers                        " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_TriggersTest");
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
        
    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup", "SerdesSyncTable");
    CHECK(baseSetup.Valid());

    PinML port1_T4 ("port1_T4p");
    PinML port1_R4 ("port1_R4p");
    PinML All_TX ("All_TX");
    PinML All_RX ("All_RX");
    PinML AllPins ("AllPins");
    PinML SysTrigTx ("SysTrigTx");
    CHECK(port1_T4.Valid());
    CHECK(port1_R4.Valid());
    CHECK(All_TX.Valid());
    CHECK(All_RX.Valid());
    CHECK(AllPins.Valid());
    CHECK(SysTrigTx.Valid());

    // Setup trigger to use SysTrigTx.
    // Setup a TX sequence 
    // Setup a RX sequence
    // setup eyemeasure on RX
    // Issue Start TX using trigger
    // Issue Start RX immediate
    // Perform eyemeasure which should fail.

    // generate trigger
    // Issue Start RX immediate
    // Perform eyemeasure which should Pass


    // Connect the serdes pins.
    // 800mV vswing will give an eye of about +-300mV
    // Setting the Hi measure at +500mV should miss the eye but catch drive high.
    // Setting the Lo measure at -500mV should miss the eye but catch drive low.
    double vswing(0.80);
    double vod(0.0);
    SERDES.DeleteAllSequences ();
    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);
    SERDES.SetDriveMode(All_TX, SERDES_DRV_MODE_PAT);
    SERDES.SetVswing(All_TX, vswing);
    SERDES.SetVod(All_TX, vod);
    //    SERDES.SetEmphasis(port1_T1, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), 0);
    //    SERDES.SetEmphasis(port1_T1, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), 0);
    //  SERDES.SetEmphasis(port1_T1, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), 0);
    SERDES.SetEqualization(All_RX, 0);
   
    PinML txPins (All_TX);
    PinML rxPins (All_RX);

    // Check default trigger states
    std::cout  << "    Test All_TX Default Trigger State" << std::endl;
    ConnectStateM1D expectDefaultConnectStates (AllPins.GetNumPins(), CONNECT_OFF);
    StringS1D expectDefaultSyncRefs (AllPins.GetNumPins(), "");
    ConnectStateM1D defaultConnectStates;
    StringS1D defaultSyncRefs;
    defaultConnectStates = SERDES.GetTriggerConnectState (AllPins);
    bool result = checkTriggerConnectStates (testResults_, m_details, AllPins, defaultConnectStates, expectDefaultConnectStates);
    CHECK(result);
    defaultSyncRefs = SERDES.GetTriggerSyncRef (AllPins);
    result = checkSyncRefValues (testResults_, m_details, AllPins, defaultSyncRefs, expectDefaultSyncRefs);
    CHECK(result);

    // Setup Sys Trigger
    std::cout  << "    Connect Trigger" << std::endl;
    SYS.ConnectSyncRef(SysTrigTx, "SysTrigTxRef");
    SERDES.ConnectTrigger(port1_T4, "SysTrigTxRef");

    // Verify trigger connect state
    ConnectStateM1D trigConnectStates;
    ConnectStateM1D expectTrigConnectStates(All_TX.GetNumPins(), CONNECT_ON);
    trigConnectStates = SERDES.GetTriggerConnectState (All_TX);
    result = checkTriggerConnectStates (testResults_, m_details, All_TX, trigConnectStates, expectTrigConnectStates);
    CHECK(result);

    StringS1D trigSyncRefs;
    StringS1D expectTrigSyncRefs(All_TX.GetNumPins(), "SysTrigTxRef");
    trigSyncRefs = SERDES.GetTriggerSyncRef (All_TX);
    result = checkSyncRefValues (testResults_, m_details, All_TX, trigSyncRefs, expectTrigSyncRefs);
    CHECK(result);

    // Common to TX and RX Sequence
    StringS patName("TOGGLE");
    UnsignedM2D failData;
    enum { BitSize32 = 32 };

    Core::Resource allPinsRsrc("HSI2x");
    Core::Register &reg(hwc.getRegister());

    // Setup TX Sequence
    StringS txName("Tx_Dataset");
    StringS txInst("COUNT 64, RPT INF");
    StringS txSeqName("Tx_SEQ");
    DatasetStruct txDataset("Drive", "", patName, txInst); 
    SERDES.DefineDataset(txName, txPins, txDataset);
    SERDES.DefineSequence(txSeqName, txPins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset(txSeqName, txName); 
    SERDES.EndSequence(txSeqName);

    // Setup RX Sequence
    StringS rxName("Rx_Dataset");
    StringS rxInst("COUNT 4124");
    StringS rxSeqName("Rx_SEQ");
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

    // prepare sequences
    SERDES.Select(txSeqName);
    SERDES.Select(rxSeqName);
    SERDES.Prepare();

    // Step_1
    SERDES.Start(txSeqName, false); // start immdeiate

    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, true);

    // eyemeasure should pass on RX for immediate mode
    std::cout  << "    Test Without Trigger Enabled - expect Pass" << std::endl;
    SERDES.Start(rxSeqName, false);
    SERDES.WaitForSequenceResult(rxSeqName, TM_PASS); 
    SERDES.ReadEyeMeasureResult(rxPins, failData);
    bool trigDefault (ValidateEyeMeasureResult(rxPins, failData, ValidateEyeMeasMode_FirstOrSecondPass)); // Expect all pass
    PrintEyeMeasureResult(rxPins, failData, "EyeMeasureResult_NoTrigEnabled");
    if (!IsSim()) {
        CHECK(trigDefault);
    }

    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "Trigger: Immediate");
    }

    SERDES.Stop(txSeqName);
    SERDES.Stop(rxSeqName);

    // Step_2
    SERDES.Start(txSeqName, true); // start when trigger occurs

    // start the RX immediate and eyemeasure
    // This eyemeasure should fail since TX Trigger was not generated.
    std::cout  << "    Test No Trigger - expect Fail" << std::endl;
    SERDES.Start(rxSeqName, false);
    SERDES.WaitForSequenceResult(rxSeqName, TM_PASS);    
    SERDES.ReadEyeMeasureResult(rxPins, failData);
    bool trigFail (ValidateEyeMeasureResult(rxPins, failData, ValidateEyeMeasMode_AllFail)); // Expect all fails
    PrintEyeMeasureResult(rxPins, failData, "EyeMeasureResult_NoTrig");
    if (!IsSim()) {
        CHECK(trigFail);
    }

    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "Trigger: Before GenerateTrigger(SyncTrig)");
    }

    SERDES.Stop(rxSeqName);

    // Step_3
    SERDES.Start(txSeqName, true); // start when trigger occurs

    // Issue Sys Trigger TX
    SYS.GenerateTrigger(SysTrigTx);

    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "Trigger: After GenerateTrigger(SyncTrig)");
    }

    // start the RX immediate and eyemeasure
    // This eyemeasure should pass since TX Trigger is generated and TX Sequence is started.
    std::cout  << "    Test After Trigger (SyncTrig) - expect Pass" << std::endl;
    SERDES.Start(rxSeqName, false);
    SERDES.WaitForSequenceResult(rxSeqName, TM_PASS);    
    SERDES.ReadEyeMeasureResult(rxPins, failData);
    bool trigPass (ValidateEyeMeasureResult(rxPins, failData, ValidateEyeMeasMode_FirstOrSecondPass));
    PrintEyeMeasureResult(rxPins, failData, "EyeMeasureResult_AfterSyncTrig");
    CHECK(trigPass);

    SERDES.Stop(rxSeqName);
    SERDES.Stop(txSeqName);  

    // Negative Test: Setup for DUT Trig and issue Sync Trigger

    SERDES.Start(txSeqName, true); // start when trigger occurs

    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "Trigger: Before GenerateTrigger(DUTTrig)");
    }

    // Trigger TX with DUT Trig
    Core::Resource TrigRsrc(UTL_GetInternalPinML(port1_T4).GetFilteredTesterBusResource());
    setupDUTTrigger(hwc, TrigRsrc, true);
    
    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "Trigger: After GenerateTrigger(DUTTrig)");
    }

    // restart the RX immediate and eyemeasure
    // This eyemeasure should fail since TX Trigger was setup for DUT Trig but Sync Trig was generated, therefore TX Sequence was not started.
    std::cout  << "    Test After Trigger (DUTTrig) - expect Fail" << std::endl;
    SERDES.Start(rxSeqName, false);
    SERDES.WaitForSequenceResult(rxSeqName, TM_PASS);    
    SERDES.ReadEyeMeasureResult(rxPins, failData);
    bool trigFail2 (ValidateEyeMeasureResult(rxPins, failData, ValidateEyeMeasMode_AllFail)); // Expect all fails
    PrintEyeMeasureResult(rxPins, failData, "EyeMeasureResult_AfterDUTTrig");
    if (!IsSim()) {
    CHECK(trigFail2);
    }

    // Cleanup
    SERDES.SetupEyeMeasure(rxPins, UTL_VOID, UTL_VOID);    
    SERDES.Stop(rxSeqName);
    SERDES.Stop(txSeqName);
    SERDES.DeleteSequence(rxSeqName);
    SERDES.DeleteSequence(txSeqName);
    SYS.DisconnectSyncRef(SysTrigTx);
    SERDES.DisconnectTrigger(txPins);
    SERDES.Disconnect(AllPins, SERDES_DCL_TO_DUT);
    setupDUTTrigger(hwc, TrigRsrc, false); // disable DUT Trigger
}

TEST(DUTTriggers)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing DUT Triggers                    " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_DUTTriggersTest");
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
        
    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup", "SerdesSyncTable");
    CHECK(baseSetup.Valid());

    PinML port1_T4 ("port1_T4p");
    PinML port1_R4 ("port1_R4p");
    PinML All_TX ("All_TX");
    PinML All_RX ("All_RX");
    PinML AllPins ("AllPins");
    PinML SysTrigTx ("SysTrigTx");
    CHECK(port1_T4.Valid());
    CHECK(port1_R4.Valid());
    CHECK(All_TX.Valid());
    CHECK(All_RX.Valid());
    CHECK(AllPins.Valid());
    CHECK(SysTrigTx.Valid());

    // Setup trigger to use SysTrigTx.
    // Setup a TX sequence 
    // Setup a RX sequence
    // setup eyemeasure on RX
    // Issue Start TX using trigger
    // Issue Start RX immediate
    // Perform eyemeasure which should fail.

    // generate trigger
    // Issue Start RX immediate
    // Perform eyemeasure which should Pass


    // Connect the serdes pins.
    // 800mV vswing will give an eye of about +-300mV
    // Setting the Hi measure at +500mV should miss the eye but catch drive high.
    // Setting the Lo measure at -500mV should miss the eye but catch drive low.
    double vswing(0.80);
    double vod(0.0);
    SERDES.DeleteAllSequences ();
    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);
    SERDES.SetDriveMode(All_TX, SERDES_DRV_MODE_PAT);
    SERDES.SetVswing(All_TX, vswing);
    SERDES.SetVod(All_TX, vod);
    //    SERDES.SetEmphasis(port1_T1, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), 0);
    //    SERDES.SetEmphasis(port1_T1, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), 0);
    //  SERDES.SetEmphasis(port1_T1, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), 0);
    SERDES.SetEqualization(All_RX, 0);
   
    PinML txPins (All_TX);
    PinML rxPins (All_RX);

    // Check default trigger states
    std::cout  << "    Test All_TX Default Trigger State" << std::endl;
    ConnectStateM1D expectDefaultConnectStates (AllPins.GetNumPins(), CONNECT_OFF);
    StringS1D expectDefaultSyncRefs (AllPins.GetNumPins(), "");
    ConnectStateM1D defaultConnectStates;
    StringS1D defaultSyncRefs;
    defaultConnectStates = SERDES.GetTriggerConnectState (AllPins);
    bool result = checkTriggerConnectStates (testResults_, m_details, AllPins, defaultConnectStates, expectDefaultConnectStates);
    CHECK(result);
    defaultSyncRefs = SERDES.GetTriggerSyncRef (AllPins);
    result = checkSyncRefValues (testResults_, m_details, AllPins, defaultSyncRefs, expectDefaultSyncRefs);
    CHECK(result);

    // Connect AllPins (DUTTrigger)
    std::cout  << "    Connect DUT Trigger" << std::endl;
    SERDES.ConnectDUTTrigger(port1_T4, SERDES_TRIGGER_FALLING);

    // Verify trigger connect state
    ConnectStateM1D trigConnectStates;
    ConnectStateM1D expectTrigConnectStates(All_TX.GetNumPins(), CONNECT_ON);
    trigConnectStates = SERDES.GetTriggerConnectState (All_TX);
    result = checkTriggerConnectStates (testResults_, m_details, All_TX, trigConnectStates, expectTrigConnectStates);
    CHECK(result);

    StringS1D trigSyncRefs;
    StringS1D expectTrigSyncRefs(All_TX.GetNumPins(), "");
    trigSyncRefs = SERDES.GetTriggerSyncRef (All_TX);
    result = checkSyncRefValues (testResults_, m_details, All_TX, trigSyncRefs, expectTrigSyncRefs);
    CHECK(result);

    // Common to TX and RX Sequence
    StringS patName("TOGGLE");
    UnsignedM2D failData;
    enum { BitSize32 = 32 };

    Core::Resource allPinsRsrc("HSI2x");
    Core::Register &reg(hwc.getRegister());

    // Setup TX Sequence
    StringS txName("Tx_Dataset");
    StringS txInst("COUNT 64, RPT INF");
    StringS txSeqName("Tx_SEQ");
    DatasetStruct txDataset("Drive", "", patName, txInst); 
    SERDES.DefineDataset(txName, txPins, txDataset);
    SERDES.DefineSequence(txSeqName, txPins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset(txSeqName, txName); 
    SERDES.EndSequence(txSeqName);

    // Setup RX Sequence
    StringS rxName("Rx_Dataset");
    StringS rxInst("COUNT 4124");
    StringS rxSeqName("Rx_SEQ");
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

    // prepare sequences
    SERDES.Select(txSeqName);
    SERDES.Select(rxSeqName);
    SERDES.Prepare();

    // Step_1
    SERDES.Start(txSeqName, false); // start immdeiate

    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, true);

    // eyemeasure should pass on RX for immediate mode
    std::cout  << "    Test Without Trigger Enabled - expect Pass" << std::endl;
    SERDES.Start(rxSeqName, false);
    SERDES.WaitForSequenceResult(rxSeqName, TM_PASS); 
    SERDES.ReadEyeMeasureResult(rxPins, failData);
    bool trigDefault (ValidateEyeMeasureResult(rxPins, failData, ValidateEyeMeasMode_FirstOrSecondPass)); // Expect all pass
    PrintEyeMeasureResult(rxPins, failData, "EyeMeasureResult_NoTrigEnabled");
    if (!IsSim()) {
        CHECK(trigDefault);
    }

    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "Trigger: Immediate");
    }

    SERDES.Stop(rxSeqName);
    SERDES.Stop(txSeqName);

    // Step_2
    SERDES.Start(txSeqName, true); // start when trigger occurs

    // start the RX immediate and eyemeasure
    // This eyemeasure should fail since TX trigger was not generated.
    std::cout  << "    Test No Trigger - Fail" << std::endl;
    SERDES.Start(rxSeqName, false);
    SERDES.WaitForSequenceResult(rxSeqName, TM_PASS);    
    SERDES.ReadEyeMeasureResult(rxPins, failData);
    bool trigFail (ValidateEyeMeasureResult(rxPins, failData, ValidateEyeMeasMode_AllFail)); // Expect all fails
    PrintEyeMeasureResult(rxPins, failData, "EyeMeasureResult_NoTrig");
    if (!IsSim()) {
        CHECK(trigFail);
    }
    SERDES.Stop(rxSeqName);
    SERDES.Stop(txSeqName);

    // Step_3
    SERDES.Start(txSeqName, true); // start when trigger occurs

    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "Trigger: Before GenerateTrigger(DUTTrig)");
    }

    // Generate Trigger for TX (DUT Trigger) 
    Core::Resource TrigRsrc(UTL_GetInternalPinML(port1_T4).GetFilteredTesterBusResource());
    setupDUTTrigger(hwc, TrigRsrc, true);
    
    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "Trigger: After GenerateTrigger(DUTTrig)");
    }

    // restart the RX immediate and eyemeasure
    // This eyemeasure should pass since TX Trigger was generated and TX Sequence has started.
    std::cout  << "    Test After Trigger (DUTTrig) - expect Pass" << std::endl;
    SERDES.Start(rxSeqName, false);
    SERDES.WaitForSequenceResult(rxSeqName, TM_PASS);    
    SERDES.ReadEyeMeasureResult(rxPins, failData);
    bool trigPass (ValidateEyeMeasureResult(rxPins, failData, ValidateEyeMeasMode_FirstOrSecondPass));
    PrintEyeMeasureResult(rxPins, failData, "EyeMeasureResult_AfterDUTTrig");
    CHECK(trigPass);

    SERDES.Stop(rxSeqName);
    SERDES.Stop(txSeqName);  

    setupDUTTrigger(hwc, TrigRsrc, false); // disable DUT Trigger


//-------------------------------------------------------------------------------------------
{
    // Negative Test: Setup for DUT Trig and issue Sync Trigger
    SYS.ConnectSyncRef(SysTrigTx, "SysTrigTxRef");
    SERDES.Start(txSeqName, true); // start when trigger occurs

    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "Trigger: Before GenerateTrigger(SyncTrig)");
    }

    // Trigger TX with Sync Trig
    SYS.GenerateTrigger(SysTrigTx);
    
    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "Trigger: After GenerateTrigger(SyncTrig)");
    }

    // restart the RX immediate and eyemeasure
    // This eyemeasure should fail since TX Trigger was setup for DUT Trig but Sync Trig was generated, therefore TX Sequence was not started.
    std::cout  << "    Test After Trigger (SyncTrig) - epxect Fail" << std::endl;
    SERDES.Start(rxSeqName, false);
    SERDES.WaitForSequenceResult(rxSeqName, TM_PASS);    
    SERDES.ReadEyeMeasureResult(rxPins, failData);
    bool trigFail (ValidateEyeMeasureResult(rxPins, failData, ValidateEyeMeasMode_AllFail)); // Expect all fails
    PrintEyeMeasureResult(rxPins, failData, "EyeMeasureResult_AfterSyncTrig");
    if (!IsSim()) {
        CHECK(trigFail);
    }

    SERDES.Stop(rxSeqName);
    SERDES.Stop(txSeqName); 
    SYS.DisconnectSyncRef(SysTrigTx);
} 

//-------------------------------------------------------------------------------------------
{
    // Postive Test: Setup for Sync Trig and issue Sync Trigger

    SYS.ConnectSyncRef(SysTrigTx, "SysTrigTxRef");
    SERDES.ConnectTrigger(port1_T4, "SysTrigTxRef");

    SERDES.Start(txSeqName, true); // start when trigger occurs

    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "Trigger: Before GenerateTrigger(SyncTrig2)");
    }

    // Trigger TX with Sync Trig
    SYS.GenerateTrigger(SysTrigTx);
    
    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "Trigger: After GenerateTrigger(SyncTrig2)");
    }

    // restart the RX immediate and eyemeasure
    // This eyemeasure should pass since TX Trigger was generated and TX Sequence has started.
    std::cout  << "    Test After Trigger (SyncTrig2) - expect Pass" << std::endl;
    SERDES.Start(rxSeqName, false);
    SERDES.WaitForSequenceResult(rxSeqName, TM_PASS);    
    SERDES.ReadEyeMeasureResult(rxPins, failData);
    bool trigPass (ValidateEyeMeasureResult(rxPins, failData, ValidateEyeMeasMode_FirstOrSecondPass));
    PrintEyeMeasureResult(rxPins, failData, "EyeMeasureResult_AfterSyncTrig2");
    CHECK(trigPass);
}

//-------------------------------------------------------------------------------------------

    // Cleanup
    SERDES.Stop(rxSeqName);
    SERDES.Stop(txSeqName);
    SERDES.SetupEyeMeasure(rxPins, UTL_VOID, UTL_VOID);    
    setupDUTTrigger(hwc, TrigRsrc, false); // disable DUT Trigger
    SERDES.DeleteSequence(rxSeqName);
    SERDES.DeleteSequence(txSeqName);
    SERDES.DisconnectTrigger(txPins);
    SYS.DisconnectSyncRef(SysTrigTx);
    SERDES.Disconnect(AllPins, SERDES_DCL_TO_DUT);
}

TEST(EyeMask)
{ 
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Performing EyeMask Test              " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_EyeMaskTest");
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

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    // PatternSetup
    UnitTestSetupObjects baseSetup ("EyeMeasureSetup");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup eyeMeasureSetup ("EyeMeasureSetup");
    CHECK(eyeMeasureSetup.Valid());
    int num_rows = eyeMeasureSetup.GetNumberOfInstrumentRows();
    CHECK_EQUAL(1, num_rows);
    InstrumentRowInfo instr_row = eyeMeasureSetup.GetInstrumentRowInfo(0);
    double freq = instr_row.UserValue.GetScalarValue();

    PinML AllPins("AllPins");
    CHECK(AllPins.Valid());

    PinML txpins = "All_TXp";
    PinML rxpins = "All_RXp";
    PinML pins(txpins+rxpins);
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    Core::Register &reg(hwc.getRegister());

    UnsignedM1D numTimeReadback;
    UnsignedM1D numLevelReadback;
    FloatM2D timeDataReadback;
    FloatM2D levelDataReadback;
    TMResultM result = TM_PASS;
    UnsignedM2D strFailData;
    UTL_SERDES_EYE_MEASURE_RESULT_STRUCT eyeMeasureStruct(UTL_SERDES_EYE_MEASURE_GET_SETUP_TASK, result, strFailData, timeDataReadback, numTimeReadback, levelDataReadback, numLevelReadback);


    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);

    SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
    SERDES.SetVod   (rxpins, HELIOS_VOD_DEFAULT);

    double dataRateMhz = freq/1e6;
    setupLaneCompensation(txpins, rxpins, VSWING_NORM, dataRateMhz);

    // Sequence setup
    enum { BitSize32 = 32 };
    DatasetStruct TxStruct("Drive",   "", "PRBS7", "COUNT 64, RPT INF");
    bool trackOn = true;
    StringS instr;
    if (trackOn)
        instr = "TRACK ON, COUNT 4096";
    else
        instr = "TRACK OFF, COUNT 4096";
    DatasetStruct RxStruct("Compare", "", "PRBS7", instr);

    SERDES.DeleteAllWaveforms();
    SERDES.DeleteAllSequences();
    SERDES.DefineDataset("TX_DS", txpins, TxStruct);
    SERDES.DefineDataset("RX_DS", rxpins, RxStruct);

    SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_NONE, BitSize32); 
    SERDES.AddDataset("TX_Sequence", "TX_DS"); 
    SERDES.EndSequence("TX_Sequence");

    SERDES.DefineSequence("RX_Sequence", rxpins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset("RX_Sequence", "RX_DS"); 
    SERDES.EndSequence("RX_Sequence");

    SERDES.Select("TX_Sequence");
    SERDES.Select("RX_Sequence");

    SERDES.Prepare();

    // EyeMeasure setup
    FloatM1D timeData(6, 0.45); // Time: A=45%, B=55%
    timeData.SetValue(1, 0.55);
    timeData.SetValue(2, 0.48);
    timeData.SetValue(3, 0.48);
    timeData.SetValue(4, 0.52);
    timeData.SetValue(5, 0.52);

    FloatM1D levelData(6, 0.0); // Level: A=0.0, B=0.0
    levelData.SetValue(2, 0.55);
    levelData.SetValue(3, -0.55);
    levelData.SetValue(4, 0.55);
    levelData.SetValue(5, -0.55);

    SERDES.SetupEyeMeasure(rxpins, timeData, levelData);

    if (RunTime.BreakpointActive("BeforeTest")){
        RunTime.Breakpoint ("BeforeTest", "EyeMeasureTest");
    }
    SERDES.Start("TX_Sequence", false); // Start transmitter (immediate).
    TMResultM txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.
    CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);

    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, false);

    SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
    TMResultM rxWaitStatus = SERDES.WaitForSequenceResult("RX_Sequence", TM_PASS);
    CHECK(TMResultM(TM_TIMEOUT) != rxWaitStatus); // Result reflects EyeMeasureTest which may not pass always for all points
    
    SerdesStatusM1D expStatus(rxpins.GetNumPins(), SERDES_STATUS_NO_ERROR);
    SerdesStatusM1D rxStatus = SERDES.ReadStatus(rxpins, expStatus);
    //CHECK_EQUAL(expStatus, rxStatus); 

    SerdesAlarmsM1D expAlarms(pins.GetNumPins(), SERDES_ALARM_NONE);
    SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(pins);
    CHECK_EQUAL(expAlarms, tstAlarms);

    // check result
    UnsignedM2D failData;
    result = SERDES.ReadEyeMeasureResult(rxpins, failData);
    //CHECK_EQUAL(TM_PASS, result);
    // The API returns combined result (Pass/Fail) for all points for all pins.  Here we want to check error counts for each pin individually.
    // If atlease one of first two points for each pin pass, we consider that to be validation of EyeMeasure.
    bool eyeMeasureTestResult = Validate6PointEyeMeasureResult(rxpins, failData);

    if (!IsSim()) {
        CHECK_EQUAL(true, eyeMeasureTestResult);
        if (! eyeMeasureTestResult) {
            std::cout << "Expected ErrorCount: A/B = 0; (C,D,E,F) <> 0" << std::endl;
            PrintEyeMeasureResult(rxpins, failData, "EyeMeasureResult_6Points");
            SerdesStatusM1D expStatus(rxpins.GetNumPins(), SERDES_STATUS_IDLE);
            SerdesStatusM1D status = SERDES.ReadStatus(rxpins, expStatus);
            bool statusResult = CheckReadStatus (rxpins, status, expStatus);

        }
    }
    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "EyeMeasureTest");
    }

    // check user data
    UTL_DRIVER_MANAGER *driverMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    static UTL_PROPERTY_MANAGER *serdesPM = driverMgr -> GetPropertyManager("serdes");
    serdesPM->ReadProperty(UTL_SERDES_PR_EYE_MEASURE_READ_RESULT, rxpins, eyeMeasureStruct); 
    CHECK(numTimeReadback.GetSize() > 0);
    CHECK_CLOSE(timeData, timeDataReadback[1], 1e-2);   
    CHECK(numLevelReadback.GetSize() > 0);
    CHECK_CLOSE(levelData, levelDataReadback[1], 1e-2);
    CHECK_EQUAL(eyeMeasureStruct.failData, failData); // Verify faildata from readEyeMeasureResult and ReadEyeMeasureStruct match exactly

    // cleanup
    SERDES.StopAll();
    SERDES.DeleteAllWaveforms();
    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);
    // restore levels setby setupLaneCompensation()
    SERDES.SetVswing(txpins, VSWING_NORM);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
    SERDES.SetEqualization(rxpins, HELIOS_EQUALIZATION_DEFAULT, HELIOS_EQUALIZATION_DCGAIN_DEFAULT);

    SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);

}

namespace {
    char calcCharNew(unsigned int fcnt) {
        if (fcnt ==   0) return '*';
        if (fcnt > 5000) return '^';
        if (fcnt < 1000) return 'o';
        return '.';
    }

    static void PrintEyeMeasureShmooResult_Level (PinML pins, double freq, FloatM1D& levelPoints, FloatM1D& timePoints, FloatM1D& timePointsUI, UnsignedM2D& failData, std::string  header = "")
    {
        utl_IPinML ipins(UTL_GetInternalPinML(pins));
        int num_time_points = timePoints.GetSize();
        for (int ii=0; ii<levelPoints.GetSize(); ++ii)
        {

            SiteIter siter = ActiveSites.Begin();
            std::stringstream ss;
            ss << "=========================================================================================================\n";
            ss << header << "\tFrequency = " << Cosmos::FrequencyValue(freq) << "\tLevel = " <<  Cosmos::VoltageValue(levelPoints[(*siter)][ii]) << "\n";
            ss << "=========================================================================================================\n";
            ss << "Pin\t\t\t\tPhase <--->femtos\t";
            for (int jj=0; jj<timePoints.GetSize(); ++jj)
                ss << std::setprecision(5) << timePoints[(*siter)][jj] << "  ";
            ss << "\n";
            ss << "   \t\t\t\tPhase <--->UI    \t";
            for (int jj=0; jj<timePointsUI.GetSize(); ++jj)
                ss << std::setprecision(5) << timePointsUI[(*siter)][jj] << "  ";
            ss << "\n";
            ss << "=========================================================================================================";  
            DLOG.Text(ss.str().c_str());

            for(utl_IPinMLIter pinItr(ipins.Begin()); !pinItr.End(); ++pinItr) {
                Core::Resource pinRsrc(pinItr->GetTesterBusResourceItem());
                SITE site(pinItr->GetSite());
                int pinIndex(pinItr->GetPinIndex());
                SV3DResourceConverter lane(pinRsrc);
                std::stringstream ss2;
                ss2  << std::setw(20) << lane << ", Ch = " << pins[pinIndex].GetChannelName(site) << "\t";
                for (int jj=0; jj<num_time_points; ++jj)
                    ss2 << calcCharNew(failData[site][pinIndex][ii * num_time_points + jj]);
                DLOG.Text(ss2.str().c_str());
            } // pinItr

        } // ii
    }

    static void PrintEyeMeasureShmooResult_Pin (PinML pins, double freq, FloatM1D& levelPoints, FloatM1D& timePoints, FloatM1D& timePointsUI, UnsignedM2D& failData, std::string  header = "")
    {
        utl_IPinML ipins(UTL_GetInternalPinML(pins));
        for(utl_IPinMLIter pinItr(ipins.Begin()); !pinItr.End(); ++pinItr) {
            Core::Resource pinRsrc(pinItr->GetTesterBusResourceItem());
            SITE site(pinItr->GetSite());
            int pinIndex(pinItr->GetPinIndex());
            SV3DResourceConverter lane(pinRsrc);
            std::stringstream ss;
            ss << "=========================================================================================================\n";
            ss << header << "\tFrquency = " << Cosmos::FrequencyValue(freq) << "\tPin = " << lane << ", Ch = " << pins[pinIndex].GetChannelName(site) << "\n";
            ss << "=========================================================================================================\n";
            ss << "Level\t\tPhase <--->femtos\t";
            for (int jj=0; jj<timePoints.GetSize(); ++jj)
                ss << std::setprecision(5) << timePoints[site][jj] << "  ";
            ss << "\n";
            ss << "     \t\tPhase <--->UI    \t";
            for (int jj=0; jj<timePointsUI.GetSize(); ++jj)
                ss << std::setprecision(5) << timePointsUI[site][jj] << "  ";
            ss << "\n";
            ss << "=========================================================================================================";  
            DLOG.Text(ss.str().c_str());

            int kk=0;
            for (int ii=0; ii<levelPoints.GetSize(); ++ii)
            {
                std::stringstream ss2;
                ss2 << std::fixed << std::setprecision(5) << std::showpos << Cosmos::VoltageValue(levelPoints[site][ii]) << "\t";
                for (int jj=0; jj<timePoints.GetSize(); ++jj)
                    ss2 << calcCharNew(failData[site][pinIndex][(ii * timePoints.GetSize()) + jj]);
                DLOG.Text(ss2.str().c_str());
            }
            ss.str(std::string());
            ss << "=========================================================================================================\n";           
            DLOG.Text(ss.str().c_str());
        } // pinItr
    }
}

TEST(EyeMaskShmoo)
{ 
    if ( IsExtendTest() ) {
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Performing EyeMask Shmoo Test        " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_EyeMaskShmooTest");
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

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    // PatternSetup
    UnitTestSetupObjects baseSetup ("EyeMeasureSetup");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup eyeMeasureSetup ("EyeMeasureSetup");
    CHECK(eyeMeasureSetup.Valid());
    int num_rows = eyeMeasureSetup.GetNumberOfInstrumentRows();
    CHECK_EQUAL(1, num_rows);
    InstrumentRowInfo instr_row = eyeMeasureSetup.GetInstrumentRowInfo(0);
    double freq = instr_row.UserValue.GetScalarValue();

    PinML AllPins("AllPins");
    CHECK(AllPins.Valid());

    PinML txpins = "All_TXp";
    PinML rxpins = "All_RXp";
    PinML pins(txpins+rxpins);
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    Core::Register &reg(hwc.getRegister());

    // Connect 
    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);

    // Levels setup
    SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
    SERDES.SetVod   (rxpins, HELIOS_VOD_DEFAULT);

    double dataRateMhz = freq/1e6;
    setupLaneCompensation(txpins, rxpins, VSWING_NORM, dataRateMhz);

    // Sequence setup
    enum { BitSize32 = 32 };
    DatasetStruct TxStruct("Drive",   "", "PRBS7", "COUNT 64, RPT INF");
    bool trackOn = true;
    StringS instr;
    if (trackOn)
        instr = "TRACK ON, COUNT 4096";
    else
        instr = "TRACK OFF, COUNT 4096";
    DatasetStruct RxStruct("Compare", "", "PRBS7", instr);

    SERDES.DeleteAllWaveforms();
    SERDES.DefineDataset("TX_DS", txpins, TxStruct);
    SERDES.DefineDataset("RX_DS", rxpins, RxStruct);

    SERDES.DeleteAllSequences();
    SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_NONE, BitSize32); 
    SERDES.AddDataset("TX_Sequence", "TX_DS"); 
    SERDES.EndSequence("TX_Sequence");

    SERDES.DefineSequence("RX_Sequence", rxpins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset("RX_Sequence", "RX_DS"); 
    SERDES.EndSequence("RX_Sequence");

    // Level and Time Steps setup
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;
    
    Axis axis_level = Axis::Find("Axis_Level");
    if ( (axis_level.GetNumberOfSteps() % 2) ) { // make it even number of points to include 0V
        OpVar op_var = OpVar::Find("EyeMeasure_Shmoo_Num_Level_Steps");
        if (op_var.Valid()) {
            const Expression expr = op_var.GetContent();
            FloatM ii = expr.GetFloatValue();
            IntS jj = ii[first_active_site];
            ++jj;
            op_var.SetContent(StringS(jj.GetText()));
        }
    }
    int num_level_steps = axis_level.GetNumberOfSteps();

    Axis axis_time = Axis::Find("Axis_Time"); // make it odd number of points to include both limits
    if (! (axis_time.GetNumberOfSteps() % 2) ) {
        OpVar op_var = OpVar::Find("EyeMeasure_Shmoo_Num_Time_Steps");
        if (op_var.Valid()) {
            const Expression expr = op_var.GetContent();
            FloatM ii = expr.GetFloatValue();
            IntS jj = ii[first_active_site];
            ++jj;
            op_var.SetContent(StringS(jj.GetText()));
        }
    }
    int num_time_steps = axis_time.GetNumberOfSteps();

    std::cout << "Frequency = " << Cosmos::FrequencyValue(freq) << ", Level Points = " << num_level_steps << " (" << Cosmos::VoltageValue(axis_level.GetStartValue()[first_active_site]) << " to " << Cosmos::VoltageValue(axis_level.GetStopValue()[first_active_site]) 
              << "), Time Points = " << num_time_steps << " (" << axis_time.GetStartValue()[first_active_site] << " to " << axis_time.GetStopValue()[first_active_site] << ")\n" << std::endl;

    // start sequences
    SERDES.Select("TX_Sequence");
    SERDES.Select("RX_Sequence");
    SERDES.Prepare();

    SERDES.Start("TX_Sequence", false); // Start transmitter (immediate).
    TMResultM txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.

    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, true);

    // EyeMeasure setup
    UnsignedM1D numTimeReadback;
    UnsignedM1D numLevelReadback;
    FloatM2D timeDataReadback;
    FloatM2D levelDataReadback;
    TMResultM result = TM_FAIL;
    UnsignedM2D strFailData;
    UTL_SERDES_EYE_MEASURE_RESULT_STRUCT eyeMeasureStruct(UTL_SERDES_EYE_MEASURE_GET_SETUP_TASK, result, strFailData, timeDataReadback, numTimeReadback, levelDataReadback, numLevelReadback);

    FloatM1D timeData(num_time_steps+1, 0.0); 
    FloatM1D levelData(num_time_steps+1, 0.0); 

    int numPins = rxpins.GetNumPins();
    int numCumPoints = (num_level_steps+1) * (num_time_steps+1);
    UnsignedM2D cumResults(numPins, numCumPoints, 0);
    FloatM1D cumLevelPoints(num_level_steps+1, 0);
    FloatM1D cumTimePoints(num_time_steps+1, 0);
    FloatM1D cumTimePointsUI(num_time_steps+1, 0);

    LTXC::Helios::EyeMeasureTimeConverter timeCvt(freq);

    // run EyeMask shmoo
    for (int ii=0; ii<= num_level_steps; ++ii) 
    {
        FloatM level_floatM = axis_level.GetValue(ii);
        double level_value = double(level_floatM[first_active_site]);
        cumLevelPoints.SetValue(ii, level_value);
        
        for (int jj=0; jj<=num_time_steps; ++jj) 
        {
            FloatM time_floatM = axis_time.GetValue(jj);
            double time_value = double(time_floatM[first_active_site]);

            // printing hw value for debug 
            int hwTimeValue = timeCvt.getHwVal(time_value);  // getHwVal returns data in femtoseconds

            cumTimePoints.SetValue(jj, hwTimeValue);
            cumTimePointsUI.SetValue(jj, time_value);

            // EyeMeasure setup
            timeData.SetValue(jj, time_value);
            levelData.SetValue(jj, level_value);

        } // jj

        SERDES.SetupEyeMeasure(rxpins, timeData, levelData); // >6 points involved 2/4/6 validation is bypassed by driver

        std::stringstream ss;
        ss << "Frequency = " << Cosmos::FrequencyValue(freq) << ", Level = " << Cosmos::VoltageValue(level_value) << ", Time = " << timeData[0][first_active_site] << " to " << timeData[num_time_steps][first_active_site];
        DLOG.Text(ss.str().c_str());

        SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
        TMResultM rxWaitStatus = SERDES.WaitForSequenceResult("RX_Sequence", TM_PASS); // Start reciever checking (immediate).

        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", "EyeMeasureShmoo: AfterSeqWait");
        }

        UnsignedM2D failData;
        // check result
        TMResultM result = SERDES.ReadEyeMeasureResult(rxpins);
        //CHECK_EQUAL(TM_PASS, result);
        result = SERDES.ReadEyeMeasureResult(rxpins, failData);
        //CHECK_EQUAL(TM_PASS, result);
        //PrintEyeMeasureResult(rxpins, failData, ss.str());
        SERDES.Stop("RX_Sequence");

        //if (level_value == 0) {
            FloatM1D tempLevel(1, level_value);
            PrintEyeMeasureShmooResult_Level(rxpins, freq, tempLevel, cumTimePoints, cumTimePointsUI, failData, "EyeMaskShmoo_Level");
        //}
        
        // Accumulate Results
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pinIndex = 0; pinIndex < numPins; ++pinIndex)
            {
                for (int jj=0; jj<=num_time_steps; ++jj)
                {
                    cumResults[(*siter)][pinIndex][ii * (num_time_steps+1) + jj] = failData[(*siter)][pinIndex][jj];
                }
            }
        }          

        std::stringstream ss2;
        DLOG.Text(ss2.str().c_str());
    } // ii
    PrintEyeMeasureShmooResult_Pin(rxpins, freq, cumLevelPoints, cumTimePoints, cumTimePointsUI, cumResults, "EyeMaskShmoo_Pin");

    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "AfterTest");
    }

    // cleanup
    SERDES.DeleteAllWaveforms();
    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);
    // restore levels setby setupLaneCompensation()
    SERDES.SetVswing(txpins, VSWING_NORM);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
    SERDES.SetEqualization(rxpins, HELIOS_EQUALIZATION_DEFAULT, HELIOS_EQUALIZATION_DCGAIN_DEFAULT);

    SERDES.Disconnect("AllPins", SERDES_DCL_TO_DUT); 
    }
}

TEST(DoPrbsTimeoutTest)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Performing Prbs Timeout Test (32Bit per Symbol) " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_DoPrbsTimeoutTest");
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

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    Cosmos::CpuTickTime tagSetup0;
    // Establish a new PatternSetup with data rate 500MHz
    UnitTestSetupObjects baseSetup ("BuiltInSetup");
    CHECK(baseSetup.Valid());

    PinML txpins("All_TX");
    PinML rxpins("All_RX");
    PinML allpins(txpins+rxpins);
    Core::Resource allPinsRsrc("HSI2x");
    Core::Register &reg(hwc.getRegister());

    enum { BitSize32 = 32 };
    SerdesAlarmsM1D expAlarms(allpins.GetNumPins(), SERDES_ALARM_NONE);
    SerdesAlarmsM1D initAlarms = SERDES.ReadAlarms(allpins);
    CHECK_EQUAL(expAlarms, initAlarms);


    SERDES.Connect(allpins, SERDES_DCL_TO_DUT);
    SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
    SERDES.SetVswing(txpins, VSWING_NORM);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
    SERDES.SetVod   (rxpins, HELIOS_VOD_DEFAULT);
    SERDES.SetEqualization(rxpins, HELIOS_EQUALIZATION_DEFAULT, HELIOS_EQUALIZATION_DCGAIN_DEFAULT);
    Cosmos::CpuTickTime tagSetup1;

    SERDES.DeleteAllWaveforms();
    SERDES.DeleteAllSequences();

    Cosmos::CpuTickTime tagSeq0;
    int expSymCount = 4124; // Must match compare count value.
    DatasetStruct TxPrbs15("Drive",   "", "PRBS15", "COUNT 64, RPT INF"); // PRBS15 = 2^15 = 32768 bit
    // RX symbol count * bitsize == measurement sample cout used for Bert measure.
    DatasetStruct RxPrbs15S("Compare", "", "PRBS15",  "COUNT   100000"); // == 6.5ms :  3.2Mbits @ 500M
    DatasetStruct RxPrbs15M("Compare", "", "PRBS15",  "COUNT  1000000"); // == 650ms :  320Mbits @ 500M
    //DatasetStruct RxPrbs15M("Compare", "", "PRBS15",  "COUNT 10000000"); // == 650ms :  320Mbits @ 500M
    DatasetStruct RxPrbs15L("Compare", "", "PRBS15", "COUNT  10000000"); // == 6.5s  :  3.2Gbits @ 500M
    SERDES.DefineDataset("TX_PRBS15", txpins, TxPrbs15);
    SERDES.DefineDataset("RX_PRBS15S", rxpins, RxPrbs15S);
    SERDES.DefineDataset("RX_PRBS15M", rxpins, RxPrbs15M);
    SERDES.DefineDataset("RX_PRBS15L", rxpins, RxPrbs15L);

    SERDES.DefineSequence("SeqTX_PRBS15", txpins, SERDES_DISPARITY_NONE, 32); 
    SERDES.AddDataset("SeqTX_PRBS15", "TX_PRBS15"); 
    SERDES.EndSequence("SeqTX_PRBS15");

    SERDES.DefineSequence("SeqRX_PRBS15S", rxpins, SERDES_DISPARITY_NONE, 32);
    SERDES.AddDataset("SeqRX_PRBS15S", "RX_PRBS15S"); 
    SERDES.EndSequence("SeqRX_PRBS15S");
    SERDES.DefineSequence("SeqRX_PRBS15M", rxpins, SERDES_DISPARITY_NONE, 32);
    SERDES.AddDataset("SeqRX_PRBS15M", "RX_PRBS15M"); 
    SERDES.EndSequence("SeqRX_PRBS15M");
    SERDES.DefineSequence("SeqRX_PRBS15L", rxpins, SERDES_DISPARITY_NONE, 32);
    SERDES.AddDataset("SeqRX_PRBS15L", "RX_PRBS15L"); 
    SERDES.EndSequence("SeqRX_PRBS15L");

    SERDES.Select("SeqTX_PRBS15");
    SERDES.Select("SeqRX_PRBS15S");
    SERDES.Select("SeqRX_PRBS15M");
    SERDES.Select("SeqRX_PRBS15L");
    SERDES.Prepare();

    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);   // Assure EyeMeasure is disabled.
    SERDES.SetTimeout(1.0); // Set timeout to 1 second.

    SERDES.Start("SeqTX_PRBS15", false); // Start transmitter (immediate).
    TMResultM ttxstat = SERDES.WaitForSequenceResult("SeqTX_PRBS15", TM_PASS); // Assure started before moving on.

    Cosmos::CpuTickTime ttag0(0), ttag1(0);
    ttag0.tag();
    SERDES.Start("SeqRX_PRBS15S", false); // Start reciever checking (immediate) with short compare.
    TMResultM trxstat = SERDES.WaitForSequenceResult("SeqRX_PRBS15S", TM_PASS);
    ttag1.tag();

    SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(allpins);
    CHECK_EQUAL(expAlarms, tstAlarms);
    CHECK_EQUAL(TMResultM(TM_PASS), ttxstat);
    CHECK_EQUAL(TMResultM(TM_PASS), trxstat);
    std::cout<<" Short  test  time: "<<Cosmos::SecondsValue(ttag1.time(ttag0))<<" status: "<<trxstat<<std::endl;
    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "PrbsTest: Short 6mS Prbs Bert measure.");
    }

    ttag0.tag();
    SERDES.Start("SeqRX_PRBS15M", false); // Do medium 650ms test. It should pass with 1sec timeout,
    trxstat = SERDES.WaitForSequenceResult("SeqRX_PRBS15M", TM_PASS);
    ttag1.tag();
    CHECK_EQUAL(TMResultM(TM_PASS), trxstat);
    std::cout<<" Medium test  time: "<<Cosmos::SecondsValue(ttag1.time(ttag0))<<" status: "<<trxstat<<std::endl;
    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "PrbsTest: Medium 600mS Prbs Bert measure.");
    }

    ttag0.tag();
    SERDES.Start("SeqRX_PRBS15L", false); // Do long 6sec test. It should timeout with 1sec timeout.
    trxstat = SERDES.WaitForSequenceResult("SeqRX_PRBS15M", TM_TIMEOUT);
    ttag1.tag();
    CHECK_EQUAL(TMResultM(TM_TIMEOUT), trxstat);
    std::cout<<" Long   test  time: "<<Cosmos::SecondsValue(ttag1.time(ttag0))<<" status: "<<trxstat<<std::endl;
    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "PrbsTest: Long 6S Prbs Bert measure (expect Timeout fail).");
    }

    SERDES.SetTimeout(8.0); // Set timeout to 8 seconds.

    ttag0.tag();
    SERDES.Start("SeqRX_PRBS15L", false); // Do long 6sec test. It should pass with 8sec timeout.
    trxstat = SERDES.WaitForSequenceResult("SeqRX_PRBS15M", TM_PASS);
    ttag1.tag();
    CHECK_EQUAL(TMResultM(TM_PASS), trxstat);
    std::cout<<" Long   test2 time: "<<Cosmos::SecondsValue(ttag1.time(ttag0))<<" status: "<<trxstat<<std::endl;
    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "PrbsTest: Long 6S Prbs Bert measure with long timeout.");
    }

    SERDES.SetTimeout(0.2); // Set timeout to 200 milSeconds.

    ttag0.tag();
    SERDES.Start("SeqRX_PRBS15M", false); // Do medium 650ms test. It should now timeout
    trxstat = SERDES.WaitForSequenceResult("SeqRX_PRBS15M", TM_TIMEOUT);
    ttag1.tag();
    CHECK_EQUAL(TMResultM(TM_TIMEOUT), trxstat);
    std::cout<<" Medium test2 time: "<<Cosmos::SecondsValue(ttag1.time(ttag0))<<" status: "<<trxstat<<std::endl;
    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "PrbsTest: Medium 600mS Prbs Bert measure with short timeout (expect Timeout result).");
    }

    // NO cleanup, roll into next test at a higher freq

    // cleanup
    SERDES.DeleteAllWaveforms();
    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);
    SERDES.Disconnect("AllPins", SERDES_DCL_TO_DUT); 
}

// This tset is added for SPR17730.  It is slightly different version of EyeScan below.  These two tests can be combined into one later stage
// Run with EyeMeasure_Shmoo_Num_Level_Steps=40; EyeMeasure_Shmoo_Level_Start=-0.02V; EyeMeasure_Shmoo_Level_Stop=+0.02V; EyeMeasure_Shmoo_Num_Time_Steps=19; EyeMeasure_Shmoo_Time_Start=0.0; EyeMeasure_Shmoo_Time_Stop=1.0;

TEST(EyeScanSPR17730)
{ 
    return;
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Performing Eye Scan Test        " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_EyeScanTest");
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

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    // PatternSetup
    UnitTestSetupObjects baseSetup ("EyeMeasureSetup");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup eyeMeasureSetup ("EyeMeasureSetup");
    CHECK(eyeMeasureSetup.Valid());
    int num_rows = eyeMeasureSetup.GetNumberOfInstrumentRows();
    CHECK_EQUAL(1, num_rows);
    InstrumentRowInfo instr_row = eyeMeasureSetup.GetInstrumentRowInfo(0);
    double freq = instr_row.UserValue.GetScalarValue();

    PinML AllPins("AllPins");
    CHECK(AllPins.Valid());

    PinML txpins = "All_TXp";
    PinML rxpins = "All_RXp";
    PinML pins(txpins+rxpins);
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    Core::Register &reg(hwc.getRegister());

    // Connect 
    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);
    // Levels setup
    SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
    SERDES.SetVod   (rxpins, HELIOS_VOD_DEFAULT);

    double dataRateMhz = freq/1e6;
    setupLaneCompensation(txpins, rxpins, VSWING_NORM, dataRateMhz);

    // Sequence setup
    enum { BitSize32 = 32 };
    DatasetStruct TxStruct("Drive",   "", "PRBS7", "COUNT 64, RPT INF");
    bool trackOn = true;
    StringS instr;
    if (trackOn)
        instr = "TRACK ON, COUNT 4096";
    else
        instr = "TRACK OFF, COUNT 4096";
    DatasetStruct RxStruct("Compare", "", "PRBS7", instr);

    SERDES.DeleteAllWaveforms();
    SERDES.DefineDataset("TX_DS", txpins, TxStruct);
    SERDES.DefineDataset("RX_DS", rxpins, RxStruct);

    SERDES.DeleteAllSequences();
    SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_NONE, BitSize32); 
    SERDES.AddDataset("TX_Sequence", "TX_DS"); 
    SERDES.EndSequence("TX_Sequence");

    SERDES.DefineSequence("RX_Sequence", rxpins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset("RX_Sequence", "RX_DS"); 
    SERDES.EndSequence("RX_Sequence");

    // Level and Time Steps setup
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;
    
    Axis axis_level = Axis::Find("Axis_Level");
    if ( (axis_level.GetNumberOfSteps() % 2) ) { // make it even number of points to include 0V
        OpVar op_var = OpVar::Find("EyeMeasure_Shmoo_Num_Level_Steps");
        if (op_var.Valid()) {
            const Expression expr = op_var.GetContent();
            FloatM ii = expr.GetFloatValue();
            IntS jj = ii[first_active_site];
            ++jj;
            op_var.SetContent(StringS(jj.GetText()));
        }
    }
    int num_level_steps = axis_level.GetNumberOfSteps();

    Axis axis_time = Axis::Find("Axis_Time"); // make it odd number of points to include both limits
    if (! (axis_time.GetNumberOfSteps() % 2) ) {
        OpVar op_var = OpVar::Find("EyeMeasure_Shmoo_Num_Time_Steps");
        if (op_var.Valid()) {
            const Expression expr = op_var.GetContent();
            FloatM ii = expr.GetFloatValue();
            IntS jj = ii[first_active_site];
            ++jj;
            op_var.SetContent(StringS(jj.GetText()));
        }
    }
    int num_time_steps = axis_time.GetNumberOfSteps();

    std::cout << "Frequency = " << Cosmos::FrequencyValue(freq) << ", Level Points = " << num_level_steps << " (" << Cosmos::VoltageValue(axis_level.GetStartValue()[first_active_site]) << " to " << Cosmos::VoltageValue(axis_level.GetStopValue()[first_active_site]) 
              << "), Time Points = " << num_time_steps << " (" << axis_time.GetStartValue()[first_active_site] << " to " << axis_time.GetStopValue()[first_active_site] << ")\n" << std::endl;

    // start sequences
    SERDES.Select("TX_Sequence");
    SERDES.Select("RX_Sequence");
    SERDES.Prepare();

    SERDES.Start("TX_Sequence", false); // Start transmitter (immediate).
    TMResultM txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.

    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, true);

    FloatM1D startTime(rxpins.GetNumPins(), axis_time.GetValue(0));
    FloatM1D stopTime(rxpins.GetNumPins(), axis_time.GetValue(num_time_steps-1));
    UnsignedM1D numTimePoints(rxpins.GetNumPins(), num_time_steps);
    FloatM1D startLevel(rxpins.GetNumPins(), axis_level.GetValue(0));
    FloatM1D stopLevel(rxpins.GetNumPins(), axis_level.GetValue(num_level_steps-1));
    UnsignedM1D numLevelPoints(rxpins.GetNumPins(), num_level_steps);
    SERDES.SetupEyeMeasure(rxpins, startTime, stopTime, numTimePoints, startLevel, stopLevel, numLevelPoints);

    SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
    TMResultM rxWaitStatus = SERDES.WaitForSequenceResult("RX_Sequence", TM_FAIL); // Start reciever checking (immediate).
    CHECK_EQUAL(TM_FAIL, rxWaitStatus);

    // EyeMeasure setup readback back of Level & Test points
    UnsignedM1D numTimeReadback;
    UnsignedM1D numLevelReadback;
    FloatM2D timeDataReadback;
    FloatM2D levelDataReadback;
    TMResultM result = TM_FAIL;
    UnsignedM2D strFailData;
    UTL_SERDES_EYE_MEASURE_RESULT_STRUCT eyeMeasureStruct(UTL_SERDES_EYE_MEASURE_GET_SETUP_TASK, result, strFailData, timeDataReadback, numTimeReadback, levelDataReadback, numLevelReadback);
    UTL_DRIVER_MANAGER *driverMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    static UTL_PROPERTY_MANAGER *serdesPM = driverMgr -> GetPropertyManager("serdes");
    serdesPM->ReadProperty(UTL_SERDES_PR_EYE_MEASURE_READ_RESULT, rxpins, eyeMeasureStruct);

    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "EyeScan: AfterSeqWait");
    }

    UnsignedM2D failData;
    // check result
    result = SERDES.ReadEyeMeasureResult(rxpins);
    if (!IsSim()) {
        CHECK_EQUAL(TM_FAIL, result);
    }
    result = SERDES.ReadEyeMeasureResult(rxpins, failData);
    if (!IsSim()) {
        CHECK_EQUAL(TM_FAIL, result);
    }
    //PrintEyeMeasureResult(rxpins, failData, ss.str());
    SERDES.Stop("RX_Sequence"); 

    int numPins = rxpins.GetNumPins();
    UnsignedM2D cumResults(numPins, (num_level_steps * num_time_steps), 0);
    FloatM1D cumLevelPoints(num_level_steps, 0);
    FloatM1D cumTimePoints(num_time_steps, 0);
    FloatM1D cumTimePointsUI(num_time_steps, 0);

    LTXC::Helios::EyeMeasureTimeConverter timeCvt(freq);

    // Fill-in Level & Time points from start, stop, step values
    for (int ii=0; ii< num_level_steps; ++ii) 
    {
        cumLevelPoints.SetValue(ii, eyeMeasureStruct.levelTestPoint[first_active_site][0][ii]); // get value from 1st pin 
        
        for (int jj=0; jj<num_time_steps; ++jj) 
        {
            double time_value = eyeMeasureStruct.timeTestPoint[first_active_site][0][jj];

            // printing hw value for debug 
            int hwTimeValue = timeCvt.getHwVal(time_value);  // getHwVal returns data in femtoseconds

            cumTimePoints.SetValue(jj, hwTimeValue);
            cumTimePointsUI.SetValue(jj, time_value);
        } // jj
    } // ii

    std::stringstream ss2;
    DLOG.Text(ss2.str().c_str());
    PrintEyeMeasureShmooResult_Level(rxpins, freq, cumLevelPoints, cumTimePoints, cumTimePointsUI, failData, "EyeScan_Level");
    PrintEyeMeasureShmooResult_Pin(rxpins, freq, cumLevelPoints, cumTimePoints, cumTimePointsUI, failData, "EyeScan_Pin");

    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "AfterTest");
    }

    // cleanup
    SERDES.DeleteAllWaveforms();
    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);
    // restore levels setby setupLaneCompensation()
    SERDES.SetVswing(txpins, VSWING_NORM);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
    SERDES.SetEqualization(rxpins, HELIOS_EQUALIZATION_DEFAULT, HELIOS_EQUALIZATION_DCGAIN_DEFAULT);

    SERDES.Disconnect("AllPins", SERDES_DCL_TO_DUT); 

}

namespace { // EyeScan result print
    char calcChar(unsigned int fcnt) {
        if (fcnt ==   0) return '*';
        if (fcnt <  250) return 'o';
        if (fcnt < 1000) return '.';
        return ' ';
    }
    void DlogEyeScanResults(const PinML &pins, double freq, int numLev, int numTim, const UTL_SERDES_EYE_MEASURE_RESULT_STRUCT &eyeRslt) {

        std::stringstream sep;
        sep << "=========================================================================================================";
        DLOG.Text(sep.str().c_str());

        utl_IPinML ipins(UTL_GetInternalPinML(pins));
        for(utl_IPinMLIter pinItr(ipins.Begin()); !pinItr.End(); ++pinItr) {
            std::stringstream ss2;
            ss2<<" "<<pinItr->GetTesterBusResourceItem()<<std::endl;
            for(int i(0), j(0); j<numLev; ++j) {
                ss2<<"   Level: ";
                if (j < eyeRslt.levelTestPoint.GetSize(1))
                    ss2<<std::setw(6)<<eyeRslt.levelTestPoint[pinItr->GetSite()][pinItr->GetPinIndex()][j];
                else ss2<<-1.0;
                ss2<<" : ";
                for(int k(0); k<numTim; ++k, ++i)
                    if (i < eyeRslt.failData.GetSize(1))
                        ss2<<calcChar(eyeRslt.failData[pinItr->GetSite()][pinItr->GetPinIndex()][i]);
                    else ss2<<'$';
                ss2<<" : "<<std::endl;
            }
            DLOG.Text(ss2.str().c_str());
        }
        DLOG.Text(sep.str().c_str());
    }
} // EyeScan result print

TEST(EyeScan)
{ 
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Performing Eye Scan Test                " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_EyeScanTest");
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

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    // PatternSetup
    UnitTestSetupObjects baseSetup ("EyeMeasureSetup");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup eyeMeasureSetup ("EyeMeasureSetup");
    CHECK(eyeMeasureSetup.Valid());
    int num_rows = eyeMeasureSetup.GetNumberOfInstrumentRows();
    CHECK_EQUAL(1, num_rows);
    InstrumentRowInfo instr_row = eyeMeasureSetup.GetInstrumentRowInfo(0);
    double freq = instr_row.UserValue.GetScalarValue();

    PinML AllPins("AllPins");
    CHECK(AllPins.Valid());

    PinML txpins = "All_TXp";
    PinML rxpins = "All_RXp";
    PinML pins(txpins+rxpins);
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    Core::Register &reg(hwc.getRegister());

    // Connect 
    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);

    // Levels setup
    SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
    SERDES.SetVod   (rxpins, HELIOS_VOD_DEFAULT);

    double dataRateMhz = freq/1e6;
    setupLaneCompensation(txpins, rxpins, VSWING_NORM, dataRateMhz);

    // Sequence setup
    enum { BitSize32 = 32 };
    DatasetStruct TxPrbs15("Drive",   "", "PRBS15", "COUNT 64, RPT INF"); // PRBS15 = 2^15 = 32768 bit
    DatasetStruct RxPrbs15("Compare", "", "PRBS15", "COUNT 4096"); //16 * 32 = 512kbits.

    SERDES.DeleteAllWaveforms();
    SERDES.DefineDataset("TX_DS", txpins, TxPrbs15);
    SERDES.DefineDataset("RX_DS", rxpins, RxPrbs15);

    SERDES.DeleteAllSequences();
    SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_NONE, BitSize32); 
    SERDES.AddDataset("TX_Sequence", "TX_DS"); 
    SERDES.EndSequence("TX_Sequence");

    SERDES.DefineSequence("RX_Sequence", rxpins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset("RX_Sequence", "RX_DS"); 
    SERDES.EndSequence("RX_Sequence");

    // Level and Time Steps setup
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    int numPins = rxpins.GetNumPins();
    
    Axis axis_level = Axis::Find("Axis_Level");
    int numLevSteps(axis_level.GetNumberOfSteps());
    UnsignedM1D num_level_steps(numPins, numLevSteps);
    FloatM1D    startLevel(numPins, axis_level.GetStartValue());
    FloatM1D    stopLevel (numPins, axis_level.GetStopValue());

    Axis axis_time = Axis::Find("Axis_Time");
    int numTimSteps(axis_time.GetNumberOfSteps());
    UnsignedM1D num_time_steps(numPins, numTimSteps);
    FloatM1D    startTime(numPins, axis_time.GetStartValue());
    FloatM1D    stopTime (numPins, axis_time.GetStopValue());

    std::cout << "Frequency = " << freq << ", Level Points = " << num_level_steps[0] << " (" << startLevel[0] << " to " << stopLevel[0] 
              << "), Time Points = " << num_time_steps[0] << " (" << startTime[0] << " to " << stopTime[0] << ")\n" << std::endl;

    // EyeMeasure setup
    UnsignedM1D numTimeReadback;
    UnsignedM1D numLevelReadback;
    FloatM2D timeDataReadback;
    FloatM2D levelDataReadback;
    TMResultM result = TM_FAIL;
    UnsignedM2D strFailData;
    UTL_SERDES_EYE_MEASURE_RESULT_STRUCT eyeMeasureStruct(UTL_SERDES_EYE_MEASURE_GET_SETUP_TASK, result, strFailData, 
                                                          timeDataReadback, numTimeReadback, levelDataReadback, numLevelReadback);

    // Prepare sequences
    SERDES.Select("TX_Sequence");
    SERDES.Select("RX_Sequence");
    SERDES.Prepare();

    SERDES.Start("TX_Sequence", false); // Start transmitter (immediate).
    TMResultM txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.

    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, true);

    // run EyeMeasure
    UnsignedM2D failData;
    std::cout << "\nShmoo starts ..." << std::endl;   
    Cosmos::CpuTickTime tag0;
    SERDES.SetupEyeMeasure(rxpins, startTime, stopTime, num_time_steps, startLevel, stopLevel, num_level_steps);
    Cosmos::CpuTickTime tag1;
    SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
    TMResultM rxWaitStatus = SERDES.WaitForSequenceResult("RX_Sequence", TM_FAIL); // Start reciever checking (immediate).
    Cosmos::CpuTickTime tag2;
    result = SERDES.ReadEyeMeasureResult(rxpins, failData);
    Cosmos::CpuTickTime tag3;
    UTL_DRIVER_MANAGER *driverMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    static UTL_PROPERTY_MANAGER *serdesPM = driverMgr -> GetPropertyManager("serdes");
    serdesPM->ReadProperty(UTL_SERDES_PR_EYE_MEASURE_READ_RESULT, rxpins, eyeMeasureStruct); 
    Cosmos::CpuTickTime tag4;
    std::cout<<" failData Size:"<<failData.GetSize(0)
             <<" PerPin="<<failData.GetSize(1)
             <<" NumPins="<<failData.GetSize(2)
             <<" NumTimePoints="<<numTimeReadback[first_active_site][0]
             <<" NumLevelPoints="<<numLevelReadback[first_active_site][0]
             <<" Times: Setup="<<Cosmos::SecondsValue(tag1.time(tag0))
             <<" Execute="<<Cosmos::SecondsValue(tag2.time(tag1))
             <<" GetResults="<<Cosmos::SecondsValue(tag3.time(tag2))
             <<" GdtGetAllResults="<<Cosmos::SecondsValue(tag4.time(tag3))
             <<std::endl;

    CHECK_EQUAL(TM_FAIL, rxWaitStatus);
    if (!IsSim()) {
        CHECK_EQUAL(TM_FAIL, result);
    }
    CHECK_EQUAL(eyeMeasureStruct.failData, failData); // Verify faildata from readEyeMeasureResult and ReadEyeMeasureStruct match exactly
    // check user data
    CHECK_EQUAL(numTimeReadback[first_active_site][0], numTimSteps);
    //CHECK_CLOSE(startTime/freq, timeDataReadback[1], 1e-4);
    CHECK_EQUAL(numLevelReadback[first_active_site][0], numLevSteps);
    //CHECK_CLOSE(startLevel, levelDataReadback[1], 1e-6);
    DlogEyeScanResults(rxpins, freq, numLevSteps, numTimSteps, eyeMeasureStruct);
    
    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "EyeMeasureShmoo: AfterSeqWait");
    }

    // NO cleanup, roll into next test at a higher freq
}

TEST(EyeScanFreq2)
{ 
    std::cout              << "\nEye Scan Test (Freq2)            " << std::endl;
    OpVar op_var = OpVar::Find("En_EyeScanTestFreqX");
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

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    // PatternSetup, switch to freq2
    UnitTestSetupObjects baseSetup ("EyeMeasureFreq2");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup eyeMeasureSetup ("EyeMeasureFreq2");
    CHECK(eyeMeasureSetup.Valid());
    int num_rows = eyeMeasureSetup.GetNumberOfInstrumentRows();
    CHECK_EQUAL(1, num_rows);
    InstrumentRowInfo instr_row = eyeMeasureSetup.GetInstrumentRowInfo(0);
    double freq = instr_row.UserValue.GetScalarValue();

    PinML txpins = "All_TXp";
    PinML rxpins = "All_RXp";
    // Pin already connect from prior test
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    // Sequence info loaded from prior test.
    // Levels setup needed after freq change
    SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
    SERDES.SetVod   (rxpins, HELIOS_VOD_DEFAULT);

    double dataRateMhz = freq/1e6;
    setupLaneCompensation(txpins, rxpins, VSWING_NORM, dataRateMhz);

    SERDES.Start("TX_Sequence", false); // Start transmitter at new frequency (immediate).
    TMResultM txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.

    // ========= LoadBoard Setup carries over from prior test.

    // EyeMeasure result grab.
    UnsignedM1D numTimeReadback;
    UnsignedM1D numLevelReadback;
    FloatM2D timeDataReadback;
    FloatM2D levelDataReadback;
    TMResultM result = TM_FAIL;
    UnsignedM2D strFailData;
    UTL_SERDES_EYE_MEASURE_RESULT_STRUCT eyeMeasureStruct(UTL_SERDES_EYE_MEASURE_GET_SETUP_TASK, result, strFailData, 
                                                          timeDataReadback, numTimeReadback, levelDataReadback, numLevelReadback);
    // run EyeMeasure
    UnsignedM2D failData;
    Cosmos::CpuTickTime tag1;
    // Eye measure carries over from prior test.
    SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
    TMResultM rxWaitStatus = SERDES.WaitForSequenceResult("RX_Sequence", TM_FAIL); // Start reciever checking (immediate).
    Cosmos::CpuTickTime tag2;
    result = SERDES.ReadEyeMeasureResult(rxpins, failData);
    Cosmos::CpuTickTime tag3;
    UTL_DRIVER_MANAGER *driverMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    static UTL_PROPERTY_MANAGER *serdesPM = driverMgr -> GetPropertyManager("serdes");
    serdesPM->ReadProperty(UTL_SERDES_PR_EYE_MEASURE_READ_RESULT, rxpins, eyeMeasureStruct); 
    Cosmos::CpuTickTime tag4;
    std::cout<<" failData Size:"<<failData.GetSize(0)
             <<" PerPin="<<failData.GetSize(1)
             <<" NumPins="<<failData.GetSize(2)
             <<" NumTimePoints="<<numTimeReadback[first_active_site][0]
             <<" NumLevelPoints="<<numLevelReadback[first_active_site][0]
             <<" Frequency="<< freq 
             <<" Times: Execute="<<Cosmos::SecondsValue(tag2.time(tag1))
             <<" GetResults="<<Cosmos::SecondsValue(tag3.time(tag2))
             <<std::endl;

    CHECK_EQUAL(TM_FAIL, rxWaitStatus);
    if (!IsSim()) {
        CHECK_EQUAL(TM_FAIL, result);
    }
    CHECK_EQUAL(eyeMeasureStruct.failData, failData); // Verify faildata from readEyeMeasureResult and ReadEyeMeasureStruct match exactly
    CHECK(numTimeReadback[first_active_site][0] > 0);
    CHECK(numLevelReadback[first_active_site][0] > 0);
    DlogEyeScanResults(rxpins, freq, 
                       numLevelReadback[first_active_site][0], 
                       numTimeReadback[first_active_site][0], eyeMeasureStruct);
    
    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "EyeMeasureShmoo: AfterSeqWait");
    }

    // NO cleanup, roll into next test at a higher freq
}

TEST(EyeScanFreq3)
{ 
    if ( IsExtendTest() ) {
    std::cout              << "\nEye Scan Test (Freq3)            " << std::endl;
    OpVar op_var = OpVar::Find("En_EyeScanTestFreqX");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** Test is bypassed **" << endl;
            return;
        }
    }

    // ========= LoadBoard Setup carries over from prior test.

    // PatternSetup, switch to freq3
    UnitTestSetupObjects baseSetup ("EyeMeasureFreq3");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup eyeMeasureSetup ("EyeMeasureFreq3");
    CHECK(eyeMeasureSetup.Valid());
    int num_rows = eyeMeasureSetup.GetNumberOfInstrumentRows();
    CHECK_EQUAL(1, num_rows);
    InstrumentRowInfo instr_row = eyeMeasureSetup.GetInstrumentRowInfo(0);
    double freq = instr_row.UserValue.GetScalarValue();

    PinML txpins = "All_TXp";
    PinML rxpins = "All_RXp";
    // Pin already connect from prior test
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    // Sequence info loaded from prior test.
    // Levels setup needed after freq change
    SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
    SERDES.SetVod   (rxpins, HELIOS_VOD_DEFAULT);

    double dataRateMhz = freq/1e6;
    setupLaneCompensation(txpins, rxpins, VSWING_NORM, dataRateMhz);

    SERDES.Start("TX_Sequence", false); // Start transmitter at new frequency (immediate).
    TMResultM txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.

    // ========= LoadBoard Setup carries over from prior test.

    // EyeMeasure result grab.
    UnsignedM1D numTimeReadback;
    UnsignedM1D numLevelReadback;
    FloatM2D timeDataReadback;
    FloatM2D levelDataReadback;
    TMResultM result = TM_FAIL;
    UnsignedM2D strFailData;
    UTL_SERDES_EYE_MEASURE_RESULT_STRUCT eyeMeasureStruct(UTL_SERDES_EYE_MEASURE_GET_SETUP_TASK, result, strFailData, 
                                                          timeDataReadback, numTimeReadback, levelDataReadback, numLevelReadback);
    // run EyeMeasure
    UnsignedM2D failData;
    Cosmos::CpuTickTime tag1;
    // Eye measure carries over from prior test.
    SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
    TMResultM rxWaitStatus = SERDES.WaitForSequenceResult("RX_Sequence", TM_FAIL); // Start reciever checking (immediate).
    Cosmos::CpuTickTime tag2;
    result = SERDES.ReadEyeMeasureResult(rxpins, failData);
    Cosmos::CpuTickTime tag3;
    UTL_DRIVER_MANAGER *driverMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    static UTL_PROPERTY_MANAGER *serdesPM = driverMgr -> GetPropertyManager("serdes");
    serdesPM->ReadProperty(UTL_SERDES_PR_EYE_MEASURE_READ_RESULT, rxpins, eyeMeasureStruct); 
    Cosmos::CpuTickTime tag4;
    std::cout<<" failData Size:"<<failData.GetSize(0)
             <<" PerPin="<<failData.GetSize(1)
             <<" NumPins="<<failData.GetSize(2)
             <<" NumTimePoints="<<numTimeReadback[first_active_site][0]
             <<" NumLevelPoints="<<numLevelReadback[first_active_site][0]
             <<" Frequency="<< freq 
             <<" Times: Execute="<<Cosmos::SecondsValue(tag2.time(tag1))
             <<" GetResults="<<Cosmos::SecondsValue(tag3.time(tag2))
             <<std::endl;

    CHECK_EQUAL(TM_FAIL, rxWaitStatus);
    if (!IsSim()) {
        CHECK_EQUAL(TM_FAIL, result);
    }
    CHECK_EQUAL(eyeMeasureStruct.failData, failData); // Verify faildata from readEyeMeasureResult and ReadEyeMeasureStruct match exactly
    CHECK(numTimeReadback[first_active_site][0] > 0);
    CHECK(numLevelReadback[first_active_site][0] > 0);
    DlogEyeScanResults(rxpins, freq,
                       numLevelReadback[first_active_site][0], 
                       numTimeReadback[first_active_site][0], eyeMeasureStruct);
    
    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "EyeMeasureShmoo: AfterSeqWait");
    }

    // NO cleanup, roll into next test at a higher freq
    }
}

TEST(EyeScanFreq4)
{ 
    if ( IsExtendTest() ) {
    std::cout              << "\nEye Scan Test (Freq4)            " << std::endl;
    OpVar op_var = OpVar::Find("En_EyeScanTestFreqX");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** Test is bypassed **" << endl;
            return;
        }
    }

    // ========= LoadBoard Setup carries over from prior test.

    // PatternSetup, switch to freq4
    UnitTestSetupObjects baseSetup ("EyeMeasureFreq4");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup eyeMeasureSetup ("EyeMeasureFreq4");
    CHECK(eyeMeasureSetup.Valid());
    int num_rows = eyeMeasureSetup.GetNumberOfInstrumentRows();
    CHECK_EQUAL(1, num_rows);
    InstrumentRowInfo instr_row = eyeMeasureSetup.GetInstrumentRowInfo(0);
    double freq = instr_row.UserValue.GetScalarValue();

    PinML txpins = "All_TXp";
    PinML rxpins = "All_RXp";
    // Pin already connect from prior test
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    // Sequence info loaded from prior test.
    // Levels setup needed after freq change
    SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
    SERDES.SetVod   (rxpins, HELIOS_VOD_DEFAULT);

    double dataRateMhz = freq/1e6;
    setupLaneCompensation(txpins, rxpins, VSWING_NORM, dataRateMhz);

    SERDES.Start("TX_Sequence", false); // Start transmitter at new frequency (immediate).
    TMResultM txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.

    // ========= LoadBoard Setup carries over from prior test.

    // EyeMeasure result grab.
    UnsignedM1D numTimeReadback;
    UnsignedM1D numLevelReadback;
    FloatM2D timeDataReadback;
    FloatM2D levelDataReadback;
    TMResultM result = TM_FAIL;
    UnsignedM2D strFailData;
    UTL_SERDES_EYE_MEASURE_RESULT_STRUCT eyeMeasureStruct(UTL_SERDES_EYE_MEASURE_GET_SETUP_TASK, result, strFailData, 
                                                          timeDataReadback, numTimeReadback, levelDataReadback, numLevelReadback);
    // run EyeMeasure
    UnsignedM2D failData;
    Cosmos::CpuTickTime tag1;
    // Eye measure carries over from prior test.
    SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
    TMResultM rxWaitStatus = SERDES.WaitForSequenceResult("RX_Sequence", TM_FAIL); // Start reciever checking (immediate).
    Cosmos::CpuTickTime tag2;
    result = SERDES.ReadEyeMeasureResult(rxpins, failData);
    Cosmos::CpuTickTime tag3;
    UTL_DRIVER_MANAGER *driverMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    static UTL_PROPERTY_MANAGER *serdesPM = driverMgr -> GetPropertyManager("serdes");
    serdesPM->ReadProperty(UTL_SERDES_PR_EYE_MEASURE_READ_RESULT, rxpins, eyeMeasureStruct); 
    Cosmos::CpuTickTime tag4;
    std::cout<<" failData Size:"<<failData.GetSize(0)
             <<" PerPin="<<failData.GetSize(1)
             <<" NumPins="<<failData.GetSize(2)
             <<" NumTimePoints="<<numTimeReadback[first_active_site][0]
             <<" NumLevelPoints="<<numLevelReadback[first_active_site][0]
             <<" Frequency="<< freq 
             <<" Times: Execute="<<Cosmos::SecondsValue(tag2.time(tag1))
             <<" GetResults="<<Cosmos::SecondsValue(tag3.time(tag2))
             <<std::endl;

    CHECK_EQUAL(TM_FAIL, rxWaitStatus);
    if (!IsSim()) {
        CHECK_EQUAL(TM_FAIL, result);
    }
    CHECK_EQUAL(eyeMeasureStruct.failData, failData); // Verify faildata from readEyeMeasureResult and ReadEyeMeasureStruct match exactly
    CHECK(numTimeReadback[first_active_site][0] > 0);
    CHECK(numLevelReadback[first_active_site][0] > 0);
    DlogEyeScanResults(rxpins, freq, 
                       numLevelReadback[first_active_site][0], 
                       numTimeReadback[first_active_site][0], eyeMeasureStruct);
    
    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "EyeMeasureShmoo: AfterSeqWait");
    }

    // NO cleanup, roll into next test at a higher freq
    }
}

TEST(EyeScanFreq5)
{ 
    if ( IsExtendTest() ) {
    std::cout              << "\nEye Scan Test (Freq5)            " << std::endl;
    OpVar op_var = OpVar::Find("En_EyeScanTestFreqX");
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

    // ========= LoadBoard Setup carries over from prior test.

    // PatternSetup, switch to freq5
    UnitTestSetupObjects baseSetup ("EyeMeasureFreq5");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup eyeMeasureSetup ("EyeMeasureFreq5");
    CHECK(eyeMeasureSetup.Valid());
    int num_rows = eyeMeasureSetup.GetNumberOfInstrumentRows();
    CHECK_EQUAL(1, num_rows);
    InstrumentRowInfo instr_row = eyeMeasureSetup.GetInstrumentRowInfo(0);
    double freq = instr_row.UserValue.GetScalarValue();

    PinML txpins = "All_TXp";
    PinML rxpins = "All_RXp";
    // Pin already connect from prior test
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    // Sequence info loaded from prior test.
    // Levels setup needed after freq change
    SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
    SERDES.SetVod   (rxpins, HELIOS_VOD_DEFAULT);

    double dataRateMhz = 6500.0;//TODO: fix hard coded value
    setupLaneCompensation(txpins, rxpins, VSWING_NORM, dataRateMhz);

    SERDES.Start("TX_Sequence", false); // Start transmitter at new frequency (immediate).
    TMResultM txWaitStatus = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.

    // ========= LoadBoard Setup carries over from prior test.

    // EyeMeasure result grab.
    UnsignedM1D numTimeReadback;
    UnsignedM1D numLevelReadback;
    FloatM2D timeDataReadback;
    FloatM2D levelDataReadback;
    TMResultM result = TM_FAIL;
    UnsignedM2D strFailData;
    UTL_SERDES_EYE_MEASURE_RESULT_STRUCT eyeMeasureStruct(UTL_SERDES_EYE_MEASURE_GET_SETUP_TASK, result, strFailData, 
                                                          timeDataReadback, numTimeReadback, levelDataReadback, numLevelReadback);

    // run EyeMeasure
    UnsignedM2D failData;
    Cosmos::CpuTickTime tag1;
    // Eye measure carries over from prior test.
    SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
    TMResultM rxWaitStatus = SERDES.WaitForSequenceResult("RX_Sequence", TM_FAIL); // Start reciever checking (immediate).
    Cosmos::CpuTickTime tag2;
    result = SERDES.ReadEyeMeasureResult(rxpins, failData);
    Cosmos::CpuTickTime tag3;
    UTL_DRIVER_MANAGER *driverMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    static UTL_PROPERTY_MANAGER *serdesPM = driverMgr -> GetPropertyManager("serdes");
    serdesPM->ReadProperty(UTL_SERDES_PR_EYE_MEASURE_READ_RESULT, rxpins, eyeMeasureStruct); 
    Cosmos::CpuTickTime tag4;
    std::cout<<" failData Size:"<<failData.GetSize(0)
             <<" PerPin="<<failData.GetSize(1)
             <<" NumPins="<<failData.GetSize(2)
             <<" NumTimePoints="<<numTimeReadback[first_active_site][0]
             <<" NumLevelPoints="<<numLevelReadback[first_active_site][0]
             <<" Frequency="<< freq 
             <<" Times: Execute="<<Cosmos::SecondsValue(tag2.time(tag1))
             <<" GetResults="<<Cosmos::SecondsValue(tag3.time(tag2))
             <<std::endl;

    CHECK_EQUAL(TM_FAIL, rxWaitStatus);
    if (!IsSim()) {
        CHECK_EQUAL(TM_FAIL, result);
    }
    CHECK_EQUAL(eyeMeasureStruct.failData, failData); // Verify faildata from readEyeMeasureResult and ReadEyeMeasureStruct match exactly
    CHECK(numTimeReadback[first_active_site][0] > 0);
    CHECK(numLevelReadback[first_active_site][0] > 0);
    DlogEyeScanResults(rxpins, freq, 
                       numLevelReadback[first_active_site][0], 
                       numTimeReadback[first_active_site][0], eyeMeasureStruct);
    
    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "EyeMeasureShmoo: AfterSeqWait");
    }

    // NO cleanup, roll into next test at a higher freq
    }
}

TEST(EyeScanCleanup)
{
    std::cout              << "\nEye Scan Cleanup            " << std::endl;
    OpVar op_var = OpVar::Find("En_EyeScanTestFreqX");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** Test is bypassed **" << endl;
            return;
        }
    }

    PinML txpins = "All_TXp";
    PinML rxpins = "All_RXp";

    // cleanup
    SERDES.DeleteAllWaveforms();
    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);
    SERDES.SetVswing(txpins, VSWING_NORM);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
    SERDES.SetEqualization(rxpins, HELIOS_EQUALIZATION_DEFAULT, HELIOS_EQUALIZATION_DCGAIN_DEFAULT);
    SERDES.Disconnect("AllPins", SERDES_DCL_TO_DUT); 
}

TEST(PatSeqExpandTest)
{ 
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Test BuiltIn Pat Sequence Expansion     " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_BuiltInSeqExpandTest");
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

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    // PatternSetup
    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup eyeMeasureSetup ("PrbsBasicSetup");
    CHECK(eyeMeasureSetup.Valid());
    int num_rows = eyeMeasureSetup.GetNumberOfInstrumentRows();
    CHECK_EQUAL(1, num_rows);
    InstrumentRowInfo instr_row = eyeMeasureSetup.GetInstrumentRowInfo(0);
    double freq = instr_row.UserValue.GetScalarValue();

    PinML AllPins("AllPins");
    CHECK(AllPins.Valid());

    PinML txpins = "All_TXp";
    PinML rxpins = "All_RXp";
    PinML pins(txpins+rxpins);
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    Core::Register &reg(hwc.getRegister());

    // Connect 
    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);

    SERDES.DeleteAllWaveforms();
    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);

    SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
    SERDES.SetVswing(txpins, 0.6);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
    SERDES.SetVod   (rxpins, HELIOS_VOD_DEFAULT);
    SERDES.SetEqualization(rxpins, HELIOS_EQUALIZATION_DEFAULT, HELIOS_EQUALIZATION_DCGAIN_DEFAULT);

    SerdesAlarmsM1D expAlarms(pins.GetNumPins(), SERDES_ALARM_NONE);
    SerdesAlarmsM1D initAlarms = SERDES.ReadAlarms(pins);
    CHECK_EQUAL(expAlarms, initAlarms);

    SerdesStatusM1D readStatus;
    SerdesStatusM1D expReadStatus(rxpins.GetNumPins(), SERDES_STATUS_IDLE);
    SerdesStatusM1D expReadStatus2(rxpins.GetNumPins(), SERDES_STATUS_SYNC_KEY_TIMEOUT);

    std::vector<std::string> expandPats;
    std::vector<std::string> expandPats_min = {"TOGGLE", "K28_5",  "PRBS7"};
    std::vector<std::string> expandPats_ext = {"TOGGLE", "K28_5",  "PRBS5",  "PRBS7", "PRBS9", "PRBS11", "PRBS13", "PRBS15"};
    if ( IsExtendTest() ) expandPats = expandPats_ext; 
    else expandPats = expandPats_min;
    for (int i = 0; i < expandPats.size(); ++i) {
        const std::string &testPat(expandPats[i]);
        int symSize(20);
        if ( ( testPat.compare(0,4,"PRBS") == 0 )) {
            symSize = stoi(testPat.substr(4, testPat.size() - 4));
            symSize = (2 << (symSize-1)) - 1;
        }
        std::cout << "\nExpanding " << testPat << " symSize="<< symSize << std::endl;
        
        DatasetStruct TxDS("Drive", "", testPat.c_str(), "COUNT 64");
        DatasetStruct TxDRpt("Drive", "", testPat.c_str(), "COUNT 1, RPT INF");
        DatasetStruct RxDS("Compare", "", testPat.c_str(), "COUNT 64");
        SERDES.DefineDataset("TX_DataSet", txpins, TxDS);
        SERDES.DefineDataset("TX_DataRpt", txpins, TxDRpt);
        SERDES.DefineDataset("RX_DataSet", rxpins, RxDS);

        SERDES.DefineSequence("TX_BISeq", txpins, SERDES_DISPARITY_NONE, symSize); 
        SERDES.AddDataset("TX_BISeq", "TX_DataRpt"); 
        SERDES.EndSequence("TX_BISeq");

        SERDES.DefineSequence("TX_ExpSeq", txpins, SERDES_DISPARITY_NONE, symSize); 
        SERDES.AddDataset("TX_ExpSeq", "TX_DataSet"); // 64
        SERDES.AddDataset("TX_ExpSeq", "TX_DataSet"); // 128
        SERDES.AddDataset("TX_ExpSeq", "TX_DataSet"); // 192
        SERDES.AddDataset("TX_ExpSeq", "TX_DataSet"); // 256
        SERDES.AddDataset("TX_ExpSeq", "TX_DataSet"); // 320
        SERDES.AddDataset("TX_ExpSeq", "TX_DataSet"); // 384
        SERDES.AddDataset("TX_ExpSeq", "TX_DataSet"); // 448
        SERDES.AddDataset("TX_ExpSeq", "TX_DataSet"); // 512
        SERDES.AddDataset("TX_ExpSeq", "TX_DataRpt"); 
        SERDES.EndSequence("TX_ExpSeq");

        SERDES.DefineSequence("RX_Sequence", rxpins, SERDES_DISPARITY_NONE, symSize);
        SERDES.AddDataset("RX_Sequence", "RX_DataSet"); 
        SERDES.EndSequence("RX_Sequence");

        SERDES.Select("TX_BISeq");
        SERDES.Select("TX_ExpSeq");
        SERDES.Select("RX_Sequence");
        SERDES.Prepare();

        UnsignedM1D expErrorCountM1D(rxpins.GetNumPins(), 0);
        UnsignedM1D errorCount(rxpins.GetNumPins(), 0);

        SERDES.Start("TX_BISeq", false); // Start transmitter builtin pattern
        TMResultM txWaitStatus = SERDES.WaitForSequenceResult("TX_BISeq", TM_PASS); // Assure started before moving on.
        // ========= Handle LoadBoard inversions (old fingerboard) =========
        setupLbrdInvert(hwc, allPinsRsrc, false);

        SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
        TMResultM rxWaitStatus = SERDES.WaitForSequenceResult("RX_Sequence", TM_PASS); // Start reciever checking (immediate).
        SERDES.ReadCounter(rxpins, SERDES_FAIL_COUNTER, errorCount, 0);

        SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(pins);
        CHECK_EQUAL(expAlarms, tstAlarms);
        CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);
        CHECK_EQUAL(TMResultM(TM_PASS), rxWaitStatus);
        CHECK_EQUAL(expErrorCountM1D, errorCount); 
        if (expErrorCountM1D != errorCount) {
            PrintUnsignedM1D(errorCount, "Pattern pass condition err counts, expect 0");
        }
        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", "BuiltInPatTest");
        }
        
        SERDES.Start("TX_ExpSeq", false); // Start transmitter builtin pattern
        txWaitStatus = SERDES.WaitForSequenceResult("TX_ExpSeq", TM_PASS); // Assure started before moving on.
        // ========= Handle LoadBoard inversions (old fingerboard) =========
        setupLbrdInvert(hwc, allPinsRsrc, false);

        SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
        rxWaitStatus = SERDES.WaitForSequenceResult("RX_Sequence", TM_PASS); // Start reciever checking (immediate).
        readStatus = SERDES.ReadStatus(rxpins, expReadStatus);
        CheckReadStatus (rxpins, readStatus, expReadStatus);
        SERDES.ReadCounter(rxpins, SERDES_FAIL_COUNTER, errorCount, 0);

        tstAlarms = SERDES.ReadAlarms(pins);
        CHECK_EQUAL(expAlarms, tstAlarms);
        CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);
        CHECK_EQUAL(TMResultM(TM_PASS), rxWaitStatus);
        CHECK_EQUAL(expErrorCountM1D, errorCount); 
        if (expErrorCountM1D != errorCount) {
            PrintUnsignedM1D(errorCount, "Pattern pass condition err counts, expect 0");
        }
        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", "ExpandedPatTest");
        }
        SERDES.DeleteAllWaveforms();
    }  // validBuiltIns
    // cleanup
    SERDES.Disconnect("AllPins", SERDES_DCL_TO_DUT);
}

TEST(LoadPatTest) 
{
    return;
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Performing Load Pattern Test            " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;
    OpVar op_var = OpVar::Find("En_DoBasicPrbsTest");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** Test is bypassed **" << endl;
            return;
        }
    }

    PinML txpins("All_TX");
    PinML rxpins("All_RX");
    PinML allpins(txpins+rxpins);

    enum { BitSize20 = 20 };
    Cosmos::CpuTickTime tagSetup0;
    SERDES.SetVswing(txpins, VSWING_NORM);
    SERDES.SetVod   (rxpins, HELIOS_VOD_DEFAULT);
    SERDES.Connect(allpins, SERDES_DCL_TO_DUT);

    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
    SERDES.SetEqualization(rxpins, 0);
    Cosmos::CpuTickTime tagSetup1;

    Cosmos::CpuTickTime tagSeq0;
    int expSymCount = 4224; // Must match compare count value.
    DatasetStruct TxPat_20b("Drive",   "SRAM", "", "COUNT 128, RPT INF");
    DatasetStruct RxPat_20b("Compare", "SRAM", "", "COUNT 4224");
    StringS1D pinstr(0);

    PinML allTx("All_TXp");
    PinML allRx("All_RXp");
    UnsignedS1D dpat(1);
    dpat[0] = 0xfac14; // 10Bit-K28p5 pat with Pos+Neg disparity  = 20bits total
    //SERDES.DeleteSequence("SeqTX_Com");
    SERDES.DefineDataset("AllTx_Com_Pat20b", allTx, TxPat_20b, dpat, pinstr);
    //SERDES.DeleteSequence("SeqRX_Com");
    SERDES.DefineDataset("AllRx_Com_Pat20b", allRx, RxPat_20b, dpat, pinstr);

    PinML port1Tx("port1_TXp");
    PinML port1Rx("port1_RXp");
    UnsignedS2D p1Pat(port1Tx.GetNumPins(), 2);
    p1Pat[0][0] = 0x2b936; // Port1-Tx1
    p1Pat[1][0] = 0x2c946; // Port1-Tx2
    p1Pat[2][0] = 0x2d956; // Port1-Tx3
    p1Pat[3][0] = 0x2e966; // Port1-Tx4
    p1Pat[0][1] = 0x5b939; // Port1-Tx1
    p1Pat[1][1] = 0x5c949; // Port1-Tx2
    p1Pat[2][1] = 0x5d959; // Port1-Tx3
    p1Pat[3][1] = 0x5e969; // Port1-Tx4
    //SERDES.DeleteSequence("SeqTX_UPort");
    SERDES.DefineDataset("P1Tx_Uniq_Pat20b", port1Tx, TxPat_20b, p1Pat, pinstr);
    //SERDES.DeleteSequence("SeqRX_UPort");
    SERDES.DefineDataset("P1Rx_Uniq_Pat20b", port1Rx, RxPat_20b, p1Pat, pinstr);

    PinML port2Tx("port2_TXp");
    PinML port2Rx("port2_RXp");
    UnsignedS2D p2Pat(port2Tx.GetNumPins(), 2);
    p2Pat[0][0] = 0x369ad; // Port2-Tx1
    p2Pat[1][0] = 0x379bd; // Port2-Tx2
    p2Pat[2][0] = 0x389cd; // Port2-Tx3
    p2Pat[3][0] = 0x399dd; // Port2-Tx4
    p2Pat[0][1] = 0xc69a2; // Port2-Tx1
    p2Pat[1][1] = 0xc79b2; // Port2-Tx2
    p2Pat[2][1] = 0xc89c2; // Port2-Tx3
    p2Pat[3][1] = 0xc99d2; // Port2-Tx4
    SERDES.DefineDataset("P2Tx_Uniq_Pat20b", port2Tx, TxPat_20b, p2Pat, pinstr);
    SERDES.DefineDataset("P2Rx_Uniq_Pat20b", port2Rx, RxPat_20b, p2Pat, pinstr);

    UnsignedS2D allPat(allTx.GetNumPins(), 1);
    allPat[0][0] = 0x5197a; // Port1-Tx1
    allPat[1][0] = 0x5298a; // Port1-Tx2
    allPat[2][0] = 0x5399a; // Port1-Tx3
    allPat[3][0] = 0x549aa; // Port1-Tx4
    allPat[4][0] = 0x559ba; // Port2-Tx1
    allPat[5][0] = 0x569ca; // Port2-Tx2
    allPat[6][0] = 0x579da; // Port2-Tx3
    allPat[7][0] = 0x589ea; // Port2-Tx4
    //SERDES.DeleteSequence("SeqTX_Uniq");
    SERDES.DefineDataset("AllTx_Uniq_Pat20b", allTx, TxPat_20b, allPat, pinstr);
    //SERDES.DeleteSequence("SeqRX_Uniq");
    SERDES.DefineDataset("AllRx_Uniq_Pat20b", allRx, RxPat_20b, allPat, pinstr);

    SERDES.DefineSequence("SeqTX_Com", allTx, SERDES_DISPARITY_NONE, BitSize20); 
    SERDES.AddDataset("SeqTX_Com", "AllTx_Com_Pat20b"); 
    SERDES.EndSequence("SeqTX_Com");
    SERDES.DefineSequence("SeqRX_Com", allRx, SERDES_DISPARITY_NONE, BitSize20); 
    SERDES.AddDataset("SeqRX_Com", "AllRx_Com_Pat20b"); 
    SERDES.EndSequence("SeqRX_Com");

    SERDES.DefineSequence("SeqTX_Uniq", allTx, SERDES_DISPARITY_NONE, BitSize20); 
    SERDES.AddDataset("SeqTX_Uniq", "AllTx_Uniq_Pat20b"); 
    SERDES.EndSequence("SeqTX_Uniq");
    SERDES.DefineSequence("SeqRX_Uniq", allRx, SERDES_DISPARITY_NONE, BitSize20); 
    SERDES.AddDataset("SeqRX_Uniq", "AllRx_Uniq_Pat20b"); 
    SERDES.EndSequence("SeqRX_Uniq");

    SERDES.DefineSequence("SeqTX_UPort", allTx, SERDES_DISPARITY_NONE, BitSize20); 
    SERDES.AddDataset("SeqTX_UPort", "P1Tx_Uniq_Pat20b"); 
    SERDES.AddDataset("SeqTX_UPort", "P2Tx_Uniq_Pat20b"); 
    SERDES.EndSequence("SeqTX_UPort");

    SERDES.DefineSequence("SeqRX_UPort", allRx, SERDES_DISPARITY_NONE, BitSize20); 
    SERDES.AddDataset("SeqRX_UPort", "P1Rx_Uniq_Pat20b"); 
    SERDES.AddDataset("SeqRX_UPort", "P2Rx_Uniq_Pat20b"); 
    SERDES.EndSequence("SeqRX_UPort");

    DatasetStruct TxPat_b1("Drive",   "SRAM", "", "COUNT 16, RPT INF");
    DatasetStruct TxPat_b2("Drive",   "SRAM", "", "COUNT 20, RPT INF");
    DatasetStruct TxPat_7b("Drive",   "SRAM", "", "COUNT 128, RPT INF");
    UnsignedS1D dpat1b7(1);
    dpat1b7[0] = 0x41221402; // 4 symbols, 1per byte
    SERDES.DefineDataset("AllTx_Com_Pat3b1", allTx, TxPat_b1, dpat1b7, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat3b2", allTx, TxPat_b2, dpat1b7, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat3b",  allTx, TxPat_7b, dpat1b7, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat5b1", allTx, TxPat_b1, dpat1b7, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat5b2", allTx, TxPat_b2, dpat1b7, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat5b",  allTx, TxPat_7b, dpat1b7, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat7b1", allTx, TxPat_b1, dpat1b7, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat7b2", allTx, TxPat_b2, dpat1b7, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat7b",  allTx, TxPat_7b, dpat1b7, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat8b1", allTx, TxPat_b1, dpat1b7, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat8b2", allTx, TxPat_b2, dpat1b7, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat8b",  allTx, TxPat_7b, dpat1b7, pinstr);
    SERDES.DefineSequence("SeqTX_3Bitb1", allTx, SERDES_DISPARITY_NONE, 3);
    SERDES.AddDataset("SeqTX_3Bitb1", "AllTx_Com_Pat3b1");
    SERDES.EndSequence("SeqTX_3Bitb1");
    SERDES.DefineSequence("SeqTX_3Bitb2", allTx, SERDES_DISPARITY_NONE, 3);
    SERDES.AddDataset("SeqTX_3Bitb2", "AllTx_Com_Pat3b2");
    SERDES.EndSequence("SeqTX_3Bitb2");
    SERDES.DefineSequence("SeqTX_3Bit", allTx, SERDES_DISPARITY_NONE, 3);
    SERDES.AddDataset("SeqTX_3Bit", "AllTx_Com_Pat3b");
    SERDES.EndSequence("SeqTX_3Bit");
    SERDES.DefineSequence("SeqTX_5Bitb1", allTx, SERDES_DISPARITY_NONE, 5);
    SERDES.AddDataset("SeqTX_5Bitb1", "AllTx_Com_Pat5b1");
    SERDES.EndSequence("SeqTX_5Bitb1");
    SERDES.DefineSequence("SeqTX_5Bitb2", allTx, SERDES_DISPARITY_NONE, 5);
    SERDES.AddDataset("SeqTX_5Bitb2", "AllTx_Com_Pat5b2");
    SERDES.EndSequence("SeqTX_5Bitb2");
    SERDES.DefineSequence("SeqTX_5Bit", allTx, SERDES_DISPARITY_NONE, 5);
    SERDES.AddDataset("SeqTX_5Bit", "AllTx_Com_Pat5b");
    SERDES.EndSequence("SeqTX_5Bit");
    SERDES.DefineSequence("SeqTX_7Bitb1", allTx, SERDES_DISPARITY_NONE, 7);
    SERDES.AddDataset("SeqTX_7Bitb1", "AllTx_Com_Pat7b1");
    SERDES.EndSequence("SeqTX_7Bitb1");
    SERDES.DefineSequence("SeqTX_7Bitb2", allTx, SERDES_DISPARITY_NONE, 7);
    SERDES.AddDataset("SeqTX_7Bitb2", "AllTx_Com_Pat7b2");
    SERDES.EndSequence("SeqTX_7Bitb2");
    SERDES.DefineSequence("SeqTX_7Bit", allTx, SERDES_DISPARITY_NONE, 7);
    SERDES.AddDataset("SeqTX_7Bit", "AllTx_Com_Pat7b");
    SERDES.EndSequence("SeqTX_7Bit");
    SERDES.DefineSequence("SeqTX_8Bitb1", allTx, SERDES_DISPARITY_NONE, 8);
    SERDES.AddDataset("SeqTX_8Bitb1", "AllTx_Com_Pat8b1");
    SERDES.EndSequence("SeqTX_8Bitb1");
    SERDES.DefineSequence("SeqTX_8Bitb2", allTx, SERDES_DISPARITY_NONE, 8);
    SERDES.AddDataset("SeqTX_8Bitb2", "AllTx_Com_Pat8b2");
    SERDES.EndSequence("SeqTX_8Bitb2");
    SERDES.DefineSequence("SeqTX_8Bit", allTx, SERDES_DISPARITY_NONE, 8);
    SERDES.AddDataset("SeqTX_8Bit", "AllTx_Com_Pat8b");
    SERDES.EndSequence("SeqTX_8Bit");

    DatasetStruct TxPat_10b("Drive",   "SRAM", "", "COUNT 128, RPT INF");
    UnsignedS1D dpat1b10(1);
    dpat1b10[0] = 0x014502ad; // 2 symbols, 1 per two-bytes.
    SERDES.DefineDataset("AllTx_Com_Pat10b", allTx, TxPat_10b, dpat1b10, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat16b", allTx, TxPat_10b, dpat1b10, pinstr);
    SERDES.DefineSequence("SeqTX_10Bit", allTx, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset("SeqTX_10Bit", "AllTx_Com_Pat10b");
    SERDES.EndSequence("SeqTX_10Bit");
    SERDES.DefineSequence("SeqTX_16Bit", allTx, SERDES_DISPARITY_NONE, 16);
    SERDES.AddDataset("SeqTX_16Bit", "AllTx_Com_Pat16b");
    SERDES.EndSequence("SeqTX_16Bit");

    DatasetStruct TxPat_40b("Drive",   "SRAM", "", "COUNT 24, RPT INF");
    UnsignedS1D dpat1b40(6);
    dpat1b40[0] = 0x9adc69a2; // Lower bits 31-0
    dpat1b40[1] = 0x28308136; // Upper bits 39-32
    dpat1b40[2] = 0x12345678; // Lower bits 31-0
    dpat1b40[3] = 0xab432157; // Upper bits 39-32
    dpat1b40[4] = 0xa2b3c4d5; // Lower bits 31-0
    dpat1b40[5] = 0xf6071829; // Upper bits 39-32

    UnsignedS1D dpat2odd(6);
    dpat2odd[0] = 0x55555555; // Lower bits 31-0
    dpat2odd[1] = 0x55555555; // Upper bits 39-32
    dpat2odd[2] = 0x66666666; // Lower bits 31-0
    dpat2odd[3] = 0x66666666; // Upper bits 39-32
    dpat2odd[4] = 0xaaaaaaaa; // Lower bits 31-0
    dpat2odd[5] = 0xaaaaaaaa; // Upper bits 39-32
    SERDES.DefineDataset("AllTx_Com_Pat36b", allTx, TxPat_40b, dpat1b40, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat40b", allTx, TxPat_40b, dpat1b40, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat44b", allTx, TxPat_40b, dpat1b40, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat60b", allTx, TxPat_40b, dpat1b40, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat92b", allTx, TxPat_40b, dpat1b40, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat32b", allTx, TxPat_40b, dpat1b40, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat64b", allTx, TxPat_40b, dpat1b40, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat96b", allTx, TxPat_40b, dpat1b40, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat33b", allTx, TxPat_40b, dpat1b40, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat63b", allTx, TxPat_40b, dpat1b40, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat65b", allTx, TxPat_40b, dpat1b40, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat95b", allTx, TxPat_40b, dpat1b40, pinstr);

    SERDES.DefineDataset("AllTx_Com_Pat36o", allTx, TxPat_40b, dpat2odd, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat40o", allTx, TxPat_40b, dpat2odd, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat44o", allTx, TxPat_40b, dpat2odd, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat60o", allTx, TxPat_40b, dpat2odd, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat92o", allTx, TxPat_40b, dpat2odd, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat33o", allTx, TxPat_40b, dpat2odd, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat63o", allTx, TxPat_40b, dpat2odd, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat65o", allTx, TxPat_40b, dpat2odd, pinstr);
    SERDES.DefineDataset("AllTx_Com_Pat95o", allTx, TxPat_40b, dpat2odd, pinstr);

    SERDES.DefineSequence("SeqTX_36Bit", allTx, SERDES_DISPARITY_NONE, 36);
    SERDES.AddDataset("SeqTX_36Bit", "AllTx_Com_Pat36b");
    SERDES.EndSequence("SeqTX_36Bit");
    SERDES.DefineSequence("SeqTX_40Bit", allTx, SERDES_DISPARITY_NONE, 40);
    SERDES.AddDataset("SeqTX_40Bit", "AllTx_Com_Pat40b");
    SERDES.EndSequence("SeqTX_40Bit");
    SERDES.DefineSequence("SeqTX_44Bit", allTx, SERDES_DISPARITY_NONE, 44);
    SERDES.AddDataset("SeqTX_44Bit", "AllTx_Com_Pat44b");
    SERDES.EndSequence("SeqTX_44Bit");
    SERDES.DefineSequence("SeqTX_60Bit", allTx, SERDES_DISPARITY_NONE, 60);
    SERDES.AddDataset("SeqTX_60Bit", "AllTx_Com_Pat60b");
    SERDES.EndSequence("SeqTX_60Bit");
    SERDES.DefineSequence("SeqTX_92Bit", allTx, SERDES_DISPARITY_NONE, 92);
    SERDES.AddDataset("SeqTX_92Bit", "AllTx_Com_Pat92b");
    SERDES.EndSequence("SeqTX_92Bit");

    SERDES.DefineSequence("SeqTX_32Bit", allTx, SERDES_DISPARITY_NONE, 32);
    SERDES.AddDataset("SeqTX_32Bit", "AllTx_Com_Pat32b");
    SERDES.EndSequence("SeqTX_32Bit");
    SERDES.DefineSequence("SeqTX_64Bit", allTx, SERDES_DISPARITY_NONE, 64);
    SERDES.AddDataset("SeqTX_64Bit", "AllTx_Com_Pat64b");
    SERDES.EndSequence("SeqTX_64Bit");
    SERDES.DefineSequence("SeqTX_96Bit", allTx, SERDES_DISPARITY_NONE, 96);
    SERDES.AddDataset("SeqTX_96Bit", "AllTx_Com_Pat96b");
    SERDES.EndSequence("SeqTX_96Bit");

    SERDES.DefineSequence("SeqTX_33Bit", allTx, SERDES_DISPARITY_NONE, 33);
    SERDES.AddDataset("SeqTX_33Bit", "AllTx_Com_Pat33b");
    SERDES.EndSequence("SeqTX_33Bit");
    SERDES.DefineSequence("SeqTX_63Bit", allTx, SERDES_DISPARITY_NONE, 63);
    SERDES.AddDataset("SeqTX_63Bit", "AllTx_Com_Pat63b");
    SERDES.EndSequence("SeqTX_63Bit");
    SERDES.DefineSequence("SeqTX_65Bit", allTx, SERDES_DISPARITY_NONE, 65);
    SERDES.AddDataset("SeqTX_65Bit", "AllTx_Com_Pat65b");
    SERDES.EndSequence("SeqTX_65Bit");
    SERDES.DefineSequence("SeqTX_95Bit", allTx, SERDES_DISPARITY_NONE, 95);
    SERDES.AddDataset("SeqTX_95Bit", "AllTx_Com_Pat95b");
    SERDES.EndSequence("SeqTX_95Bit");

    SERDES.DefineSequence("SeqTX_36BitX", allTx, SERDES_DISPARITY_NONE, 36);
    SERDES.AddDataset("SeqTX_36BitX", "AllTx_Com_Pat36o");
    SERDES.EndSequence("SeqTX_36BitX");
    SERDES.DefineSequence("SeqTX_40BitX", allTx, SERDES_DISPARITY_NONE, 40);
    SERDES.AddDataset("SeqTX_40BitX", "AllTx_Com_Pat40o");
    SERDES.EndSequence("SeqTX_40BitX");
    SERDES.DefineSequence("SeqTX_44BitX", allTx, SERDES_DISPARITY_NONE, 44);
    SERDES.AddDataset("SeqTX_44BitX", "AllTx_Com_Pat44o");
    SERDES.EndSequence("SeqTX_44BitX");
    SERDES.DefineSequence("SeqTX_60BitX", allTx, SERDES_DISPARITY_NONE, 60);
    SERDES.AddDataset("SeqTX_60BitX", "AllTx_Com_Pat60o");
    SERDES.EndSequence("SeqTX_60BitX");
    SERDES.DefineSequence("SeqTX_92BitX", allTx, SERDES_DISPARITY_NONE, 92);
    SERDES.AddDataset("SeqTX_92BitX", "AllTx_Com_Pat92o");
    SERDES.EndSequence("SeqTX_92BitX");

    SERDES.DefineSequence("SeqTX_33BitX", allTx, SERDES_DISPARITY_NONE, 33);
    SERDES.AddDataset("SeqTX_33BitX", "AllTx_Com_Pat33o");
    SERDES.EndSequence("SeqTX_33BitX");
    SERDES.DefineSequence("SeqTX_63BitX", allTx, SERDES_DISPARITY_NONE, 63);
    SERDES.AddDataset("SeqTX_63BitX", "AllTx_Com_Pat63o");
    SERDES.EndSequence("SeqTX_63BitX");
    SERDES.DefineSequence("SeqTX_65BitX", allTx, SERDES_DISPARITY_NONE, 65);
    SERDES.AddDataset("SeqTX_65BitX", "AllTx_Com_Pat65o");
    SERDES.EndSequence("SeqTX_65BitX");
    SERDES.DefineSequence("SeqTX_95BitX", allTx, SERDES_DISPARITY_NONE, 95);
    SERDES.AddDataset("SeqTX_95BitX", "AllTx_Com_Pat95o");
    SERDES.EndSequence("SeqTX_95BitX");
    Cosmos::CpuTickTime tagSeq1;

    Cosmos::CpuTickTime tagLoad0;
    SERDES.Select("SeqTX_Com");
    SERDES.Select("SeqRX_Com");
    SERDES.Select("SeqTX_Uniq");
    SERDES.Select("SeqRX_Uniq");
    SERDES.Select("SeqTX_UPort");
    SERDES.Select("SeqRX_UPort");
    SERDES.Select("SeqTX_3Bitb2");
    SERDES.Select("SeqTX_3Bitb1");
    SERDES.Select("SeqTX_3Bit");
    SERDES.Select("SeqTX_5Bitb2");
    SERDES.Select("SeqTX_5Bitb1");
    SERDES.Select("SeqTX_5Bit");
    SERDES.Select("SeqTX_7Bitb2");
    SERDES.Select("SeqTX_7Bitb1");
    SERDES.Select("SeqTX_7Bit");
    SERDES.Select("SeqTX_8Bitb2");
    SERDES.Select("SeqTX_8Bitb1");
    SERDES.Select("SeqTX_8Bit");

    SERDES.Select("SeqTX_10Bit");
    SERDES.Select("SeqTX_16Bit");
    SERDES.Select("SeqTX_36Bit");
    SERDES.Select("SeqTX_40Bit");
    SERDES.Select("SeqTX_44Bit");
    SERDES.Select("SeqTX_60Bit");
    SERDES.Select("SeqTX_92Bit");
    SERDES.Select("SeqTX_32Bit");
    SERDES.Select("SeqTX_64Bit");
    SERDES.Select("SeqTX_96Bit");
    SERDES.Select("SeqTX_33Bit");
    SERDES.Select("SeqTX_63Bit");
    SERDES.Select("SeqTX_65Bit");
    SERDES.Select("SeqTX_95Bit");

    SERDES.Select("SeqTX_36BitX");
    SERDES.Select("SeqTX_40BitX");
    SERDES.Select("SeqTX_44BitX");
    SERDES.Select("SeqTX_60BitX");
    SERDES.Select("SeqTX_92BitX");
    SERDES.Select("SeqTX_33BitX");
    SERDES.Select("SeqTX_63BitX");
    SERDES.Select("SeqTX_65BitX");
    SERDES.Select("SeqTX_95BitX");
    SERDES.Prepare();   
    Cosmos::CpuTickTime tagLoad1;

    std::cout<<" UserPat20Times: Setup="<<Cosmos::SecondsValue(tagSetup1.time(tagSetup0))
             <<" SeqDefine="<<Cosmos::SecondsValue(tagSeq1.time(tagSeq0))
             <<" SeqLoad="<<Cosmos::SecondsValue(tagLoad1.time(tagLoad0))
             <<std::endl;
    //SERDES.DeleteAllSequences();
}

namespace {
    unsigned int nextValue(unsigned int currVal) {
        int lsb = currVal & 0x00000001; // lfsr[0]
        lsb ^= (((currVal & 0x00000002) == 0) ? 0 : 1); // lfsr[1]
        lsb ^= (((currVal & 0x00200000) == 0) ? 0 : 1); // lfsr[21]
        lsb ^= (((currVal & 0x80000000) == 0) ? 0 : 1); // lfsr[31]
        return (currVal<<1)+lsb;
    }
    void generatePat(UnsignedS1D &pat, unsigned int seed) {
        unsigned int val(seed);
        for(int x(0); x<pat.GetSize(); ++x, val = nextValue(val)) 
            pat[x] = val;
    }
    void generatePat1(UnsignedS1D &pat) {
        generatePat(pat, 0x12991203);
    }
    void generatePat2(UnsignedS1D &pat) {
        generatePat(pat, 0xab1025c);
    }
    void generatePat3(UnsignedS1D &pat) {
        generatePat(pat, 0x1480321);
    }
}

// Patterns crossing multi-segment (512 boundary)
TEST(MultiSegTxPatTest)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Performing Multi-segment TX Pattern Test " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;
    OpVar op_var = OpVar::Find("En_DoMultiSegTest");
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

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());

    PinML AllPins("AllPins");
    CHECK(AllPins.Valid());

    PinML txpins("All_TX");
    PinML rxpins("All_RX");
    PinML allpins(txpins+rxpins);
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(allpins).GetFilteredTesterBusResource());

    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);
    SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
    SERDES.SetVswing(txpins, 0.8);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
    SERDES.SetCompareMode(rxpins, SERDES_CMP_MODE_PATTERN);
    SERDES.SetVod   (rxpins, HELIOS_VOD_DEFAULT);
    SERDES.SetEqualization(rxpins, HELIOS_EQUALIZATION_DEFAULT, HELIOS_EQUALIZATION_DCGAIN_DEFAULT);
    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);
    SERDES.DeleteAllSequences(); // Assure we are starting from a clean pattern state.
    SERDES.DeleteAllWaveforms();

    //---------------------------------------------------------------------------------
    DatasetStruct TxTogS ("Drive", "", "TOGGLE", "COUNT 1");  // 10bit
    DatasetStruct TxTog1 ("Drive", "", "TOGGLE", "COUNT 1, RPT 410");  // 10bit * 410
    DatasetStruct TxTog2 ("Drive", "", "TOGGLE", "COUNT 1, RPT 494");  // 10bit * 494
    DatasetStruct TxZ100 ("Drive", "", "ALL_ZERO", "COUNT 1, RPT 100");  // 10bit * 100
    DatasetStruct TxZ240 ("Drive", "", "ALL_ZERO", "COUNT 1, RPT 240");  // 10bit * 240
    DatasetStruct TxH240 ("Drive", "", "ALL_ONE",  "COUNT 1, RPT 240");  // 10bit * 240
    DatasetStruct TxK28xx("Drive", "", "K28_5", "COUNT 2, RPT 8");  // 10bit * 16
    DatasetStruct TxSLock("Drive", "", "", "COUNT 2, RPT 8");    // 10bit * 16 
    DatasetStruct TxUDat1("Drive", "", "", "COUNT 1");         // 1 - 10bit user data symbol
    DatasetStruct TxUDatE("Drive", "", "", "");                // 10bitx2 user data as given (even number)
    DatasetStruct TxUDt80("Drive", "", "", "COUNT 2, RPT 40"); // 10bit * 16 
    DatasetStruct TxTail ("Drive", "", "", "RPT INF");         // 10bitx2 Rpt tail data for padding.
    DatasetStruct TxZCont("Drive", "", "ALL_ZERO", "COUNT 1, RPT INF");  // 10bit * cont
    DatasetStruct TxHCont("Drive", "", "ALL_ONE",  "COUNT 1, RPT INF");  // 10bit * cont

    DatasetStruct RxTest0("Compare", "", "ALL_ZERO", "TRACK ON, COUNT 512"); 
    DatasetStruct RxTest1("Compare", "", "ALL_ONE",  "TRACK ON, COUNT 512"); 
    DatasetStruct RxTestU("Compare", "", "",         "TRACK ON, COUNT 512"); 
    StringS1D pinstr(0);

    PinML allTx("All_TXp");
    PinML allRx("All_RXp");
    UnsignedS1D idlePatP(1); // 1 Pos polarity idle symbol K28.3 = 11 0000 1100
    idlePatP[0] = 0x030c;
    UnsignedS1D idlePatN(1); // 1 Neg polarity idle symbol K28.3 = 00 1111 0011
    idlePatN[0] = 0x00f3;
    UnsignedS1D idlePat2(1); // IdlePat starts Pos, ends Neg, 2 symbols
    idlePat2[0] = 0x00f3030c;
    UnsignedS1D k27n7Sym(1); // 1 Neg disparity K27.7 symbol
    k27n7Sym[0] = 0x0368;
    UnsignedS1D k29p7Sym(1); // 1 Pos disparity K29.7 symbol
    k29p7Sym[0] = 0x0117;
    UnsignedS1D manK28(1); // K28_5 starts Pos, ends Neg, 2 symbols
    manK28[0] = 0x03eb0014;

    SERDES.DefineDataset("Tog10Bit",   allTx, TxTogS);
    SERDES.DefineDataset("LockOnClk1", allTx, TxTog1);
    SERDES.DefineDataset("LockOnClk2", allTx, TxTog2);
    SERDES.DefineDataset("LockOnSym", allTx, TxSLock, idlePat2 , pinstr);
    SERDES.DefineDataset("GotoIdle",  allTx, TxUDatE, idlePat2 , pinstr);
    SERDES.DefineDataset("GenIdleP",  allTx, TxUDat1, idlePatP , pinstr);
    SERDES.DefineDataset("GenK27n7",  allTx, TxUDat1, k27n7Sym , pinstr);
    SERDES.DefineDataset("GenK29p7",  allTx, TxUDat1, k29p7Sym , pinstr);
    SERDES.DefineDataset("GenIdleN",  allTx, TxUDat1, idlePatN , pinstr);
    SERDES.DefineDataset("EndIdle",   allTx, TxTail,  idlePat2 , pinstr);
    SERDES.DefineDataset("ZPad100",   allTx, TxZ100);
    SERDES.DefineDataset("ZPad240",   allTx, TxZ240);
    SERDES.DefineDataset("HPad240",   allTx, TxH240);
    SERDES.DefineDataset("IdlePad80", allTx, TxUDt80, idlePat2 , pinstr);
    SERDES.DefineDataset("OneCont",   allTx, TxHCont);
    SERDES.DefineDataset("ZeroCont",  allTx, TxZCont);
    SERDES.DefineDataset("EndIdle",   allTx, TxTail,  idlePat2 , pinstr);
    SERDES.DefineDataset("LockB28",   allTx, TxK28xx);
    SERDES.DefineDataset("LockM28",   allTx, TxSLock, manK28 , pinstr);

    SERDES.DefineDataset("RxTest0",    allRx, RxTest0);
    SERDES.DefineDataset("RxTest1",    allRx, RxTest1);
    SERDES.DefineDataset("RxTestIdle", allRx, RxTestU, idlePat2 , pinstr);

    unsigned int patSize1(1024);
    unsigned int patSize2(2048);
    unsigned int patSize3(2465);
    UnsignedS1D sendDPat1(patSize1);
    UnsignedS1D sendDPat2(patSize2);
    UnsignedS1D sendDPat3(patSize3);
    generatePat1(sendDPat1); // Patterns all start with +Disparity, end with -Disparity
    generatePat2(sendDPat2);
    generatePat3(sendDPat3);
    SERDES.DefineDataset("TxSendData1", allTx, TxUDatE, sendDPat1, pinstr);
    SERDES.DefineDataset("TxSendData2", allTx, TxUDatE, sendDPat2, pinstr);
    SERDES.DefineDataset("TxSendData3", allTx, TxUDatE, sendDPat3, pinstr);

    SERDES.DefineSequence("MultiSegTX1a_10B", allTx, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset ("MultiSegTX1a_10B", "LockOnClk2");  //  494
    SERDES.AddDataset ("MultiSegTX1a_10B", "LockOnSym");   //   16 = 510
    SERDES.AddDataset ("MultiSegTX1a_10B", "GenIdleP");    //    1 = 511
    SERDES.AddDataset ("MultiSegTX1a_10B", "GenK27n7");    //    1 = 512 == segment break.
    SERDES.AddDataset ("MultiSegTX1a_10B", "TxSendData1"); // 2048
    SERDES.AddDataset ("MultiSegTX1a_10B", "GenK29p7");    //    1
    SERDES.AddDataset ("MultiSegTX1a_10B", "GenIdleN");    //    1
    SERDES.AddDataset ("MultiSegTX1a_10B", "OneCont");     // Rpt one
    SERDES.EndSequence("MultiSegTX1a_10B");

    SERDES.DefineSequence("MultiSegTX1b_10B", allTx, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset ("MultiSegTX1b_10B", "LockOnClk1");  //  410
    SERDES.AddDataset ("MultiSegTX1b_10B", "LockOnSym");   //   16
    SERDES.AddDataset ("MultiSegTX1b_10B", "GenIdleP");    //    1
    SERDES.AddDataset ("MultiSegTX1b_10B", "GenK27n7");    //    1
    SERDES.AddDataset ("MultiSegTX1b_10B", "TxSendData1"); // 2048
    SERDES.AddDataset ("MultiSegTX1b_10B", "GenK29p7");    //    1
    SERDES.AddDataset ("MultiSegTX1b_10B", "GenIdleN");    //    1
    SERDES.AddDataset ("MultiSegTX1b_10B", "EndIdle");     // Continuous idle pattern
    SERDES.EndSequence("MultiSegTX1b_10B");

    SERDES.DefineSequence("MultiSegTX2a_10B", allTx, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset ("MultiSegTX2a_10B", "LockOnClk1");  //  410
    SERDES.AddDataset ("MultiSegTX2a_10B", "LockOnSym");   //   16
    SERDES.AddDataset ("MultiSegTX2a_10B", "GotoIdle");    //    2
    SERDES.AddDataset ("MultiSegTX2a_10B", "GenIdleP");    //    1
    SERDES.AddDataset ("MultiSegTX2a_10B", "GenK27n7");    //    1
    SERDES.AddDataset ("MultiSegTX2a_10B", "TxSendData2"); // 4096
    SERDES.AddDataset ("MultiSegTX2a_10B", "GenK29p7");    //    1
    SERDES.AddDataset ("MultiSegTX2a_10B", "GenIdleN");    //    1
    SERDES.AddDataset ("MultiSegTX2a_10B", "EndIdle");     // Continuous idle pattern
    SERDES.EndSequence("MultiSegTX2a_10B");

    SERDES.DefineSequence("MultiSegTX2b_10B", allTx, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset ("MultiSegTX2b_10B", "LockOnClk1");  //  410
    SERDES.AddDataset ("MultiSegTX2b_10B", "LockOnSym");   //   16
    SERDES.AddDataset ("MultiSegTX2b_10B", "GotoIdle");    //    2
    SERDES.AddDataset ("MultiSegTX2b_10B", "GenIdleP");    //    1
    SERDES.AddDataset ("MultiSegTX2b_10B", "GenK27n7");    //    1 = 430
    SERDES.AddDataset ("MultiSegTX2b_10B", "TxSendData2"); // 4096
    SERDES.AddDataset ("MultiSegTX2b_10B", "GenK29p7");    //    1
    SERDES.AddDataset ("MultiSegTX2b_10B", "GenIdleN");    //    1
    SERDES.AddDataset ("MultiSegTX2b_10B", "IdlePad80");  // Idle pad, stopping on a 0 value.
    SERDES.EndSequence("MultiSegTX2b_10B");

    SERDES.DefineSequence("MultiSegTX3_10B", allTx, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset ("MultiSegTX3_10B", "LockOnClk2"); // Toggle pat, n transitions.
    SERDES.AddDataset ("MultiSegTX3_10B", "LockOnSym"); // 8syms +/-Disp
    SERDES.AddDataset ("MultiSegTX3_10B", "GenIdleP"); // 1sym +disp
    SERDES.AddDataset ("MultiSegTX3_10B", "GenK27n7"); // 1sym -disp
    SERDES.AddDataset ("MultiSegTX3_10B", "TxSendData3"); // Even # syms, end on -disp
    SERDES.AddDataset ("MultiSegTX3_10B", "GenK29p7"); // 1sym +disp
    SERDES.AddDataset ("MultiSegTX3_10B", "GenIdleN"); // 1sym -disp
    SERDES.AddDataset ("MultiSegTX3_10B", "ZeroCont");  // Rpt zero
    SERDES.EndSequence("MultiSegTX3_10B");

    SERDES.DefineSequence("MultiSegTX4a_10B", allTx, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset ("MultiSegTX4a_10B", "Tog10Bit"); // Toggle pat, n transitions. 1
    SERDES.AddDataset ("MultiSegTX4a_10B", "Tog10Bit"); // Toggle pat, n transitions. 2
    SERDES.AddDataset ("MultiSegTX4a_10B", "GenIdleP"); // 1sym +disp   30c           3
    SERDES.AddDataset ("MultiSegTX4a_10B", "GenK27n7"); // 1sym -disp   368           4
    SERDES.AddDataset ("MultiSegTX4a_10B", "GenIdleP"); // 1sym +disp   30c           5
    SERDES.AddDataset ("MultiSegTX4a_10B", "GenIdleN"); // 1sym -disp   0f3           6
    SERDES.AddDataset ("MultiSegTX4a_10B", "GenK29p7"); // 1sym +disp   117           7
    SERDES.AddDataset ("MultiSegTX4a_10B", "GenIdleN"); // 1sym -disp   0f3           8
    SERDES.AddDataset ("MultiSegTX4a_10B", "GenIdleP"); // 1sym +disp   30c           9
    SERDES.AddDataset ("MultiSegTX4a_10B", "GenIdleN"); // 1sym -disp   0f3          10
    SERDES.AddDataset ("MultiSegTX4a_10B", "GenIdleP"); // 1sym +disp   30c          11
    SERDES.AddDataset ("MultiSegTX4a_10B", "GenIdleN"); // 1sym -disp   0f3          12
    SERDES.AddDataset ("MultiSegTX4a_10B", "GenIdleP"); // 1sym +disp   30c          13
    SERDES.AddDataset ("MultiSegTX4a_10B", "GenIdleN"); // 1sym -disp   0f3          14
    SERDES.AddDataset ("MultiSegTX4a_10B", "GenIdleP"); // 1sym +disp   30c          15
    SERDES.AddDataset ("MultiSegTX4a_10B", "GenIdleN"); // 1sym -disp   0f3          16
    SERDES.AddDataset ("MultiSegTX4a_10B", "ZPad240");  // 240 zeros                240 = Seq0
    SERDES.AddDataset ("MultiSegTX4a_10B", "LockB28");  // 16 syms                   16
    SERDES.AddDataset ("MultiSegTX4a_10B", "OneCont");  // one repeat 240 ones      240 = Seq1, cont = Seg2
    SERDES.EndSequence("MultiSegTX4a_10B");

    SERDES.DefineSequence("MultiSegTX4b_10B", allTx, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset ("MultiSegTX4b_10B", "Tog10Bit"); // Toggle pat, n transitions. 1
    SERDES.AddDataset ("MultiSegTX4b_10B", "Tog10Bit"); // Toggle pat, n transitions. 2
    SERDES.AddDataset ("MultiSegTX4b_10B", "GenIdleP"); // 1sym +disp   30c           3
    SERDES.AddDataset ("MultiSegTX4b_10B", "GenK27n7"); // 1sym -disp   368           4
    SERDES.AddDataset ("MultiSegTX4b_10B", "GenIdleP"); // 1sym +disp   30c           5
    SERDES.AddDataset ("MultiSegTX4b_10B", "GenIdleN"); // 1sym -disp   0f3           6
    SERDES.AddDataset ("MultiSegTX4b_10B", "GenK29p7"); // 1sym +disp   117           7
    SERDES.AddDataset ("MultiSegTX4b_10B", "GenIdleN"); // 1sym -disp   0f3           8
    SERDES.AddDataset ("MultiSegTX4b_10B", "GenIdleP"); // 1sym +disp   30c           9
    SERDES.AddDataset ("MultiSegTX4b_10B", "GenIdleN"); // 1sym -disp   0f3          10
    SERDES.AddDataset ("MultiSegTX4b_10B", "GenIdleP"); // 1sym +disp   30c          11
    SERDES.AddDataset ("MultiSegTX4b_10B", "GenIdleN"); // 1sym -disp   0f3          12
    SERDES.AddDataset ("MultiSegTX4b_10B", "GenIdleP"); // 1sym +disp   30c          13
    SERDES.AddDataset ("MultiSegTX4b_10B", "GenIdleN"); // 1sym -disp   0f3          14
    SERDES.AddDataset ("MultiSegTX4b_10B", "GenIdleP"); // 1sym +disp   30c          15
    SERDES.AddDataset ("MultiSegTX4b_10B", "GenIdleN"); // 1sym -disp   0f3          16
    SERDES.AddDataset ("MultiSegTX4b_10B", "ZPad240");  // 240 zeros                240 = Seq0
    SERDES.AddDataset ("MultiSegTX4b_10B", "LockB28");  // 16 syms                   16
    SERDES.AddDataset ("MultiSegTX4b_10B", "HPad240");  // 240 ones                 240 = Seq1
    SERDES.AddDataset ("MultiSegTX4b_10B", "LockOnSym"); // 16 syms                  16
    SERDES.AddDataset ("MultiSegTX4b_10B", "ZPad240");  // 240 zeros                240 = Seq2
    SERDES.AddDataset ("MultiSegTX4b_10B", "LockM28");  // 16 syms                   16
    SERDES.AddDataset ("MultiSegTX4b_10B", "ZPad240");  // 240 zeros                240 = Seq3
    SERDES.EndSequence("MultiSegTX4b_10B");

    SERDES.DefineSequence("MultiSegTX4c_10B", allTx, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset ("MultiSegTX4c_10B", "Tog10Bit"); // Toggle pat, n transitions. 1
    SERDES.AddDataset ("MultiSegTX4c_10B", "Tog10Bit"); // Toggle pat, n transitions. 2
    SERDES.AddDataset ("MultiSegTX4c_10B", "GenIdleP"); // 1sym +disp   30c           3
    SERDES.AddDataset ("MultiSegTX4c_10B", "GenK27n7"); // 1sym -disp   368           4
    SERDES.AddDataset ("MultiSegTX4c_10B", "GenIdleP"); // 1sym +disp   30c           5
    SERDES.AddDataset ("MultiSegTX4c_10B", "GenIdleN"); // 1sym -disp   0f3           6
    SERDES.AddDataset ("MultiSegTX4c_10B", "GenK29p7"); // 1sym +disp   117           7
    SERDES.AddDataset ("MultiSegTX4c_10B", "GenIdleN"); // 1sym -disp   0f3           8
    SERDES.AddDataset ("MultiSegTX4c_10B", "GenIdleP"); // 1sym +disp   30c           9
    SERDES.AddDataset ("MultiSegTX4c_10B", "GenIdleN"); // 1sym -disp   0f3          10
    SERDES.AddDataset ("MultiSegTX4c_10B", "GenIdleP"); // 1sym +disp   30c          11
    SERDES.AddDataset ("MultiSegTX4c_10B", "GenIdleN"); // 1sym -disp   0f3          12
    SERDES.AddDataset ("MultiSegTX4c_10B", "GenIdleP"); // 1sym +disp   30c          13
    SERDES.AddDataset ("MultiSegTX4c_10B", "GenIdleN"); // 1sym -disp   0f3          14
    SERDES.AddDataset ("MultiSegTX4c_10B", "GenIdleP"); // 1sym +disp   30c          15
    SERDES.AddDataset ("MultiSegTX4c_10B", "GenIdleN"); // 1sym -disp   0f3          16
    SERDES.AddDataset ("MultiSegTX4c_10B", "ZPad240");  // 240 zeros                240 = Seq0
    SERDES.AddDataset ("MultiSegTX4c_10B", "LockB28");  // 16 syms                   16
    SERDES.AddDataset ("MultiSegTX4c_10B", "HPad240");  // 240 ones                 240 = Seq1
    SERDES.AddDataset ("MultiSegTX4c_10B", "LockOnSym"); // 16 syms                   16
    SERDES.AddDataset ("MultiSegTX4c_10B", "ZPad100");  // 100 zeros                100
    SERDES.AddDataset ("MultiSegTX4c_10B", "EndIdle");  // Rpt +/- disp                  = Seq2 & 3
    SERDES.EndSequence("MultiSegTX4c_10B");

    SERDES.DefineSequence("MultiSegTX4d_10B", allTx, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset ("MultiSegTX4d_10B", "Tog10Bit"); // Toggle pat, n transitions. 1
    SERDES.AddDataset ("MultiSegTX4d_10B", "Tog10Bit"); // Toggle pat, n transitions. 2
    SERDES.AddDataset ("MultiSegTX4d_10B", "GenIdleP"); // 1sym +disp   30c           3
    SERDES.AddDataset ("MultiSegTX4d_10B", "GenK27n7"); // 1sym -disp   368           4
    SERDES.AddDataset ("MultiSegTX4d_10B", "GenIdleP"); // 1sym +disp   30c           5
    SERDES.AddDataset ("MultiSegTX4d_10B", "GenIdleN"); // 1sym -disp   0f3           6
    SERDES.AddDataset ("MultiSegTX4d_10B", "GenK29p7"); // 1sym +disp   117           7
    SERDES.AddDataset ("MultiSegTX4d_10B", "GenIdleN"); // 1sym -disp   0f3           8
    SERDES.AddDataset ("MultiSegTX4d_10B", "GenIdleP"); // 1sym +disp   30c           9
    SERDES.AddDataset ("MultiSegTX4d_10B", "GenIdleN"); // 1sym -disp   0f3          10
    SERDES.AddDataset ("MultiSegTX4d_10B", "GenIdleP"); // 1sym +disp   30c          11
    SERDES.AddDataset ("MultiSegTX4d_10B", "GenIdleN"); // 1sym -disp   0f3          12
    SERDES.AddDataset ("MultiSegTX4d_10B", "GenIdleP"); // 1sym +disp   30c          13
    SERDES.AddDataset ("MultiSegTX4d_10B", "GenIdleN"); // 1sym -disp   0f3          14
    SERDES.AddDataset ("MultiSegTX4d_10B", "GenIdleP"); // 1sym +disp   30c          15
    SERDES.AddDataset ("MultiSegTX4d_10B", "GenIdleN"); // 1sym -disp   0f3          16
    SERDES.AddDataset ("MultiSegTX4d_10B", "ZPad240");  // 240 zeros                240 = Seq0
    SERDES.AddDataset ("MultiSegTX4d_10B", "LockB28");  // 16 syms                   16
    SERDES.AddDataset ("MultiSegTX4d_10B", "HPad240");  // 240 ones                 240 = Seq1
    SERDES.AddDataset ("MultiSegTX4d_10B", "LockOnSym"); // 16 syms                  16
    SERDES.AddDataset ("MultiSegTX4d_10B", "ZPad240");  // 240 zeros                240 = Seq2
    SERDES.AddDataset ("MultiSegTX4d_10B", "LockM28");  // 16 syms                   16
    SERDES.AddDataset ("MultiSegTX4d_10B", "HPad240");  // 240 ones                240 = Seq3
    SERDES.EndSequence("MultiSegTX4d_10B");

    SERDES.DefineSequence("Test_Rx0", allRx, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset ("Test_Rx0", "RxTest0");
    SERDES.EndSequence("Test_Rx0");

    SERDES.DefineSequence("Test_Rx1", allRx, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset ("Test_Rx1", "RxTest1");
    SERDES.EndSequence("Test_Rx1");

    SERDES.DefineSequence("Test_RxIdle", allRx, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset ("Test_RxIdle", "RxTestIdle");
    SERDES.EndSequence("Test_RxIdle");

    SERDES.Select("MultiSegTX1a_10B");
    SERDES.Select("MultiSegTX1b_10B");
    SERDES.Select("MultiSegTX2a_10B");
    SERDES.Select("MultiSegTX2b_10B");
    SERDES.Select("MultiSegTX3_10B");
    SERDES.Select("MultiSegTX4a_10B");
    SERDES.Select("MultiSegTX4b_10B");
    SERDES.Select("MultiSegTX4c_10B");
    SERDES.Select("MultiSegTX4d_10B");
    SERDES.Select("Test_Rx0");
    SERDES.Select("Test_Rx1");
    SERDES.Select("Test_RxIdle");
    SERDES.Prepare();

    TMResultM txStat, rxStat;
    SerdesStatusM1D readStatus;
    SerdesStatusM1D expReadStatus(allRx.GetNumPins(), SERDES_STATUS_IDLE);
    SerdesStatusM1D expReadStatus2(allRx.GetNumPins(), SERDES_STATUS_SYNC_KEY_TIMEOUT);

    //---------------------------------------------------------------------------------
    SERDES.Start("MultiSegTX1a_10B", false); // Start transmitter (immediate).
    txStat = SERDES.WaitForSequenceResult("MultiSegTX1a_10B", TM_PASS); // Assure started before moving on.
    CHECK_EQUAL(TM_PASS, txStat);
    std::cout<<"1)  Test for TX with MultiSegTX1a_10B (exp Pass)      == "<<txStat<<std::endl;
    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, false);

    SERDES.Start("Test_Rx1", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_Rx1", TM_PASS);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus);
    CheckReadStatus (allRx, readStatus, expReadStatus);
    CHECK_EQUAL(TM_PASS, rxStat);
    std::cout<<"1.a) Test for 1 with MultiSegTX1a_10B (exp Pass)      == "<<rxStat<<std::endl;

    SERDES.Start("Test_Rx0", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_Rx0", TM_FAIL);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus2);
    CheckReadStatus (allRx, readStatus, expReadStatus2);
    CHECK_EQUAL(TM_FAIL, rxStat);
    std::cout<<"1.b) Test for 0 with MultiSegTX1a_10B (exp Fail)      == "<<rxStat<<std::endl;

    SERDES.Start("Test_RxIdle", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_RxIdle", TM_FAIL);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus2);
    CheckReadStatus (allRx, readStatus, expReadStatus2);
    CHECK_EQUAL(TM_FAIL, rxStat);
    std::cout<<"1.c) Test for Idle with MultiSegTX1a_10B (exp Fail)   == "<<rxStat<<std::endl;

    if (RunTime.BreakpointActive("AfterTest"))
        RunTime.Breakpoint ("AfterTest", "MultiSegTX1a_10B end Cont1");

    SERDES.Start("MultiSegTX1b_10B", false); // Start transmitter (immediate).
    txStat = SERDES.WaitForSequenceResult("MultiSegTX1b_10B", TM_PASS); // Assure started before moving on.
    CHECK_EQUAL(TM_PASS, txStat);
    std::cout<<"2)   Test for TX with MultiSegTX1b_10B (exp Pass)     == "<<txStat<<std::endl;
    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, false);

    SERDES.Start("Test_RxIdle", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_RxIdle", TM_PASS);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus);
    CheckReadStatus (allRx, readStatus, expReadStatus);
    CHECK_EQUAL(TM_PASS, rxStat);
    std::cout<<"2.a) Test for Idle with MultiSegTX1b_10B (exp Pass)   == "<<rxStat<<std::endl;

    if (RunTime.BreakpointActive("AfterTest"))
        RunTime.Breakpoint ("AfterTest", "MultiSegTX1a_10B end Idle");


    SERDES.Start("Test_Rx1", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_Rx1", TM_FAIL);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus2);
    CheckReadStatus (allRx, readStatus, expReadStatus2);
    CHECK_EQUAL(TM_FAIL, rxStat);
    std::cout<<"2.b) Test for 1 with MultiSegTX1b_10B (exp Fail)      == "<<rxStat<<std::endl;

    SERDES.Start("Test_Rx0", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_Rx0", TM_FAIL);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus2);
    CheckReadStatus (allRx, readStatus, expReadStatus2);
    CHECK_EQUAL(TM_FAIL, rxStat);
    std::cout<<"2.c) Test for 0 with MultiSegTX1b_10B (exp Fail)      == "<<rxStat<<std::endl;

    if (RunTime.BreakpointActive("AfterTest"))
        RunTime.Breakpoint ("AfterTest", "MultiSegTX1b_10B end Cont Idle");


    SERDES.Start("MultiSegTX2a_10B", false); // Start transmitter (immediate).
    txStat = SERDES.WaitForSequenceResult("MultiSegTX2a_10B", TM_PASS); // Assure started before moving on.
    CHECK_EQUAL(TM_PASS, txStat);
    std::cout<<"3)   Test for TX with MultiSegTX2a_10B (exp Pass)     == "<<txStat<<std::endl;

    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, false);
    SERDES.Start("Test_RxIdle", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_RxIdle", TM_PASS);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus);
    CheckReadStatus (allRx, readStatus, expReadStatus);
    CHECK_EQUAL(TM_PASS, rxStat);
    std::cout<<"3.a) Test for Idle with MultiSegTX2a_10B (exp Pass)   == "<<rxStat<<std::endl;

    SERDES.Start("Test_Rx1", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_Rx1", TM_FAIL);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus2);
    CheckReadStatus (allRx, readStatus, expReadStatus2);
    CHECK_EQUAL(TM_FAIL, rxStat);
    std::cout<<"3.b) Test for 1 with MultiSegTX2a_10B (exp Fail)      == "<<rxStat<<std::endl;

    SERDES.Start("Test_Rx0", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_Rx0", TM_FAIL);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus2);
    CheckReadStatus (allRx, readStatus, expReadStatus2);
    CHECK_EQUAL(TM_FAIL, rxStat);
    std::cout<<"3.c) Test for 0 with MultiSegTX2a_10B (exp Fail)      == "<<rxStat<<std::endl;

    if (RunTime.BreakpointActive("AfterTest"))
        RunTime.Breakpoint ("AfterTest", "MultiSegTX2a_10B end Cont Idle");

    SERDES.Start("MultiSegTX2b_10B", false); // Start transmitter (immediate).
    txStat = SERDES.WaitForSequenceResult("MultiSegTX2b_10B", TM_PASS); // Assure started before moving on.
    CHECK_EQUAL(TM_PASS, txStat);
    std::cout<<"4)   Test for TX with MultiSegTX2b_10B (exp Pass)     == "<<txStat<<std::endl;
    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, false);

    SERDES.Start("Test_Rx0", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_Rx0", TM_PASS);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus);
    CheckReadStatus (allRx, readStatus, expReadStatus);
    CHECK_EQUAL(TM_PASS, rxStat);
    std::cout<<"4.a) Test for 0 with MultiSegTX2b_10B (exp Pass)      == "<<rxStat<<std::endl;

    SERDES.Start("Test_Rx1", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_Rx1", TM_FAIL);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus2);
    CheckReadStatus (allRx, readStatus, expReadStatus2);
    CHECK_EQUAL(TM_FAIL, rxStat);
    std::cout<<"4.b) Test for 1 with MultiSegTX2b_10B (exp Fail)      == "<<rxStat<<std::endl;

    SERDES.Start("Test_RxIdle", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_RxIdle", TM_FAIL);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus2);
    CheckReadStatus (allRx, readStatus, expReadStatus2);
    CHECK_EQUAL(TM_FAIL, rxStat);
    std::cout<<"4.c) Test for Idle with MultiSegTX2b_10B (exp Fail)   == "<<rxStat<<std::endl;

    if (RunTime.BreakpointActive("AfterTest"))
        RunTime.Breakpoint ("AfterTest", "MultiSegTX2b_10B end Idle Stop on 0");

    SERDES.Start("MultiSegTX3_10B", false); // Start transmitter (immediate).
    txStat = SERDES.WaitForSequenceResult("MultiSegTX3_10B", TM_PASS); // Assure started before moving on.
    CHECK_EQUAL(TM_PASS, txStat);
    std::cout<<"5)   Test for TX with MultiSegTX3_10B (exp Pass)      == "<<txStat<<std::endl;
    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, false);

    SERDES.Start("Test_Rx0", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_Rx0", TM_PASS);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus);
    CheckReadStatus (allRx, readStatus, expReadStatus);
    CHECK_EQUAL(TM_PASS, rxStat);
    std::cout<<"5.a) Test for 0 with MultiSegTX3_10B (exp Pass)       == "<<rxStat<<std::endl;

    SERDES.Start("Test_Rx1", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_Rx1", TM_FAIL);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus2);
    CheckReadStatus (allRx, readStatus, expReadStatus2);
    CHECK_EQUAL(TM_FAIL, rxStat);
    std::cout<<"5.b) Test for 1 with MultiSegTX3_10B (exp Fail)       == "<<rxStat<<std::endl;

    SERDES.Start("Test_RxIdle", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_RxIdle", TM_FAIL);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus2);
    CheckReadStatus (allRx, readStatus, expReadStatus2);
    CHECK_EQUAL(TM_FAIL, rxStat);
    std::cout<<"5.c) Test for Idle with MultiSegTX3_10B (exp Fail)    == "<<rxStat<<std::endl;

    if (RunTime.BreakpointActive("AfterTest"))
        RunTime.Breakpoint ("AfterTest", "MultiSegTX3_10B end Cont 0");

    SERDES.Start("MultiSegTX4a_10B", false); // Start transmitter (immediate).
    txStat = SERDES.WaitForSequenceResult("MultiSegTX4a_10B", TM_PASS); // Assure started before moving on.
    CHECK_EQUAL(txStat, TMResultM(TM_PASS));
    std::cout<<"6)   Test for TX with MultiSegTX4a_10B (exp Pass)     == "<<txStat<<std::endl;
    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, false);

    SERDES.Start("Test_Rx1", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_Rx1", TM_PASS);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus);
    CheckReadStatus (allRx, readStatus, expReadStatus);
    CHECK_EQUAL(TM_PASS, rxStat);
    std::cout<<"6.a) Test for 1 with MultiSegTX4a_10B (exp Pass)      == "<<rxStat<<std::endl;

    SERDES.Start("Test_Rx0", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_Rx0", TM_FAIL);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus2);
    CheckReadStatus (allRx, readStatus, expReadStatus2);
    CHECK_EQUAL(TM_FAIL, rxStat);
    std::cout<<"6.b) Test for 0 with MultiSegTX4a_10B (exp Fail)      == "<<rxStat<<std::endl;

    SERDES.Start("Test_RxIdle", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_RxIdle", TM_FAIL);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus2);
    CheckReadStatus (allRx, readStatus, expReadStatus2);
    CHECK_EQUAL(TM_FAIL, rxStat);
    std::cout<<"6.c) Test for Idle with MultiSegTX4a_10B (exp Fail)   == "<<rxStat<<std::endl;

    if (RunTime.BreakpointActive("AfterTest"))
        RunTime.Breakpoint ("AfterTest", "MultiSegTX4a_10B (2seq, end 1)");

    SERDES.Start("MultiSegTX4b_10B", false); // Start transmitter (immediate).
    txStat = SERDES.WaitForSequenceResult("MultiSegTX4b_10B", TM_PASS); // Assure started before moving on.
    CHECK_EQUAL(TM_PASS, txStat);
    std::cout<<"7)   Test for TX with MultiSegTX4b_10B (exp Pass)     == "<<txStat<<std::endl;
    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, false);

    SERDES.Start("Test_Rx0", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_Rx0", TM_PASS);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus);
    CheckReadStatus (allRx, readStatus, expReadStatus);
    CHECK_EQUAL(TM_PASS, rxStat);
    std::cout<<"7.a) Test for 0 with MultiSegTX4b_10B (exp Pass)      == "<<rxStat<<std::endl;

    SERDES.Start("Test_Rx1", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_Rx1", TM_FAIL);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus2);
    CheckReadStatus (allRx, readStatus, expReadStatus2);
    CHECK_EQUAL(TM_FAIL, rxStat);
    std::cout<<"7.b) Test for 1 with MultiSegTX4b_10B (exp Fail)      == "<<rxStat<<std::endl;

    SERDES.Start("Test_RxIdle", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_RxIdle", TM_FAIL);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus2);
    CheckReadStatus (allRx, readStatus, expReadStatus2);
    CHECK_EQUAL(TM_FAIL, rxStat);
    std::cout<<"7.c) Test for Idle with MultiSegTX4b_10B (exp Fail)   == "<<rxStat<<std::endl;

    if (RunTime.BreakpointActive("AfterTest"))
        RunTime.Breakpoint ("AfterTest", "MultiSegTX4b_10B (4seq, end 0)");

    SERDES.Start("MultiSegTX4c_10B", false); // Start transmitter (immediate).
    txStat = SERDES.WaitForSequenceResult("MultiSegTX4c_10B", TM_PASS); // Assure started before moving on.
    CHECK_EQUAL(TM_PASS, txStat);
    std::cout<<"8)   Test for TX with MultiSegTX4c_10B (exp Pass)     == "<<txStat<<std::endl;
    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, false);

    SERDES.Start("Test_RxIdle", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_RxIdle", TM_PASS);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus);
    CheckReadStatus (allRx, readStatus, expReadStatus);
    std::cout<<"8.a) Test for Idle with MultiSegTX4c_10B (exp Pass)   == "<<rxStat<<std::endl;

    CHECK_EQUAL(TM_PASS, rxStat);
    SERDES.Start("Test_Rx1", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_Rx1", TM_FAIL);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus2);
    CheckReadStatus (allRx, readStatus, expReadStatus2);
    CHECK_EQUAL(TM_FAIL, rxStat);
    std::cout<<"8.b) Test for 1 with MultiSegTX4c_10B (exp Fail)      == "<<rxStat<<std::endl;

    SERDES.Start("Test_Rx0", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_Rx0", TM_FAIL);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus2);
    CheckReadStatus (allRx, readStatus, expReadStatus2);
    CHECK_EQUAL(TM_FAIL, rxStat);
    std::cout<<"8.c) Test for 0 with MultiSegTX4c_10B (exp Fail)      == "<<rxStat<<std::endl;
    if (RunTime.BreakpointActive("AfterTest"))
        RunTime.Breakpoint ("AfterTest", "MultiSegTX4c_10B (4seq, end cont Idle)");

    SERDES.Start("MultiSegTX4d_10B", false); // Start transmitter (immediate).
    txStat = SERDES.WaitForSequenceResult("MultiSegTX4d_10B", TM_PASS); // Assure started before moving on.
    CHECK_EQUAL(TM_PASS, txStat);
    std::cout<<"9)   Test for TX with MultiSegTX4d_10B (exp Pass)     == "<<txStat<<std::endl;
    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, false);

    SERDES.Start("Test_Rx0", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_Rx0", TM_PASS);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus);
    CheckReadStatus (allRx, readStatus, expReadStatus);
    CHECK_EQUAL(TM_PASS, rxStat);
    std::cout<<"9.a) Test for 0 with MultiSegTX4d_10B (exp Pass)      == "<<rxStat<<std::endl;

    SERDES.Start("Test_Rx1", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_Rx1", TM_FAIL);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus2);
    CheckReadStatus (allRx, readStatus, expReadStatus2);
    CHECK_EQUAL(TM_FAIL, rxStat);
    std::cout<<"9.b) Test for 1 with MultiSegTX4d_10B (exp Fail)      == "<<rxStat<<std::endl;

    SERDES.Start("Test_RxIdle", false); // Start rx check.
    rxStat = SERDES.WaitForSequenceResult("Test_RxIdle", TM_FAIL);
    readStatus = SERDES.ReadStatus(allRx, expReadStatus2);
    CheckReadStatus (allRx, readStatus, expReadStatus2);
    CHECK_EQUAL(TM_FAIL, rxStat);
    std::cout<<"9.c) Test for Idle with MultiSegTX4d_10B (exp Fail)   == "<<rxStat<<std::endl;
    if (RunTime.BreakpointActive("AfterTest"))
        RunTime.Breakpoint ("AfterTest", "MultiSegTX4d_10B (4seq, end 1)");

    SerdesAlarmsM1D expAlarms(allpins.GetNumPins(), SERDES_ALARM_NONE);
    SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(allpins);
    CHECK_EQUAL(tstAlarms, expAlarms);

    SERDES.DeleteAllWaveforms();
    SERDES.Disconnect(allpins, SERDES_DCL_TO_DUT); 
}


namespace {
    static bool CheckLoopbackByEyeMeasure(const PinML &txPins, const PinML &rxPins, UnsignedM2D &failData)
    {
        IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

        enum { BitSize32 = 32 };

        PinML pins("AllPins");
        Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
/*
        // ========= LoadBoard Setup =========
        bool doLoadBoardInvert = true;
        bool isLoadBoardOn = true;
        if (!checkForMainStreet(hwc)) { // If mainstreet is present, loadboard cannot be de-selected.
            OpVar op_var2 = OpVar::Find("En_Loadboard");
            if (op_var2.Valid()) {
                const Expression expr = op_var2.GetContent();
                if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
                    isLoadBoardOn = false;
                }
            }
        }
        // ========= LoadBoard Setup =========
*/
        StringS rxName("Rx_Dataset");
        StringS txName("Tx_Dataset");
        StringS patName("TOGGLE");
        StringS txInst("COUNT 64, RPT INF");
        StringS rxInst("TRACK OFF, COUNT 4124");
        StringS rxSeqName("Rx_SEQ");
        StringS txSeqName("Tx_SEQ");

        DatasetStruct txDataset("Drive", "", patName, txInst); 
        SERDES.DefineDataset(txName, txPins, txDataset);
        SERDES.DefineSequence(txSeqName, txPins, SERDES_DISPARITY_NONE, BitSize32);
        SERDES.AddDataset(txSeqName, txName); 
        SERDES.EndSequence(txSeqName);

        DatasetStruct rxDataset("Compare", "", patName, rxInst); 
        SERDES.DefineDataset(rxName, rxPins, rxDataset);
        SERDES.DefineSequence(rxSeqName, rxPins, SERDES_DISPARITY_NONE, BitSize32);
        SERDES.AddDataset(rxSeqName, rxName); 
        SERDES.EndSequence(rxSeqName);

        // Setup for 2 point EyeMeasure
        FloatM1D timeData(2, 0.20);
        timeData.SetValue(1, 0.80);
        FloatM1D levelData(2, 0.0);  
        SERDES.SetupEyeMeasure(rxPins, timeData, levelData);

        SERDES.Select(txSeqName);
        SERDES.Select(rxSeqName);
        SERDES.Prepare();

        SERDES.Start(txSeqName, false);
        TMResultM txlowaitStatus = SERDES.WaitForSequenceResult(txSeqName, TM_PASS); 

#if 0
        // This test do not use loadboard, just one finger card with manual connections
        // ========= Handle LoadBoard inversions (old fingerboard) =========
        setupLbrdInvert(hwc, allPinsRsrc, doLoadBoardInvert);
#endif

        SERDES.Start(rxSeqName, false);
        TMResultM waitStatus = SERDES.WaitForSequenceResult(rxSeqName, TM_PASS);    
        TMResultM result = SERDES.ReadEyeMeasureResult(rxPins, failData);

        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", "After Loopback EyeMeasure");
        }

        // cleanup
        SERDES.SetupEyeMeasure(rxPins, UTL_VOID, UTL_VOID);    
        SERDES.Stop(rxSeqName);
        SERDES.Stop(txSeqName);
        SERDES.DeleteAllSequences(); // do not call SERDES.DeleteAllWaveforms(), next test will fail
        return true;
    }
}

TEST(ProtoFB_Loopback)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing ProtoFingerBoard Loopback " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

// This is a special test that uses the proto fingerboard.
// This enable flag is false because a different fingerboard is required.
// Lane_7 will be put in loopback mode.
// TX_2 is connected to RX_7.
// TX_7 is connected to RX_17
// With pinmode set to loopback sending a pattern on TX_2 should be seen on RX_17
// port1_T2 is TX_2
// port1_T1 is TX_7
// port1_R1 is RX_7
// port1_R3 is RX_17

    OpVar op_var = OpVar::Find("En_ProtoFB_LoopbackTest");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            return;
        }
    }

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_loopback", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_2 : SITE_1);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());

    CHECK(baseSetup.Valid());

    PinML AllPins("AllPins");
    PinML port1_T2p("port1_T2p");
    PinML port1_T1p("port1_T1p");
    PinML port1_R1p("port1_R1p");
    PinML port1_R3p("port1_R3p");
    PinML txpins("port1_T1p + port1_T2p");
    PinML rxpins("port1_R1p + port1_R3p");
    CHECK(AllPins.Valid());
    CHECK(port1_T1p.Valid());
    CHECK(port1_R1p.Valid());
    CHECK(port1_T2p.Valid());
    CHECK(port1_R3p.Valid());
    CHECK(txpins.Valid());
    CHECK(rxpins.Valid());

    // Connect the serdes pins.
    // 800mV vswing will give an eye of about +-300mV
    // Setting the Hi measure at +500mV should miss the eye but catch drive high.
    // Setting the Lo measure at -500mV should miss the eye but catch drive low.
    double vswing(0.80);
    double vod(0.0);
    SERDES.DeleteAllSequences ();
    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);
    SERDES.SetVswing(txpins, vswing);
    SERDES.SetVod(rxpins, vod);
    SERDES.SetEqualization(rxpins, 0);
   
    std::cout << "  Test loopback using EyeMeasure" << std::endl;
    SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
    SERDES.SetCompareMode(rxpins, SERDES_CMP_MODE_PATTERN);
    UnsignedM2D failData;
    bool loopbackResult(false);

    std::cout << "    1)Test pattern from port1_T2 to port1_R1" << std::endl;
    CheckLoopbackByEyeMeasure(port1_T2p, port1_R1p, failData);   
    // The API returns combined result (Pass/Fail) for all points for all pins.  Here we want to check error counts for each pin individually.
    // If at least one of first two eye points for each pin pass, we consider that to be validation of EyeMeasure.
    loopbackResult = ValidateEyeMeasureResult(port1_R1p, failData, ValidateEyeMeasMode_FirstOrSecondPass);
    PrintEyeMeasureResult(port1_R1p, failData, "EyeMeasureResult_T2_R1");
    CHECK(loopbackResult);

    std::cout << "    2)Test pattern from port1_T1 to port1_R3" << std::endl;
    CheckLoopbackByEyeMeasure(port1_T1p, port1_R3p, failData);    
    loopbackResult = ValidateEyeMeasureResult(port1_R3p, failData, ValidateEyeMeasMode_FirstOrSecondPass);
    PrintEyeMeasureResult(port1_R3p, failData, "EyeMeasureResult_T1_R3");
    CHECK(loopbackResult);

    std::cout << "    3)Test no loopback on port1_T1, from port1_T2 port1_R3" << std::endl;
    CheckLoopbackByEyeMeasure(port1_T2p, port1_R3p, failData);    
    loopbackResult = ValidateEyeMeasureResult(port1_R3p, failData, ValidateEyeMeasMode_AllFail);
    PrintEyeMeasureResult(port1_R3p, failData, "EyeMeasureResult_noloopback_T2_R3");
    CHECK(loopbackResult);

    std::cout << "    4)Test loopback on port1_T1, from port1_T2 port1_R3" << std::endl;
    SERDES.SetDriveMode(port1_T1p, SERDES_DRV_MODE_LOOPBACK);
    CheckLoopbackByEyeMeasure(port1_T2p, port1_R3p, failData);    
    loopbackResult = ValidateEyeMeasureResult(port1_R3p, failData, ValidateEyeMeasMode_FirstOrSecondPass);
    PrintEyeMeasureResult(port1_R3p, failData, "EyeMeasureResult_loopback_T2_R3");
    CHECK(loopbackResult);

    // try adding jitter to loopback pin
    std::cout << "    5)Test loopback jitter on port1_T1, from port1_T2 port1_R3" << std::endl;
    SERDES.SetJitterMode(port1_T1p, SERDES_JT_MODE_ON);
    SERDES.SetRandomJitterAmplitude(port1_T1p, 0.7); // 70% jitter
    CheckLoopbackByEyeMeasure(port1_T2p, port1_R3p, failData);   
    loopbackResult = ValidateEyeMeasureResult(port1_R3p, failData, ValidateEyeMeasMode_AllFail);
    PrintEyeMeasureResult(port1_R3p, failData, "EyeMeasureResult_loopback_jitter_T2_R3");
    CHECK(loopbackResult);

    // Verify no jitter loopback passes again
    std::cout << "    6)Test loopback no jitter port1_T1 from port1_T2 port1_R3" << std::endl;
    SERDES.SetJitterMode(port1_T1p, SERDES_JT_MODE_OFF);
    SERDES.SetRandomJitterAmplitude(port1_T1p, 0.0); // 0% jitter
    CheckLoopbackByEyeMeasure(port1_T2p, port1_R3p, failData);   
    loopbackResult = ValidateEyeMeasureResult(port1_R3p, failData, ValidateEyeMeasMode_FirstOrSecondPass);
    PrintEyeMeasureResult(port1_R3p, failData, "EyeMeasureResult_loopback_nojitter_T2_R3");
    CHECK(loopbackResult);

    // cleanup
    SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
    SERDES.Disconnect(AllPins, SERDES_DCL_TO_DUT);
    SERDES.DeleteAllWaveforms();
}

TEST(MixedInstrumentsTest)
{ 
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Performing MixedInstruments Test        " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    int numImas(SYS.GetNumberOfIMAModules());
    if (numImas > 1) { // we don't have 2 HSI1x so skip for now
        cout << " ** Test is bypassed **" << endl;
        return;
    }
    OpVar op_var = OpVar::Find("En_MixedInstrumentsTest");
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

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24_Mixed", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK(LoadedSites.GetLargestSite() == SITE_3);
    }
    // PatternSetup
    UnitTestSetupObjects baseSetup ("MixedInstrumentsSetup");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup mixedSetup ("MixedInstrumentsSetup");
    CHECK(mixedSetup.Valid());
    int num_rows = mixedSetup.GetNumberOfInstrumentRows();
    CHECK_EQUAL(1, num_rows);
    InstrumentRowInfo instr_row = mixedSetup.GetInstrumentRowInfo(0);
    double freq = instr_row.UserValue.GetScalarValue();

    PinML hsi2xTxPins = "port1_T1p";
    PinML hsi2xRxPins = "port1_R1p";

    PinML hsi1xTxPins = "port1_T4p";
    PinML hsi1xRxPins = "port1_R4p";

    PinML AllPins("AllPins");
    CHECK(AllPins.Valid());

    PinML txpins = "All_TXp";
    PinML rxpins = "All_RXp";
    PinML pins(txpins+rxpins);
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    Core::Register &reg(hwc.getRegister());

    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);
    SERDES.DisconnectTrigger(txpins);
    SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
    SERDES.SetVswing(txpins, 0.8);
    SERDES.SetVod   (rxpins, HELIOS_VOD_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
    SERDES.SetEqualization(rxpins, HELIOS_EQUALIZATION_DEFAULT, HELIOS_EQUALIZATION_DCGAIN_DEFAULT);

    // Sequence setup common
    enum { BitSize32 = 32 };
    DatasetStruct TxToggle("Drive",   "", "TOGGLE", "COUNT 64, RPT INF");
    DatasetStruct RxToggle("Compare", "", "TOGGLE", "TRACK OFF, COUNT 4096");

    SERDES.DeleteAllWaveforms();
    SERDES.DeleteAllSequences();

    // Sequence setup HSI2x
    SERDES.DefineDataset("HSI2xTX_DS", hsi2xTxPins, TxToggle);
    SERDES.DefineDataset("HSI2xRX_DS", hsi2xRxPins, RxToggle);

    SERDES.DefineSequence("HSI2xTX_Sequence", hsi2xTxPins, SERDES_DISPARITY_NONE, BitSize32); 
    SERDES.AddDataset("HSI2xTX_Sequence", "HSI2xTX_DS"); 
    SERDES.EndSequence("HSI2xTX_Sequence");

    SERDES.DefineSequence("HSI2xRX_Sequence", hsi2xRxPins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset("HSI2xRX_Sequence", "HSI2xRX_DS"); 
    SERDES.EndSequence("HSI2xRX_Sequence");

    SERDES.Select("HSI2xTX_Sequence");
    SERDES.Select("HSI2xRX_Sequence");

    // Sequence setup HSI1x
    SERDES.DefineDataset("HSI1xTX_DS", hsi1xTxPins, TxToggle);
    SERDES.DefineDataset("HSI1xRX_DS", hsi1xRxPins, RxToggle);

    SERDES.DefineSequence("HSI1xTX_Sequence", hsi1xTxPins, SERDES_DISPARITY_NONE, BitSize32); 
    SERDES.AddDataset("HSI1xTX_Sequence", "HSI1xTX_DS"); 
    SERDES.EndSequence("HSI1xTX_Sequence");

    SERDES.DefineSequence("HSI1xRX_Sequence", hsi1xRxPins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset("HSI1xRX_Sequence", "HSI1xRX_DS"); 
    SERDES.EndSequence("HSI1xRX_Sequence");

    SERDES.Select("HSI1xTX_Sequence");
    SERDES.Select("HSI1xRX_Sequence");

    SERDES.Prepare();

    // EyeMeasure setup
    FloatM1D timeData(6, 0.45); // Time: A=45%, B=55%
    timeData.SetValue(1, 0.55);
    timeData.SetValue(2, 0.48);
    timeData.SetValue(3, 0.48);
    timeData.SetValue(4, 0.52);
    timeData.SetValue(5, 0.52);

    FloatM1D levelData(6, 0.0); // Level: A=0.0, B=0.0
    levelData.SetValue(2, 0.55);
    levelData.SetValue(3, -0.55);
    levelData.SetValue(4, 0.55);
    levelData.SetValue(5, -0.55);

    SERDES.SetupEyeMeasure(hsi2xRxPins, timeData, levelData);
    SERDES.SetupEyeMeasure(hsi1xRxPins, timeData, levelData);

    if (RunTime.BreakpointActive("BeforeTest")){
        RunTime.Breakpoint ("BeforeTest", "AfterSetup");
    }

    { // Start HSI2x only
        SERDES.Start("HSI2xTX_Sequence", false); // Start transmitter (immediate).
        TMResultM txWaitStatus = SERDES.WaitForSequenceResult("HSI2xTX_Sequence", TM_PASS); // Assure started before moving on.
        CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);

        // ========= Handle LoadBoard inversions (old fingerboard) =========
        setupLbrdInvert(hwc, allPinsRsrc, false);

        SERDES.Start("HSI2xRX_Sequence", false); // Start reciever checking (immediate).
        TMResultM rxWaitStatus = SERDES.WaitForSequenceResult("HSI2xRX_Sequence", TM_PASS);
        CHECK(TMResultM(TM_TIMEOUT) != rxWaitStatus); // Result reflects EyeMeasureTest which may not pass always for all points

        // check result
        SerdesStatusM1D expStatus(hsi2xRxPins.GetNumPins(), SERDES_STATUS_NO_ERROR);
        SerdesStatusM1D rxStatus = SERDES.ReadStatus(hsi2xRxPins, expStatus);
        //CHECK_EQUAL(expStatus, rxStatus); 

        SerdesAlarmsM1D expAlarms(pins.GetNumPins(), SERDES_ALARM_NONE);
        SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(pins);
        CHECK_EQUAL(expAlarms, tstAlarms);

        UnsignedM2D failData;
        TMResultM result = SERDES.ReadEyeMeasureResult(hsi2xRxPins, failData);
        //CHECK_EQUAL(TM_PASS, result);
        // The API returns combined result (Pass/Fail) for all points for all pins.  Here we want to check error counts for each pin individually.
        // If atlease one of first two points for each pin pass, we consider that to be validation of EyeMeasure.
        bool eyeMeasureTestResult = Validate6PointEyeMeasureResult(hsi2xRxPins, failData);

        if (!IsSim()) {
            CHECK_EQUAL(true, eyeMeasureTestResult);
            if (! eyeMeasureTestResult) {
                std::cout << "Expected ErrorCount: A/B = 0; (C,D,E,F) <> 0" << std::endl;
                PrintEyeMeasureResult(hsi2xRxPins, failData, "HSI2xEyeMeasureResult_6Points");
                SerdesStatusM1D expStatus(hsi2xRxPins.GetNumPins(), SERDES_STATUS_IDLE);
                SerdesStatusM1D status = SERDES.ReadStatus(hsi2xRxPins, expStatus);
                bool statusResult = CheckReadStatus (hsi2xRxPins, status, expStatus);
            }
        }
        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", "HSI2x EyeMeasureTest");
        }
        SERDES.Stop("HSI2xRX_Sequence");
        SERDES.Stop("HSI2xTX_Sequence");
    }

    { // Start HSI1x only 
        SERDES.Start("HSI1xTX_Sequence", false); // Start transmitter (immediate).
        TMResultM txWaitStatus = SERDES.WaitForSequenceResult("HSI1xTX_Sequence", TM_PASS); // Assure started before moving on.
        CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);

        // ========= Handle LoadBoard inversions (old fingerboard) =========
        setupLbrdInvert(hwc, allPinsRsrc, false);

        SERDES.Start("HSI1xRX_Sequence", false); // Start reciever checking (immediate).
        TMResultM rxWaitStatus = SERDES.WaitForSequenceResult("HSI1xRX_Sequence", TM_PASS);
        CHECK(TMResultM(TM_TIMEOUT) != rxWaitStatus); // Result reflects EyeMeasureTest which may not pass always for all points
        
        // check result
        SerdesStatusM1D expStatus(hsi1xRxPins.GetNumPins(), SERDES_STATUS_NO_ERROR);
        SerdesStatusM1D rxStatus = SERDES.ReadStatus(hsi1xRxPins, expStatus);
        //CHECK_EQUAL(expStatus, rxStatus); 

        SerdesAlarmsM1D expAlarms(pins.GetNumPins(), SERDES_ALARM_NONE);
        SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(pins);
        CHECK_EQUAL(expAlarms, tstAlarms);

        UnsignedM2D failData;
        TMResultM result = SERDES.ReadEyeMeasureResult(hsi1xRxPins, failData);
        //CHECK_EQUAL(TM_PASS, result);
        // The API returns combined result (Pass/Fail) for all points for all pins.  Here we want to check error counts for each pin individually.
        // If atlease one of first two points for each pin pass, we consider that to be validation of EyeMeasure.
        bool eyeMeasureTestResult = Validate6PointEyeMeasureResult(hsi1xRxPins, failData);

        if (!IsSim()) {
            CHECK_EQUAL(true, eyeMeasureTestResult);
            if (! eyeMeasureTestResult) {
                std::cout << "Expected ErrorCount: A/B = 0; (C,D,E,F) <> 0" << std::endl;
                PrintEyeMeasureResult(hsi1xRxPins, failData, "HSI1xEyeMeasureResult_6Points");
                SerdesStatusM1D expStatus(hsi1xRxPins.GetNumPins(), SERDES_STATUS_IDLE);
                SerdesStatusM1D status = SERDES.ReadStatus(hsi1xRxPins, expStatus);
                bool statusResult = CheckReadStatus (hsi1xRxPins, status, expStatus);
            }
        }
        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", "HSI1x EyeMeasureTest");
        }
        SERDES.Stop("HSI1xRX_Sequence");
        SERDES.Stop("HSI1xTX_Sequence");
    }

    { // Start both HSI2x & HSI1x Sequences at the same time
        SERDES.Start("HSI2xTX_Sequence", false); // Start transmitter (immediate).
        TMResultM txWaitStatus2 = SERDES.WaitForSequenceResult("HSI2xTX_Sequence", TM_PASS); // Assure started before moving on.
        CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus2);

        SERDES.Start("HSI1xTX_Sequence", false); // Start transmitter (immediate).
        TMResultM txWaitStatus1 = SERDES.WaitForSequenceResult("HSI1xTX_Sequence", TM_PASS); // Assure started before moving on.
        CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus1);

        // ========= Handle LoadBoard inversions (old fingerboard) =========
        setupLbrdInvert(hwc, allPinsRsrc, false);

        SERDES.Start("HSI2xRX_Sequence", false); // Start reciever checking (immediate).
        TMResultM rxWaitStatus2 = SERDES.WaitForSequenceResult("HSI2xRX_Sequence", TM_PASS);
        CHECK(TMResultM(TM_TIMEOUT) != rxWaitStatus2); // Result reflects EyeMeasureTest which may not pass always for all points

        SERDES.Start("HSI1xRX_Sequence", false); // Start reciever checking (immediate).
        TMResultM rxWaitStatus1 = SERDES.WaitForSequenceResult("HSI1xRX_Sequence", TM_PASS);
        CHECK(TMResultM(TM_TIMEOUT) != rxWaitStatus1); // Result reflects EyeMeasureTest which may not pass always for all points

        // check result for HSI2x
        SerdesStatusM1D expStatus2(hsi2xRxPins.GetNumPins(), SERDES_STATUS_NO_ERROR);
        SerdesStatusM1D rxStatus2 = SERDES.ReadStatus(hsi2xRxPins, expStatus2);
        //CHECK_EQUAL(expStatus2, rxStatus2); 

        UnsignedM2D failData2;
        TMResultM result = SERDES.ReadEyeMeasureResult(hsi2xRxPins, failData2);
        //CHECK_EQUAL(TM_PASS, result);
        // The API returns combined result (Pass/Fail) for all points for all pins.  Here we want to check error counts for each pin individually.
        // If atlease one of first two points for each pin pass, we consider that to be validation of EyeMeasure.
        bool eyeMeasureTestResult2 = Validate6PointEyeMeasureResult(hsi2xRxPins, failData2);

        if (!IsSim()) {
            CHECK_EQUAL(true, eyeMeasureTestResult2);
            if (! eyeMeasureTestResult2) {
                std::cout << "Expected ErrorCount: A/B = 0; (C,D,E,F) <> 0" << std::endl;
                PrintEyeMeasureResult(hsi2xRxPins, failData2, "HSI2xEyeMeasureResult_6Points");
                SerdesStatusM1D expStatus2(hsi2xRxPins.GetNumPins(), SERDES_STATUS_IDLE);
                SerdesStatusM1D status2 = SERDES.ReadStatus(hsi2xRxPins, expStatus2);
                bool statusResult2 = CheckReadStatus (hsi2xRxPins, status2, expStatus2);
            }
        }

        SerdesAlarmsM1D expAlarms2(pins.GetNumPins(), SERDES_ALARM_NONE);
        SerdesAlarmsM1D tstAlarms2 = SERDES.ReadAlarms(pins);
        CHECK_EQUAL(expAlarms2, tstAlarms2);

        // check result for HSI1x
        SerdesStatusM1D expStatus1(hsi1xRxPins.GetNumPins(), SERDES_STATUS_NO_ERROR);
        SerdesStatusM1D rxStatus1 = SERDES.ReadStatus(hsi1xRxPins, expStatus1);
        //CHECK_EQUAL(expStatus1, rxStatus1); 

        SerdesAlarmsM1D expAlarms1(pins.GetNumPins(), SERDES_ALARM_NONE);
        SerdesAlarmsM1D tstAlarms1 = SERDES.ReadAlarms(pins);
        CHECK_EQUAL(expAlarms1, tstAlarms1);

        UnsignedM2D failData1;
        result = SERDES.ReadEyeMeasureResult(hsi1xRxPins, failData1);
        //CHECK_EQUAL(TM_PASS, result);
        // The API returns combined result (Pass/Fail) for all points for all pins.  Here we want to check error counts for each pin individually.
        // If atlease one of first two points for each pin pass, we consider that to be validation of EyeMeasure.
        bool eyeMeasureTestResult1 = Validate6PointEyeMeasureResult(hsi1xRxPins, failData1);

        if (!IsSim()) {
            CHECK_EQUAL(true, eyeMeasureTestResult1);
            if (! eyeMeasureTestResult1) {
                std::cout << "Expected ErrorCount: A/B = 0; (C,D,E,F) <> 0" << std::endl;
                PrintEyeMeasureResult(hsi1xRxPins, failData1, "HSI1xEyeMeasureResult_6Points");
                SerdesStatusM1D expStatus1(hsi1xRxPins.GetNumPins(), SERDES_STATUS_IDLE);
                SerdesStatusM1D status1 = SERDES.ReadStatus(hsi1xRxPins, expStatus1);
                bool statusResult1 = CheckReadStatus (hsi1xRxPins, status1, expStatus1);
            }
        }

        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", "HSI2x & HSI1x EyeMeasureTest");
        }

        SERDES.Stop("HSI2xRX_Sequence");
        SERDES.Stop("HSI2xTX_Sequence");
        SERDES.Stop("HSI1xRX_Sequence");
        SERDES.Stop("HSI1xTX_Sequence");
    }

    // cleanup
    SERDES.DeleteAllWaveforms();
    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);
    SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
}

TEST(MixedInstrumentsTrigger)
{ 
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Performing MixedInstruments Triggers    " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;
    int numImas(SYS.GetNumberOfIMAModules());
    if (numImas > 1) { // we don't have 2 HSI1x so skip for now
        cout << " ** Test is bypassed **" << endl;
        return;
    }

    OpVar op_var = OpVar::Find("En_MixedInstrumentsTest");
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

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24_Mixed", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK(LoadedSites.GetLargestSite() == SITE_3);
    }

    // PatternSetup
    UnitTestSetupObjects baseSetup ("MixedInstrumentsSetup", "MixedInstrumentsSyncTable");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup mixedSetup ("MixedInstrumentsSetup");
    CHECK(mixedSetup.Valid());
    int num_rows = mixedSetup.GetNumberOfInstrumentRows();
    CHECK_EQUAL(1, num_rows);
    InstrumentRowInfo instr_row = mixedSetup.GetInstrumentRowInfo(0);
    double freq = instr_row.UserValue.GetScalarValue();

    PinML AllPins("AllPins");
    CHECK(AllPins.Valid());

    PinML txpins = "All_TXp";
    PinML rxpins = "All_RXp";
    PinML pins(txpins+rxpins);
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    Core::Register &reg(hwc.getRegister());

    PinML hsi2xTxpins = "All_TXp - port1_T4p - port2_T2p";
    PinML hsi2xRxpins = "All_RXp - port1_R4p - port2_R2p";
    PinML hsi2xpins(hsi2xTxpins+hsi2xRxpins); 
    Core::Resource hsi2xpinsRsrc(UTL_GetInternalPinML(hsi2xpins).GetFilteredTesterBusResource());
    PinML hsi2xTxSeqPins = "port1_T1p";
    PinML hsi2xRxSeqPins = "port1_R1p";
    PinML hsi2xTrigPins = "port1_T2p";

    PinML hsi1xTxpins = "port1_T4p + port2_T2p";
    PinML hsi1xRxpins = "port1_R4p + port2_R2p";
    PinML hsi1xpins(hsi1xTxpins+hsi1xRxpins);
    Core::Resource hsi1xpinsRsrc(UTL_GetInternalPinML(hsi1xpins).GetFilteredTesterBusResource());
    PinML hsi1xTxSeqPins = "port1_T4p";
    PinML hsi1xRxSeqPins = "port1_R4p";

    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);
    SERDES.DisconnectTrigger(txpins);
    SERDES.SetDriveMode(txpins, SERDES_DRV_MODE_PAT);
    SERDES.SetVswing(txpins, 0.8);
    SERDES.SetVod   (rxpins, HELIOS_VOD_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
    SERDES.SetEqualization(rxpins, HELIOS_EQUALIZATION_DEFAULT, HELIOS_EQUALIZATION_DCGAIN_DEFAULT);

    // Sequence setup common
    enum { BitSize32 = 32 };
    DatasetStruct TxToggle("Drive",   "", "TOGGLE", "COUNT 64, RPT INF");
    DatasetStruct RxToggle("Compare", "", "TOGGLE", "TRACK OFF, COUNT 4096");

    SERDES.DeleteAllWaveforms();
    SERDES.DeleteAllSequences();

    // Sequence setup HSI2x
    SERDES.DefineDataset("HSI2xTX_DS", hsi2xTxSeqPins, TxToggle);
    SERDES.DefineDataset("HSI2xRX_DS", hsi2xRxSeqPins, RxToggle);
    SERDES.DefineSequence("HSI2xTX_Sequence", hsi2xTxSeqPins, SERDES_DISPARITY_NONE, BitSize32); 
    SERDES.AddDataset("HSI2xTX_Sequence", "HSI2xTX_DS"); 
    SERDES.EndSequence("HSI2xTX_Sequence");
    SERDES.DefineSequence("HSI2xRX_Sequence", hsi2xRxSeqPins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset("HSI2xRX_Sequence", "HSI2xRX_DS"); 
    SERDES.EndSequence("HSI2xRX_Sequence");
    SERDES.Select("HSI2xTX_Sequence");
    SERDES.Select("HSI2xRX_Sequence");

    // Sequence setup HSI1x
    SERDES.DefineDataset("HSI1xTX_DS", hsi1xTxSeqPins, TxToggle);
    SERDES.DefineDataset("HSI1xRX_DS", hsi1xRxSeqPins, RxToggle);
    SERDES.DefineSequence("HSI1xTX_Sequence", hsi1xTxSeqPins, SERDES_DISPARITY_NONE, BitSize32); 
    SERDES.AddDataset("HSI1xTX_Sequence", "HSI1xTX_DS"); 
    SERDES.EndSequence("HSI1xTX_Sequence");
    SERDES.DefineSequence("HSI1xRX_Sequence", hsi1xRxSeqPins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset("HSI1xRX_Sequence", "HSI1xRX_DS"); 
    SERDES.EndSequence("HSI1xRX_Sequence");
    SERDES.Select("HSI1xTX_Sequence");
    SERDES.Select("HSI1xRX_Sequence");

    SERDES.Prepare();

    // EyeMeasure setup
    FloatM1D timeData(6, 0.45); // Time: A=45%, B=55%
    timeData.SetValue(1, 0.55);
    timeData.SetValue(2, 0.48);
    timeData.SetValue(3, 0.48);
    timeData.SetValue(4, 0.52);
    timeData.SetValue(5, 0.52);

    FloatM1D levelData(6, 0.0); // Level: A=0.0, B=0.0
    levelData.SetValue(2, 0.55);
    levelData.SetValue(3, -0.55);
    levelData.SetValue(4, 0.55);
    levelData.SetValue(5, -0.55);

    SERDES.SetupEyeMeasure(hsi2xRxSeqPins, timeData, levelData);
    SERDES.SetupEyeMeasure(hsi1xRxSeqPins, timeData, levelData);

    if (RunTime.BreakpointActive("BeforeTest")){
        RunTime.Breakpoint ("BeforeTest", "Mixed SwTrig EyeMeasureTest");
    }

    // Start immediate (Sw Trigger)
    SERDES.Start("HSI2xTX_Sequence", false);
    SERDES.Start("HSI1xTX_Sequence", false);
      
    TMResultM hsi2xTxWaitStatus = SERDES.WaitForSequenceResult("HSI2xTX_Sequence", TM_PASS); // Assure started before moving on.
    CHECK_EQUAL(TMResultM(TM_PASS), hsi2xTxWaitStatus);
    TMResultM hsi1xTxWaitStatus = SERDES.WaitForSequenceResult("HSI1xTX_Sequence", TM_PASS); // Assure started before moving on.
    CHECK_EQUAL(TMResultM(TM_PASS), hsi1xTxWaitStatus);

    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, hsi2xpinsRsrc, false);
    setupLbrdInvert(hwc, hsi1xpinsRsrc, false);

    SERDES.Start("HSI2xRX_Sequence", false); // Start reciever checking (immediate).
    SERDES.Start("HSI1xRX_Sequence", false); // Start reciever checking (immediate).

    { // verify HSI2x
        TMResultM rxWaitStatus = SERDES.WaitForSequenceResult("HSI2xRX_Sequence", TM_PASS);
        CHECK(TMResultM(TM_TIMEOUT) != rxWaitStatus); // Result reflects EyeMeasureTest which may not pass always for all points

        SerdesStatusM1D expStatus(hsi2xRxSeqPins.GetNumPins(), SERDES_STATUS_NO_ERROR);
        SerdesStatusM1D rxStatus = SERDES.ReadStatus(hsi2xRxSeqPins, expStatus);
        //CHECK_EQUAL(expStatus, rxStatus); 

        SerdesAlarmsM1D expAlarms(pins.GetNumPins(), SERDES_ALARM_NONE);
        SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(pins);
        CHECK_EQUAL(expAlarms, tstAlarms);

        // check result
        UnsignedM2D failData;
        TMResultM result = SERDES.ReadEyeMeasureResult(hsi2xRxSeqPins, failData);
        //CHECK_EQUAL(TM_PASS, result);
        // The API returns combined result (Pass/Fail) for all points for all pins.  Here we want to check error counts for each pin individually.
        // If atlease one of first two points for each pin pass, we consider that to be validation of EyeMeasure.
        bool eyeMeasureTestResult = Validate6PointEyeMeasureResult(hsi2xRxSeqPins, failData);

        if (!IsSim()) {
            CHECK_EQUAL(true, eyeMeasureTestResult);
            if (! eyeMeasureTestResult) {
                std::cout << "Expected ErrorCount: A/B = 0; (C,D,E,F) <> 0" << std::endl;
                PrintEyeMeasureResult(hsi2xRxSeqPins, failData, "HSI2xEyeMeasureResult_6Points");
                SerdesStatusM1D expStatus(hsi2xRxSeqPins.GetNumPins(), SERDES_STATUS_IDLE);
                SerdesStatusM1D status = SERDES.ReadStatus(hsi2xRxSeqPins, expStatus);
                bool statusResult = CheckReadStatus (hsi2xRxSeqPins, status, expStatus);

            }
        }
        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", "HSI2x SWTrig EyeMeasureTest");
        }
        SERDES.Stop("HSI2xRX_Sequence");
        SERDES.Stop("HSI2xTX_Sequence");
    }

    { // verify HSI1x
        TMResultM hsi1xRxWaitStatus = SERDES.WaitForSequenceResult("HSI1xRX_Sequence", TM_PASS);
        CHECK(TMResultM(TM_TIMEOUT) != hsi1xRxWaitStatus); // Result reflects EyeMeasureTest which may not pass always for all points

        SerdesStatusM1D expStatus(hsi1xRxSeqPins.GetNumPins(), SERDES_STATUS_NO_ERROR);
        SerdesStatusM1D rxStatus = SERDES.ReadStatus(hsi1xRxSeqPins, expStatus);
        //CHECK_EQUAL(expStatus, rxStatus); 

        SerdesAlarmsM1D expAlarms(pins.GetNumPins(), SERDES_ALARM_NONE);
        SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(pins);
        CHECK_EQUAL(expAlarms, tstAlarms);

        // check result
        UnsignedM2D failData;
        TMResultM result = SERDES.ReadEyeMeasureResult(hsi1xRxSeqPins, failData);
        //CHECK_EQUAL(TM_PASS, result);
        // The API returns combined result (Pass/Fail) for all points for all pins.  Here we want to check error counts for each pin individually.
        // If atlease one of first two points for each pin pass, we consider that to be validation of EyeMeasure.
        bool eyeMeasureTestResult = Validate6PointEyeMeasureResult(hsi1xRxSeqPins, failData);

        if (!IsSim()) {
            CHECK_EQUAL(true, eyeMeasureTestResult);
            if (! eyeMeasureTestResult) {
                std::cout << "Expected ErrorCount: A/B = 0; (C,D,E,F) <> 0" << std::endl;
                PrintEyeMeasureResult(hsi1xRxSeqPins, failData, "HSI1xEyeMeasureResult_6Points");
                SerdesStatusM1D expStatus(hsi1xRxSeqPins.GetNumPins(), SERDES_STATUS_IDLE);
                SerdesStatusM1D status = SERDES.ReadStatus(hsi1xRxSeqPins, expStatus);
                bool statusResult = CheckReadStatus (hsi1xRxSeqPins, status, expStatus);

            }
        }
        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", "HSI1x SwTrig EyeMeasureTest");
        }
        SERDES.Stop("HSI1xRX_Sequence");
        SERDES.Stop("HSI1xTX_Sequence");
    }

    // setup SysTrigger for hsi2x pins
    SYS.ConnectSyncRef("SysTrigTx", "SysTrigTxRef");
    SERDES.ConnectTrigger(hsi2xTrigPins, "SysTrigTxRef");

    // setup DUT Trigger for hsi1x pins
    SERDES.ConnectDUTTrigger(hsi1xTxSeqPins, SERDES_TRIGGER_FALLING);

    // Verify trigger connect state
    ConnectStateM1D trigConnectStates;
    PinML txSeqPins = (hsi2xTxSeqPins + hsi1xTxSeqPins);
//    PinML txSeqPins = (hsi2xTxSeqPins);
    ConnectStateM1D expectTrigConnectStates(txSeqPins.GetNumPins(), CONNECT_ON);
    trigConnectStates = SERDES.GetTriggerConnectState (txSeqPins);
    bool trigResult = checkTriggerConnectStates (testResults_, m_details, txSeqPins, trigConnectStates, expectTrigConnectStates);
    CHECK(trigResult);

    if (RunTime.BreakpointActive("BeforeTest")){
        RunTime.Breakpoint ("BeforeTest", "Mixed HwTrig EyeMeasureTest");
    }

    // Start on Hw Trigger
    SERDES.Start("HSI2xTX_Sequence", true);
    SERDES.Start("HSI1xTX_Sequence", true);

    // Issue SysTrigger for hsi2x pins
    SYS.GenerateTrigger("SysTrigTx");

    // Generate DUT Trigger for hsi1x pins
    Core::Resource TrigRsrc(UTL_GetInternalPinML(hsi1xTxSeqPins).GetFilteredTesterBusResource());
    setupDUTTrigger(hwc, TrigRsrc, true);
        
    hsi2xTxWaitStatus = SERDES.WaitForSequenceResult("HSI2xTX_Sequence", TM_PASS); // Assure started before moving on.
    CHECK_EQUAL(TMResultM(TM_PASS), hsi2xTxWaitStatus);
    hsi1xTxWaitStatus = SERDES.WaitForSequenceResult("HSI1xTX_Sequence", TM_PASS); // Assure started before moving on.
    CHECK_EQUAL(TMResultM(TM_PASS), hsi1xTxWaitStatus);

    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, hsi2xpinsRsrc, false);
    setupLbrdInvert(hwc, hsi1xpinsRsrc, false);

    SERDES.Start("HSI2xRX_Sequence", false); // Start reciever checking (immediate).
    SERDES.Start("HSI1xRX_Sequence", false); // Start reciever checking (immediate).

    { // verify HSI2x
        TMResultM rxWaitStatus = SERDES.WaitForSequenceResult("HSI2xRX_Sequence", TM_PASS);
        CHECK(TMResultM(TM_TIMEOUT) != rxWaitStatus); // Result reflects EyeMeasureTest which may not pass always for all points

        SerdesStatusM1D expStatus(hsi2xRxSeqPins.GetNumPins(), SERDES_STATUS_NO_ERROR);
        SerdesStatusM1D rxStatus = SERDES.ReadStatus(hsi2xRxSeqPins, expStatus);
        //CHECK_EQUAL(expStatus, rxStatus); 

        SerdesAlarmsM1D expAlarms(pins.GetNumPins(), SERDES_ALARM_NONE);
        SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(pins);
        CHECK_EQUAL(expAlarms, tstAlarms);

        // check result
        UnsignedM2D failData;
        TMResultM result = SERDES.ReadEyeMeasureResult(hsi2xRxSeqPins, failData);
        //CHECK_EQUAL(TM_PASS, result);
        // The API returns combined result (Pass/Fail) for all points for all pins.  Here we want to check error counts for each pin individually.
        // If atlease one of first two points for each pin pass, we consider that to be validation of EyeMeasure.
        bool eyeMeasureTestResult = Validate6PointEyeMeasureResult(hsi2xRxSeqPins, failData);

        if (!IsSim()) {
            CHECK_EQUAL(true, eyeMeasureTestResult);
            if (! eyeMeasureTestResult) {
                std::cout << "Expected ErrorCount: A/B = 0; (C,D,E,F) <> 0" << std::endl;
                PrintEyeMeasureResult(hsi2xRxSeqPins, failData, "HSI2xEyeMeasureResult_6Points");
                SerdesStatusM1D expStatus(hsi2xRxSeqPins.GetNumPins(), SERDES_STATUS_IDLE);
                SerdesStatusM1D status = SERDES.ReadStatus(hsi2xRxSeqPins, expStatus);
                bool statusResult = CheckReadStatus (hsi2xRxSeqPins, status, expStatus);

            }
        }
        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", "HSI2x HwTrig (SysTrigger)");
        }
    }

    { // verify HSI1x
        TMResultM hsi1xRxWaitStatus = SERDES.WaitForSequenceResult("HSI1xRX_Sequence", TM_PASS);
        CHECK(TMResultM(TM_TIMEOUT) != hsi1xRxWaitStatus); // Result reflects EyeMeasureTest which may not pass always for all points

        SerdesStatusM1D expStatus(hsi1xRxSeqPins.GetNumPins(), SERDES_STATUS_NO_ERROR);
        SerdesStatusM1D rxStatus = SERDES.ReadStatus(hsi1xRxSeqPins, expStatus);
        //CHECK_EQUAL(expStatus, rxStatus); 

        SerdesAlarmsM1D expAlarms(pins.GetNumPins(), SERDES_ALARM_NONE);
        SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(pins);
        CHECK_EQUAL(expAlarms, tstAlarms);

        // check result
        UnsignedM2D failData;
        TMResultM result = SERDES.ReadEyeMeasureResult(hsi1xRxSeqPins, failData);
        //CHECK_EQUAL(TM_PASS, result);
        // The API returns combined result (Pass/Fail) for all points for all pins.  Here we want to check error counts for each pin individually.
        // If atlease one of first two points for each pin pass, we consider that to be validation of EyeMeasure.
        bool eyeMeasureTestResult = Validate6PointEyeMeasureResult(hsi1xRxSeqPins, failData);

        if (!IsSim()) {
            CHECK_EQUAL(true, eyeMeasureTestResult);
            if (! eyeMeasureTestResult) {
                std::cout << "Expected ErrorCount: A/B = 0; (C,D,E,F) <> 0" << std::endl;
                PrintEyeMeasureResult(hsi1xRxSeqPins, failData, "HSI1xEyeMeasureResult_6Points");
                SerdesStatusM1D expStatus(hsi1xRxSeqPins.GetNumPins(), SERDES_STATUS_IDLE);
                SerdesStatusM1D status = SERDES.ReadStatus(hsi1xRxSeqPins, expStatus);
                bool statusResult = CheckReadStatus (hsi1xRxSeqPins, status, expStatus);

            }
        }
        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", "HSI1x HwTrig (DUT Trigger)");
        }
    }

    // cleanup
    setupDUTTrigger(hwc, TrigRsrc, false); // disable DUT Trigger
    SERDES.DeleteAllWaveforms();
    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);
    SYS.DisconnectSyncRef("SysTrigTx");
    SERDES.DisconnectTrigger(txSeqPins);
    SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
} // End of MixedTriggers


TEST(BitStreamCapture)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing BitStreamCapture API            " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_BitStreamCaptureTest");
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
        
    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());

    PinML All_TX ("All_TX");
    PinML All_RX ("All_RX");
    PinML AllPins("AllPins");
    
    SERDES.Initialize(AllPins);
   
    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);

    SERDES.SetDriveMode(All_TX, SERDES_DRV_MODE_PAT);
    SERDES.SetVswing(All_TX, 0.8);
    SERDES.SetVod   (All_RX, HELIOS_VOD_DEFAULT);
    SERDES.SetEmphasis(All_TX, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(All_TX, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    SERDES.SetEmphasis(All_TX, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
    SERDES.SetEqualization(All_RX, HELIOS_EQUALIZATION_DEFAULT, HELIOS_EQUALIZATION_DCGAIN_DEFAULT);

    // Connect and run all lanes and then stop all lanes 
    // So all the status registers are in a known state.
    PinML txPins ("port1_T3p"); // (All_TX);
    PinML rxPins ("port1_R3p"); // (All_RX);
    PinML pins(txPins+rxPins);
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    Core::Register &reg(hwc.getRegister());


    std::vector<std::string> patList = {"TOGGLE","K28_5","PRBS7"};
    for (int i = 0; i < patList.size(); ++i) {
        // Common to TX and RX Sequence
        StringS patName(patList[i].c_str());

        UnsignedM2D failData;
        enum { BitSize32 = 32 };

        // Setup TX Sequence
        StringS txDsName("Tx_Dataset");
        StringS txInst("COUNT 64, RPT INF");
        DatasetStruct txDataset("Drive", "", patName, txInst); 
        SERDES.DefineDataset(txDsName, txPins, txDataset);
        StringS txSeqName("Tx_SEQ");
        SERDES.DefineSequence(txSeqName, txPins, SERDES_DISPARITY_NONE, BitSize32);
        SERDES.AddDataset(txSeqName, txDsName); 
        SERDES.EndSequence(txSeqName);

        // Setup RX Sequence
        StringS rxDsName("Rx_Dataset");
        StringS rxInst("TRACK OFF, COUNT 4096");
        DatasetStruct rxDataset("Compare", "", patName, rxInst); 
        SERDES.DefineDataset(rxDsName, rxPins, rxDataset);

        StringS rxSeqName("Rx_SEQ");
        SERDES.DefineSequence(rxSeqName, rxPins, SERDES_DISPARITY_NONE, BitSize32);
        SERDES.AddDataset(rxSeqName, rxDsName); 
        SERDES.EndSequence(rxSeqName);

        SERDES.Select(txSeqName);
        SERDES.Select(rxSeqName);
        Sites originalSites(ActiveSites);
        SITE firstSite = ActiveSites.Begin().GetValue();
        RunTime.SetActiveSites(firstSite);

        SERDES.Prepare();

        if (true) {
            // EyeMeasure setup
            FloatM1D timeData(6, 0.45); // Time: A=45%, B=55%
            timeData.SetValue(1, 0.55);
            timeData.SetValue(2, 0.48);
            timeData.SetValue(3, 0.48);
            timeData.SetValue(4, 0.52);
            timeData.SetValue(5, 0.52);

            FloatM1D levelData(6, 0.0); // Level: A=0.0, B=0.0
            levelData.SetValue(2, 0.55);
            levelData.SetValue(3, -0.55);
            levelData.SetValue(4, 0.55);
            levelData.SetValue(5, -0.55);

            SERDES.SetupEyeMeasure(rxPins, timeData, levelData);
        }

        UnsignedS numUI(125);
        SERDES.SetupBitStreamCapture(rxPins, numUI);

        SERDES.Start(txSeqName, false);
        TMResultM txWaitStatus = SERDES.WaitForSequenceResult(txSeqName, TM_PASS);
        CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);
        if (RunTime.BreakpointActive("AfterStart"))
            RunTime.Breakpoint ("AfterStart", "Start txSeq");

        // ========= Handle LoadBoard inversions (old fingerboard) =========
        setupLbrdInvert(hwc, allPinsRsrc, false);

        SERDES.Start(rxSeqName, false);
        TMResultM rxWaitStatus = SERDES.WaitForSequenceResult(rxSeqName, TM_PASS);
        CHECK(TMResultM(TM_TIMEOUT) != rxWaitStatus); // Result reflects EyeMeasureTest which may not pass always for all points
        //if (RunTime.BreakpointActive("AfterStart"))
        //    RunTime.Breakpoint ("AfterStart", "Start rxSeq");

        SerdesStatusM1D expReadStatus(rxPins.GetNumPins(), SERDES_STATUS_NO_ERROR);
        SerdesStatusM1D rxReadStatus = SERDES.ReadStatus(rxPins, expReadStatus);
        if (!IsSim()) {
            //CHECK(CheckReadStatus (rxPins, rxReadStatus, expReadStatus));
        }

        SerdesAlarmsM1D expAlarms(pins.GetNumPins(), SERDES_ALARM_NONE);
        SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(pins);
        CHECK_EQUAL(expAlarms, tstAlarms);

        std::cout << "patName=" << patName << ", numUI=" << numUI << std::endl;
        int numPins = rxPins.GetNumPins();
        int numSamples = 4096;
        UnsignedM2D acqDataM2D(numPins, numUI, 0);
        UnsignedM2D expDataM2D(numPins, numUI,  0);
        SERDES.ReadBitStreamCapture(rxPins, acqDataM2D, expDataM2D);
        PrintUnsignedM2D(rxPins, acqDataM2D, "BitStreamCapture", true);  

        if (RunTime.BreakpointActive("AfterTest"))
            RunTime.Breakpoint ("AfterTest", (const char*)patName);

        RunTime.SetActiveSites(originalSites);       
        SERDES.Stop(rxSeqName);
        SERDES.Stop(txSeqName);
        SERDES.DeleteAllWaveforms();
        SERDES.SetupEyeMeasure(rxPins, UTL_VOID, UTL_VOID);
        SERDES.ClearBitStreamCapture(rxPins);

    } // patList
    SERDES.Disconnect(AllPins, SERDES_DCL_TO_DUT);       
}

TEST(AnalogCaptureBuiltin)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing AnalogCapture - Builtin         " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_AnalogCaptureTest");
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
        
    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());

    PinML All_TX ("All_TX");
    PinML All_RX ("All_RX");
    PinML AllPins("AllPins");

    SERDES.Initialize(AllPins);
   
    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);

    SERDES.SetDriveMode(All_TX, SERDES_DRV_MODE_PAT);
    SERDES.SetVswing(All_TX, 0.8);
    SERDES.SetVod   (All_RX, HELIOS_VOD_DEFAULT);
    SERDES.SetEmphasis(All_TX, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(All_TX, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    SERDES.SetEmphasis(All_TX, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
    SERDES.SetEqualization(All_RX, HELIOS_EQUALIZATION_DEFAULT, HELIOS_EQUALIZATION_DCGAIN_DEFAULT);
    SERDES.SetupEyeMeasure(All_RX, UTL_VOID, UTL_VOID);
    SERDES.ClearBitStreamCapture(All_RX);
    SERDES.ClearAnalogCapture(All_RX);


    // Connect and run all lanes and then stop all lanes 
    // So all the status registers are in a known state.
    PinML txPins ("port1_T3p"); // (All_TX);
    PinML rxPins ("port1_R3p"); // (All_RX);
    PinML pins(txPins+rxPins);
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    Core::Register &reg(hwc.getRegister());


    //std::vector<std::string> patList = {"ALL_ZERO","ALL_ONE","TOGGLE","K28_5","PRBS5","PRBS5_INV","PRBS7","PRBS7_INV","PRBS9","PRBS9_INV","PRBS11","PRBS11_INV","PRBS13","PRBS13_INV","PRBS15","PRBS15_INV"};
    std::vector<std::string> patList;
    std::vector<std::string> patList_min = {"K28_5"};
    std::vector<std::string> patList_ext = {"K28_5","PRBS7"};
    if ( IsExtendTest() ) patList = patList_ext;
    else patList = patList_min;

    std::stringstream ss;

    for (int i = 0; i < patList.size(); ++i) {
        // Common to TX and RX Sequence
        StringS patName(patList[i].c_str());
        ss << "patName=" << patName;

        UnsignedM2D failData;
        enum { BitSize32 = 32 };

        // Setup TX Sequence
        StringS txDsName("Tx_Dataset");
        StringS txInst("COUNT 64, RPT INF");
        DatasetStruct txDatasetStruct("Drive", "", patName, txInst); 
        SERDES.DefineDataset(txDsName, txPins, txDatasetStruct);
        StringS txSeqName("Tx_SEQ");
        SERDES.DefineSequence(txSeqName, txPins, SERDES_DISPARITY_NONE, BitSize32);
        SERDES.AddDataset(txSeqName, txDsName); 
        SERDES.EndSequence(txSeqName);

        // Setup RX Sequence
        StringS rxDsName("Rx_Dataset");
        StringS rxInst("TRACK OFF, COUNT 4096");
        DatasetStruct rxDataset("Compare", "", patName, rxInst); 
        SERDES.DefineDataset(rxDsName, rxPins, rxDataset);

        StringS rxSeqName("Rx_SEQ");
        SERDES.DefineSequence(rxSeqName, rxPins, SERDES_DISPARITY_NONE, BitSize32);
        SERDES.AddDataset(rxSeqName, rxDsName); 
        SERDES.EndSequence(rxSeqName);

        SERDES.Select(txSeqName);
        SERDES.Select(rxSeqName);
        Sites originalSites(ActiveSites);
        SITE firstSite = ActiveSites.Begin().GetValue();
        RunTime.SetActiveSites(firstSite);
        SERDES.Prepare();

        // EyeMeasure setup
        bool runEyeMeas(false);
        FloatM1D timeData(6, 0.45); // Time: A=45%, B=55%
        timeData.SetValue(1, 0.55);
        timeData.SetValue(2, 0.48);
        timeData.SetValue(3, 0.48);
        timeData.SetValue(4, 0.52);
        timeData.SetValue(5, 0.52);

        FloatM1D levelData(6, 0.0); // Level: A=0.0, B=0.0
        levelData.SetValue(2, 0.55);
        levelData.SetValue(3, -0.55);
        levelData.SetValue(4, 0.55);
        levelData.SetValue(5, -0.55);
        if (runEyeMeas) {
            SERDES.SetupEyeMeasure(rxPins, timeData, levelData);
        }

        // BitStream Capture setup
        bool runBitStream(false);
        UnsignedS bsc_numUI(512);
        if (runBitStream) {
            SERDES.SetupBitStreamCapture(rxPins, bsc_numUI);
            ss << ", BitStreamCapture: numUI=" << bsc_numUI;
        }

        // Analog Capture setup
        bool runAnalog(true);
        UnsignedS numUI(63);
        FloatS minVod(-0.55);
        FloatS maxVod(+0.55);
        UnsignedS uiOffset(2);
        if (runAnalog) {
            SERDES.SetupAnalogCapture(rxPins, numUI, minVod, maxVod, uiOffset);
            ss << ", AnalogCapture: numUI=" << numUI << ", minVod=" << minVod << ", maxVod=" << maxVod << ", offset=" << uiOffset << std::endl;
        }

        SERDES.Start(txSeqName, false);
        TMResultM txWaitStatus = SERDES.WaitForSequenceResult(txSeqName, TM_PASS);
        CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);
        if (RunTime.BreakpointActive("AfterStart"))
            RunTime.Breakpoint ("AfterStart", "Start txSeq");

        // ========= Handle LoadBoard inversions (old fingerboard) =========
        setupLbrdInvert(hwc, allPinsRsrc, false);

        SERDES.Start(rxSeqName, false);
        TMResultM rxWaitStatus = SERDES.WaitForSequenceResult(rxSeqName, TM_PASS);
        CHECK(TMResultM(TM_TIMEOUT) != rxWaitStatus); // Result reflects EyeMeasureTest which may not pass always for all points
        //if (RunTime.BreakpointActive("AfterStart"))
        //    RunTime.Breakpoint ("AfterStart", "Start rxSeq");

        SerdesStatusM1D expReadStatus(rxPins.GetNumPins(), SERDES_STATUS_NO_ERROR);
        SerdesStatusM1D rxReadStatus = SERDES.ReadStatus(rxPins, expReadStatus);
        if (!IsSim()) {
            //CHECK(CheckReadStatus (rxPins, rxReadStatus, expReadStatus));
        }

        SerdesAlarmsM1D expAlarms(pins.GetNumPins(), SERDES_ALARM_NONE);
        SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(pins);
        CHECK_EQUAL(expAlarms, tstAlarms);

        if (runAnalog) {
            int numPins = rxPins.GetNumPins();
            int numSamples = 4032;
            FloatM2D capData(numPins, numSamples, 0);
            FloatM2D expCapData(numPins, numSamples,  0);
            FloatM1D sampleInterval(numPins, 0.0);
            FloatM1D expSampleInterval(numPins, 0);
            SERDES.ReadAnalogCapture(rxPins, capData, sampleInterval, expCapData, expSampleInterval);
            ss << "Capture Data size=" << capData.GetSize(1) << std::endl;
            CHECK_EQUAL(numSamples, capData.GetSize(1));
            //PrintFloatM2D(rxPins, capData, "AnalogCaptureData", true);  
            //PrintFloatM1D(sampleInterval, expSampleInterval, "AnalogCaptureSampleInterval", true);  
            ss << std::endl;
        }
        ss << std::endl;

        if (RunTime.BreakpointActive("AfterTest"))
            RunTime.Breakpoint ("AfterTest", (const char*)patName);

        RunTime.SetActiveSites(originalSites);       
        SERDES.Stop(rxSeqName);
        SERDES.Stop(txSeqName);
        SERDES.DeleteAllWaveforms();
        SERDES.SetupEyeMeasure(rxPins, UTL_VOID, UTL_VOID);
        SERDES.ClearBitStreamCapture(rxPins);
        SERDES.ClearAnalogCapture(rxPins);

    } // patList
    DLOG.Text(ss.str().c_str());
    SERDES.Disconnect(AllPins, SERDES_DCL_TO_DUT);       
}

TEST(AnalogCaptureUser)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing AnalogCapture - User Pattern    " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_AnalogCaptureTest");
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
        
    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int largestSite(imaMod > 0 ? SITE_6 : SITE_3);
        CHECK(LoadedSites.GetLargestSite() == largestSite);
    }

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());

    PinML All_TX ("All_TX");
    PinML All_RX ("All_RX");
    PinML AllPins("AllPins");

    SERDES.Initialize(AllPins);
   
    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);

    SERDES.SetDriveMode(All_TX, SERDES_DRV_MODE_PAT);
    SERDES.SetVswing(All_TX, 0.8);
    SERDES.SetVod   (All_RX, HELIOS_VOD_DEFAULT);
    SERDES.SetEmphasis(All_TX, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    SERDES.SetEmphasis(All_TX, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    SERDES.SetEmphasis(All_TX, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
    SERDES.SetEqualization(All_RX, HELIOS_EQUALIZATION_DEFAULT, HELIOS_EQUALIZATION_DCGAIN_DEFAULT);
    SERDES.SetupEyeMeasure(All_RX, UTL_VOID, UTL_VOID);
    SERDES.ClearBitStreamCapture(All_RX);
    SERDES.ClearAnalogCapture(All_RX);

    // Connect and run all lanes and then stop all lanes 
    // So all the status registers are in a known state.
    PinML txPins ("port1_T3p"); // (All_TX);
    PinML rxPins ("port1_R3p"); // (All_RX);
    PinML pins(txPins+rxPins);
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    Core::Register &reg(hwc.getRegister());

    std::stringstream ss;

    // Common to TX and RX Sequence
    StringS patName("User");
    ss << "patName=" << patName;
    UnsignedM2D failData;
    StringS1D SymbolInstr (txPins.GetNumPins(), "");

    enum { BitSize32 = 32 };
    UnsignedS2D SymbolData(txPins.GetNumPins(), 4);

    SymbolData[0][0] = 0x01020304;
    SymbolData[0][1] = 0x0506070f;
    SymbolData[0][2] = 0xbbc549aa;
    SymbolData[0][3] = 0x0506070f;

    // Setup TX Sequence
    StringS txDsName("Tx_Dataset");
    StringS txInst("COUNT 64, RPT INF");
    DatasetStruct txDatasetStruct("Drive", "", "", txInst); 
    SERDES.DefineDataset(txDsName, txPins, txDatasetStruct, SymbolData, SymbolInstr);
    StringS txSeqName("Tx_SEQ");
    SERDES.DefineSequence(txSeqName, txPins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset(txSeqName, txDsName); 
    SERDES.EndSequence(txSeqName);

    // Setup RX Sequence
    StringS rxDsName("Rx_Dataset");
    StringS rxInst("TRACK OFF, COUNT 64");
    DatasetStruct rxDataset("Compare", "", "", rxInst); 
    SERDES.DefineDataset(rxDsName, rxPins, rxDataset, SymbolData, SymbolInstr);
    StringS rxSeqName("Rx_SEQ");
    SERDES.DefineSequence(rxSeqName, rxPins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset(rxSeqName, rxDsName); 
    SERDES.EndSequence(rxSeqName);

    SERDES.Select(txSeqName);
    SERDES.Select(rxSeqName);
    Sites originalSites(ActiveSites);
    SITE firstSite = ActiveSites.Begin().GetValue();
    RunTime.SetActiveSites(firstSite);
    SERDES.Prepare();

    // EyeMeasure setup
    bool runEyeMeas(false);
    FloatM1D timeData(6, 0.45); // Time: A=45%, B=55%
    timeData.SetValue(1, 0.55);
    timeData.SetValue(2, 0.48);
    timeData.SetValue(3, 0.48);
    timeData.SetValue(4, 0.52);
    timeData.SetValue(5, 0.52);
    FloatM1D levelData(6, 0.0); // Level: A=0.0, B=0.0
    levelData.SetValue(2, 0.55);
    levelData.SetValue(3, -0.55);
    levelData.SetValue(4, 0.55);
    levelData.SetValue(5, -0.55);
    if (runEyeMeas) {
        SERDES.SetupEyeMeasure(rxPins, timeData, levelData);
    }

    // BitStream Capture setup
    bool runBitStream(false);
    UnsignedS bsc_numUI(512);
    if (runBitStream) {
        SERDES.SetupBitStreamCapture(rxPins, bsc_numUI);
        ss << ", BitStreamCapture: numUI=" << bsc_numUI;
    }

    // Analog Capture setup
    bool runAnalog(true);
    UnsignedS numUI(33);
    FloatS minVod(-0.55);
    FloatS maxVod(+0.55);
    UnsignedS uiOffset(0);
    if (runAnalog) { // AnalogCapture setup
        SERDES.SetupAnalogCapture(rxPins, numUI, minVod, maxVod, uiOffset);
        ss << ", numUI=" << numUI << ", minVod=" << minVod << ", maxVod=" << maxVod << ", offset=" << uiOffset << std::endl;
    }

    SERDES.Start(txSeqName, false);
    TMResultM txWaitStatus = SERDES.WaitForSequenceResult(txSeqName, TM_PASS);
    CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);
    if (RunTime.BreakpointActive("AfterStart"))
        RunTime.Breakpoint ("AfterStart", "Start txSeq");

    // ========= Handle LoadBoard inversions (old fingerboard) =========
    setupLbrdInvert(hwc, allPinsRsrc, false);

    SERDES.Start(rxSeqName, false);
    TMResultM rxWaitStatus = SERDES.WaitForSequenceResult(rxSeqName, TM_PASS);
    CHECK(TMResultM(TM_TIMEOUT) != rxWaitStatus); // Result reflects EyeMeasureTest which may not pass always for all points
//    if (RunTime.BreakpointActive("AfterStart"))
//        RunTime.Breakpoint ("AfterStart", "Start rxSeq");

    SerdesStatusM1D expReadStatus(rxPins.GetNumPins(), SERDES_STATUS_NO_ERROR);
    SerdesStatusM1D rxReadStatus = SERDES.ReadStatus(rxPins, expReadStatus);
    if (!IsSim()) {
        //CHECK(CheckReadStatus (rxPins, rxReadStatus, expReadStatus));
    }

    SerdesAlarmsM1D expAlarms(pins.GetNumPins(), SERDES_ALARM_NONE);
    SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(pins);
    CHECK_EQUAL(expAlarms, tstAlarms);

    if (runAnalog) {
        int numPins = rxPins.GetNumPins();
        int numSamples = 2112;  // 2112/33  = 64
        FloatM2D capData(numPins, numSamples, 0);
        FloatM2D expCapData(numPins, numSamples,  0);
        FloatM1D sampleInterval(numPins, 0);
        FloatM1D expSampleInterval(numPins, 0);
        SERDES.ReadAnalogCapture(rxPins, capData, sampleInterval, expCapData, expSampleInterval);
        ss << "Capture Data size=" << capData.GetSize(1) << std::endl;
        CHECK_EQUAL(numSamples, capData.GetSize(1));
        //PrintFloatM2D(rxPins, capData, "AnalogCaptureData", true);  
        //PrintFloatM1D(sampleInterval, expSampleInterval, "AnalogCaptureSampleInterval", true);  
        ss << std::endl;
    }
    ss << std::endl;
    DLOG.Text(ss.str().c_str());

    if (RunTime.BreakpointActive("AfterTest"))
        RunTime.Breakpoint ("AfterTest", "User");

    RunTime.SetActiveSites(originalSites);
        
    SERDES.Stop(rxSeqName);
    SERDES.Stop(txSeqName);
    SERDES.DeleteAllWaveforms();
    SERDES.SetupEyeMeasure(rxPins, UTL_VOID, UTL_VOID);
    SERDES.ClearBitStreamCapture(rxPins);
    SERDES.ClearAnalogCapture(rxPins);
    SERDES.Disconnect(AllPins, SERDES_DCL_TO_DUT);
        
}


struct FixtureCalStruct {
    double fixtureCalValue;     // holds the average of the user supplied TX-P and TX-N trace properation delays
    double fixtureCalOffset;    // holds the offset between fixtureCalValue and the maximum lane
    double userDelayOffset;     // holds the value used by SERDES.SetDriveOffset API
    int regFine;                // holds the readback value of the fine delay register
    int regCoarse;              // holds the readback value of the coarse delay register
    double regFineValue;        // holds the readback value of the fine delay register in seconds
    double regCoarseValue;      // holds the readback value of the coarse delay register in seconds

    FixtureCalStruct ( double fixture_cal_value ) { 
        fixtureCalValue   = fixture_cal_value;
        fixtureCalOffset  = -1.0;
        userDelayOffset   = -1.0;
        regFine           = -1;
        regCoarse         = -1;
        regFineValue      = -1.0;
        regCoarseValue    = -1.0;
    }
};

TEST(FixtureCalibration)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Fixture Calibration                     " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_FixtureCalibration");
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

    // The approach on this unit-test is to read the user calibration values from the adapterboard, using
    // object-acces. From those numbers determine the lane offset in reference to the max lane.
    // From that value calculate the coarse delay value and fine delay and convert them to time.
    // Compare that time value to the coarse & fine delay FW registers.

    bool status = true;
    Loadboard* lb = (Loadboard *)TR_FindSymbol("FixtureCalAdapt", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("FixtureCalAdapt") );
    }
    UnitTestSetupObjects setup_object ("PSetup3", "BasicSerdesTests");
    CHECK(setup_object.Valid());
    PinML txpins = "All_TX";

    // Execute fixture calibration via the SERDES API
    StringS CalibrationFile ("HSI2xFunctionalEUT");
    BoolS LoadFromFile (false);
    TMResultM resultM = SERDES.CalibrateFixture(txpins, CalibrationFile, LoadFromFile);
    CHECK(resultM == TM_PASS);

    // ----------------------------------------------------------------------
    // Obtain the RTD values from the selected adapterboard.
    // ----------------------------------------------------------------------
    Core::SitelessHwResource lanes;
    std::map<Core::SitelessHwResource, FixtureCalStruct> fixtureCalInfo; // indexed by "lane" resource, contains the averaged RTD values of P and N
    Adapterboard adapt ("FixtureCalAdapt");
    if (adapt.Valid()) {
        utl_IPinML ipins = UTL_GetInternalPinML(txpins);
        FloatML pinRTDs = adapt.GetCalibrationRTD (txpins);
        for (int ii=0; ii<txpins.GetNumPins(); ii++) {
            SiteIter siteIter = ActiveSites.Begin();
            for (siteIter.Begin(); !siteIter.End(); ++siteIter) {
                const utl_PinSRec& pinSrec = ipins.GetFilteredPinRec(siteIter.GetValue(), ii);
                if (pinSrec.Valid()) {
                    SV3DResourceConverter lane (pinSrec.GetTesterBusResourceItem());
                    lanes |= lane;
                    std::map <Core::SitelessHwResource, FixtureCalStruct>::iterator fixtureCalInfoIter = fixtureCalInfo.find(lane.getFirstResourceItem());
                    if (fixtureCalInfoIter == fixtureCalInfo.end()) {
                        FixtureCalStruct info ((double)(pinRTDs[ii][*siteIter]));
                        fixtureCalInfo.insert (std::pair<Core::Resource, FixtureCalStruct>(lane.getFirstResourceItem(), info));
                    }
                    else
                        fixtureCalInfoIter->second.fixtureCalValue = (fixtureCalInfoIter->second.fixtureCalValue + (double)(pinRTDs[ii][*siteIter])) / 2.0;
                }
            }
        }
    }

    // ----------------------------------------------------------------------
    // Figure out the max delay pin and calc each pin's offset to the max pin
    // ----------------------------------------------------------------------
    double max = 0.0;
    int maxRsrc = -1;
    for(std::map <Core::SitelessHwResource, FixtureCalStruct>::const_iterator fixtureCalInfoIter = fixtureCalInfo.begin(); fixtureCalInfoIter != fixtureCalInfo.end(); ++fixtureCalInfoIter)
        if (fixtureCalInfoIter->second.fixtureCalValue > max) {
            max = fixtureCalInfoIter->second.fixtureCalValue;
            maxRsrc = fixtureCalInfoIter->first.getFirstResourceItem().getRsrcNum();
        }

    // ----------------------------------------------------------------------
    // Determine the fixture-cal-offset based on the fixture-cal-value and the max lane
    // ----------------------------------------------------------------------
    for(std::map <Core::SitelessHwResource, FixtureCalStruct>::iterator fixtureCalInfoIter = fixtureCalInfo.begin(); fixtureCalInfoIter != fixtureCalInfo.end(); ++fixtureCalInfoIter)
        fixtureCalInfoIter->second.fixtureCalOffset = max - fixtureCalInfoIter->second.fixtureCalValue;

    // ----------------------------------------------------------------------
    // Setup some arbitrary delay values to ensure fixture cal and 
    // SetDriveOffset work properly together
    // ----------------------------------------------------------------------
    FloatM1D driveDelay (txpins.GetNumPins(), 0.0);
    FloatM laneValue1 (0.0);
    FloatM laneValue2 (0.0);
    int ii = 1;
    SiteIter siteIter = ActiveSites.Begin();
    for (siteIter.Begin(); !siteIter.End(); ++siteIter) {
        laneValue1[*siteIter] = 432e-12 * ii++;
        laneValue2[*siteIter] = 789e-12 * ii++;
    }

    for (int ii=0; ii<txpins.GetNumPins(); ++ii) {
        if ((txpins[ii].GetName() == StringS("port1_T3p")) || (txpins[ii].GetName() == StringS("port1_T3n")))
            driveDelay.SetValue(ii, laneValue1);
        if ((txpins[ii].GetName() == StringS("port2_T1p")) || (txpins[ii].GetName() == StringS("port2_T1n")))
            driveDelay.SetValue(ii, laneValue2);
    }

    utl_IPinML ipins = UTL_GetInternalPinML(txpins);
    for (int ii=0; ii<txpins.GetNumPins(); ++ii) {
        siteIter = ActiveSites.Begin();
        for (siteIter.Begin(); !siteIter.End(); ++siteIter) {
            const utl_PinSRec& pinSrec = ipins.GetFilteredPinRec(siteIter.GetValue(), ii);
            if (pinSrec.Valid()) {
                SV3DResourceConverter lane (pinSrec.GetTesterBusResourceItem());
                std::map <Core::SitelessHwResource, FixtureCalStruct>::iterator fixtureCalInfoIter = fixtureCalInfo.find(lane.getFirstResourceItem());
                if (fixtureCalInfoIter != fixtureCalInfo.end()) {
                    fixtureCalInfoIter->second.userDelayOffset = driveDelay[ii][*siteIter];
                }
            }
        }
    }

    // ----------------------------------------------------------------------
    // The drive offset values vary depending on data rates.
    // The following code picks several data-rates and checks the SV3D delay registers 
    // ----------------------------------------------------------------------
    Search data_rate_search;
    Axis data_rate_axis = Axis::Find("Axis_DataRate_2");
    CHECK(data_rate_axis.Valid());
    data_rate_search.SetAxis (data_rate_axis);

    const int numDataRates = 4;
    int dataRates [numDataRates] = { 500, 501, 1601, 12800 };

    for (int ii = 0; ii < numDataRates; ++ii) {
        data_rate_search.ExecuteStep (dataRates[ii]);      // set the new data rate using the search object
        SERDES.SetDriveOffset(txpins, driveDelay);         // causes the back-end of commit-data-rate to occur and sets delay values on different resources

        if (ii==0)
            continue; // ignore the first data-rate out of the set. this is to ensure a data-rate change occurred; and that this test is not depended upon a previous test using the same data rate.

        Core::Resource txRsrc(UTL_GetInternalPinML(txpins).GetFilteredTesterBusResource());
        CHECK(!txRsrc.empty());
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        SV3DResourceConverter lanes(txRsrc);

        // loop through the TxGroups and obtain the fine delay from the TX_FIN_DELAY register
        for(Helios::TxGroupLaneIter txLaneIter(lanes); !txLaneIter.atEnd(); ++txLaneIter) {
            reg.setResource((*txLaneIter).getFirstResourceItem());
            int regval = reg.read(HELIOS::SV3D::TX_FIN_DELAY);
            double val  = (regval - (-300000)) * 1e-15;

            Core::SitelessHwResource grpLanes;
            txLaneIter.getGroupRsrc(grpLanes);

            for(Core::RsrcItemIter rIter(grpLanes); !rIter.atEnd(); ++rIter) { // iterate through the group of upto 4 lanes
                std::map <Core::SitelessHwResource, FixtureCalStruct>::iterator fixtureCalInfoIter = fixtureCalInfo.find (rIter.getRsrcId());
                if (fixtureCalInfoIter != fixtureCalInfo.end()) {
                    fixtureCalInfoIter->second.regFine = regval;
                    fixtureCalInfoIter->second.regFineValue = val;
                }
            }
        }

        double decimationLSB = getDecimationLSB (dataRates[ii] * 1e6);
        std::cout << "FixtureCal Check - data-rate: " << Cosmos::RealValue((dataRates[ii] * 1e6), "bps") << ", ui: " << Cosmos::SecondsValue(1/(dataRates[ii] * 1e6));
        std::cout << ", decimation lsb: " << Cosmos::SecondsValue(decimationLSB);
        std::cout << ", max fixture calibration value: " << Cosmos::SecondsValue(max);
        std::cout << ", max fixture lane: " << maxRsrc << " (index " << ii << ")" << std::endl;

        // loop through resources and read the coarse delay
        for(std::map <Core::SitelessHwResource, FixtureCalStruct>::iterator fixtureCalInfoIter = fixtureCalInfo.begin(); fixtureCalInfoIter != fixtureCalInfo.end(); ++fixtureCalInfoIter) {
            reg.setResource (fixtureCalInfoIter->first);
            int regval = reg.read(HELIOS::SV3D::TX_CRS_DELAY);
            double val = (768 - regval) * decimationLSB;

            fixtureCalInfoIter->second.regCoarse      = regval;
            fixtureCalInfoIter->second.regCoarseValue = val;
        }

        for(std::map <Core::SitelessHwResource, FixtureCalStruct>::const_iterator fixtureCalInfoIter = fixtureCalInfo.begin(); fixtureCalInfoIter != fixtureCalInfo.end(); ++fixtureCalInfoIter) {
            
            double usrDly  = fixtureCalInfoIter->second.fixtureCalOffset + fixtureCalInfoIter->second.userDelayOffset;  // user delay (whether via fixture cal or SetDriveOffset)
            double regDly  = fixtureCalInfoIter->second.regCoarseValue   + fixtureCalInfoIter->second.regFineValue;     // register delay (coarse and fine)
            double delta   = usrDly - regDly;
            double margin  = decimationLSB * 1.25;

            if (abs(delta) > margin) {
                std::cout <<  " *** Error *** Lane: " << fixtureCalInfoIter->first.getFirstResourceItem().getRsrcNum();
                std::cout <<  "  usrDly: "            << Cosmos::SecondsValue ( usrDly                                       );
                std::cout <<  ", regDly: "            << Cosmos::SecondsValue ( regDly                                       );
                std::cout <<  ", delta: "             << Cosmos::SecondsValue ( delta                                        );
                std::cout <<  ", margin: "            << Cosmos::SecondsValue ( margin                                       );
                std::cout <<  "      (fixCal: "       << Cosmos::SecondsValue ( fixtureCalInfoIter->second.fixtureCalValue   );
                std::cout <<  ", fixOff: "            << Cosmos::SecondsValue ( fixtureCalInfoIter->second.fixtureCalOffset  );
                std::cout <<  ", drvDly: "            << Cosmos::SecondsValue ( fixtureCalInfoIter->second.userDelayOffset   );
                std::cout <<  ")      (regCrs: "      <<                        fixtureCalInfoIter->second.regCoarse         ;
                std::cout <<  ", regFin: "            <<                        fixtureCalInfoIter->second.regFine            ;
                std::cout <<  ", regCrsVal: "         << Cosmos::SecondsValue ( fixtureCalInfoIter->second.regCoarseValue    );
                std::cout <<  ", regFinVal: "         << Cosmos::SecondsValue ( fixtureCalInfoIter->second.regFineValue      );
                std::cout <<  ")"                     << std::endl;
                status = false;
            }
        }

        bool debugPrint = false;
        if (debugPrint == true) {
            for(std::map <Core::SitelessHwResource, FixtureCalStruct>::const_iterator fixtureCalInfoIter = fixtureCalInfo.begin(); fixtureCalInfoIter != fixtureCalInfo.end(); ++fixtureCalInfoIter) {

                double usrDly  = fixtureCalInfoIter->second.fixtureCalOffset + fixtureCalInfoIter->second.userDelayOffset;  // user delay (whether via fixture cal or SetDriveOffset)
                double regDly  = fixtureCalInfoIter->second.regCoarseValue   + fixtureCalInfoIter->second.regFineValue;     // register delay (coarse and fine)
                double delta   = usrDly - regDly;
                double margin  = decimationLSB * 1.25;

                std::cout <<  "  Lane: "              << fixtureCalInfoIter->first.getFirstResourceItem().getRsrcNum();
                std::cout <<  "  usrDly: "            << Cosmos::SecondsValue ( usrDly                                       );
                std::cout <<  ", regDly: "            << Cosmos::SecondsValue ( regDly                                       );
                std::cout <<  ", delta: "             << Cosmos::SecondsValue ( delta                                        );
                std::cout <<  ", margin: "            << Cosmos::SecondsValue ( margin                                       );
                std::cout <<  "      (fixCal: "       << Cosmos::SecondsValue ( fixtureCalInfoIter->second.fixtureCalValue   );
                std::cout <<  ", fixOff: "            << Cosmos::SecondsValue ( fixtureCalInfoIter->second.fixtureCalOffset  );
                std::cout <<  ", drvDly: "            << Cosmos::SecondsValue ( fixtureCalInfoIter->second.userDelayOffset   );
                std::cout <<  ")      (regCrs: "      <<                        fixtureCalInfoIter->second.regCoarse         ;
                std::cout <<  ", regFin: "            <<                        fixtureCalInfoIter->second.regFine            ;
                std::cout <<  ", regCrsVal: "         << Cosmos::SecondsValue ( fixtureCalInfoIter->second.regCoarseValue    );
                std::cout <<  ", regFinVal: "         << Cosmos::SecondsValue ( fixtureCalInfoIter->second.regFineValue      );
                std::cout <<  ")"                     << std::endl;
            }
            std::cout << std::endl;
        }
    }
    data_rate_search.Restore(false);
    CHECK (status == true);
}


// In unit test environment, END_OF_TEST event is not called between multiple executions of the test, this leaves
// certain objects and setups uncleared. This test is added to avoid that.
TEST(FinalCleanup)
{
    std::cout              << "\nFinal Cleanup            " << std::endl;
    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_rx24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK(LoadedSites.GetLargestSite() >= SITE_1);
    }
    PinML All_TX("All_TX");
    PinML All_RX("All_RX");
}
