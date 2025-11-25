//-----------------------------------------------------------------------------
// HSI2xFunctionalEUTLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the Helios drivers.
// Requires a uno file with Two multilane ports, port1 and port2.
//  Multi-site is used to expand the pins utilized. 
//
//  Test utilizes PinGroups: 
//     port1_TX, port1_TXp, port1_TXn, port1_RXp, port1_RXn
//     port2_TX, port2_TXp, port2_TXn, port2_RXp, port2_RXn
//     All_TX, All_TXp, All_TXn, All_RX, All_RXp, All_RXn, All_port1, All_port2a24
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
#include "support_lib/helios_sv3/helios.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"
#include "support_lib/helios_sv3/manageUserData.h" // To get access to built-in Prbs dataGenerator.
#include "hsi2x_driver.h"
#include "hsi2x_properties.h"

#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "config/phx_hsi1x/HeliosGlobals.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "instrument_generic/generic/Instrument.h"
#include <iomanip>
#include "UTL_ModelInterface.h"

// For registers.
#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"

#define ENABLE_ExtValidation          1
#define ENABLE_CheckResources         1
#define ENABLE_OnLoad                 1
#define ENABLE_HWRegAccess            1
#define ENABLE_DoBasicPrbsTest        1
#define ENABLE_ConnectStates          1
#define ENABLE_PinModes               1
#define ENABLE_JitterPinMode          1
#define ENABLE_JitterAPIs             1
#define ENABLE_JitterGroupsNegTest    1
#define ENABLE_DriveOffset            1
#define ENABLE_Levels                 1
#define ENABLE_LevelsObject           1
#define ENABLE_Vswing                 1
#define ENABLE_Vcom                   1
#define ENABLE_Emphasis               1
#define ENABLE_Equalization           1
#define ENABLE_Vod                    1
#define ENABLE_Waveform               1
#define ENABLE_Dataset                1
#define ENABLE_Wavelet                1
#define ENABLE_Sequence               1
#define ENABLE_EyeMeasure             1
#define ENABLE_BitStreamCapture       1
#define ENABLE_AnalogCapture          1
#define ENABLE_UserPat20Test          1
#define ENABLE_UserPat20Test1         1
#define ENABLE_UserPat20Test2         1
#define ENABLE_MultiSegTxPatTest1     1
#define ENABLE_PrbsSeqExpand          1
#define ENABLE_DataRate               1
#define ENABLE_InitializeDefaults     1
#define ENABLE_ReadStatus             1
#define ENABLE_Timeout                1
#define ENABLE_Triggers               1
#define ENABLE_DUTTriggers            1
#define ENABLE_PinTypeNegTest         1
#define ENABLE_MinMaxConstraitTest    1
#define ENABLE_FanOutTest             1
#define ENABLE_TXOnlyPinsTest         1
#define ENABLE_RXOnlyPinsTest         1
#define ENABLE_FixtureCalibration     1
#define ENABLE_SetInstrumentMode      1
#define ENABLE_MixedSerdesInstruments 1

using namespace LTXC;
using namespace LTXC::Helios;
using namespace LTXC::PHX_HSI2x::SEG1::HS2;

using Helios::SV3DResourceConverter;

bool isEUT = false;  // TestHeliosEUT.cpp set true because standalone EUT not supporting user defined constraint

IntS1D          Max_ivalue, Min_ivalue;
UnsignedS1D     Max_uvalue, Min_uvalue;
FloatS1D        Max_fvalue, Min_fvalue;

namespace {
    ////////////////////////////////////////////////////////////////////////////////
    //
    void dprintf(const char* format, ...)
    {
        va_list arglist;
        va_start(arglist, format);
        vprintf(format, arglist);
        va_end(arglist);
    }
    
    ////////////////////////////////////////////////////////////////////////////////
    //
    const char* passFail[] = { "*F*", " P " };
    
    inline unsigned int encodeDAC(double dac_value, double dac_lsb) {
        return (round(dac_value / dac_lsb));
    }
    ////////////////////////////////////////////////////////////////////////////////
    //
    string resourceName(PinM pin, SITE siteNo)
    {
        return (const char*) UTL_GetInternalPinML(pin).GetPinRec(siteNo, 0).GetResourceName();
    }

    ////////////////////////////////////////////////////////////////////////////////
    //
    uint32_t pinColumnWidthMax(PinML pins)
    {
        uint32_t szMax = 4;
        uint32_t sz;
        uint32_t numPins = pins.GetNumPins();
        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            sz = strlen((const char*) pins[pinNo].GetName());
            szMax = max(szMax, sz);
        }
        return szMax + 1;
    }
    
    ////////////////////////////////////////////////////////////////////////////////
    //
    uint32_t resourceColumnWidthMax(PinML pins, Sites sites = LoadedSites)
    {
        uint32_t szMax = 9;
        uint32_t numPins = pins.GetNumPins();
        for (SiteIter siteItr = LoadedSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
            {
    
                uint32_t sz = (uint32_t) resourceName(pins[pinNo], siteNo).size();
                szMax = max(szMax, sz);
            }
        }
        return szMax + 1;
    }
    

    unsigned int regRead(Core::HWContext &hwc, PinML &pins, unsigned int regAddr) {
        utl_IPinML ipins( UTL_GetInternalPinML(pins));
        SV3DResourceConverter lanes(ipins.GetFilteredTesterBusResource());
        Core::SegmentRsrcIter laneItr(lanes);
        if (laneItr.atEnd())
            return 0; // nothing to read defaults to 0.

        Core::Register &reg(hwc.getRegister());
        reg.setResource(laneItr.getFirstResourceItem());
        return reg.read(regAddr);
    }
    ////////////////////////////////////////////////////////////////////////////////
    //
    bool checkRegister(PinML pinML, const char* regName, uint32_t regNo, uint32_t mask, uint32_t offset, UnsignedM1D expectedValues)
    {
        bool result = true;
        bool printHeader = true;
    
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
 //                   if (!pass) 
                    {
                        uint32_t pinColumnWidth = pinColumnWidthMax(pinML);
                        uint32_t resourceColumnWidth = resourceColumnWidthMax(pinML);
                        uint32_t registerColumnWidth = max((uint32_t) 10, (uint32_t) strlen(regName));
    
                        if (printHeader)
                        {
                            dprintf("Check register:\n");
                            dprintf("    %-*s%5s %-*s %-*s  %10s %6s %10s %10s %5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", registerColumnWidth, "register", "mask", "shift", "actual", "expected", "P/F");
                            dprintf("    %-*s%5s %-*s %-*s  %10s %6s %10s %10s %5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", registerColumnWidth, "--------", "----", "-----", "------", "--------", "---");
    
                            printHeader = false;
                        }
                        dprintf("    %-*s%5d %-*s %-*s  0x%08x %6d 0x%08x 0x%08x %5s\n",
                                pinColumnWidth, (const char*) pinSrec.GetPinName(),
                                siteNo,
                                resourceColumnWidth, (const char*) pinSrec.GetResourceName(),
                                registerColumnWidth, regName,
                                mask,
                                offset, value, expectedValue, passFail[pass]);
                    }
                    result &= pass;
                }
    
            }
        }
        return result;
    }
    
    ////////////////////////////////////////////////////////////////////////////////
    //
    bool checkRegister(PinML pinML, const char* regName, uint32_t regNo, uint32_t mask, uint32_t offset, uint32_t expected)
    {
        return checkRegister(pinML, regName, regNo, mask, offset, UnsignedM1D(pinML.GetNumPins(), expected));
    }
}


static bool checkEqualRdArr(const int val, const Core::SitelessHwResource &lanes, const Cosmos::ConstArrayOfInt &arr) 
{
    for(Core::RsrcItemIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
        int i((laneItr.getInstrRelativeId() - Helios::MAX_DUTCHANNELS_PER_BOARD) % arr.size());
        if (val != arr[i]) return false;
    }
    return true;
}

static bool checkEqualRdArr(int *expArr, const Core::SitelessHwResource &lanes, int *arr, int sz) 
{
    for(Core::RsrcItemIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
        int i((laneItr.getInstrRelativeId() - Helios::MAX_DUTCHANNELS_PER_BOARD) % sz);
        if (expArr[i] != arr[i]) return false;
    }
    return true;
}


//-----------------------------------------------------------------------------
#if ENABLE_CheckResources
TEST(Check_Resources)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Check Resources Test                    " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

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

            std::cout <<"  " <<std::setw(20)<< rsrcName
                      <<"  Slot=" << std::setw(2) << slot
                      <<", Lane=" << std::setw(2) << lane
                      <<", Instance=" << std::setw(3) <<instance
                      <<", InstrRelId="<< std::setw(3) << pinSRec.GetTesterBusResourceItem().getInstrRelativeId()
                      <<", Pgid=" << std::setw(5) << pinSRec.GetPgid()
                      <<", HwType="<< std::setw(2) << pinSRec.GetHardwareType()
                      <<", PinName="  << pinSRec.GetPinName()
                      <<", TesterBus:RItem="  << rItem.getName()
                      <<", TesterBus:Rsrc= "<< tbusRsrc;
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
#endif



#if ENABLE_ExtValidation
TEST(EnableExtendedValidation)
{
    // Note that this must be the very first thing we do, otherwise
    // once used, the pins will no pick up the validation HW types,
    // because their dirty flags will be cleared.
    
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Enabling the extended validation        " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;
    
    int tx(UTL_RESOURCE_MANAGER::instance()->GetHardwareType (Helios::UTL_HWTYPE_HSI2x_TX));
    int rx(UTL_RESOURCE_MANAGER::instance()->GetHardwareType (Helios::UTL_HWTYPE_HSI2x_RX));
    UTL_AddValidationTypes ("All_TX", &tx, 1);  
    UTL_AddValidationTypes ("All_RX", &rx, 1);  

    UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("serdes")->
    GetPropertyManager()->SetExtendedValidation(true);
}
#endif

//-----------------------------------------------------------------------------
// TESTS
//-----------------------------------------------------------------------------
namespace { // OnLoad functions
    static void CheckDefaultValues(const PinML &pins, const PinML &txpins, const PinML &rxpins)
    {
        IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

        CHECK_EQUAL(SERDES_STATUS_HOME_KEEP_ALIVE, SERDES.ReadStatus(txpins, UTL_VOID)); 
        CHECK_EQUAL(SERDES_STATUS_IDLE, SERDES.ReadStatus(rxpins, UTL_VOID)); 

        CHECK_EQUAL(HELIOS_VSWING_DEFAULT, SERDES.GetVswing(pins));
        CHECK_EQUAL(HELIOS_VCOM_DEFAULT, SERDES.GetVcom(pins));
        CHECK_EQUAL(HELIOS_VOD_DEFAULT, SERDES.GetVod(pins));

        CHECK_EQUAL(HELIOS_EMPHASIS_DEFAULT, SERDES.GetEmphasis(pins)); 
        CHECK_EQUAL(HELIOS_EMPHASIS_DEFAULT, SERDES.GetEmphasis(pins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP))); 
        CHECK_EQUAL(HELIOS_EMPHASIS_POST_TAP1_DEFAULT, SERDES.GetEmphasis(pins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1))); 
        CHECK_EQUAL(HELIOS_EMPHASIS_POST_TAP2_DEFAULT, SERDES.GetEmphasis(pins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2)));

        CHECK_EQUAL(HELIOS_EQUALIZATION_DEFAULT, SERDES.GetEqualization(pins));   
        FloatM1D eqDCGain;  
        CHECK_EQUAL(HELIOS_EQUALIZATION_DEFAULT, SERDES.GetEqualization(pins, eqDCGain));   
        CHECK_EQUAL(HELIOS_EQUALIZATION_DCGAIN_DEFAULT, eqDCGain);   

        CHECK_EQUAL(SERDES_JT_MODE_OFF, SERDES.GetJitterMode(pins)); 
        CHECK_EQUAL(HELIOS_JITTER_AMP_DEFAULT, SERDES.GetJitterAmplitude(pins)); 
        CHECK_EQUAL(HELIOS_JITTER_FREQ_DEFAULT, SERDES.GetJitterFrequency(pins)); 
        CHECK_EQUAL(HELIOS_RAND_JITTER_DEFAULT, SERDES.GetRandomJitterAmplitude(pins)); 

        CHECK_EQUAL(CONNECT_OFF, SERDES.GetConnectState(pins, SerdesConnectPathS(SERDES_DCL_TO_DUT)));        
        CHECK_EQUAL(SERDES_DRV_MODE_PAT, SERDES.GetDriveMode(pins)); 
        CHECK_EQUAL(SERDES_COM_MODE_OFF, SERDES.GetCommonMode(pins)); 
        CHECK_EQUAL(SERDES_CMP_MODE_PATTERN, SERDES.GetCompareMode(pins)); 
       	StringM1D instrMode(txpins.GetNumPins(),"HSI2:EXT_PIN:DIFF");
       	std::cout << SERDES.GetInstrumentMode(txpins, "HSI2:EXT_PIN") << std::endl;
        CHECK_EQUAL(instrMode, SERDES.GetInstrumentMode(txpins, "HSI2:EXT_PIN"));
    }
} // Onload functions

#if ENABLE_OnLoad
TEST(OnLoadTest)
{
    // This MUST be the first test executed for HSI1X.
    // It's to check the Status Register reads right after program Load before any driver calls to HSI1x

    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing OnLoad settings                 " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    static bool runOnce (false);
    if (runOnce == true) return;

    runOnce = true;

    PinML pins = "AllPins";
    PinML rxpins = "All_RX";
    PinML txpins = "All_TX";

    CHECK(pins.Valid());
    CHECK(txpins.Valid());
    CHECK(rxpins.Valid());

    // verify Default values
    CheckDefaultValues(pins, txpins, rxpins);

    // Use a for loop to run this 2 times.
    // At the end of first run, call SERDES.Initialze();
    // At the end of second time call HSI2x_DRIVER::ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD)
    // to verify both sw paths work.

    int numLoops = 1;
    for (int idx = 0; idx < numLoops; ++idx) 
    {
        // Use SERDES Set APIs to set some value for each API.
        // Then Use SERDES Get APIs to verify the readback value is the same.

        // change Default values
        {
            PinML txPinGroup1("port1_T2p + port2_T1p");
            CHECK(txPinGroup1.Valid());
            PinML rxPinGroup1("port1_R2p + port2_R1p");
            CHECK(rxPinGroup1.Valid());
   
            SERDES.SetVswing(txPinGroup1, 0.2);
            CHECK_EQUAL(0.2, SERDES.GetVswing(txPinGroup1));

            SERDES.SetVcom(txPinGroup1, 0.4);
            CHECK_EQUAL(0.4, SERDES.GetVcom(txPinGroup1));

            SERDES.SetVod(rxPinGroup1, 0.33);
            CHECK_EQUAL(0.33, SERDES.GetVod(rxPinGroup1));

            SERDES.SetEmphasis(txPinGroup1, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), 0.555);
            CHECK_EQUAL(0.555, SERDES.GetEmphasis(txPinGroup1, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP))); 

            SERDES.SetEmphasis(txPinGroup1, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), -0.625);
            CHECK_EQUAL(-0.625, SERDES.GetEmphasis(txPinGroup1, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1))); 

            SERDES.SetEmphasis(txPinGroup1, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), 0.75);
            CHECK_EQUAL(0.75, SERDES.GetEmphasis(txPinGroup1, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2)));

            SERDES.SetEqualization(rxPinGroup1, 0.25, 1.35);
            FloatM1D eqDCGain;  
            CHECK_EQUAL(0.25, SERDES.GetEqualization(rxPinGroup1, eqDCGain));   
            CHECK_EQUAL(1.35, eqDCGain);   

            SERDES.SetJitterMode(txPinGroup1, SERDES_JT_MODE_ON);
            CHECK_EQUAL(SERDES_JT_MODE_ON, SERDES.GetJitterMode(txPinGroup1)); 

            SERDES.SetJitterAmplitude(txPinGroup1, 0.7);
            CHECK_EQUAL(0.7, SERDES.GetJitterAmplitude(txPinGroup1));

            SERDES.SetJitterFrequency(txPinGroup1, 2000.0e3);
            CHECK_EQUAL(2000.0e3, SERDES.GetJitterFrequency(txPinGroup1));

            SERDES.SetRandomJitterAmplitude(txPinGroup1, 0.5);
            CHECK_EQUAL(0.5, SERDES.GetRandomJitterAmplitude(txPinGroup1));

            SERDES.Connect(txPinGroup1, SerdesConnectPathS(SERDES_DCL_TO_DUT));
            CHECK_EQUAL(CONNECT_ON, SERDES.GetConnectState(txPinGroup1, SerdesConnectPathS(SERDES_DCL_TO_DUT)));        

            SERDES.SetDriveMode(txPinGroup1, SERDES_DRV_MODE_HIGH);
            CHECK_EQUAL(SERDES_DRV_MODE_HIGH, SERDES.GetDriveMode(txPinGroup1)); 

            SERDES.SetCommonMode(txPinGroup1, SERDES_COM_MODE_ON);
            CHECK_EQUAL(SERDES_COM_MODE_ON, SERDES.GetCommonMode(txPinGroup1)); 

            SERDES.SetCompareMode(rxPinGroup1, SERDES_CMP_MODE_OFF);
            CHECK_EQUAL(SERDES_CMP_MODE_OFF, SERDES.GetCompareMode(rxPinGroup1)); 
            
            SERDES.SetInstrumentMode(txPinGroup1, "HSI2:EXT_PIN:C_PHY");
            StringM1D instrMode(txPinGroup1.GetNumPins(),"HSI2:EXT_PIN:C_PHY");
            CHECK_EQUAL(instrMode, SERDES.GetInstrumentMode(txPinGroup1, "HSI2:EXT_PIN"));           
        }

        // Now send initialize and verify default values.    
        if (idx == 0) {
            SERDES.Initialize(pins);
        }
        else {
            UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
            dvrMgr -> ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
        }

        // verify Default values again
        CheckDefaultValues(pins, txpins, rxpins);
    } // for numLoops
}
#endif

namespace {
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

#if ENABLE_HWRegAccess
TEST(HWRegAccess)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing HW RegAccess                    " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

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
    //SERDES.SetJitterAmplitude(pins, 0.24);
    //SERDES.SetJitterFrequency(pins, 25.8e5);

    //SERDES.Start(xxx, yyy); // Trigger start to assure HW is loaded.
    RunTime.SetActiveSites(SITE_3+SITE_6+SITE_9);
    SERDES.SetJitterAmplitude(pins, 0.45);
    SERDES.SetJitterFrequency(pins, 23.1e4);

    RunTime.SetActiveSites(SITE_1+SITE_4+SITE_7);
    SERDES.SetJitterAmplitude(pins, 0.114);
    SERDES.SetJitterFrequency(pins, 42.1e6);

    RunTime.SetActiveSites(origSites); // Set back to all sites 
    Cosmos::ArrayOfInt rdArr(16); // 16 lanes per segment.
    SV3DResourceConverter lanes(allPinsRsrc);
    for(Core::SegmentRsrcIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
        reg.setResource(*laneItr); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::TX_JT_AMP,  rdArr);
        printRdArrDec(laneItr.getRegisterBus().getName()+"-JitAmpl", rdArr);
    }
    for(Core::SegmentRsrcIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
        reg.setResource(*laneItr); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::TX_JT_FREQ, rdArr);
        printRdArrDec(laneItr.getRegisterBus().getName()+"-JitFreq", rdArr);
    }

    if (!preFlg)
        reg.disableTracing(0xff);
}
#endif



#if ENABLE_DoBasicPrbsTest
TEST(DoBasicPrbsTest)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Performing Basic Prbs Test (32Bit per Symbol) " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    PinML txpins("All_TX");
    PinML rxpins("All_RX");
    PinML allpins(txpins+rxpins);
    Core::Resource allPinsRsrc("HSI2x");

    enum { BitSize32 = 32 };
    //SERDES.Initialize(allpins);  // Initialize all pins.
    SerdesStatusM1D txExpIStat(txpins.GetNumPins(), SERDES_STATUS_HOME_KEEP_ALIVE);
    SerdesStatusM1D rxExpIStat(rxpins.GetNumPins(), SERDES_STATUS_IDLE);
    SerdesAlarmsM1D expAlarms(allpins.GetNumPins(), SERDES_ALARM_NONE);
    SerdesStatusM1D txInitStat = SERDES.ReadStatus(txpins, txExpIStat);
    SerdesStatusM1D rxInitStat = SERDES.ReadStatus(rxpins, rxExpIStat);
    SerdesAlarmsM1D initAlarms = SERDES.ReadAlarms(allpins);
    CHECK_EQUAL(txInitStat, txExpIStat);
    CHECK_EQUAL(rxInitStat, rxExpIStat);
    CHECK_EQUAL(initAlarms, expAlarms);

    // Establish a new PatternSetup ("PrbsBasicSetup") with a slot data rate 1.2GHz
    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup prbsSetup ("PrbsBasicSetup");
    CHECK(prbsSetup.Valid());

    CHECK( SERDES.GetCommonMode(txpins) == SERDES_COM_MODE_OFF);
    CHECK( SERDES.GetCommonMode(rxpins) == SERDES_COM_MODE_OFF);

    SERDES.SetVswing(txpins, 0.8);  // VSwing   = 800mV
    SERDES.SetVod   (rxpins, 0.0);  // VThresh  = 0.0V
    SERDES.Connect(allpins, SERDES_DCL_TO_DUT);

    DatasetStruct TxPrbs7BI("Drive",   "", "PRBS7", "COUNT 1, RPT INF"); // PRBS7 = 2^7 = 127 bit
    DatasetStruct RxPrbs7BI("Compare", "", "PRBS7", "COUNT 4, RPT 128"); // 127 * 512
    SERDES.DefineDataset("TX_PRBS7_BI", txpins, TxPrbs7BI);
    SERDES.DefineDataset("RX_PRBS7_BI", rxpins, RxPrbs7BI);
    SERDES.DefineSequence("SeqTX_PRBS7_BI", txpins, SERDES_DISPARITY_NONE, 127); 
    SERDES.AddDataset("SeqTX_PRBS7_BI", "TX_PRBS7_BI"); 
    SERDES.EndSequence("SeqTX_PRBS7_BI");
    SERDES.DefineSequence("SeqRX_PRBS7_BI", rxpins, SERDES_DISPARITY_NONE, 127); 
    SERDES.AddDataset("SeqRX_PRBS7_BI", "RX_PRBS7_BI"); 
    SERDES.EndSequence("SeqRX_PRBS7_BI");

    Helios::DataManager &dmgr(Helios::DataManager::Reference());
    Helios::UserWaveform *prbs7Bitx(dmgr.findWaveform("TX_PRBS7_BI"));
    const Helios::BitImage &prbsImg(prbs7Bitx->getDataImage()->getImageLaneMap().iteratePerValue().data());
    std::cout<<" Prbs7Img="<<prbsImg<<std::endl;

    DatasetStruct TxPrbs15("Drive",   "", "PRBS15", "COUNT 64, RPT INF"); // PRBS15 = 2^15 = 32768 bit
    DatasetStruct RxPrbs15C("Compare", "", "PRBS15", "COUNT 2048, TRACK ON"); //16 * 32 = 512kbits, use CDR clk
    DatasetStruct RxPrbs15S("Compare", "", "PRBS15", "COUNT 2048, TRACK OFF"); //16 * 32 = 512kbits, use Sys Clk
    DatasetStruct RxPrbs15I("Compare", "", "PRBS15_INV", "COUNT 2048, TRACK ON"); //16 * 32 = 512kbits, use CDR Clk
    DatasetStruct RxAllZero("Compare", "", "ALL_ONE",  "COUNT 2048, TRACK ON"); //16 * 32 = 512kbits, use CDR Clk
    DatasetStruct RxAllOne ("Compare", "", "ALL_ZERO", "COUNT 2048, TRACK ON"); //16 * 32 = 512kbits, use CDR Clk
    SERDES.DefineDataset("TX_PRBS15",  txpins, TxPrbs15);
    SERDES.DefineDataset("RX_PRBS15C", rxpins, RxPrbs15C);
    SERDES.DefineDataset("RX_PRBS15S", rxpins, RxPrbs15S);
    SERDES.DefineDataset("RX_PRBS15I", rxpins, RxPrbs15I);
    SERDES.DefineDataset("RX_AllZero", rxpins, RxAllZero);
    SERDES.DefineDataset("RX_AllOne",  rxpins, RxAllOne);

    SERDES.DefineSequence("SeqTX_PRBS15", txpins, SERDES_DISPARITY_NONE, BitSize32); 
    SERDES.AddDataset("SeqTX_PRBS15", "TX_PRBS15"); 
    SERDES.EndSequence("SeqTX_PRBS15");

    SERDES.DefineSequence("SeqRX_PRBS15Cdr", rxpins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset("SeqRX_PRBS15Cdr", "RX_PRBS15C"); 
    SERDES.EndSequence("SeqRX_PRBS15Cdr");

    SERDES.DefineSequence("SeqRX_PRBS15Sys", rxpins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset("SeqRX_PRBS15Sys", "RX_PRBS15S"); 
    SERDES.EndSequence("SeqRX_PRBS15Sys");

    SERDES.DefineSequence("SeqRX_PRBS15Inv", rxpins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset("SeqRX_PRBS15Inv", "RX_PRBS15I"); 
    SERDES.EndSequence("SeqRX_PRBS15Inv");

    SERDES.DefineSequence("SeqRX_AllZero", rxpins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset("SeqRX_AllZero", "RX_AllZero"); 
    SERDES.EndSequence("SeqRX_AllZero");

    SERDES.DefineSequence("SeqRX_AllOne", rxpins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset("SeqRX_AllOne", "RX_AllOne"); 
    SERDES.EndSequence("SeqRX_AllOne");

    // Define a HKA pattern
    DatasetStruct Stop_Struct("Drive", "", "ALL_ZERO", "COUNT 16");
    SERDES.DefineDataset("Stop_DS", txpins, Stop_Struct);
    SERDES.DefineSequence("StopTxSeq", txpins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset("StopTxSeq", "Stop_DS");
    SERDES.EndSequence("StopTxSeq");
    /*
    SERDES.DefineSequence("EmptyTxSeq", txpins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.EndSequence("EmptyTxSeq");
    SERDES.DefineSequence("EmptyRxSeq", rxpins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.EndSequence("EmptyRxSeq");
    SERDES.Stop("EmptyRxSeq");
    SERDES.Stop("EmptyTxSeq");
    DatasetStruct TxPrbs15b("Drive", "", "PRBS15", "COUNT 32"); //16 * 32k = 512kbits.
    SERDES.DefineDataset("TX_PRBS15", txpins, TxPrbs15b);
    */

    SERDES.Select("StopTxSeq");
    SERDES.Select("SeqTX_PRBS15");
    SERDES.Select("SeqRX_PRBS15Cdr");
    SERDES.Select("SeqRX_PRBS15Sys");
    SERDES.Select("SeqRX_PRBS15Inv");
    SERDES.Select("SeqRX_AllZero");
    SERDES.Select("SeqRX_AllOne");
    SERDES.Prepare();

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    hwc.usDelay().wait(); // FIXME - remove when we get BusyDelay for both SV3D processors
    SV3DResourceConverter lanes(allPinsRsrc);
    for(Core::SegmentRsrcIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
        reg.setResource(*laneItr);
        reg.write(0xfe20, 0xffff); // Put all channels into internal Tx->Rx Diagnostic loopback mode 
    }
    SERDES.Start("SeqTX_PRBS15", false); // Start transmitter (immediate).
    SERDES.Start("SeqRX_PRBS15Cdr", false); // Start reciever checking (immediate), using CDR clk.

    TMResultM tstat = SERDES.WaitForSequenceResult("SeqRX_PRBS15Cdr", TM_PASS); // Start reciever checking (immediate).

    SerdesStatusM1D txExpTStat(txpins.GetNumPins(), SERDES_STATUS_INFINITE_REPEAT);
    SerdesStatusM1D rxExpTStat(rxpins.GetNumPins(), SERDES_STATUS_IDLE);
    SerdesStatusM1D txTstStat = SERDES.ReadStatus(txpins, txExpTStat);
    SerdesStatusM1D rxTstStat = SERDES.ReadStatus(rxpins, rxExpTStat);
    SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(allpins);
    unsigned int clkMode(regRead(hwc, rxpins, HELIOS::SV3D::RX_REFCLK_SRC));

    CHECK_EQUAL(txTstStat, txExpTStat);
    CHECK_EQUAL(rxTstStat, rxExpTStat);
    CHECK_EQUAL(tstAlarms, expAlarms);
    CHECK_EQUAL(tstat, TMResultM(TM_PASS));
    CHECK_EQUAL(clkMode, 1);

    PinML rppins("All_RXp");
    unsigned int expTCount(BitSize32 * 2048); // RxPrbs15: Count 2048 * SymbolSize
    UnsignedM1D expECntM1D(rppins.GetNumPins(), 0);
    UnsignedM1D expTCntM1D(rppins.GetNumPins(), expTCount);
    UnsignedM1D errCount;
    SERDES.ReadCounter(rppins, SERDES_FAIL_COUNTER, errCount, 0);
    CHECK_EQUAL(errCount, expECntM1D);

    // 2 point EyeMeasure setup
    FloatM1D timeData(2, 0.45);
    timeData.SetValue(1, 0.55);
    FloatM1D levelData(2, 0.3);
    SERDES.SetupEyeMeasure(rxpins, timeData, levelData); // EyeMeasure should be enabled to use Sys clk.
    SERDES.SetVod   (rxpins, -0.50);  // VThresh  = -0.5V should fail all counts
    SERDES.Start("SeqRX_PRBS15Sys", false); // Start reciever checking (immediate), using Sys clk.
    tstat = SERDES.WaitForSequenceResult("SeqRX_PRBS15Sys", TM_FAIL); // Wait for test to complete.
    clkMode = regRead(hwc, rxpins, HELIOS::SV3D::RX_REFCLK_SRC);
    SERDES.ReadCounter(rppins, SERDES_FAIL_COUNTER, errCount, expTCount);
    CHECK_EQUAL(tstat, TMResultM(TM_FAIL));
    CHECK_EQUAL(errCount, expTCntM1D);
    CHECK_EQUAL(clkMode, 0);
    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);

    SERDES.SetVod   (rxpins, 0.50);  // VThresh  = 0.5V should fail all counts
    SERDES.Start("SeqRX_PRBS15Cdr", false); // Start reciever checking (immediate), using CDR clk.
    tstat = SERDES.WaitForSequenceResult("SeqRX_PRBS15Cdr", TM_FAIL); // Wait for test to complete.
    clkMode = regRead(hwc, rxpins, HELIOS::SV3D::RX_REFCLK_SRC);
    SERDES.ReadCounter(rppins, SERDES_FAIL_COUNTER, errCount, expTCount);
    CHECK_EQUAL(tstat, TMResultM(TM_FAIL));
    CHECK_EQUAL(errCount, expTCntM1D);
    CHECK_EQUAL(clkMode, 1);

    SERDES.Start("SeqRX_PRBS15Inv", false); // Start reciever checking (immediate), using CDR clk.
    tstat = SERDES.WaitForSequenceResult("SeqRX_PRBS15Inv", TM_FAIL); // Wait for test to complete.
    CHECK_EQUAL(tstat, TMResultM(TM_FAIL));

    SERDES.Start("SeqRX_AllZero", false); // Start reciever checking (immediate), using CDR clk.
    tstat = SERDES.WaitForSequenceResult("SeqRX_AllZero", TM_FAIL); // Wait for test to complete.
    CHECK_EQUAL(tstat, TMResultM(TM_FAIL));

    SERDES.Start("SeqRX_AllOne", false); // Start reciever checking (immediate), using CDR clk.
    tstat = SERDES.WaitForSequenceResult("SeqRX_AllOne", TM_FAIL); // Wait for test to complete.
    CHECK_EQUAL(tstat, TMResultM(TM_FAIL));

    SERDES.Start("StopTxSeq", false); // Start TX in HomeKeepalive (immediate).
    SerdesStatusM1D txExpEStat(txpins.GetNumPins(), SERDES_STATUS_HOME_KEEP_ALIVE);
    SerdesStatusM1D rxExpEStat(rxpins.GetNumPins(), SERDES_STATUS_IDLE);
    SerdesStatusM1D txEndStat = SERDES.ReadStatus(txpins, txExpEStat);
    SerdesStatusM1D rxEndStat = SERDES.ReadStatus(rxpins, rxExpEStat);
    SerdesAlarmsM1D endAlarms = SERDES.ReadAlarms(allpins);
    CHECK_EQUAL(txEndStat, txExpEStat);
    CHECK_EQUAL(rxEndStat, rxExpEStat);
    CHECK_EQUAL(endAlarms, expAlarms);
}
#endif


//----------------------------------------------------------------------------

static const char *GetCommonModeName(SerdesCommonModeS mode) {
    switch(mode) {
        case SERDES_COM_MODE_ON:       return "SERDES_COM_MODE_ON";
        case SERDES_COM_MODE_OFF:      return "SERDES_COM_MODE_OFF";
        default:                       return "ERROR_DRV_MODE_UNKNOWN";
    }
}

//----------------------------------------------------------------------------

static const char *GetDriveModeName(SerdesDrvModeS mode) {
    switch(mode) {
        case SERDES_DRV_MODE_PAT:      return "SERDES_DRV_MODE_PAT";
        case SERDES_DRV_MODE_HIGH:     return "SERDES_DRV_MODE_HIGH";
        case SERDES_DRV_MODE_LOW:      return "SERDES_DRV_MODE_LOW";
        case SERDES_DRV_MODE_LOOPBACK: return "SERDES_DRV_MODE_LOOPBACK";
        default:                       return "ERROR_DRV_MODE_UNKNOWN";
    }
}

//----------------------------------------------------------------------------

static const char *GetCompareModeName(SerdesCmpModeS mode) {
    switch(mode) {
        case SERDES_CMP_MODE_PATTERN: return "SERDES_CMP_MODE_PATTERN";
        case SERDES_CMP_MODE_OFF:     return "SERDES_CMP_MODE_OFF";
        default:                      return "SERDES_CMP_MODE_UNKNOWN";
    }
}

//----------------------------------------------------------------------------

static const char *GetJitterModeName(SerdesJitterModeS mode) {
    switch(mode) {
        case SERDES_JT_MODE_OFF:     return "SERDES_JT_MODE_OFF";
        case SERDES_JT_MODE_PATTERN: return "SERDES_JT_MODE_PATTERN";
        case SERDES_JT_MODE_ON:      return "SERDES_JT_MODE_ON";
        default:                     return "SERDES_JT_MODE_UNKNOWN";
    }
}


//----------------------------------------------------------------------------

bool CheckCommonMode (PinML pins, StringS message, SerdesCommonModeM1D expected_values) {
    bool ret = true;
    SerdesCommonModeM1D value = SERDES.GetCommonMode (pins);
    if (value != expected_values) {
        ret = false;
        char buff[1024];
        for (int ii=0; ii<pins.GetNumPins(); ii++) {
            SiteIter site_iter = ActiveSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (value[site_iter.GetValue()][ii] != expected_values[site_iter.GetValue()][ii])
                    sprintf (buff, "*ERROR*");
                else
                    sprintf (buff, "       ");
                printf ("%s %s CommonMode pin:     %10s, site: %d, expected mode: %s, actual mode: %s\n", 
                        (const char *)message,
                        buff,
                        (const char *)pins[ii].GetName(),
                        site_iter.GetValue(),
                        GetCommonModeName (expected_values[site_iter.GetValue()][ii]),
                        GetCommonModeName (value[site_iter.GetValue()][ii]));
            }
        }
    }
    return ret;
}

//----------------------------------------------------------------------------

bool CheckDriveMode (PinML pins, StringS message, SerdesDrvModeM1D expected_values) {
    bool ret = true;
    SerdesDrvModeM1D value = SERDES.GetDriveMode (pins);
    if (value != expected_values) {
        ret = false;
        char buff[1024];
        for (int ii=0; ii<pins.GetNumPins(); ii++) {
            SiteIter site_iter = ActiveSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (value[site_iter.GetValue()][ii] != expected_values[site_iter.GetValue()][ii])
                    sprintf (buff, "*ERROR*");
                else
                    sprintf (buff, "       ");
                printf ("%s %s DriveMode pin:     %10s, site: %d, expected mode: %s, actual mode: %s\n", 
                        (const char *)message,
                        buff,
                        (const char *)pins[ii].GetName(),
                        site_iter.GetValue(),
                        GetDriveModeName (expected_values[site_iter.GetValue()][ii]),
                        GetDriveModeName (value[site_iter.GetValue()][ii]));
            }
        }
    }
    return ret;
}

//----------------------------------------------------------------------------

bool CheckCompareMode (PinML pins, StringS message, SerdesCmpModeM1D expected_values) {
    bool ret = true;
    SerdesCmpModeM1D value = SERDES.GetCompareMode (pins);
    if (value != expected_values) {
        ret = false;
        char buff[1024];
        for (int ii=0; ii<pins.GetNumPins(); ii++) {
            SiteIter site_iter = ActiveSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (value[ii][site_iter.GetValue()] != expected_values[ii][site_iter.GetValue()])
                    sprintf (buff, "*ERROR*");
                else
                    sprintf (buff, "       ");
                printf ("%s %s CompareMode pin:   %10s, site: %d, expected mode: %s, actual mode: %s\n", 
                        (const char *)message,
                        buff,
                        (const char *)pins[ii].GetName(),
                        site_iter.GetValue(),
                        GetCompareModeName (expected_values[ii][site_iter.GetValue()]),
                        GetCompareModeName (value[ii][site_iter.GetValue()]));
            }
        }
    }
    return ret;
}


//----------------------------------------------------------------------------

bool CheckJitterMode (PinML pins, StringS message, SerdesJitterModeM1D expected_values) {
    bool ret = true;
    SerdesJitterModeM1D value = SERDES.GetJitterMode (pins);
    if (value != expected_values) {
        ret = false;
        char buff[1024];
        for (int ii=0; ii<pins.GetNumPins(); ii++) {
            SiteIter site_iter = ActiveSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (value[ii][site_iter.GetValue()] != expected_values[ii][site_iter.GetValue()])
                    sprintf (buff, "*ERROR*");
                else
                    sprintf (buff, "       ");
                printf ("%s %s JitterMode pin:   %10s, site: %d, expected mode: %s, actual mode: %s\n", 
                        (const char *)message,
                        buff,
                        (const char *)pins[ii].GetName(),
                        site_iter.GetValue(),
                        GetJitterModeName (expected_values[ii][site_iter.GetValue()]),
                        GetJitterModeName (value[ii][site_iter.GetValue()]));
            }
        }
    }
    return ret;
}

//----------------------------------------------------------------------------

bool CheckJitterControl (PinML pins, StringS message, StringM1D actual_values, StringM1D expected_values) {
    bool ret = true;
    if (actual_values != expected_values) {
        char buff[1024];
        for (int ii=0; ii<pins.GetNumPins(); ii++) {
            SiteIter site_iter = ActiveSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (actual_values[ii][site_iter.GetValue()] != expected_values[ii][site_iter.GetValue()]) {
                    ret = false;
                    sprintf (buff, "*ERROR*");
                }
                else
                    sprintf (buff, "       ");
                printf ("%s %s JitterControl pin:   %10s, site: %d, expected mode: \"%s\", actual mode: \"%s\"\n", 
                        (const char *)message,
                        buff,
                        (const char *)pins[ii].GetName(),
                        site_iter.GetValue(),
                        static_cast<const char *>(expected_values[ii][site_iter.GetValue()]),
                        static_cast<const char *>(actual_values[ii][site_iter.GetValue()]));
            }
        }
    }
    return ret;
}

bool CheckRegisterReads (PinML pins, StringS message, IntM1D expected_values, IntM1D values) {
    bool ret = true;
    if (values != expected_values) {
        ret = false;
        char buff[1024];
        for (int ii=0; ii<pins.GetNumPins(); ii++) {
            SiteIter site_iter = ActiveSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (values[ii][site_iter.GetValue()] != expected_values[ii][site_iter.GetValue()])
                    sprintf (buff, "*ERROR*");
                else
                    sprintf (buff, "       ");
                printf ("%s %s RegisterRead pin:   %10s, site: %d, expected: %d, actual: %d\n", 
                        (const char *)message,
                        buff,
                        (const char *)pins[ii].GetName(),
                        site_iter.GetValue(),
                        (int)expected_values[ii][site_iter.GetValue()],
                        (int)values[ii][site_iter.GetValue()]);
            }
        }
    }
    return ret;
}

bool CheckRegisterReadsHex (PinML pins, StringS message, IntM1D expected_values, IntM1D values) {
    bool ret = true;
    if (values != expected_values) {
        ret = false;
        char buff[1024];
        for (int ii=0; ii<pins.GetNumPins(); ii++) {
            SiteIter site_iter = ActiveSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (values[ii][site_iter.GetValue()] != expected_values[ii][site_iter.GetValue()])
                    sprintf (buff, "*ERROR*");
                else
                    sprintf (buff, "       ");
                printf ("%s %s RegisterRead pin:   %10s, site: %d, expected: 0x%X, actual: 0x%X\n", 
                        (const char *)message,
                        buff,
                        (const char *)pins[ii].GetName(),
                        site_iter.GetValue(),
                        (int)expected_values[ii][site_iter.GetValue()],
                        (int)values[ii][site_iter.GetValue()]);
            }
        }
    }
    return ret;
}

bool checkTriggerConnectState (UnitTest::TestResults& testResults_,
                               const UnitTest::TestDetails& m_details,
                               PinM pin, ConnectStateM value, ConnectStateM expectValue)
{
    bool ret = true;
    if (value != expectValue) {
        std::cout << "  Error Check Trigger Connect State for pin: " << pin.GetName () << " = " << value << ", expected " << expectValue << std::endl;
        ret = false;
    }
    return ret;
}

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

bool checkSyncRefValue (UnitTest::TestResults& testResults_,
                        const UnitTest::TestDetails& m_details,
                        PinM pin, StringS value, StringS expectValue)
{
    bool ret = true;
    if (value != expectValue) {
        std::cout << "  Error Check Trigger Sync Ref for pin: " << pin.GetName () << " = " << value << ", expected " << expectValue << std::endl;
        ret = false;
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

bool CheckConstraint(PinM &pin, StringS minMax, FloatS expected_value, FloatS value)
{
    bool ret = true;
    if (value != expected_value) {
        ret = false;
        printf("Error %s constraint pin: %10s, expected: %f, actual: %f\n",
               (const char *)minMax,
               (const char *)pin.GetName(),
               (double)expected_value,
               (double)value);
    }
    return ret;
}

#if ENABLE_ConnectStates
TEST(ConnectStates)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Connect States                   " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    PinML AllPins = "AllPins";
    PinML AllPort1 = "AllPort1";
    PinML AllPort2 = "AllPort2";

    CHECK(AllPins.Valid());

    Core::Resource allPinsRsrc("HSI2x");
    CHECK(!allPinsRsrc.empty());

    std::cout << "    Test cache read back" << std::endl;
    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);
    ConnectStateM1D connState(SERDES.GetConnectState(AllPins, SERDES_DCL_TO_DUT));
    CHECK_EQUAL(CONNECT_ON, connState);

    SERDES.Disconnect( AllPins, SERDES_DCL_TO_DUT);
    connState = SERDES.GetConnectState(AllPins, SERDES_DCL_TO_DUT);
    CHECK_EQUAL(CONNECT_OFF, connState);

    SERDES.Connect(AllPort1, SERDES_DCL_AC_TO_DUT);
    ConnectStateM1D connState1(SERDES.GetConnectState(AllPort1, SERDES_DCL_AC_TO_DUT));
    CHECK_EQUAL(CONNECT_ON, connState1);
    connState1 = SERDES.GetConnectState(AllPort1, SERDES_DCL_TO_DUT);
    CHECK_EQUAL(CONNECT_ON, connState1);
    ConnectStateM1D connState2(SERDES.GetConnectState(AllPort2, SERDES_DCL_AC_TO_DUT));
    CHECK_EQUAL(CONNECT_OFF, connState2);
    connState2 = SERDES.GetConnectState(AllPort2, SERDES_DCL_TO_DUT);
    CHECK_EQUAL(CONNECT_OFF, connState2);

    SERDES.Connect(AllPort2, SERDES_DCL_DC_TO_DUT);
    connState2 = SERDES.GetConnectState(AllPort2, SERDES_DCL_DC_TO_DUT);
    CHECK_EQUAL(CONNECT_ON, connState2);
    connState1 = SERDES.GetConnectState(AllPort1, SERDES_DCL_TO_DUT);
    CHECK_EQUAL(CONNECT_ON, connState1);
    connState = SERDES.GetConnectState(AllPins, SERDES_DCL_TO_DUT);
    CHECK_EQUAL(CONNECT_ON, connState);

    //pintype
    SERDES.Disconnect( AllPins, SERDES_DCL_TO_DUT);
    connState = SERDES.GetConnectState(AllPins, SERDES_DCL_DC_TO_DUT);
    CHECK_EQUAL(CONNECT_OFF, connState);

    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);
    connState = SERDES.GetConnectState(AllPins, SERDES_DCL_DC_TO_DUT);
    CHECK_EQUAL(CONNECT_ON, connState);
}
#endif

#if ENABLE_PinModes
TEST(PinModes)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing PinModes APIs                   " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    PinML AllPins = "AllPins";
    PinML All_TXp = "All_TXp";
    PinML All_TXn = "All_TXn";
    PinML All_RXp = "All_RXp";
    PinML All_RXn = "All_RXn";
    PinML TXPins = "All_TX";
    PinML RXPins = "All_RX";
    CHECK(TXPins.Valid());
    CHECK(RXPins.Valid());   
    CHECK(AllPins.Valid());
    CHECK(All_TXp.Valid());
    CHECK(All_TXn.Valid());
    CHECK(All_RXp.Valid());
    CHECK(All_RXn.Valid());
   
    Core::Resource allPinsRsrc("HSI2x");
    CHECK(!allPinsRsrc.empty());

    // *******************************************************************
    // Test Drive Modes
    // *******************************************************************
    std::cout << "  Test Drive Modes" << std::endl;
    std::cout << "    Test cache read back" << std::endl;

    SERDES.SetDriveMode(AllPins,SERDES_DRV_MODE_PAT);
    SerdesDrvModeM1D driveMode = SERDES.GetDriveMode(AllPins);
    CHECK( driveMode == SERDES_DRV_MODE_PAT );

    SERDES.SetDriveMode(AllPins,SERDES_DRV_MODE_LOW);
    driveMode = SERDES.GetDriveMode(AllPins);
    CHECK( driveMode == SERDES_DRV_MODE_LOW );

    SERDES.SetDriveMode(AllPins,SERDES_DRV_MODE_HIGH);
    driveMode = SERDES.GetDriveMode(AllPins);
    CHECK( driveMode == SERDES_DRV_MODE_HIGH );

    SERDES.SetDriveMode(AllPins,SERDES_DRV_MODE_LOOPBACK);
    EV_String errorStr;    driveMode = SERDES.GetDriveMode(AllPins);
    CHECK( driveMode == SERDES_DRV_MODE_LOOPBACK );

    // Multi-modes setting
    // Thi tests the cache.  Only TXp pins are written.
    std::cout << "    Test multi-mode verify via cache" << std::endl;
    utl_IPinML iPins  = UTL_GetInternalPinML (All_TXp);
    SerdesDrvModeM1D txDriveMode(All_TXp.GetNumPins(), SERDES_DRV_MODE_PAT);
    SERDES_DRV_MODE drv_value(SERDES_DRV_MODE_PAT);
    int counter(0);
    Core::Resource driveLoopRsrc;
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        if ((counter % 4) == 0) {
            drv_value = SERDES_DRV_MODE_PAT;
        }
        else if ((counter % 4) == 1) {
            drv_value = SERDES_DRV_MODE_LOW;
        }
        else if ((counter % 4) == 2) {
            drv_value = SERDES_DRV_MODE_HIGH;
        }
        else {
            drv_value = SERDES_DRV_MODE_LOOPBACK;
            driveLoopRsrc |= piter->GetTesterBusResourceItem();
        }
        
        txDriveMode[(*piter).GetSite()][pinIndex] = drv_value;
        counter++;
    }

    SERDES.SetDriveMode(All_TXp,txDriveMode);
    bool ok = CheckDriveMode(All_TXp, "", txDriveMode);
    CHECK(ok);
    
    // Do register read to verify RX Loopback is set.
    std::cout << "    Test multi-mode loopback reg read" << std::endl;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    utl_IPinMLIter piter = iPins.Begin();
    int lbVal = 0x20000; // RxLoopback bit
    for (; !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        reg.setResource(SV3DResourceConverter(piter->GetTesterBusResourceItem()).getFirstResourceItem());
        int val = reg.read(HELIOS::SV3D::TX_PAT_SELCT);
        drv_value = txDriveMode[(*piter).GetSite()][pinIndex];
        if (drv_value == SERDES_DRV_MODE_LOOPBACK) {
            CHECK((val & lbVal) == lbVal);
        }
    }

    driveMode = SERDES.GetDriveMode(AllPins);
    driveMode[SITE_1] = SERDES_DRV_MODE_LOW;
    driveMode[SITE_2] = SERDES_DRV_MODE_HIGH;
    SERDES.SetDriveMode(AllPins, driveMode);
    CHECK(driveMode == SERDES.GetDriveMode(AllPins));
    
    
    
    std::cout << "    Test back to default" << std::endl;
    SERDES.SetDriveMode(AllPins,SERDES_DRV_MODE_PAT);
    driveMode = SERDES.GetDriveMode(AllPins);
    CHECK( driveMode == SERDES_DRV_MODE_PAT );


    // *******************************************************************
    // Test Compare Modes
    // *******************************************************************
    std::cout << "  Test Compare Modes" << std::endl;
    std::cout << "    Test cache read back" << std::endl;

    SERDES.SetCompareMode(AllPins, SERDES_CMP_MODE_PATTERN);
    SerdesCmpModeM1D cmpMode = SERDES.GetCompareMode(AllPins);
    CHECK( cmpMode == SERDES_CMP_MODE_PATTERN);

    SERDES.SetCompareMode(AllPins, SERDES_CMP_MODE_OFF);
    cmpMode = SERDES.GetCompareMode(AllPins);
    CHECK( cmpMode == SERDES_CMP_MODE_OFF);

    std::cout << "    Test multi-mode verify via cache" << std::endl;
    // Use ALL_RXn since that's waht is available in uno file.            cmpMode[(*piter).GetSite()][pinIndex] = SERDES_CMP_MODE_OFF;

    SerdesCmpModeM1D CompareDataM1D(All_RXn.GetNumPins(), SERDES_CMP_MODE_PATTERN);
    iPins = UTL_GetInternalPinML (All_RXn);
    SERDES_CMP_MODE cmp_value(SERDES_CMP_MODE_PATTERN);
    counter = 0;
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        if ((counter % 2) == 0) {
            cmp_value = SERDES_CMP_MODE_PATTERN;
        }
        else {
            cmp_value = SERDES_CMP_MODE_OFF;
        }

        CompareDataM1D[(*piter).GetSite()][pinIndex] = cmp_value;
        counter++;
    }
    SERDES.SetCompareMode(All_RXn, CompareDataM1D);
    ok = CheckCompareMode(All_RXn, "", CompareDataM1D);
    CHECK(ok);

    std::cout << "    Test back to default" << std::endl;
    SERDES.SetCompareMode(AllPins, SERDES_CMP_MODE_PATTERN);
    cmpMode = SERDES.GetCompareMode(AllPins);
    CHECK( cmpMode == SERDES_CMP_MODE_PATTERN);

    // *******************************************************************
    // Test Load Modes
    // *******************************************************************
    std::cout << "  Test Load Modes" << std::endl;
    std::cout << "    Test cache read back" << std::endl;

    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);

    SERDES.SetLoadMode(AllPins, SERDES_LD_MODE_OFF);
    SerdesLoadModeM1D loadMode = SERDES.GetLoadMode(AllPins);
    CHECK( loadMode == SERDES_LD_MODE_OFF );

    // Negative test, should fault.
    SERDES.SetLoadMode(AllPins, SERDES_LD_MODE_VTT);


    SERDES.Disconnect( AllPins, SERDES_DCL_TO_DUT);
    
    // *******************************************************************
    // Test Common Modes
    // *******************************************************************
    std::cout << "  Test Common Modes" << std::endl;
    std::cout << "    Test cache read back" << std::endl;

    SerdesCommonModeM1D comMode = SERDES.GetCommonMode(AllPins);
    CHECK( comMode == SERDES_COM_MODE_OFF);  // default
    CHECK( SERDES.GetCommonMode(TXPins) == SERDES_COM_MODE_OFF);
    CHECK( SERDES.GetCommonMode(RXPins) == SERDES_COM_MODE_OFF);
    
    // SCALAR check
    // SetVswing, SetVComMode, SetVcom only affect TXPins, and noop for RXPins
    FloatM1D vswing(AllPins.GetNumPins(), 0.4);
    CHECK(SERDES.GetVswing(AllPins) == 0.8);   
    SERDES.SetVswing(AllPins, vswing);
    CHECK(vswing == SERDES.GetVswing(AllPins));
    
    // negative test: mismatch value b/w pin pair
    comMode = SERDES_COM_MODE_ON;
    comMode[SITE_1] = SERDES_COM_MODE_OFF;
    comMode[SITE_2][2] = SERDES_COM_MODE_ON;
    comMode[SITE_2][6] = SERDES_COM_MODE_OFF;
    SERDES.SetCommonMode(TXPins, comMode);
    
    std::cout << "    Test scalar VcomMode set" << std::endl;        
    std::cout << "       Test VcomMode set allPin but only effect TXpins" << std::endl;        
    SERDES.SetCommonMode(AllPins, SERDES_COM_MODE_ON);
    CHECK( SERDES.GetCommonMode(TXPins) == SERDES_COM_MODE_ON);
    CHECK( SERDES.GetCommonMode(RXPins) == SERDES_COM_MODE_OFF);
    SerdesCommonModeM1D txComMode(TXPins.GetNumPins(), SERDES_COM_MODE_ON);
    SerdesCommonModeM1D rxComMode(RXPins.GetNumPins(), SERDES_COM_MODE_OFF); 
    bool val = checkRegister(TXPins, "DUT_CONNECT", DUT_CONNECT, DUT_CONNECT_VCOM_MODE, DUT_CONNECT_VCOM_MODE_OFFSET, (IntM1D)txComMode);
    CHECK (val == true );
    val = checkRegister(RXPins, "DUT_CONNECT", DUT_CONNECT, DUT_CONNECT_VCOM_MODE, DUT_CONNECT_VCOM_MODE_OFFSET, (IntM1D)rxComMode);
    CHECK (val == true );

    SERDES.SetCommonMode(AllPins, SERDES_COM_MODE_OFF);    
    std::cout << "       Test VcomMode set TXP but also effect TXN" << std::endl; 
    SERDES.SetCommonMode(All_TXp, SERDES_COM_MODE_ON);
    CHECK( SERDES.GetCommonMode(All_TXp) == SERDES_COM_MODE_ON);
    CHECK( SERDES.GetCommonMode(All_TXn) == SERDES_COM_MODE_ON);
    txComMode = SERDES_COM_MODE_ON;
    val = checkRegister(TXPins, "DUT_CONNECT", DUT_CONNECT, DUT_CONNECT_VCOM_MODE, DUT_CONNECT_VCOM_MODE_OFFSET, (IntM1D)txComMode);
    CHECK (val == true );
    val = checkRegister(RXPins, "DUT_CONNECT", DUT_CONNECT, DUT_CONNECT_VCOM_MODE, DUT_CONNECT_VCOM_MODE_OFFSET, (IntM1D)rxComMode);
    CHECK (val == true );
    
    SERDES.SetCommonMode(AllPins, SERDES_COM_MODE_OFF);
    comMode = SERDES.GetCommonMode(AllPins);
    CHECK( comMode == SERDES_COM_MODE_OFF );
   
    // Non Scalar check
    std::cout << "    Test non-scalar VcomMode set" << std::endl;     
    SerdesCommonModeM1D txpComMode(All_TXp.GetNumPins(), SERDES_COM_MODE_OFF);
    txpComMode[SITE_1] = SERDES_COM_MODE_ON;
    txpComMode[SITE_2] = SERDES_COM_MODE_ON;
    txpComMode[SITE_4] = SERDES_COM_MODE_ON;
    SERDES.SetCommonMode(All_TXp, txpComMode);
    CHECK_EQUAL( txpComMode, SERDES.GetCommonMode(All_TXp) );
    CHECK_EQUAL( txpComMode, SERDES.GetCommonMode(All_TXn) );
    val = checkRegister(All_TXp, "DUT_CONNECT", DUT_CONNECT, DUT_CONNECT_VCOM_MODE, DUT_CONNECT_VCOM_MODE_OFFSET, (IntM1D)txpComMode);
    CHECK (val == true );
    val = checkRegister(All_TXn, "DUT_CONNECT", DUT_CONNECT, DUT_CONNECT_VCOM_MODE, DUT_CONNECT_VCOM_MODE_OFFSET, (IntM1D)txpComMode);
    CHECK (val == true );

    
    SERDES.SetCommonMode(TXPins, SERDES_COM_MODE_OFF);
    
    comMode[SITE_1] = comMode[SITE_2] = SERDES_COM_MODE_ON;
    SERDES.SetCommonMode(AllPins, comMode);
    txComMode = SERDES_COM_MODE_OFF;
    txComMode[SITE_1] = txComMode[SITE_2] = SERDES_COM_MODE_ON;
    CHECK( txComMode == SERDES.GetCommonMode(TXPins) );
    
    val = checkRegister(TXPins, "DUT_CONNECT", DUT_CONNECT, DUT_CONNECT_VCOM_MODE, DUT_CONNECT_VCOM_MODE_OFFSET, (IntM1D)txComMode);
    CHECK (val == true );

    
}
#endif

#if ENABLE_JitterPinMode
TEST(JitterPinMode)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Test Jitter PinMode                        " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    PinML port1_TX1p ("port1_T1p");
    PinML port1_TX2p ("port1_T2p");
    PinML port1_TX3p ("port1_T3p");
    PinML port1_TX4p ("port1_T4p");
    PinML port1_RX1p ("port1_R1p");
    PinML port1_RX2p ("port1_R2p");
    PinML port1_RX3p ("port1_R3p");
    PinML port1_RX4p ("port1_R4p");
    PinML All_TXp ("All_TXp");
    PinML AllPins ("AllPins");
    CHECK (port1_TX1p.Valid());
    CHECK (port1_TX2p.Valid());
    CHECK (port1_TX3p.Valid());
    CHECK (port1_TX4p.Valid());
    CHECK (All_TXp.Valid());
    CHECK (port1_RX1p.Valid());
    CHECK (port1_RX2p.Valid());
    CHECK (port1_RX3p.Valid());
    CHECK (port1_RX4p.Valid());
    CHECK (AllPins.Valid());

    // load the jitter LB.
    Loadboard* lb = (Loadboard *)TR_FindSymbol("JitterTestLB", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("JitterTestLB") );
    }
    SERDES.SetJitterAmplitude(AllPins, HELIOS_JITTER_AMP_DEFAULT);

    // Negative test, should fault
    SERDES.SetJitterMode(AllPins, SERDES_JT_MODE_PATTERN);
    SERDES.SetJitterMode(AllPins, SERDES_JT_MODE_OFF);
    SerdesJitterModeM1D jitterMode = SERDES.GetJitterMode(AllPins);
    CHECK_EQUAL(SERDES_JT_MODE_OFF, jitterMode);

    StringM1D jitterControl;
    StringM1D expectedJitterControl(AllPins.GetNumPins(), "");
    jitterMode = SERDES.GetJitterMode(AllPins, jitterControl);    
    CHECK_EQUAL(SERDES_JT_MODE_OFF, jitterMode);
    bool ok = CheckJitterControl (AllPins, "Jitter OFF", jitterControl, expectedJitterControl);
    CHECK(ok);

    SERDES.SetJitterMode(AllPins, SERDES_JT_MODE_ON);
    StringM1D expectedJitterControl1(AllPins.GetNumPins(), "DJ,RJ");
    jitterMode = SERDES.GetJitterMode(AllPins, jitterControl);    
    CHECK( jitterMode == SERDES_JT_MODE_ON);
    ok = CheckJitterControl (AllPins, "Jitter ON", jitterControl, expectedJitterControl1);
    CHECK(ok);

    std::cout << "    Test multi-mode verify via cache" << std::endl;
    All_TXp = "All_TXp";
    utl_IPinML iPins = UTL_GetInternalPinML (All_TXp);
    SerdesJitterModeM1D txJitterMode(All_TXp.GetNumPins(), SERDES_JT_MODE_OFF);
    SERDES_JITTER_MODE jit_mode(SERDES_JT_MODE_OFF);
    int counter (0);
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); piter++) {
        int index (counter / 3); // 3 site LB
        int pinIndex = (*piter).GetPinIndex();
        if ((index % 2) == 0) {
            jit_mode = SERDES_JT_MODE_ON;
        }
        else {
            jit_mode = SERDES_JT_MODE_OFF;
        }
        
        txJitterMode[(*piter).GetSite()][pinIndex] = jit_mode;
    }

    SERDES.SetJitterMode(All_TXp, txJitterMode);
    ok = CheckJitterMode(All_TXp, "", txJitterMode);
    CHECK(ok);

    std::cout << "    Test Jitter Control" << std::endl;
    StringM1D expectedJitterControl2(AllPins.GetNumPins(), "DJ");
    SERDES.SetJitterMode(AllPins, SERDES_JT_MODE_ON, "DJ");
    jitterMode = SERDES.GetJitterMode(AllPins, jitterControl);    
    CHECK_EQUAL(SERDES_JT_MODE_ON, jitterMode);
    ok = CheckJitterControl (AllPins, "Jitter ON DJ", jitterControl, expectedJitterControl2);
    CHECK(ok);

    StringM1D expectedJitterControl3(AllPins.GetNumPins(), "");
    SERDES.SetJitterMode(AllPins, SERDES_JT_MODE_OFF, "RJ");
    jitterMode = SERDES.GetJitterMode(AllPins, jitterControl);    
    CHECK_EQUAL(SERDES_JT_MODE_OFF, jitterMode);
    ok = CheckJitterControl (AllPins, "Jitter OFF DJ", jitterControl, expectedJitterControl3);
    CHECK(ok);

    StringM1D expectedJitterControl4(AllPins.GetNumPins(), "DJ,RJ");
    SERDES.SetJitterMode(AllPins, SERDES_JT_MODE_ON, "   RJ,   DJ"); // Add spaces to verify control parser.
    jitterMode = SERDES.GetJitterMode(AllPins, jitterControl);    
    CHECK_EQUAL(SERDES_JT_MODE_ON, jitterMode);
    ok = CheckJitterControl (AllPins, "Jitter ON DJ,RJ", jitterControl, expectedJitterControl4);
    CHECK(ok);

    SERDES.SetJitterMode(AllPins, SERDES_JT_MODE_ON, UTL_VOID);
    jitterMode = SERDES.GetJitterMode(AllPins, jitterControl);    
    CHECK_EQUAL(SERDES_JT_MODE_ON, jitterMode);
    ok = CheckJitterControl (AllPins, "Jitter ON DJ,RJ", jitterControl, expectedJitterControl4);
    CHECK(ok);   

    std::cout << "    Test Jitter Mixed Control" << std::endl;
    StringM1D txJitterCtl(All_TXp.GetNumPins(), "DJ");
    StringM1D expectedJitterControl5(AllPins.GetNumPins(), "DJ,RJ");
    SerdesJitterModeM1D txJitterMode1(All_TXp.GetNumPins(), SERDES_JT_MODE_OFF);
    SERDES_JITTER_MODE jit_mode1(SERDES_JT_MODE_OFF);

    const char *str("DJ");
    const char *expStr("DJ");
    jit_mode = SERDES_JT_MODE_ON;
    counter = 0;
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        int index (counter / 3);  // 3 site program
        if (index == 0) {
            str = "RJ";
            expStr = "";
            jit_mode = SERDES_JT_MODE_OFF;
        }
        else if (index == 2) {
            str = "DJ,RJ";
            expStr = "DJ,RJ";
            jit_mode = SERDES_JT_MODE_ON;
        }
        else {
            str = "DJ";
            expStr = "DJ";
            jit_mode = SERDES_JT_MODE_ON;

        }

        txJitterMode1[(*piter).GetSite()][pinIndex] = jit_mode;
        txJitterCtl[(*piter).GetSite()][pinIndex] = str;
        expectedJitterControl5[(*piter).GetSite()][pinIndex] = expStr;

        counter++;
    }

    SERDES.SetJitterMode(All_TXp, txJitterMode1, txJitterCtl);
    jitterMode = SERDES.GetJitterMode(All_TXp, jitterControl); 
    ok = CheckJitterMode(All_TXp, "", txJitterMode1);
    CHECK(ok);
    ok = CheckJitterControl (All_TXp, "Jitter Control Random", jitterControl, expectedJitterControl5);
    CHECK(ok);

    std::cout << "    Test Jitter Control Negative Test" << std::endl;
    SERDES.SetJitterMode(AllPins, SERDES_JT_MODE_ON, "RJ,BJ");
    SERDES.SetJitterMode(AllPins, SERDES_JT_MODE_ON, "CJ");
    
    // set some values wrong and verify only 1 error
    StringM1D txJitterCtl1(All_TXp.GetNumPins(), "DJ");
    counter = 0;
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        if ((counter % 3) == 0) {
            str = "RJ";
        }
        else if ((counter % 2) == 0) {
            str = "DJ,RJ";
        }
        else 
            str = "DJ";

        if (pinIndex == 2) {
            txJitterCtl1[(*piter).GetSite()][pinIndex] = "GJ";
        }
        else {
            txJitterCtl1[(*piter).GetSite()][pinIndex] = str;
        }
        counter++;
    }

    SERDES.SetJitterMode(All_TXp, txJitterMode, txJitterCtl1);

    std::cout << "    Test back to default" << std::endl;
    SERDES.SetJitterMode(AllPins, SERDES_JT_MODE_OFF);
    jitterMode = SERDES.GetJitterMode(AllPins);
    CHECK( jitterMode == SERDES_JT_MODE_OFF);
}
#endif

#if ENABLE_JitterAPIs
TEST(JitterAPIs)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Test Jitter APIs                        " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    // load the constraint loadboard which has some serdes pin using a constraint pintype.
    Loadboard* lb = (Loadboard *)TR_FindSymbol("JitterTestLB", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("JitterTestLB") );
    }

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());

    PinML port1_T1p = "port1_T1p";
    PinML port1_T1n =  "port1_T1n";
    PinML AllPins = "AllPins";
    PinML All_TX = "All_TX";
    PinML All_TXp = "All_TXp";

    std::cout << "  Test JitterAmplitude..." << std::endl;
    std::cout << "    Test multi-mode verify via cache" << std::endl;
    utl_IPinML iPins = UTL_GetInternalPinML (All_TXp);
    FloatM1D txJitterAmp(All_TXp.GetNumPins(), 0.0);
    IntM1D txJitterAmpResult(All_TXp.GetNumPins(), 0);
    int counter(0);
    double value(0.0);
    double datarate(1.2e9);  // Same value as in PatternSetup object PrbsBasicSetup
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        int index (counter / 3); // 3 site program
        if (index == 0) {
            value = 0.3;
        }
        else if (index == 1) {
            value = 0.9;
        }
        else {
            value = 0.7;
        }

        txJitterAmp[(*piter).GetSite()][pinIndex] = value;
        value /= datarate;
        value /= 1e-12;
        txJitterAmpResult[(*piter).GetSite()][pinIndex] = (int)value;
        // std::cout << pinIndex << " " << counter << " utl_iPinMLIter Write Amp Val = " << value << "  " << piter->GetPinName() << " Site:" << piter->GetSite() << std::endl;
        counter++;
    }

    SERDES.SetJitterAmplitude(All_TXp, txJitterAmp);
    CHECK (txJitterAmp == SERDES.GetJitterAmplitude(All_TXp));

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    
    // register read ipinmlIter
    IntM1D rdVals1(iPins.GetNumPins(), 0.0);
    utl_IPinMLIter pItr(iPins.Begin()); 
    utl_IRWIntM1DIter viter1(rdVals1, pItr); 
    int count = 0;
    for(; !pItr.End(); pItr++) {
        int pinIndex = (*pItr).GetPinIndex();
        reg.setResource(SV3DResourceConverter(pItr->GetTesterBusResourceItem()).getFirstResourceItem());
        // reg.write(HELIOS::SV3D::TX_JT_AMP, 125);
        int val = reg.read(HELIOS::SV3D::TX_JT_AMP);
        *viter1 = val;
        // std::cout << pinIndex << " " << count << " utl_iPinMLIter Amp Val = " << val << "  " << pItr->GetPinName() << " Site:" << pItr->GetSite() << std::endl;
        count ++;
    }
#if NEED_FIX
    bool ok = CheckRegisterReads (All_TXp, "", txJitterAmpResult, rdVals1);
    CHECK(ok);
#endif

    // register read RsrcIter
    std::map<int, unsigned int> rsrcIdxToVal;
    SV3DResourceConverter lanes(iPins.GetFilteredTesterBusResource());
    for(Core::RsrcItemIter rItr(lanes); !rItr.atEnd(); ++rItr) {
        reg.setResource(*rItr);
        // reg.write(HELIOS::SV3D::TX_JT_AMP, 125);
        int val = reg.read(HELIOS::SV3D::TX_JT_AMP);
        // std::cout << "RsrcIter Amp Val = " << val << std::endl;
        rsrcIdxToVal[rItr.getResourceItem().getRsrcNum()] = val;
    }
    IntM1D rdVals2(iPins.GetNumPins(), 0.0);
    pItr = iPins.Begin(); 
    utl_IRWIntM1DIter viter2(rdVals2, pItr); 
    for(; !pItr.End(); pItr++) {
        *viter2 = rsrcIdxToVal[SV3DResourceConverter(pItr->GetTesterBusResourceItem()).getFirstResourceItem().getRsrcNum()];
    }
#if NEED_FIX
    ok = CheckRegisterReads (All_TXp, "", txJitterAmpResult, rdVals2);
    CHECK(ok);
#endif


#if 0  // BROKEN
    // dma read
    rsrcIdxToVal.clear();
    Cosmos::ArrayOfInt rdArr(16); // 16 lanes per segment.
    SV3DResourceConverter lanes(iPins.GetFilteredTesterBusResource());
    for(Core::SegmentRsrcIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
        reg.setResource(*laneItr); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::TX_JT_AMP,  rdArr);
        // printRdArrDec(laneItr.getRegisterBus().getName()+"-JitAmpl", rdArr);
        int idx(0);
        for(Core::RsrcItemIter rItr(*laneItr); !rItr.atEnd(); ++rItr, ++idx) 
            rsrcIdxToVal[rItr.getResourceItem().getRsrcNum()] = rdArr[idx];
    }
    IntM1D rdVals(iPins.GetNumPins(), 0.0);
    pItr = iPins.Begin(); 
    utl_IRWIntM1DIter viter(rdVals, pItr); 
    for(; !pItr.End(); pItr++) {
        *viter = rsrcIdxToVal[SV3DResourceConverter(pItr->GetTesterBusResourceItem()).getFirstResourceItem().getRsrcNum()];
    }
    ok = CheckRegisterReads (All_TXp, "", txJitterAmpResult, rdVals);
    CHECK(ok);
#endif


    // Turn DJ Off and verify cache is still correct
    SERDES.SetJitterMode(All_TXp, SERDES_JT_MODE_OFF, "DJ");
    CHECK (txJitterAmp == SERDES.GetJitterAmplitude(All_TXp));

    // Turn DJ back on.
    SERDES.SetJitterMode(All_TXp, SERDES_JT_MODE_ON, "DJ");

    // negative test, should fault
    SERDES.SetJitterAmplitude(All_TXp, 1.01);  // test high limit
    SERDES.SetJitterAmplitude(All_TXp, -0.01);  // test low limit
   

    std::cout << "  Test JitterWaveform..." << std::endl;
    SERDES.SetJitterWaveform(port1_T1p, SERDES_JT_SINE_WAVE);
    CHECK( SERDES.GetJitterWaveform(port1_T1p) == SERDES_JT_SINE_WAVE );
    CHECK( SERDES.GetJitterWaveform(port1_T1n) == SERDES_JT_SINE_WAVE );
    SERDES.SetJitterWaveform(AllPins, SERDES_JT_SINE_WAVE);
    CHECK( SERDES.GetJitterWaveform(All_TX) == SERDES_JT_SINE_WAVE );
    CHECK( SERDES.GetJitterWaveform(All_TX) == SERDES_JT_SINE_WAVE );

    // negative test, should fault
    SERDES.SetJitterWaveform(port1_T1p, SERDES_JT_TRIANGLE_WAVE);
    SERDES.SetJitterWaveform(port1_T1p, SERDES_JT_SQUARE_WAVE);
    
    std::cout << "  Test JitterFreq..." << std::endl;
    std::cout << "    Test multi-mode verify via cache" << std::endl;
    iPins = UTL_GetInternalPinML (All_TXp);
    FloatM1D txJitterFreq(All_TXp.GetNumPins(), 0.0);
    IntM1D txJitterFreqResult(All_TXp.GetNumPins(), 0.0);
    counter = 0;
    value = 0.0;
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        int index (counter / 3);  // 3 site program
        if (index  == 0) {
            value = 5286;
        }
        else if (index == 1) {
            value = 824.1e3;
        }
        else {
            value = 38.7e3;
        }

        txJitterFreq[(*piter).GetSite()][pinIndex] = value;
        txJitterFreqResult[(*piter).GetSite()][pinIndex] = (int)value;
        counter++;
    }

    SERDES.SetJitterFrequency(All_TXp, txJitterFreq);
    CHECK (txJitterFreq == SERDES.GetJitterFrequency(All_TXp));

#if 0 // DMA BROKEN
    // dma read
    rsrcIdxToVal.clear();
    SV3DResourceConverter lanes(iPins.GetFilteredTesterBusResource());
    for(Core::SegmentRsrcIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
        reg.setResource(*laneItr); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::TX_JT_FREQ,  rdArr);
        // printRdArrDec(laneItr.getRegisterBus().getName()+"-JitFreq", rdArr);
        int idx(0);
        for(Core::RsrcItemIter rItr(*laneItr); !rItr.atEnd(); ++rItr, ++idx) 
            rsrcIdxToVal[rItr.getResourceItem().getRsrcNum()] = rdArr[idx];
    }
    IntM1D rdVals3(iPins.GetNumPins(), 0.0);
    pItr = iPins.Begin(); 
    utl_IRWIntM1DIter viter3(rdVals3, pItr); 
    for(pItr = iPins.Begin(); !pItr.End(); pItr++) {
        *viter3 = rsrcIdxToVal[SV3DResourceConverter(pItr->GetTesterBusResourceItem()).getFirstResourceItem().getRsrcNum()];
    }
    ok = CheckRegisterReads (All_TXp, "", txJitterFreqResult, rdVals3);
    CHECK(ok);
#endif
    
    // register read ipinmlIter
    IntM1D rdVals3(iPins.GetNumPins(), 0.0);
    pItr = iPins.Begin(); 
    utl_IRWIntM1DIter viter3(rdVals3, pItr); 
    count = 0;
    for(; !pItr.End(); pItr++) {
        int pinIndex = (*pItr).GetPinIndex();
        reg.setResource(SV3DResourceConverter(pItr->GetTesterBusResourceItem()).getFirstResourceItem());
        // reg.write(HELIOS::SV3D::TX_JT_AMP, 125);
        int val = reg.read(HELIOS::SV3D::TX_JT_FREQ);
        *viter3 = val;
        // std::cout << pinIndex << " " << count << " utl_iPinMLIter Amp Val = " << val << "  " << pItr->GetPinName() << " Site:" << pItr->GetSite() << std::endl;
        count ++;
    }
#if NEED_FIX
    ok = CheckRegisterReads (All_TXp, "", txJitterFreqResult, rdVals3);
    CHECK(ok);
#endif

    // negative test, should fault
    SERDES.SetJitterFrequency(All_TXp, 80.1e6);  // test high limit
    SERDES.SetJitterFrequency(All_TXp, 99.9);  // test low limit

    std::cout << "  Test Random Jitter..." << std::endl;
    std::cout << "    Test multi-mode verify via cache" << std::endl;
    iPins = UTL_GetInternalPinML (All_TXp);
    FloatM1D txRandJitter(All_TXp.GetNumPins(), 0.0);
    IntM1D txRandJitterResult(All_TXp.GetNumPins(), 0.0);
    counter = 0;
    value = 0.0;
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        int index (counter / 3); // 3 site program
        if (index == 0) {
            value = 0.2;
        }
        else if (index == 1) {
            value = 0.5;
        }
        else {
            value = 0.8;
        }

        txRandJitter[(*piter).GetSite()][pinIndex] = value;
        value /= datarate;
        value /= 1e-12;
        txRandJitterResult[(*piter).GetSite()][pinIndex] = (int) value;
        counter++;
    }


    SERDES.SetRandomJitterAmplitude(All_TXp, txRandJitter);
    CHECK (txRandJitter == SERDES.GetRandomJitterAmplitude(All_TXp));

    // register read ipinmlIter
    IntM1D rdVals4(iPins.GetNumPins(), 0.0);
    pItr = iPins.Begin(); 
    utl_IRWIntM1DIter viter4(rdVals4, pItr); 
    count = 0;
    for(; !pItr.End(); pItr++) {
        int pinIndex = (*pItr).GetPinIndex();
        reg.setResource(SV3DResourceConverter(pItr->GetTesterBusResourceItem()).getFirstResourceItem());
        // reg.write(HELIOS::SV3D::TX_JT_AMP, 125);
        int val = reg.read(HELIOS::SV3D::TX_JT_RAND);
        *viter4 = val;
        // std::cout << pinIndex << " " << count << " utl_iPinMLIter Amp Val = " << val << "  " << pItr->GetPinName() << " Site:" << pItr->GetSite() << std::endl;
        count ++;
    }
#if NEED_FIX
    ok = CheckRegisterReads (All_TXp, "", txRandJitterResult, rdVals4);
    CHECK(ok);
#endif

    // negative test, should fault
    SERDES.SetRandomJitterAmplitude(All_TXp, 1.01);  // test high limit
    SERDES.SetRandomJitterAmplitude(All_TXp, -0.01);  // test low limit

    // Turn off Jitter
    SERDES.SetJitterAmplitude(All_TXp, 0);
    SERDES.SetRandomJitterAmplitude(All_TXp, 0);  // test high limit
    SERDES.SetJitterMode(All_TXp, SERDES_JT_MODE_OFF);
}
#endif

#if ENABLE_JitterGroupsNegTest
TEST(JitterGroupsNegTest)
{

    // Need the orig my_lb loadboard for negative testing of the grups.
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Negative Test Jitter Groups             " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    // load the constraint loadboard which has some serdes pin using a constraint pintype.
    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("my_lb") );
    }

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());

    PinML All_TXp ("All_TXp");
    CHECK(All_TXp.Valid());

    std::cout << "  Test Jitter Modes" << std::endl;
    std::cout << "    Test multi-mode verify via cache" << std::endl;
    utl_IPinML iPins = UTL_GetInternalPinML (All_TXp);
    SerdesJitterModeM1D txJitterMode(All_TXp.GetNumPins(), SERDES_JT_MODE_OFF);
    SERDES_JITTER_MODE jit_mode(SERDES_JT_MODE_OFF);
    int counter (0);
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        if ((counter % 3) == 0) {
            jit_mode = SERDES_JT_MODE_OFF;
        }
        else {
            jit_mode = SERDES_JT_MODE_ON;
        }

        txJitterMode[(*piter).GetSite()][pinIndex] = jit_mode;
        counter++;
    }
    // should give errors
    SERDES.SetJitterMode(All_TXp, txJitterMode); 


    std::cout << "    Test Jitter Mixed Control" << std::endl;
    StringM1D txJitterCtl(All_TXp.GetNumPins(), "DJ");
    SerdesJitterModeM1D txJitterMode1(All_TXp.GetNumPins(), SERDES_JT_MODE_OFF);
    SERDES_JITTER_MODE jit_mode1(SERDES_JT_MODE_OFF);

    const char *str("DJ");
    //const char *expStr("DJ");
    jit_mode = SERDES_JT_MODE_ON;
    counter = 0;
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();

        if ((counter % 3) == 0) {
            str = "RJ";
            //expStr = "";
            jit_mode = SERDES_JT_MODE_OFF;
        }
        else if ((counter % 2) == 0) {
            str = "DJ,RJ";
            //expStr = "DJ,RJ";
            jit_mode = SERDES_JT_MODE_ON;
        }
        else {
            str = "DJ";
            //expStr = "DJ";
            jit_mode = SERDES_JT_MODE_ON;

        }

        txJitterMode1[(*piter).GetSite()][pinIndex] = jit_mode;
        txJitterCtl[(*piter).GetSite()][pinIndex] = str;

        counter++;
    }
    // should give error
    SERDES.SetJitterMode(All_TXp, txJitterMode1, txJitterCtl);


    std::cout << "  Test JitterAmplitude..." << std::endl;
    std::cout << "    Test multi-mode verify via cache" << std::endl;
    FloatM1D txJitterAmp(All_TXp.GetNumPins(), 0.0);
    counter = 0;
    double value(0.0);
    double datarate(1.2e9);  // Same value as in PatternSetup object PrbsBasicSetup
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        if ((counter % 3) == 0) {
            value = 0.3;
        }
        else if ((counter % 3) == 1) {
            value = 0.9;
        }
        else {
            value = 0.7;
        }

        txJitterAmp[(*piter).GetSite()][pinIndex] = value;
        value /= datarate;
        value /= 1e-12;
        // std::cout << pinIndex << " " << counter << " utl_iPinMLIter Write Amp Val = " << value << "  " << piter->GetPinName() << " Site:" << piter->GetSite() << std::endl;
        counter++;
    }
    // should give error
    SERDES.SetJitterAmplitude(All_TXp, txJitterAmp);

    std::cout << "  Test JitterFreq..." << std::endl;
    std::cout << "    Test multi-mode verify via cache" << std::endl;
    iPins = UTL_GetInternalPinML (All_TXp);
    FloatM1D txJitterFreq(All_TXp.GetNumPins(), 0.0);
    counter = 0;
    value = 0.0;
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        if ((counter % 3) == 0) {
            value = 5286;
        }
        else if ((counter % 3) == 1) {
            value = 824.1e3;
        }
        else {
            value = 38.7e3;
        }

        txJitterFreq[(*piter).GetSite()][pinIndex] = value;
        counter++;
    }
    // should give error
    SERDES.SetJitterFrequency(All_TXp, txJitterFreq);


    std::cout << "  Test Random Jitter..." << std::endl;
    std::cout << "    Test multi-mode verify via cache" << std::endl;
    iPins = UTL_GetInternalPinML (All_TXp);
    FloatM1D txRandJitter(All_TXp.GetNumPins(), 0.0);
    counter = 0;
    value = 0.0;
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        if ((counter % 3) == 0) {
            value = 0.2;
        }
        else if ((counter % 3) == 1) {
            value = 0.5;
        }
        else {
            value = 0.8;
        }

        txRandJitter[(*piter).GetSite()][pinIndex] = value;
        value /= datarate;
        value /= 1e-12;
        counter++;
    }
    // should give error
    SERDES.SetRandomJitterAmplitude(All_TXp, txRandJitter);
}
#endif

#if ENABLE_DriveOffset
TEST(DriveOffset)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Drive Offset                    " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    // load the jitter LB which has pin assignment according to TxGroup 
    Loadboard* lb = (Loadboard *)TR_FindSymbol("JitterTestLB", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("JitterTestLB") );
    }

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());

    PinML pins = "AllPins";
    CHECK(pins.Valid());

    PinML rxpins = "All_RXp";
    PinML txpins = "All_TXp";

    // check default user value
    CHECK_EQUAL(0.0, SERDES.GetDriveOffset(txpins) );    

    // check default coarse/fine delay values - register readback
    Core::Resource testPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    CHECK(!testPinsRsrc.empty());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::ResourceManager &rmgr(Core::ResourceManager::Reference());

    Cosmos::ArrayOfInt rdFineDelay(4); // 4 groups per segment.
    Cosmos::ArrayOfInt rdCoarseDelay(16); // 16 lanes per segment.
    SV3DResourceConverter lanes(testPinsRsrc);
    for(Core::SegmentRsrcIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
        const Core::SitelessHwResource &segLanes(*laneItr);
        reg.setResource(segLanes); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::TX_CRS_DELAY,  rdCoarseDelay);       
        bool checkResult(true);
        checkResult = checkEqualRdArr(HELIOS_COARSE_DELAY_DEFAULT, segLanes, rdCoarseDelay);
        CHECK_EQUAL(true, checkResult);

        for (int ii=0; ii<4; ++ii) {
            reg.setResource(rmgr.getResourceId(laneItr.getRegisterBus().getBaseRsrc()+ii));
            rdFineDelay[ii] = reg.read(HELIOS::SV3D::TX_FIN_DELAY);        
        } 
        checkResult = checkEqualRdArr(HELIOS_FINE_DELAY_DEFAULT, segLanes, rdFineDelay);
        CHECK_EQUAL(true, checkResult);
    }

    // scalar value
    SERDES.SetDriveOffset(txpins, -64e-9);           // -ve Test (only +ve Values alllowed)

    // testing max constraint (scalar)
    SERDES.SetDriveOffset(txpins, 164.0e-9);         // -ve Test (>RangeMax)

    // testing max constraint (non-scalar)
    FloatM1D Values(txpins.GetNumPins(), 160.0e-9);  // _ve Test (different values for pins that belong to same TxGroup)
    Values[SITE_2][3] = 164.792e-9;
    SERDES.SetDriveOffset(txpins, Values);           // -ve Test (>RangeMax)

    SERDES.SetDriveOffset(txpins, 149.0e-9);         // +ve Test
    CHECK_EQUAL(149.0e-9, SERDES.GetDriveOffset(txpins) ); 

    // set per-pin values
    Values = 149.0e-9;                               // +ve Test (different values for pins that belong to same TxGroup)
    Values.SetValue(2, 130.0e-9);
    Values[SITE_1] = 140.0e-9;
    Values[SITE_2][2] = 124.0e-9;
    Values[SITE_2][6] = 111.0e-9;
    SERDES.SetDriveOffset(txpins, Values);

    Values = 149.0e-9;
    Values.SetValue(2, 130.0e-9);
    Values.SetValue(6, 111.0e-9);
    SERDES.SetDriveOffset(txpins, Values);           // +ve Test
    CHECK_EQUAL(Values, SERDES.GetDriveOffset(txpins) ); 

    // register readback
    int expCoarseDelayBusA [16] = {-662,-662,-662,0,0,-662,-662,-662,-480,-480,-662,-662,0,-480,-662,0};
    int expCoarseDelayBusB [16] = {-662,-662,0,-662,-662,0,-662,-662,-298,-298,-662,-662,-298,0,-662,0};

    int expFineDelayBusA [4] = {LTXC::Helios::HELIOS_FINE_DELAY_DEFAULT, LTXC::Helios::HELIOS_FINE_DELAY_DEFAULT, LTXC::Helios::HELIOS_FINE_DELAY_DEFAULT, LTXC::Helios::HELIOS_FINE_DELAY_DEFAULT};
    int expFineDelayBusB [4] = {LTXC::Helios::HELIOS_FINE_DELAY_DEFAULT, LTXC::Helios::HELIOS_FINE_DELAY_DEFAULT, LTXC::Helios::HELIOS_FINE_DELAY_DEFAULT, LTXC::Helios::HELIOS_FINE_DELAY_DEFAULT};
    int fineDelay [4] = {0,0,0,0};

    Cosmos::ArrayOfInt rdArr(16); // 16 lanes per segment.
    for(Core::SegmentRsrcIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
        const Core::SitelessHwResource &segLanes(*laneItr);
        reg.setResource(segLanes); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::TX_CRS_DELAY,  rdArr);       
        bool checkResult(true);
        if ((laneItr.getRegisterBus().getName().find("BusA") != std::string::npos))
            checkResult = checkEqualRdArr(expCoarseDelayBusA, segLanes, (int *)rdArr.getBuffer(), 16);
        else
            checkResult = checkEqualRdArr(expCoarseDelayBusB, segLanes, (int *)rdArr.getBuffer(), 16);
        CHECK_EQUAL(true, checkResult);

        for (int ii=0; ii<4; ++ii) {
            reg.setResource(rmgr.getResourceId(laneItr.getRegisterBus().getBaseRsrc()+ii));
            fineDelay[ii] = reg.read(HELIOS::SV3D::TX_FIN_DELAY);        
        } 
        if ((laneItr.getRegisterBus().getName().find("BusA") != std::string::npos))
            checkResult = checkEqualRdArr(expFineDelayBusA, segLanes, fineDelay, 4);
        else
            checkResult = checkEqualRdArr(expFineDelayBusB, segLanes, fineDelay, 4);
        CHECK_EQUAL(true, checkResult);
    }

    // restore default loadboard
    lb = (Loadboard *)TR_FindSymbol("my_lb", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("my_lb") );
    }
}
#endif 


#if ENABLE_Levels
TEST(Levels)
{
    // Levels APIs not supported by Helios

    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Level settings                  " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    PinML pins = "AllPins";
    CHECK(pins.Valid());

    //Tx
    SERDES.GetConstraints(pins, SERDES_CONSTR_VIH, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HELIOS_LEVEL_MIN, Min_fvalue);
    CHECK_EQUAL(HELIOS_LEVEL_MAX, Max_fvalue);
    SERDES.SetVih(pins, 0.75);
    CHECK_EQUAL(HELIOS_LEVEL_DEFAULT, SERDES.GetVih(pins));   

    SERDES.GetConstraints(pins, SERDES_CONSTR_VIL, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HELIOS_LEVEL_MIN, Min_fvalue);
    CHECK_EQUAL(HELIOS_LEVEL_MAX, Max_fvalue);
    SERDES.SetVil(pins, 4.5);
    CHECK_EQUAL(HELIOS_LEVEL_DEFAULT, SERDES.GetVil(pins));   

    SERDES.SetVihVil(pins, 0.3, 0.2);
    CHECK_EQUAL(HELIOS_LEVEL_DEFAULT, SERDES.GetVih(pins));   
    CHECK_EQUAL(HELIOS_LEVEL_DEFAULT, SERDES.GetVil(pins));

    SERDES.GetConstraints(pins, SERDES_CONSTR_VOB, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HELIOS_LEVEL_MIN, Min_fvalue);
    CHECK_EQUAL(HELIOS_LEVEL_MAX, Max_fvalue);
    SERDES.SetVob(pins, 6.7);
    CHECK_EQUAL(HELIOS_LEVEL_DEFAULT, SERDES.GetVob(pins));   
        
    // Rx
    SERDES.GetConstraints(pins, SERDES_CONSTR_VREF, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HELIOS_LEVEL_MIN, Min_fvalue);
    CHECK_EQUAL(HELIOS_LEVEL_MAX, Max_fvalue);
    SERDES.SetVref(pins, 8.25);
    CHECK_EQUAL(HELIOS_LEVEL_DEFAULT, SERDES.GetVref(pins));   
}
#endif

bool CheckValue (PinML pins, StringS message, FloatM1D values, FloatM1D expected_values) {
    bool ret = true;
    if (values != expected_values) {
        ret = false;
        char buff[1024];
        for (int ii=0; ii<pins.GetNumPins(); ii++) {
            SiteIter site_iter = ActiveSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (values[site_iter.GetValue()][ii] != expected_values[site_iter.GetValue()][ii])
                    sprintf (buff, "*ERROR*");
                else
                    sprintf (buff, "       ");
                printf ("%s %s pin:     %10s, site: %d, expected value: %f, actual value: %f\n", 
                        (const char *)message,
                        buff,
                        (const char *)pins[ii].GetName(),
                        site_iter.GetValue(),
                        expected_values[site_iter.GetValue()][ii],
                        values[site_iter.GetValue()][ii]);
            }
        }
    }
    return ret;
}

#if ENABLE_LevelsObject
TEST(LevelsObject)
{ 
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Level Object                    " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    PinML pins = "AllPins";
    PinML rxpins = "All_RX";
    PinML txpins = "All_TX";
    CHECK(pins.Valid());
    CHECK(rxpins.Valid());
    CHECK(txpins.Valid());

    UnitTestSetupObjects setup_object1 ("Levels1");
    CHECK(setup_object1.Valid());

    CHECK_EQUAL(0.45, SERDES.GetEmphasis(pins));
    CHECK_EQUAL(0.58, SERDES.GetVswing(pins));
    CHECK_EQUAL(HELIOS_VCOM_DEFAULT, SERDES.GetVcom(rxpins));
    CHECK_EQUAL(0.50, SERDES.GetVcom(txpins));
    CHECK_EQUAL(0.9, SERDES.GetEqualization(pins));
    CHECK_EQUAL(0.42, SERDES.GetVod(pins));
}
#endif

#if ENABLE_Vcom
TEST(Vcom)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Vcom settings                 " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    PinML AllPins = "AllPins";
    PinML All_TXp = "All_TXp";
    PinML All_TXn = "All_TXn";
    PinML All_RXp = "All_RXp";
    PinML All_RXn = "All_RXn";
    PinML TXPins = "All_TX";
    PinML RXPins = "All_RX";
    CHECK(TXPins.Valid());
    CHECK(RXPins.Valid());   
    CHECK(AllPins.Valid());
    CHECK(All_TXp.Valid());
    CHECK(All_TXn.Valid());
    CHECK(All_RXp.Valid());
    CHECK(All_RXn.Valid());
 
    SERDES.Initialize(AllPins);
    
    // Default
    CHECK_EQUAL(HELIOS_VCOM_DEFAULT, SERDES.GetVcom(AllPins));  
    
    // constraints
    SERDES.GetConstraints(AllPins, SERDES_CONSTR_VCOM, Max_fvalue, Min_fvalue); 
    CHECK_EQUAL(HELIOS_VCOM_MIN, Min_fvalue);
    CHECK_EQUAL(HELIOS_VCOM_MAX, Max_fvalue);

    // negative
    // out of range
    SERDES.SetVcom(TXPins, HELIOS_VCOM_MIN-1);
    SERDES.SetVcom(TXPins, HELIOS_VCOM_MAX+1);
    // mismatch value b/w pin pair
    FloatM1D Values(TXPins.GetNumPins(), 0.53);
    Values.SetValue(2, FloatM(0.08));
    Values[SITE_1] = 0.2;
    Values[SITE_2][2] = 0.1;
    Values[SITE_2][6] = 0.35;
    Values[SITE_3] = 0.6;
    SERDES.SetVcom(TXPins, Values);
    
    // scalar value
    SERDES.SetVcom(TXPins, 0.67);
    CHECK_EQUAL(0.67, SERDES.GetVcom(TXPins));

    // No-op for rx pins 
    SERDES.SetVcom(RXPins, 0.42);
    CHECK_EQUAL(HELIOS_VCOM_DEFAULT, SERDES.GetVcom(RXPins));

    // Mix of tx and rx  
    SERDES.SetVcom(PinML("port1_T1n + port2_R4n"), 0.48);
    CHECK_EQUAL(0.48, SERDES.GetVcom(PinML("port1_T1n")) );
    // No-op for rx
    CHECK_EQUAL(HELIOS_VCOM_DEFAULT, SERDES.GetVcom(PinML("port2_R4n")) );

    // set TXn and check TXp, RXp, RXn
    PinML txpins = "port2_T3n";
    SERDES.SetVcom(txpins, 0.59);
    CHECK_EQUAL(0.59, SERDES.GetVcom(txpins) );
    txpins = "port2_T3p";
    CHECK_EQUAL(0.59, SERDES.GetVcom(txpins) );
    PinML rxpins = "port2_R3p + port2_R3n";
    CHECK_EQUAL(HELIOS_VCOM_DEFAULT, SERDES.GetVcom(rxpins) );
 
    // Note that: CM_DAC_REF register is available only on TXP, 
    // so if the user pass in TXN-> find matching TXP resource to program
    // and update the cache for both TXP and TXN
    // program hw and update cache
    // Therefore checkRegister() test only valid for TXP pins
    
    // Scalar check, vcom only applied to TX pins not RX
    FloatM1D txvcom(TXPins.GetNumPins(), 1.0);
    FloatM1D rxvcom(RXPins.GetNumPins(), HELIOS_VCOM_DEFAULT);
    
    SERDES.SetVcom(AllPins, 1.0);       
    CHECK_CLOSE(HELIOS_VCOM_DEFAULT, SERDES.GetVcom(RXPins), 10e-9);
    CHECK_CLOSE(1.0, SERDES.GetVcom(TXPins), 10e-9);
    
    int txvcomDAC = encodeDAC(1.0, CM_DAC_REF_VAL_LSB) & CM_DAC_REF_VAL;
    int rxvcomDAC = encodeDAC(HELIOS_VCOM_DEFAULT, CM_DAC_REF_VAL_LSB) & CM_DAC_REF_VAL;
    
    bool val = checkRegister(All_TXp, "CM_DAC_REF", CM_DAC_REF, CM_DAC_REF_VAL, CM_DAC_REF_VAL_OFFSET, txvcomDAC);
    CHECK (val == true );

    SERDES.SetVcom(AllPins, HELIOS_VCOM_DEFAULT);    
    std::cout << "    Test Vcom set TXP but also effect TXN cache" << std::endl; 
    SERDES.SetVcom(All_TXp, 0.8);
    CHECK_CLOSE( 0.8, SERDES.GetVcom(All_TXp), 10e-9);
    CHECK_CLOSE( 0.8, SERDES.GetVcom(All_TXn), 10e-9);
    CHECK_CLOSE( HELIOS_VCOM_DEFAULT, SERDES.GetVcom(RXPins), 10e-9);
    
    txvcomDAC = encodeDAC(0.8, CM_DAC_REF_VAL_LSB) & CM_DAC_REF_VAL;
    val = checkRegister(All_TXp, "CM_DAC_REF", CM_DAC_REF, CM_DAC_REF_VAL, CM_DAC_REF_VAL_OFFSET, txvcomDAC);
    CHECK (val == true );

    std::cout << "    Test Vcom set TXN will program TXP and update both TXN/TXP caches" << std::endl; 
    SERDES.SetVcom(All_TXn, 0.4);
    CHECK_CLOSE( 0.4, SERDES.GetVcom(All_TXp), 10e-9);
    CHECK_CLOSE( 0.4, SERDES.GetVcom(All_TXn), 10e-9);
    CHECK_CLOSE( HELIOS_VCOM_DEFAULT, SERDES.GetVcom(RXPins), 10e-9);
    
    txvcomDAC = encodeDAC(0.4, CM_DAC_REF_VAL_LSB) & CM_DAC_REF_VAL;
    val = checkRegister(All_TXp, "CM_DAC_REF", CM_DAC_REF, CM_DAC_REF_VAL, CM_DAC_REF_VAL_OFFSET, txvcomDAC);
    CHECK (val == true );
    
    // Non Scalar check
    std::cout << "    Test non-scalar Vcom set" << std::endl;     
    FloatM1D txpVcom(All_TXp.GetNumPins(), 0.7);
    txpVcom[SITE_1] = 0.56;
    txpVcom[SITE_2] = 0.5;
    txpVcom[SITE_4] = 0.3;
    SERDES.SetVcom(All_TXp, txpVcom);
    CHECK_CLOSE( txpVcom, SERDES.GetVcom(All_TXp), 10e-9);
    CHECK_CLOSE( txpVcom, SERDES.GetVcom(All_TXn), 10e-9);
    CHECK_CLOSE( HELIOS_VCOM_DEFAULT, SERDES.GetVcom(RXPins), 10e-9);
    
    UnsignedM1D txpVcomDAC(All_TXp.GetNumPins(), encodeDAC(0.7, CM_DAC_REF_VAL_LSB) & CM_DAC_REF_VAL);
    txpVcomDAC[SITE_1] = encodeDAC(0.56, CM_DAC_REF_VAL_LSB) & CM_DAC_REF_VAL;
    txpVcomDAC[SITE_2] = encodeDAC(0.5, CM_DAC_REF_VAL_LSB) & CM_DAC_REF_VAL;
    txpVcomDAC[SITE_4] = encodeDAC(0.3, CM_DAC_REF_VAL_LSB) & CM_DAC_REF_VAL;
    val = checkRegister(All_TXp, "CM_DAC_REF", CM_DAC_REF, CM_DAC_REF_VAL, CM_DAC_REF_VAL_OFFSET, txpVcomDAC);
    CHECK (val == true );

    std::cout << "    Test non-scalar Vcom set using mixed TXP & TXN pins" << std::endl;
    PinML pins = "port1_T1p + port2_T2n + port1_T3n";
    FloatM1D txVcom(pins.GetNumPins(), 0.7);
    txVcom[SITE_1] = 0.4;
    txVcom[SITE_2] = 0.5;
    txVcom[SITE_4] = 0.3;
    SERDES.SetVcom(pins, txVcom);
    CHECK_CLOSE( txVcom, SERDES.GetVcom(pins), 10e-9);
    CHECK_CLOSE( HELIOS_VCOM_DEFAULT, SERDES.GetVcom(RXPins), 10e-9);
    
    UnsignedM1D txVcomDAC(pins.GetNumPins(), encodeDAC(0.7, CM_DAC_REF_VAL_LSB) & CM_DAC_REF_VAL);
    txVcomDAC[SITE_1] = encodeDAC(0.4, CM_DAC_REF_VAL_LSB) & CM_DAC_REF_VAL;
    txVcomDAC[SITE_2] = encodeDAC(0.5, CM_DAC_REF_VAL_LSB) & CM_DAC_REF_VAL;
    txVcomDAC[SITE_4] = encodeDAC(0.3, CM_DAC_REF_VAL_LSB) & CM_DAC_REF_VAL;
    // Note CheckRegister() only available for TXP when check CM_DAC_REF register 
    // so need to collected only TXP pins
    pins = "port1_T1p + port2_T2p + port1_T3p";
    val = checkRegister(pins, "CM_DAC_REF", CM_DAC_REF, CM_DAC_REF_VAL, CM_DAC_REF_VAL_OFFSET, txVcomDAC);
    CHECK (val == true );

    SERDES.SetVcom(AllPins, HELIOS_VCOM_DEFAULT);       
}
#endif

#if ENABLE_Vswing
TEST(Vswing)
{ 
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Vswing settings                 " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    PinML pins = "AllPins";
    CHECK(pins.Valid());

    PinML rxpins = "All_RX";
    PinML txpins = "All_TX";

    // constraints & default value check 
    SERDES.SetVswing(pins, HELIOS_VSWING_DEFAULT);
    SERDES.GetConstraints(txpins, SERDES_CONSTR_VSWING, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HELIOS_VSWING_MIN, Min_fvalue);
    CHECK_EQUAL(HELIOS_VSWING_MAX, Max_fvalue);

    // default value
    CHECK_EQUAL(HELIOS_VSWING_DEFAULT, SERDES.GetVswing(pins));

    // constraint errors
    SERDES.SetVswing(rxpins, HELIOS_VSWING_MIN-1);
    SERDES.SetVswing(rxpins, HELIOS_VSWING_MAX+1);
    
    // scalar value
    SERDES.SetVswing(txpins, 0.67);
    CHECK_EQUAL(0.67, SERDES.GetVswing(pins));

    // No-op for rx pins 
    SERDES.SetVswing(rxpins, 0.42);
    CHECK_EQUAL(0.67, SERDES.GetVswing(pins));

    // Mix of tx and rx  
    SERDES.SetVswing(PinML("port1_T1n + port2_R4n"), 0.48);
    CHECK_EQUAL(0.48, SERDES.GetVswing(PinML("port1_T1n")) );
    // No-op for rx
    CHECK_EQUAL(0.67, SERDES.GetVswing(PinML("port2_R4n")) );

    // set TXn and check TXp, RXp, RXn
    txpins = "port2_T3n";
    SERDES.SetVswing(txpins, 0.59);
    CHECK_EQUAL(0.59, SERDES.GetVswing(txpins) );
    txpins = "port2_T3p";
    CHECK_EQUAL(0.59, SERDES.GetVswing(txpins) );
    rxpins = "port2_R3p + port2_R3n";
    CHECK_EQUAL(0.59, SERDES.GetVswing(rxpins) );

    // set per-pin values
    FloatM1D NewValues(pins.GetNumPins(), 0.5);
    NewValues.SetValue(2, FloatM(0.8));
    SERDES.SetVswing(pins, NewValues);    
    NewValues[SITE_1] = 0.2;
    NewValues[SITE_2][2] = 0.1;
    NewValues[SITE_2][6] = 0.35;
    NewValues[SITE_3] = 0.6;
    SERDES.SetVswing(pins, NewValues);
    
    // SetVswing:
    // all site1 Vswing are 0.2, sit2 3 0.6
    // all Vswing[][2] start out 0.8, then Vswing[SITE1]p2] = 0.2, [SITE2][p2] = 0.35, [SITE3][2] = 0.6, the rest
    // 0.5 as Vswing[remainingsite][2] = Vswing[remainingsite][6] or p[18], p[22 as same lane = 0.5
    // all Vswing pf t3p, t3n, r3p, r3n start out with 0.5, then override by 0.8
    // since Vswing[SITE_2][2] t3p is in the same lane as Vswing[SITE_2][6] t3n, hence 0.35 win
    //       Vswing[SITE_2][18] r3p, and Vswing[SITE_2][22] r3n, also in the same lane so 0.35 
    //       all site 3 will has Vswing = 0.6
    //       
    NewValues = 0.5;
    NewValues[SITE_1] = 0.2;
    NewValues[SITE_3] = 0.6;
    NewValues[SITE_2][2] = NewValues[SITE_2][6] = NewValues[SITE_2][18] = NewValues[SITE_2][22] = 0.35;
    
    CHECK_EQUAL(NewValues, SERDES.GetVswing(pins) ); 
    
    txpins = "All_TXp";
    rxpins = "All_RXp";
    FloatM1D Values(txpins.GetNumPins(), 0.53);
    Values.SetValue(2, FloatM(0.08));
    Values[SITE_1] = 0.2;
    Values[SITE_2][2] = 0.1;
    Values[SITE_2][6] = 0.35;
    Values[SITE_3] = 0.6;

    SERDES.SetVswing(txpins, Values);
    CHECK_EQUAL(Values, SERDES.GetVswing(txpins) ); 
    CHECK_EQUAL(Values, SERDES.GetVswing(rxpins) );    
        
    // Register check
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    CHECK(!allPinsRsrc.empty());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    Cosmos::ArrayOfInt rdArr(16); // 16 lanes per segment.
    // check Register Write
    int expVal = (0.6/HELIOS_LEVEL_RESOLUTION);
    Sites originalSites(ActiveSites);
    RunTime.SetActiveSites(SITE_3);
    hwc.usDelay().wait(); // FIXME - remove when we get BusyDelay for both SV3D processors
    SV3DResourceConverter lanes(allPinsRsrc);
    SERDES.Connect(pins, SERDES_DCL_TO_DUT);     
    for(Core::SegmentRsrcIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
        const Core::SitelessHwResource &segLanes(*laneItr);
        reg.setResource(segLanes); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::TX_VSWING,  rdArr);
        std::cout << "expVal = " << expVal << " rdArr = [";
        for (int ii = 0; ii < 16; ++ii)
            std::cout << rdArr[ii] << ", ";
        std::cout << "]" << std::endl;
        bool checkResult = checkEqualRdArr(expVal, segLanes, rdArr); // SITE_3 = 8 Lanes
        CHECK_EQUAL(true, checkResult);
        if (!checkResult) { 
            std::stringstream ss;
            ss << laneItr.getRegisterBus().getName() << "-Vswing, ExpectedValue=" << expVal;
            printRdArrDec(ss.str(), rdArr);
        }
    }
    RunTime.SetActiveSites(originalSites);
    for(Core::SegmentRsrcIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
        reg.setResource(*laneItr); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::TX_VSWING,  rdArr);
        printRdArrDec(laneItr.getRegisterBus().getName()+"-Vswing", rdArr);
    }
    
    // vswing is out of range for COMMODE
    SERDES.SetVswing(pins, 0.8);
    SERDES.SetCommonMode(pins, SERDES_COM_MODE_ON); // error
    SERDES.SetCommonMode(pins, SERDES_COM_MODE_OFF);
    SERDES.SetVswing(pins, 0.8);  // ok
    SERDES.SetCommonMode(pins, SERDES_COM_MODE_ON); // error
    SERDES.SetVswing(pins, 0.5);  // ok    
    SERDES.SetCommonMode(pins, SERDES_COM_MODE_ON); // ok       
    SERDES.SetCommonMode(pins, SERDES_COM_MODE_OFF); // back to default
    SERDES.SetVswing(pins, 0.8);  // ok back to default
    
}
#endif


#if ENABLE_Emphasis
TEST(Emphasis)
{ 
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Emphasis settings               " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    PinML pins = "AllPins";
    CHECK(pins.Valid());

    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    CHECK(!allPinsRsrc.empty());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    PinML rxpins = "All_RX";
    PinML txpins = "All_TX";
    
    // check default value
    SERDES.SetEmphasis(pins, HELIOS_EMPHASIS_DEFAULT);   
    CHECK_EQUAL(HELIOS_EMPHASIS_DEFAULT, SERDES.GetEmphasis(txpins));   
    SERDES.SetEmphasis(pins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_DEFAULT);
    CHECK_EQUAL(HELIOS_EMPHASIS_DEFAULT, SERDES.GetEmphasis(pins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP)));
    SERDES.SetEmphasis(pins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
    CHECK_EQUAL(HELIOS_EMPHASIS_POST_TAP1_DEFAULT, SERDES.GetEmphasis(pins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1)));
    SERDES.SetEmphasis(pins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
    CHECK_EQUAL(HELIOS_EMPHASIS_POST_TAP2_DEFAULT, SERDES.GetEmphasis(pins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2)));

    // check constraint
    SERDES.GetConstraints(txpins, SERDES_CONSTR_EMPHASIS, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HELIOS_EMPHASIS_MIN, Min_fvalue);
    CHECK_EQUAL(HELIOS_EMPHASIS_MAX, Max_fvalue);

    SERDES.GetConstraints(txpins, SERDES_CONSTR_EMPHASIS_POST_TAP1, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HELIOS_EMPHASIS_POST_TAP1_MIN, Min_fvalue);
    CHECK_EQUAL(HELIOS_EMPHASIS_POST_TAP1_MAX, Max_fvalue);

    SERDES.GetConstraints(txpins, SERDES_CONSTR_EMPHASIS_POST_TAP2, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HELIOS_EMPHASIS_POST_TAP2_MIN, Min_fvalue);
    CHECK_EQUAL(HELIOS_EMPHASIS_POST_TAP2_MAX, Max_fvalue);

    // constraint errors
    SERDES.SetEmphasis(txpins, HELIOS_EMPHASIS_MIN-1);
    SERDES.SetEmphasis(txpins, HELIOS_EMPHASIS_MAX+1);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), HELIOS_EMPHASIS_MIN-1);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), HELIOS_EMPHASIS_POST_TAP1_MIN-1);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), HELIOS_EMPHASIS_POST_TAP2_MIN-1);

    // constraint errors - per site control
    SerdesEmphasisControlM EmphasisControl(SERDES_EMPHASIS_PRE_TAP);
    EmphasisControl[SITE_2]= SERDES_EMPHASIS_POST_TAP1;
    EmphasisControl[SITE_5]= SERDES_EMPHASIS_POST_TAP2;
    FloatM1D Values(txpins.GetNumPins(), HELIOS_EMPHASIS_MIN-1);
    Values[SITE_2] = HELIOS_EMPHASIS_POST_TAP1_MIN-1;
    Values[SITE_5] = HELIOS_EMPHASIS_POST_TAP2_MIN-1;
    SERDES.SetEmphasis(txpins, EmphasisControl, Values);

    // check default value again
    CHECK_EQUAL(HELIOS_EMPHASIS_DEFAULT, SERDES.GetEmphasis(txpins));      
    CHECK_EQUAL(HELIOS_EMPHASIS_DEFAULT, SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP)));   
    CHECK_EQUAL(HELIOS_EMPHASIS_POST_TAP1_DEFAULT, SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1)));   
    CHECK_EQUAL(HELIOS_EMPHASIS_POST_TAP2_DEFAULT, SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2)));   

    // set scalar value 
    SERDES.SetEmphasis(PinML("port1_T2p+port2_R1p"), 0.36);
    CHECK_EQUAL(0.36, SERDES.GetEmphasis(PinML("port1_T2p")));  
    CHECK_EQUAL(0.36, SERDES.GetEmphasis(PinML("port1_T2p"), SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP)));
    // No-op for rx
    CHECK_EQUAL(HELIOS_EMPHASIS_DEFAULT, SERDES.GetEmphasis(PinML("port2_R1p"))); 
    CHECK_EQUAL(HELIOS_EMPHASIS_DEFAULT, SERDES.GetEmphasis(PinML("port2_R1p"), SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP))); 
    
    txpins = "All_TXp";
    rxpins = "All_RXp";

    // set using SetEmphasis(pins,value)
    SERDES.SetEmphasis(txpins , 0.111);
    CHECK_EQUAL(0.111, SERDES.GetEmphasis(txpins));  
    CHECK_EQUAL(0.111, SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP)));  

    // set using SetEmphasis(pins, value, control )
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), 0.555);
    CHECK_EQUAL(0.555, SERDES.GetEmphasis(txpins));
    CHECK_EQUAL(0.555, SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP))); 
    CHECK_EQUAL(HELIOS_EMPHASIS_POST_TAP1_DEFAULT, SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1))); 
    CHECK_EQUAL(HELIOS_EMPHASIS_POST_TAP2_DEFAULT, SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2))); 

    // check POST_TAP1
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), -0.625);
    CHECK_EQUAL(-0.625, SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1))); 

    // check POST_TAP2
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), 0.75);
    CHECK_EQUAL(0.75, SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2)));

    // set per-pin values using SetEmphasis(pin, value)
    FloatM1D Values2(txpins.GetNumPins(), 0.0);
    Values2.SetValue(5, FloatM(0.678));
    Values2[SITE_1] = 0.25;
    Values2[SITE_3][6] = 0.10;
    Values2[SITE_4][5] = 0.15;
    Values2[SITE_2][1] = 0.03;
    SERDES.SetEmphasis(txpins, Values2);
    CHECK_EQUAL(Values2, SERDES.GetEmphasis(txpins));    
    CHECK_EQUAL(Values2, SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP)));  

    // set per-pin values using SetEmphasis(pin, value, control)
    SerdesEmphasisControlM EmphasisControl2 = SERDES_EMPHASIS_POST_TAP2;
    EmphasisControl2[SITE_1]= SERDES_EMPHASIS_PRE_TAP;
    EmphasisControl2[SITE_4]= SERDES_EMPHASIS_POST_TAP1;

    FloatM1D Values3(txpins.GetNumPins(),0.51);
    Values3.SetValue(5, FloatM(0.85));
    Values3[SITE_1] = 0.875;
    Values3[SITE_3][2] = 0.33;
    Values3[SITE_2][6] = 0.93;
    Values3[SITE_4] = -0.18;
    FloatM1D readback;
    SERDES.SetEmphasis(txpins, EmphasisControl2, Values3);
    readback = SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP));
    CHECK_EQUAL(Values3[SITE_1], readback[SITE_1]);

    readback = SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1));
    CHECK_EQUAL(Values3[SITE_4], readback[SITE_4]);

    readback = SERDES.GetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2));
    CHECK_EQUAL(Values3[SITE_2], readback[SITE_2]);
    CHECK_EQUAL(Values3[SITE_3], readback[SITE_3]);

    readback = SERDES.GetEmphasis(txpins, EmphasisControl2);
    CHECK_EQUAL(Values3, readback);

    // check Register Write

    LTXC::Helios::EmphasisPreTapConverter preCvt;
    int preTapWeight = preCvt.getHwVal(0.875);

    LTXC::Helios::EmphasisPostTap1Converter tap1Cvt;
    int postTap1Weight = tap1Cvt.getHwVal(-0.625);

    LTXC::Helios::EmphasisPostTap2Converter tap2Cvt;
    int postTap2Weight = tap2Cvt.getHwVal(0.75);

    int expVal = ( ((preTapWeight & 0xFF) << 24) | ((postTap1Weight & 0xFF) << 16) | ((postTap2Weight & 0xFF) << 8) );

    Sites originalSites(ActiveSites);
    RunTime.SetActiveSites(SITE_1);
    Cosmos::ArrayOfInt rdArr(16); // 16 lanes per segment.
    SV3DResourceConverter lanes(allPinsRsrc);
    for(Core::SegmentRsrcIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
        const Core::SitelessHwResource &segLanes(*laneItr);
        reg.setResource(segLanes); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::TX_PREEMPH,  rdArr);
        bool checkResult = checkEqualRdArr(expVal, segLanes, rdArr); // SITE_1 = 8 Lanes
        CHECK_EQUAL(true, checkResult);
        if (!checkResult)
            printRdArr(laneItr.getRegisterBus().getName()+"-Emphasis", rdArr);
    }
    RunTime.SetActiveSites(originalSites);
    for(Core::SegmentRsrcIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
        reg.setResource(*laneItr); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::TX_PREEMPH,  rdArr);
        printRdArr(laneItr.getRegisterBus().getName()+"-Emphasis", rdArr);
    }
}
#endif

#if ENABLE_Equalization
TEST(Equalization)
{ 
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Equalization settings           " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    PinML pins = "AllPins";
    CHECK(pins.Valid());

    PinML rxpins = "All_RX";
    PinML txpins = "All_TX";

    SERDES.GetConstraints(rxpins, SERDES_CONSTR_EQUALIZATION, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HELIOS_EQUALIZATION_MIN, Min_fvalue);
    CHECK_EQUAL(HELIOS_EQUALIZATION_MAX, Max_fvalue);

    SERDES.GetConstraints(rxpins, SERDES_CONSTR_EQUALIZATION_DCGAIN, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HELIOS_EQUALIZATION_DCGAIN_MIN, Min_fvalue);
    CHECK_EQUAL(HELIOS_EQUALIZATION_DCGAIN_MAX, Max_fvalue);

    // default value
    SERDES.SetEqualization(pins, HELIOS_EQUALIZATION_DEFAULT);      
    CHECK_EQUAL(HELIOS_EQUALIZATION_DEFAULT, SERDES.GetEqualization(rxpins));

    SERDES.SetEqualization(pins, HELIOS_EQUALIZATION_DEFAULT, HELIOS_EQUALIZATION_DCGAIN_DEFAULT); 
    FloatM1D eqDCGain(rxpins.GetNumPins());
    CHECK_EQUAL(HELIOS_EQUALIZATION_DEFAULT, SERDES.GetEqualization(rxpins, eqDCGain));   
    CHECK_EQUAL(HELIOS_EQUALIZATION_DCGAIN_DEFAULT, eqDCGain);  

    // constraint errors
    SERDES.SetEqualization(rxpins, HELIOS_EQUALIZATION_MIN-1);
    SERDES.SetEqualization(rxpins, HELIOS_EQUALIZATION_MAX+1);

    SERDES.SetEqualization(rxpins, HELIOS_EQUALIZATION_MIN-1, HELIOS_EQUALIZATION_DCGAIN_MIN-1);
    SERDES.SetEqualization(rxpins, HELIOS_EQUALIZATION_MAX+1, HELIOS_EQUALIZATION_DCGAIN_MAX+1);

    // scalar value
    SERDES.SetEqualization(rxpins[0], 0.45);
    CHECK_EQUAL(0.45, SERDES.GetEqualization(rxpins[0]));   

    SERDES.SetEqualization(rxpins[0], 0.55, 2.0);
    CHECK_EQUAL(0.55, SERDES.GetEqualization(rxpins[0]));
    FloatM eqDCGainSingle;
    CHECK_EQUAL(0.55, SERDES.GetEqualization(rxpins[0], eqDCGainSingle));   
    CHECK_EQUAL(2.0, eqDCGainSingle);   

    SERDES.SetEqualization(rxpins, 0.25);
    CHECK_EQUAL(0.25, SERDES.GetEqualization(rxpins));   

    SERDES.SetEqualization(rxpins, 0.25, 3.0);
    CHECK_EQUAL(0.25, SERDES.GetEqualization(rxpins, eqDCGain));   
    CHECK_EQUAL(3.0, eqDCGain);   

    // set per-pin values
    txpins = "All_TXp";
    rxpins = "All_RXp";
    FloatM1D Values(rxpins.GetNumPins(), 0.4);
    Values.SetValue(5, FloatM(0.678));
    Values[SITE_3] = 0.625;
    Values[SITE_2][2] = 0.45;
    Values[SITE_4][6] = 0.99;
    SERDES.SetEqualization(rxpins, Values);
    CHECK_EQUAL(Values, SERDES.GetEqualization(rxpins) );
    CHECK_EQUAL(Values, SERDES.GetEqualization(txpins) );

    FloatM1D Values_2(rxpins.GetNumPins(), 5.0);
    Values_2.SetValue(5, FloatM(2.33));
    Values_2[SITE_3] = 1.12;
    Values_2[SITE_2][2] = 2.12;
    Values_2[SITE_4][6] = 4.5;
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

    // check Equalization Value
    LTXC::Helios::EqualizationConverter equalCvt;
    int expVal = equalCvt.getHwVal(0.625);
    Sites originalSites(ActiveSites);
    RunTime.SetActiveSites(SITE_3);
    Cosmos::ArrayOfInt rdArr(16); // 16 lanes per segment.
    SV3DResourceConverter lanes(allPinsRsrc);
    for(Core::SegmentRsrcIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
        const Core::SitelessHwResource &segLanes(*laneItr);
        reg.setResource(segLanes); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::RX_EQ_CTRL, rdArr);
        bool checkResult = checkEqualRdArr(expVal, segLanes, rdArr); // SITE_3 = 8 Lanes
        CHECK_EQUAL(true, checkResult);
        if (!checkResult) 
            printRdArr(laneItr.getRegisterBus().getName()+"-Equalization", rdArr);
    }
    RunTime.SetActiveSites(originalSites);
    for(Core::SegmentRsrcIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
        reg.setResource(*laneItr); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::RX_EQ_CTRL, rdArr);
        printRdArr(laneItr.getRegisterBus().getName()+"-Equalization", rdArr);
    }

    // check Equalization DCGain Value
    LTXC::Helios::EqualizationDCGainConverter dcgainCvt;
    expVal = dcgainCvt.getHwVal(1.12);
    RunTime.SetActiveSites(SITE_3);
    for(Core::SegmentRsrcIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
        const Core::SitelessHwResource &segLanes(*laneItr);
        reg.setResource(segLanes); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::RX_EQ_DCGAIN, rdArr);
        bool checkResult = checkEqualRdArr(expVal, segLanes, rdArr); // SITE_3 = 8 Lanes
        CHECK_EQUAL(true, checkResult);
        if (!checkResult) 
            printRdArr(laneItr.getRegisterBus().getName()+"-EqualizationDCGain", rdArr);
    }
    RunTime.SetActiveSites(originalSites);
    for(Core::SegmentRsrcIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
        reg.setResource(*laneItr); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::RX_EQ_CTRL, rdArr);
        printRdArr(laneItr.getRegisterBus().getName()+"-EqualizationDCGain", rdArr);
    }
}
#endif

#if ENABLE_Vod
TEST(Vod)
{ 
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Vod settings                    " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    PinML pins = "AllPins";
    CHECK(pins.Valid());

    PinML rxpins = "All_RX";
    PinML txpins = "All_TX";

    // constraints & default value check 
    SERDES.SetVod   (rxpins, HELIOS_VOD_DEFAULT);
    SERDES.GetConstraints(rxpins, SERDES_CONSTR_VOD, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HELIOS_VOD_MIN, Min_fvalue);
    CHECK_EQUAL(HELIOS_VOD_MAX, Max_fvalue);
    // default value
    CHECK_EQUAL(HELIOS_VOD_DEFAULT, SERDES.GetVod(pins));

    // constraint errors
    SERDES.SetVod(rxpins, HELIOS_VOD_MIN-1);
    SERDES.SetVod(rxpins, HELIOS_VOD_MAX+0.5);

    // scalar value
    SERDES.SetVod(rxpins, 0.3);
    // since pins has same set of TX and RX and TX & RX share same cache, the result be same as passing rxpins
    CHECK_EQUAL(0.3, SERDES.GetVod(pins));

    // No-op for tx pins
    SERDES.SetVod(txpins, 0.42);
    CHECK_EQUAL(0.3, SERDES.GetVod(pins));

    // Mix of rx and tx
    SERDES.SetVod(PinML("port1_T3p + port2_T1n"), 0.42);
    CHECK_EQUAL(0.3, SERDES.GetVod(pins));

    // set RXp and check RXn, TXp, TXn
    rxpins = "port1_R3p";
    SERDES.SetVod(rxpins, 0.12);
    CHECK_EQUAL(0.12, SERDES.GetVod(rxpins) );
    rxpins = "port1_R3n";
    CHECK_EQUAL(0.12, SERDES.GetVod(rxpins) );
    txpins = "port1_T3p + port1_T3n";
    CHECK_EQUAL(0.12, SERDES.GetVod(txpins) );

    // set per-pin values
    txpins = "All_TXp";
    rxpins = "All_RXp";
    FloatM1D Values(rxpins.GetNumPins(), 0.4);
    Values.SetValue(5, FloatM(0.08));
    Values[SITE_1] = 0.2;
    Values[SITE_2][3] = 0.1;
    Values[SITE_5][7] = 0.35;
    
    SERDES.SetVod(rxpins, Values);
    CHECK_EQUAL(Values, SERDES.GetVod(rxpins) );
    CHECK_EQUAL(Values, SERDES.GetVod(txpins) );

    // check Register Write
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    CHECK(!allPinsRsrc.empty());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    int expVal = (0.2/HELIOS_LEVEL_RESOLUTION);
    Sites originalSites(ActiveSites);
    RunTime.SetActiveSites(SITE_1);
    Cosmos::ArrayOfInt rdArr(16); // 16 lanes per segment.
    SV3DResourceConverter lanes(allPinsRsrc);
    for(Core::SegmentRsrcIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
        const Core::SitelessHwResource &segLanes(*laneItr);
        reg.setResource(segLanes); // Read all lanes for each segment.
        reg.dmaRead(HELIOS::SV3D::RX_CMP_THRESV,  rdArr);
        bool checkResult = checkEqualRdArr(expVal, segLanes, rdArr); // SITE_1 = 8 Lanes
        CHECK_EQUAL(true, checkResult);
        if (!checkResult)
            printRdArrDec(laneItr.getRegisterBus().getName()+"-Vod", rdArr);
    }
    RunTime.SetActiveSites(originalSites);
}
#endif

#if ENABLE_Waveform
TEST(Waveform_Negative)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Waveform APIs (Neg)             " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    // load the jitter LB which has pin assignment according to TxGroup 
    Loadboard* lb = (Loadboard *)TR_FindSymbol("JitterTestLB", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("JitterTestLB") );
    }

    UnitTestSetupObjects baseSetup ("PatSetup_3G");
    CHECK(baseSetup.Valid());

    //This loadboard uses only one slot, DataRate is setup for only one slot.  The next test uses my_lb loadboard
    //which utilizes 3 slots.  The DateRate for @slot1 and @slot2 are not set, thereby generates error
}

TEST(Waveform_NegativeCont)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Waveform APIs (Neg)             " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    // load the jitter LB which has pin assignment according to TxGroup 
    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("my_lb") );
    }

    PinML pins = "AllPins";
    CHECK(pins.Valid());

    PinML txpins = "All_TXp";
    PinML rxpins = "All_RXp";
    PinML allpins = "All_TXp + All_RXp";
        
    SERDES.DeleteAllWaveforms();

    SERDES.Connect(allpins, SERDES_DCL_TO_DUT); 
    DatasetStruct RxPrbs15("Compare", "", "PRBS15", "COUNT 1024"); 
    SERDES.DefineDataset("RX_PRBS15", rxpins[0], RxPrbs15);
    SERDES.DefineSequence("Sequence_1", rxpins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset("Sequence_1", "RX_PRBS15"); 
    SERDES.EndSequence("Sequence_1");
    SERDES.Select("Sequence_1");
    SERDES.Prepare();
    SERDES.Start("Sequence_1", false); // -ve no Active DataRate set for @slot1 and @slot2

    SERDES.DeleteAllWaveforms();
}

TEST(Waveform)
{ 
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Waveform APIs                   " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    // load the jitter LB which has pin assignment according to TxGroup 
    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("my_lb") );
    }

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup prbsSetup ("PrbsBasicSetup");
    CHECK(prbsSetup.Valid());

    PinML pins = "AllPins";
    CHECK(pins.Valid());

    PinML txpins = "All_TXp";
    PinML rxpins = "All_RXp";
    PinML allpins = "All_TXp + All_RXp";
        
    SERDES.DeleteAllWaveforms();
    StringS1D waveformNames = SERDES.GetWaveformNames(pins[0]);
    CHECK_EQUAL(0, waveformNames.GetSize());

    // DefineCaptureWaveform()
    SERDES.DefineCaptureWaveform("CaptureWaveform", pins, 1024); // -ve test
    waveformNames = SERDES.GetWaveformNames(pins[0]);
    CHECK_EQUAL(0, waveformNames.GetSize());

    // DefineSendWaveform() - M1D/M2D
    UnsignedM1D symbolDataM1D(1024, 0x02AA02AA);
    SERDES.DefineSendWaveform("SendWaveform", txpins, symbolDataM1D);
    UnsignedM2D symbolDataM2D(symbolDataM1D);
    SERDES.DefineSendWaveform("SendWaveform2", txpins, symbolDataM1D);
    waveformNames = SERDES.GetWaveformNames(pins[0]);
    CHECK_EQUAL(2, waveformNames.GetSize());

    // DeleteWaveform()
    SERDES.DeleteWaveform(waveformNames[0]);
    waveformNames = SERDES.GetWaveformNames(pins[0]);
    CHECK_EQUAL(1, waveformNames.GetSize());

    // DeleteAllWaveforms() & GetWaveformNames()
    SERDES.DeleteAllWaveforms();
    waveformNames = SERDES.GetWaveformNames(pins[0]);
    CHECK_EQUAL(0, waveformNames.GetSize());

    // ReadWaveform();
    SERDES.Connect(allpins, SERDES_DCL_TO_DUT);   
    DatasetStruct RxPrbs15("Compare", "", "PRBS15", "COUNT 1024"); 
    SERDES.DefineDataset("RX_PRBS15", rxpins[0], RxPrbs15);
    SERDES.DefineSequence("Sequence_1", rxpins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset("Sequence_1", "RX_PRBS15");
    SERDES.EndSequence("Sequence_1");

    SERDES.Select("Sequence_1");
    SERDES.Prepare();

    SERDES.Start("Sequence_1", false);
    SERDES.WaitForSequenceResult("Sequence_1", "RX_PRBS15", TM_PASS); // -ve Waiting for a Waveform within a sequence is not supported by Helios
    SERDES.WaitForSequenceResult("Sequence_1", TM_PASS);
    UnsignedM2D acqDataM2D(1024, 0);
    UnsignedM2D expDataM2D(1024, 0);
    SERDES.ReadWaveform("Sequence_1", "RX_PRBS15", acqDataM2D, expDataM2D);
    UnsignedM1D acqDataM1D(1024, 0);
    UnsignedM1D expDataM1D(1024, 0);
    SERDES.ReadWaveform("Sequence_1", "RX_PRBS15", acqDataM1D, expDataM1D); // When M1D is passed in, data for first pin is returned
    CHECK_EQUAL(expDataM2D, acqDataM2D);
    CHECK_EQUAL(expDataM1D, acqDataM1D);
    
    // GetSequenceNames()
    StringS1D sequenceNames = SERDES.GetSequenceNames(rxpins[0]);
    CHECK_EQUAL(1, sequenceNames.GetSize());
    
    // GetSeqEntryCount()
    UnsignedS seqEntryCount = SERDES.GetSeqEntryCount("Sequence_1");
    CHECK_EQUAL(1, seqEntryCount.GetScalarValue());
    // GetSeqEntrySettings()
    StringS seqEntrySettings = SERDES.GetSeqEntrySettings("Sequence_1", 0, true);
    std::cout << "settings ..." << seqEntrySettings << std::endl;
}
#endif

#if ENABLE_Dataset
TEST(Dataset)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Dataset settings             " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    PinML pins = "AllPins";
    CHECK(pins.Valid());

    PinML rxpins = "All_RX";
    PinML txpins = "All_TX";

    // DefineDataset() - without SymbolData & SymbolInstruction

    // Mode
    std::vector<std::string> invalidModes = {"","Dummy","Acquire","Mask"};
    for (int i = 0; i < invalidModes.size(); ++i) {
        DatasetStruct DS_1(invalidModes[i].c_str(), "SRAM", "PRBS15", "COUNT 16"); // -ve 
        SERDES.DefineDataset("Set_1", txpins, DS_1);
        SERDES.DeleteAllWaveforms();
    }
    DatasetStruct DS_10("Drive", "SRAM", "PRBS15", "COUNT 16"); // +ve 
    SERDES.DefineDataset("Set_1", txpins, DS_10);
    DatasetStruct DS_11("CompaRe", "SRAM", "PRBS15", "COUNT 16"); // +ve 
    SERDES.DefineDataset("Set_2", rxpins, DS_11);
    SERDES.DeleteAllWaveforms();

    // Location
    std::vector<std::string> invalidLocations = {"DRAM"};
    for (int i = 0; i < invalidLocations.size(); ++i) {
        DatasetStruct DS_1("Drive", invalidLocations[i].c_str(), "PRBS15", "COUNT 16"); // -ve 
        SERDES.DefineDataset("Set_1", txpins, DS_1);
        SERDES.DeleteAllWaveforms();
    }
    std::vector<std::string> validLocations = {"","SRAM"};
    for (int i = 0; i < validLocations.size(); ++i) {
        DatasetStruct DS_1("Drive", validLocations[i].c_str(), "PRBS15", "COUNT 16"); // +ve 
        SERDES.DefineDataset("Set_1", txpins, DS_1);
        SERDES.DeleteAllWaveforms();
    }
    DatasetStruct DS_20("Drive", UTL_VOID, "PRBS15", "COUNT 16"); // +ve 
    SERDES.DefineDataset("Set_1", txpins, DS_20);
    SERDES.DeleteAllWaveforms();

    // BuiltIn Patterns
    std::vector<std::string> invalidBuiltIns = {"","Dummy"}; 
    for (int i = 0; i < invalidBuiltIns.size(); ++i) {
        DatasetStruct DS_1("Drive", "SRAM",  invalidBuiltIns[i].c_str(), "COUNT 16"); // -ve 
        SERDES.DefineDataset("Set_1", txpins, DS_1);
        SERDES.DeleteAllWaveforms();
    }
    std::vector<std::string> validBuiltIns = {"PRBS5","PRBS5_INV","PRBS7","PRBS7_INV","PRBS9","PRBS9_INV",
                                              "PRBS11","PRBS11_INV","PRBS13","PRBS13_INV","PRBS15","PRBS15_INV",
                                              "PRBS21","PRBS21_INV","PRBS23","PRBS23_INV","PRBS31","PRBS31_INV",
                                              "TOGGLE","ALL_ONE","ALL_ZERO","K28_5"}; 

    // Positive test exercising each of the built-in patterns
    SERDES.Connect(pins, SERDES_DCL_TO_DUT);
    for (int i = 0; i < validBuiltIns.size(); ++i) {

        DatasetStruct TX_DataStruct ("Drive", "SRAM",  validBuiltIns[i].c_str(), "COUNT 16"); // +ve 
        SERDES.DefineDataset  	    ("TX_DataSet", txpins, TX_DataStruct);
	SERDES.DefineSequence 	    ("TX_Sequence", txpins, SERDES_DISPARITY_NONE, 32);
	SERDES.AddDataset     	    ("TX_Sequence", "TX_DataSet"); 
	SERDES.EndSequence    	    ("TX_Sequence");
	SERDES.Select               ("TX_Sequence");

        DatasetStruct RX_DataStruct ("Compare", "SRAM",  validBuiltIns[i].c_str(), "COUNT 16, TRACK ON"); // +ve 
        SERDES.DefineDataset  	    ("RX_DataSet", rxpins, RX_DataStruct);
	SERDES.DefineSequence 	    ("RX_Sequence", rxpins, SERDES_DISPARITY_NONE, 32);
	SERDES.AddDataset     	    ("RX_Sequence", "RX_DataSet"); 
	SERDES.EndSequence    	    ("RX_Sequence");
	SERDES.Select               ("RX_Sequence");

	SERDES.Prepare ();
        SERDES.Start                ("TX_Sequence", false);
	SERDES.Start                ("RX_Sequence", false);
	SERDES.StopAll ();

        SERDES.DeleteAllWaveforms();
    }  
    SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);   

    // Dataset Instructions
    // Notes_1: The Dataset config is validated by Generic Layer(common error conditions for all instruments) followed by 
    //          Physical Layer (instrument specific error conditions).  Certain instructions are applicable for Tx/Rx only.  
    //          Some instructions could pass this test in Generic Layer yet fail in Physical Layer for specific instrument.
    //          If the config fails Generic Layer, validation stops at that level.
    // Notes_2: To get past COUNT error (enforced by Generic Layer), COUNT is added along with other instructions. 
    // Notes_3: To get past Tx/Rx validation in Generic Layer, instructions are tested with Tx/Rx setup. 
    std::vector<std::string> invalidInstructions_tx = {"", "COUNT 16, Dummy", "COUNT 16, SUB 2", "COUNT 16, OOB ON", "COUNT 16, TRACK OFF", "COUNT 16, TRACK ON", "COUNT 16, JITTER OFF", "COUNT 16, EYEMASK OFF", "COUNT 16, EYEMASK ON", "COUNT 16, CMODE ACQ", "COUNT 16, LOOP", "COUNT 16, ENDLOOP", "COUNT 16, KA", "COUNT 16, INIT 1"}; 
    for (int i = 0; i < invalidInstructions_tx.size(); ++i) {
        DatasetStruct DS_1("Drive", "SRAM",  "PRBS15", invalidInstructions_tx[i].c_str()); // -ve 
        SERDES.DefineDataset("Set_1", txpins, DS_1);
        SERDES.DeleteAllWaveforms();
    }
    std::vector<std::string> invalidInstructions_rx = {"COUNT 16, SYNC ON", "COUNT 16, MATCH1 ON", "COUNT 16, MATCH2 ON", "COUNT 16, MATCH3 ON", "COUNT 16, MATCH4 ON", "COUNT 16, EYEMASK OFF"}; 
    for (int i = 0; i < invalidInstructions_rx.size(); ++i) {
        DatasetStruct DS_1("Compare", "SRAM",  "PRBS15", invalidInstructions_rx[i].c_str()); // -ve 
        SERDES.DefineDataset("Set_1", rxpins, DS_1);
        SERDES.DeleteAllWaveforms();
    }

    std::vector<std::string> validInstructions_tx = {"COUNT 16, RPT 5", "COUNT 16, JITTER ON", "COUNT 16"}; 
    for (int i = 0; i < validInstructions_tx.size(); ++i) {
        DatasetStruct DS_1("Drive", "SRAM",  "PRBS15", validInstructions_tx[i].c_str()); // +ve 
        SERDES.DefineDataset("Set_1", txpins, DS_1);
        SERDES.DeleteAllWaveforms();
    }
    std::vector<std::string> validInstructions_rx = {"COUNT 16, TRACK ON, EYEMASK ON", "COUNT 16, TRACK OFF" }; 
    for (int i = 0; i < validInstructions_rx.size(); ++i) {
        DatasetStruct DS_1("Compare", "SRAM",  "PRBS15", validInstructions_rx[i].c_str()); // +ve 
        SERDES.DefineDataset("Set_1", rxpins, DS_1);
        SERDES.DeleteAllWaveforms();
    }

    // Misc

    // -ve Acquire without COUNT is checked by generic layer, before erroring out for Acquire/Mask in physical layer
    DatasetStruct DS_50("Acquire", "", "PRBS15", ""); 
    SERDES.DefineDataset("Set_1", rxpins, DS_50);

    // physical layer validations
    DatasetStruct DS_51("Drive", "", "PRBS15", "COUNT 16"); // -ve Drive with rxpins
    SERDES.DefineDataset("Set_1", rxpins, DS_51);
    DatasetStruct DS_52("Compare", "", "PRBS15", "COUNT 16"); // -ve Compare with txpins
    SERDES.DefineDataset("Set_1", txpins, DS_52);

    // DefineDataset() - with SymbolData & SymbolInstruction

    // validating Symbol Instructions
    std::vector<std::string> invalidSymbolInstructions_tx = {"", "Dummy", "RPT 2", "SUB 2", "OOB ON", "TRACK ON", "TRACK OFF", "JITTER ON", "EYEMASK ON", "EYEMASK OFF", "CMODE ON", "SYNC ON", "MATCH1 ON", "MATCH2 ON", "MATCH3 ON", "MATCH4 ON", "LOOP", "ENDLOOP", "KA", "COUNT 10", "INIT 1"}; 
    for (int i = 0; i < invalidSymbolInstructions_tx.size(); ++i) {
        DatasetStruct DS_1("Drive", "SRAM",  "PRBS15", "COUNT 32"); // -ve 
        UnsignedM1D TxSymbolData(1024, 0x02AA02AA);
        StringS1D TxSymbolInstr (pins.GetNumPins(), invalidSymbolInstructions_tx[i].c_str());
        SERDES.DefineDataset("Set_1", txpins, DS_1, TxSymbolData, TxSymbolInstr);
        SERDES.DeleteAllWaveforms();
    }

    // validating Symbol Instructions
    std::vector<std::string> validSymbolInstructions_tx = {""}; 
    for (int i = 0; i < validSymbolInstructions_tx.size(); ++i) {
        DatasetStruct DS_1("Drive", "SRAM",  "PRBS15", "COUNT 32"); // -ve 
        UnsignedM1D TxSymbolData(1024, 0x02AA02AA);
        StringS1D TxSymbolInstr (pins.GetNumPins(), validSymbolInstructions_tx[i].c_str());
        SERDES.DefineDataset("Set_1", txpins, DS_1, TxSymbolData, TxSymbolInstr);
        SERDES.DeleteAllWaveforms();
    }
}
#endif

#if ENABLE_Wavelet
TEST(Wavelet)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Wavelet settings             " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    PinML pins = "AllPins";
    CHECK(pins.Valid());

    PinML rxpins = "All_RX";
    PinML txpins = "All_TX";

    SERDES.DeleteAllWaveforms();

    // Wavelet Instructions
    std::vector<std::string> invalidInstructions_tx =  {"", "Dummy", "SUB 2", "OOB ON", "TRACK OFF", "TRACK ON", "JITTER OFF", "EYEMASK OFF", "EYEMASK ON", "CMODE ACQ", "SYNC ON", "MATCH1 ON", "MATCH2 ON", "MATCH3 ON", "MATCH4 ON", "LOOP", "ENDLOOP", "KA", "COUNT 16", "INIT 1"}; 
    for (int i = 0; i < invalidInstructions_tx.size(); ++i) {
        UnsignedM1D symbolDataM1D(1024, 0x02AA02AA);
        SERDES.DefineSendWaveform("SendWaveform", txpins, symbolDataM1D);
        SERDES.DefineSequence("Sequence_1", txpins, SERDES_DISPARITY_NONE, 10);
        SERDES.AddWavelet("Sequence_1", "SendWaveform", invalidInstructions_tx[i].c_str()); // -ve
        SERDES.EndSequence("Sequence_1");
        SERDES.DeleteSequence("Sequence_1");
    }

    std::vector<std::string> validInstructions_tx1 = {"RPT 2", "RPT 6",   "JITTER ON"}; 
    std::vector<std::string> validInstructions_tx2 = {"RPT 5", "RPT INF", "JITTER ON"}; 
    for (int i = 0; i < validInstructions_tx2.size(); ++i) {
        SERDES.DefineSequence("Sequence_1", txpins, SERDES_DISPARITY_NONE, 10);
        UnsignedM1D symbolDataM1D(1024, 0x02AA02AA);
        SERDES.DefineSendWaveform("SendWaveform_1", txpins, symbolDataM1D);
        SERDES.AddWavelet("Sequence_1", "SendWaveform_1", validInstructions_tx1[i].c_str()); // +ve
        UnsignedM2D symbolDataM2D(symbolDataM1D);
        SERDES.DefineSendWaveform("SendWaveform_2", txpins, symbolDataM1D);
        SERDES.AddWavelet("Sequence_1", "SendWaveform_2", validInstructions_tx2[i].c_str()); // +ve
        SERDES.EndSequence("Sequence_1");
        SERDES.DeleteSequence("Sequence_1");
    }

    SERDES.DeleteAllWaveforms();
}
#endif

#if ENABLE_Sequence
TEST(Sequence)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Sequence settings             " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    PinML pins = "AllPins";
    CHECK(pins.Valid());

    PinML rxpins = "All_RX";
    PinML txpins = "All_TX";

    SERDES.Connect(pins, SERDES_DCL_TO_DUT);

    // Define Sequences
    DatasetStruct TxPrbs15("Drive", "", "PRBS15", "COUNT 1024"); 
    SERDES.DefineDataset("TX_PRBS15", txpins[0], TxPrbs15);
    SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_8B10B, 10); // -ve test for SERDES_DISPARITY_8B10B
    SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset("TX_Sequence", "TX_PRBS15"); 
    SERDES.EndSequence("TX_Sequence");

    DatasetStruct RxPrbs15("Compare", "", "PRBS15", "COUNT 1024"); 
    SERDES.DefineDataset("RX_PRBS15", rxpins[0], RxPrbs15);
    SERDES.DefineSequence("RX_Sequence", rxpins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset("TX_Sequence", "RX_PRBS15");  // -ve test for Sequence that is not currently open
    
    UnsignedM1D symbolDataM1D(1024, 0x02AA02AA);
    SERDES.DefineSendWaveform("SendWaveform_1", txpins, symbolDataM1D);
    SERDES.AddWavelet("TX_Sequence", "SendWaveform_1", "RPT 2");  // -ve test for Sequence that is not currently open

    SERDES.AddDataset("RX_Sequence", "RX_PRBS15"); 
    SERDES.AddSyncWord("RX_Sequence", rxpins[0], "01010101");
    SERDES.AddMatchWord("RX_Sequence", rxpins[0], "01010101", 1);
    SERDES.EndSequence("RX_Sequence");

    StringS1D txsequenceNames = SERDES.GetSequenceNames(txpins[0]);
    CHECK_EQUAL(1, txsequenceNames.GetSize());

    StringS1D rxsequenceNames = SERDES.GetSequenceNames(rxpins[0]);
    CHECK_EQUAL(1, rxsequenceNames.GetSize());

    // Delete single sequence
    SERDES.DeleteSequence("TX_Sequence");

    txsequenceNames = SERDES.GetSequenceNames(txpins[0]);
    CHECK_EQUAL(0, txsequenceNames.GetSize());

    SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset("TX_Sequence", "TX_PRBS15"); 
    SERDES.EndSequence("TX_Sequence");

    txsequenceNames = SERDES.GetSequenceNames(txpins[0]);
    CHECK_EQUAL(1, txsequenceNames.GetSize());

    rxsequenceNames = SERDES.GetSequenceNames(rxpins[0]);
    CHECK_EQUAL(1, rxsequenceNames.GetSize());

    // Stop all sequences
    SERDES.StopAll();

    // StopAll suppose to force all lanes into HOME_KEEP_ALIVE mode
    SerdesStatusM1D txStatus;
    SerdesStatusM1D txExpStatus(txpins.GetNumPins(), SERDES_STATUS_HOME_KEEP_ALIVE);
    txStatus = SERDES.ReadStatus(txpins, txExpStatus);
    CHECK_EQUAL(txExpStatus, txStatus);
    SerdesStatusM1D rxStatus;
    SerdesStatusM1D rxExpStatus(rxpins.GetNumPins(), SERDES_STATUS_HOME_KEEP_ALIVE);
    rxStatus = SERDES.ReadStatus(rxpins, rxExpStatus);
    CHECK_EQUAL(rxExpStatus, rxStatus);

    // Delete all sequences
    SERDES.DeleteAllSequences();

    txsequenceNames = SERDES.GetSequenceNames(txpins[0]);
    CHECK_EQUAL(0, txsequenceNames.GetSize());

    rxsequenceNames = SERDES.GetSequenceNames(rxpins[0]);
    CHECK_EQUAL(0, rxsequenceNames.GetSize());

    // -ve test for Go/noGo test with TRACK OFF
    SERDES.DeleteAllWaveforms();
    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);
    DatasetStruct RxTrackOff("Compare", "", "PRBS15", "TRACK OFF, COUNT 1024"); 
    SERDES.DefineDataset("RX_PRBS15_TRACK_OFF", rxpins[0], RxTrackOff);
    SERDES.DefineSequence("RX_Sequence", rxpins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset("RX_Sequence", "RX_PRBS15_TRACK_OFF");
    SERDES.EndSequence("RX_Sequence");
    SERDES.Select("RX_Sequence");
    SERDES.Prepare();
    SERDES.Start("RX_Sequence", false);                       // triggers error for "TRACK OFF"

    // -ve test for Pins not connected    
    SERDES.DeleteAllWaveforms();
    SERDES.Disconnect(PinML("port1_R1n"), SERDES_DCL_TO_DUT); 
    DatasetStruct RxStruct("Compare", "", "PRBS15", "TRACK ON, COUNT 1024"); 
    SERDES.DefineDataset("RX_PRBS15", rxpins[0], RxStruct);
    SERDES.DefineSequence("RX_Sequence", rxpins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset("RX_Sequence", "RX_PRBS15");
    SERDES.EndSequence("RX_Sequence");
    SERDES.Select("RX_Sequence");
    SERDES.Prepare();
    SERDES.Start("RX_Sequence", false);                       // triggers error, for "port1_R1n" not connected

    // validating RX Memory size (Max supported by HSI2x = 1,044,480 bits = (1,044,480/512 =) 2,040 pages
    {
        StringS1D RxSymbolInstr(0);
        DatasetStruct RxStruct("Compare", "SRAM", "", "");    

        UnsignedS1D RxSymbolData1(32640, 0x02AA02AA);  // 32640 * 32 = 1044480 +ve
        SERDES.DefineDataset("RX_DS1", rxpins, RxStruct, RxSymbolData1, RxSymbolInstr);

        SERDES.DefineSequence("RX_Sequence", rxpins, SERDES_DISPARITY_NONE, 32); 
        SERDES.AddDataset("RX_Sequence", "RX_DS1"); 
        SERDES.EndSequence("RX_Sequence");
        SERDES.Select("RX_Sequence");
        SERDES.Prepare();
        SERDES.DeleteAllWaveforms();

        UnsignedS1D RxSymbolData2(32000, 0x02AA02AA);  // (DS_2 + DS_3) = 32,640 * 32 = 1,044,480 +ve
        SERDES.DefineDataset("RX_DS2", rxpins, RxStruct, RxSymbolData2, RxSymbolInstr);

        UnsignedS1D RxSymbolData3(640, 0x02BB02BB);  
        SERDES.DefineDataset("RX_DS3", rxpins, RxStruct, RxSymbolData3, RxSymbolInstr);

        SERDES.DefineSequence("RX_Sequence", rxpins, SERDES_DISPARITY_NONE, 32); 
        SERDES.AddDataset("RX_Sequence", "RX_DS2"); 
        SERDES.AddDataset("RX_Sequence", "RX_DS3"); 
        SERDES.EndSequence("RX_Sequence");
        SERDES.Select("RX_Sequence");
        SERDES.Prepare();
        SERDES.DeleteAllWaveforms();


        UnsignedS1D RxSymbolData4(32641, 0x02AA02AA);  // 32,641 * 32 = 1,044,512 -ve
        SERDES.DefineDataset("RX_DS4", rxpins, RxStruct, RxSymbolData4, RxSymbolInstr);

        SERDES.DefineSequence("RX_Sequence", rxpins, SERDES_DISPARITY_NONE, 32); 
        SERDES.AddDataset("RX_Sequence", "RX_DS4"); 
        SERDES.EndSequence("RX_Sequence");
        SERDES.Select("RX_Sequence");
        SERDES.Prepare();
        SERDES.DeleteAllWaveforms();

        SERDES.DeleteAllWaveforms();
        UnsignedS1D RxSymbolData5(32000, 0x02AA02AA);  // (DS_5 + DS_6) = 32,641 * 32 = 1,044,512 -ve
        SERDES.DefineDataset("RX_DS5", rxpins, RxStruct, RxSymbolData5, RxSymbolInstr);

        UnsignedS1D RxSymbolData6(641, 0x02BB02BB);  
        SERDES.DefineDataset("RX_DS6", rxpins, RxStruct, RxSymbolData6, RxSymbolInstr);

        SERDES.DefineSequence("RX_Sequence", rxpins, SERDES_DISPARITY_NONE, 32); 
        SERDES.AddDataset("RX_Sequence", "RX_DS5"); 
        SERDES.AddDataset("RX_Sequence", "RX_DS6"); 
        SERDES.EndSequence("RX_Sequence");
        SERDES.Select("RX_Sequence");
        SERDES.Prepare();
        SERDES.DeleteSequence("RX_Sequence");

        SERDES.DeleteAllSequences();
        SERDES.DeleteAllWaveforms();
    }

    // validating TX Memory size (Max supported by HSI2x = 8,589,930,496 bits = (8,589,930,496/512) = 16,777,208 pages
    { // -ve Requires >124 pattern slots
        SERDES.DeleteAllSequences();
        SERDES.DeleteAllWaveforms();

        StringS1D TxSymbolInstr(0);
        DatasetStruct TxStruct("Drive", "SRAM", "", "");    

        int numSeqs = 11; //1366;
        int numDS = 12;
        int dataId = 0;
        for (int seqId=0; seqId<numSeqs; seqId++) {
            std::stringstream seqName;
            seqName << "Sequence_" << seqId;
            SERDES.DefineSequence(seqName.str().c_str(), txpins, SERDES_DISPARITY_NONE, 32); 

            for (int dsId = 0; dsId<numDS; dsId++) {
                std::stringstream dsName;
                dsName << seqName.str() << "_DS_" << dsId;
                UnsignedS1D TxSymbolData(16384, dataId); dataId++;
                SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData, TxSymbolInstr);
                SERDES.AddDataset(seqName.str().c_str(), dsName.str().c_str()); 
            }
            SERDES.EndSequence(seqName.str().c_str());
            SERDES.Select(seqName.str().c_str());
        }
        SERDES.Prepare();

        SERDES.DeleteAllSequences();
        SERDES.DeleteAllWaveforms();
    }


}
TEST(BertSyncErrThresholdDCVInterface)
{ 

    std::cout << std::endl << "------------------------------------------" << std::endl;
    std::cout              << "Testing BertSyncErrThreshold DCV Interface" << std::endl;
    std::cout              << "------------------------------------------" << std::endl;

    // Check the DCV interface for controlling the BertSyncErrThreshold

    HSI2x_DRIVER * hsi2xDriver(HSI2x_DRIVER::getInstance());
    CHECK (hsi2xDriver != NULL);

    if (hsi2xDriver != NULL) {

        unsigned int ret_value = hsi2xDriver->GetBertSyncErrThreshold ();
        CHECK (ret_value == 3);

        unsigned int value = 10; // change it to non-default value
        hsi2xDriver->SetBertSyncErrThreshold (value);
        ret_value = hsi2xDriver->GetBertSyncErrThreshold ();
        CHECK (ret_value == value);

        value = 1; // Any value < 3 is upgraded to default value of 3 by driver
        hsi2xDriver->SetBertSyncErrThreshold (value);
        ret_value = hsi2xDriver->GetBertSyncErrThreshold ();
        CHECK (ret_value == 3);
    }
}
#endif

#if ENABLE_EyeMeasure
TEST(EyeMeasure)
{ 
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing EyeMeasure settings             " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    PinML pins = "AllPins";
    CHECK(pins.Valid());

    PinML txpins = "All_TXp";
    PinML rxpins = "All_RXp";
    PinML allpins = "All_TXp + All_RXp";

    UTL_DRIVER_MANAGER *driverMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    static UTL_PROPERTY_MANAGER *serdesPM = driverMgr -> GetPropertyManager("serdes");

    UnsignedM1D numTimeReadback;
    UnsignedM1D numLevelReadback;
    FloatM2D timeDataReadback;
    FloatM2D levelDataReadback;
    TMResultM result = TM_PASS;
    UnsignedM2D failData;
    UTL_SERDES_EYE_MEASURE_RESULT_STRUCT eyeMeasureStruct(UTL_SERDES_EYE_MEASURE_GET_SETUP_TASK, result, failData, timeDataReadback, numTimeReadback, levelDataReadback, numLevelReadback);

    // First do a passing 2 point test.
    FloatM1D timeData(2, 0.45);
    timeData.SetValue(1, 0.55);
    FloatM1D levelData(2, 0.3);
    SERDES.SetupEyeMeasure(rxpins, timeData, levelData);

    // Error check with TX pins, Eye's are only valid on RX pins
    SERDES.SetupEyeMeasure(txpins, timeData, levelData);

    // Error check with TX & RX pins, Eye's are only valid on RX pins
    SERDES.SetupEyeMeasure(pins, timeData, levelData);

    // Error check for time constaint for point A
    timeData.SetValue(0, -0.05);
    SERDES.SetupEyeMeasure(rxpins, timeData, levelData);
    timeData.SetValue(0, 0.45);

    // Error Checking - Try to use 5 points (not supported)
    timeData.Resize(5, 0.55, SV_CONTENT_LOSE);
    levelData.Resize(5, 0.3, SV_CONTENT_LOSE);
    SERDES.SetupEyeMeasure(rxpins, timeData, levelData);

    // Error Checking - Try to use different points for Time and Level
    timeData.Resize(4, 0.25, SV_CONTENT_LOSE); // Time: A=25%, B=75%, C=50%, D=50%
    timeData.SetValue(1, 0.75);
    timeData.SetValue(2, 0.50);
    timeData.SetValue(3, 0.50);
    levelData.Resize(6, 0.0, SV_CONTENT_LOSE); // Level: A=0.0, B=0.0, C=0.3, D=(-0.3), E=0.3, F=(-0.3)
    levelData.SetValue(2, 0.3);
    levelData.SetValue(3, -0.3);
    levelData.SetValue(4, 0.3);
    levelData.SetValue(5, -0.3);
    SERDES.SetupEyeMeasure(rxpins, timeData, levelData);

    // Resize Level to same size of Time 
    timeData.Resize(4, SV_CONTENT_KEEP); // Time: A=25%, B=75%, C=50%, D=50%
    levelData.Resize(4, SV_CONTENT_KEEP); // Level: A=0.0, B=0.0, C=0.3, D=(-0.3)

    // Error Checking - Invalid Level Values !(B > A)
    timeData.SetValue(1, 0.24);
    SERDES.SetupEyeMeasure(rxpins, timeData, levelData);
    timeData.SetValue(1, 0.75); // restore

    // Error Checking - Invalid Time Values !(C == D)
    timeData.SetValue(3, 0.45);
    SERDES.SetupEyeMeasure(rxpins, timeData, levelData);
    // Time (C == D)
    timeData.SetValue(3, 0.50);

    // Error Checking - Invalid Level Values !(C > A)
    levelData.SetValue(2, -0.3);
    SERDES.SetupEyeMeasure(rxpins, timeData, levelData);
    // Level (C > A)
    levelData.SetValue(2, 0.3);

    // Sequence setup
    SERDES.Connect(allpins, SERDES_DCL_TO_DUT);
    enum { BitSize32 = 32 };
    DatasetStruct DS_1("Compare", "", "PRBS15", "COUNT 16"); //16 * 32k = 512kbits.
    SERDES.DefineDataset("Set_1", rxpins, DS_1);

    SERDES.DefineSequence("Sequence_1", rxpins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset("Sequence_1", "Set_1"); 
    SERDES.EndSequence("Sequence_1");
    SERDES.Select("Sequence_1");
    SERDES.Prepare();

    // Step_1 : write all rxpins to 4 points and do EyeMeasure
    // Time: A=25%, B=75%, C=50%, D=50%  
    // Level: A=0.0, B=0.0, C=0.3, D=(-0.3)
    SERDES.SetupEyeMeasure(rxpins, timeData, levelData);

    SERDES.Start("Sequence_1", false);
    TMResultM waitStatus = SERDES.WaitForSequenceResult("Sequence_1", TM_PASS);    

    // check result
    result = SERDES.ReadEyeMeasureResult(rxpins);
    CHECK_EQUAL(TM_PASS, result);
    result = SERDES.ReadEyeMeasureResult(rxpins, failData);
    CHECK_EQUAL(TM_PASS, result);
    CHECK_EQUAL(0, failData);

    // check user data
    serdesPM->ReadProperty(UTL_SERDES_PR_EYE_MEASURE_READ_RESULT, rxpins, eyeMeasureStruct); 
    CHECK(numTimeReadback.GetSize() > 0);   
    CHECK_CLOSE(timeData, timeDataReadback[1], 1e-6);
    CHECK(numLevelReadback.GetSize() > 0);
    CHECK_CLOSE(levelData, levelDataReadback[1], 1e-6);

    // store this value for Step_4
    FloatM1D oldTimeData(timeDataReadback[1]); 
    FloatM1D oldLevelData(levelDataReadback[1]); 

    // Step_2 : change 2 pins to 2 points and do EyeMeasure
    timeData.Resize(2, 0.4, SV_CONTENT_LOSE); // A=40%, B=65%
    timeData.SetValue(1, 0.65);
    levelData.Resize(2, 0.22, SV_CONTENT_LOSE); // A=0.22, B=0.22
    SERDES.SetupEyeMeasure(PinML("port1_R3p + port2_R1p"), timeData, levelData);

    DatasetStruct DS_2("Compare", "", "PRBS15", "COUNT 16"); //16 * 32k = 512kbits.
    SERDES.DefineDataset("Set_2", PinML("port1_R3p + port2_R1p"), DS_1);
    SERDES.DefineSequence("Sequence_2", PinML("port1_R3p + port2_R1p"), SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset("Sequence_2", "Set_2"); 
    SERDES.EndSequence("Sequence_2");
    SERDES.Select("Sequence_1"); // Keep Sequence_1 and Sequence_2 loaded in memory.
    SERDES.Select("Sequence_2");
    SERDES.Prepare();

    SERDES.Start("Sequence_2", false);
    waitStatus = SERDES.WaitForSequenceResult("Sequence_1", TM_PASS);

    // check result
    result = SERDES.ReadEyeMeasureResult(PinML("port1_R3p + port2_R1p"));
    CHECK_EQUAL(TM_PASS, result);
    result = SERDES.ReadEyeMeasureResult(PinML("port1_R3p + port2_R1p"), failData);
    CHECK_EQUAL(TM_PASS, result);
    CHECK_EQUAL(0, failData);

    // check user data
    serdesPM->ReadProperty(UTL_SERDES_PR_EYE_MEASURE_READ_RESULT, PinML("port1_R3p + port2_R1p"), eyeMeasureStruct);   
    CHECK_CLOSE(timeData, timeDataReadback[1], 1e-6);
    CHECK_CLOSE(levelData, levelDataReadback[1], 1e-6);

    // Step_3 : Try to do EyeMeasure on all rxpins again, should result in error message since 2 pins have different number of test points
    SERDES.Stop("Sequence_1");
    SERDES.Start("Sequence_1", false);

    // Step_4 : fix the length of 2 pins and do EyeMeasure on all rxpins again,
    serdesPM->ReadProperty(UTL_SERDES_PR_EYE_MEASURE_READ_RESULT, rxpins, eyeMeasureStruct); 
    timeData.Resize(4, 0.4, SV_CONTENT_LOSE); // Time: A=40%, B=65%, C=52%, D=52%
    timeData.SetValue(1, 0.65);
    timeData.SetValue(2, 0.52);
    timeData.SetValue(3, 0.52);
    levelData.Resize(4, 0.22, SV_CONTENT_LOSE); // Level: A=0.22, B=0.22, C=0.4, D=(-0.4)
    levelData.SetValue(2, 0.4);
    levelData.SetValue(3, -0.4);

    SERDES.SetupEyeMeasure(PinML("port1_R3p + port2_R1p"), timeData, levelData);
    SERDES.Stop("Sequence_1");
    SERDES.Start("Sequence_1", false);
    waitStatus = SERDES.WaitForSequenceResult("Sequence_1", TM_PASS);

    // check result
    result = SERDES.ReadEyeMeasureResult(rxpins);
    CHECK_EQUAL(TM_PASS, result);
    result = SERDES.ReadEyeMeasureResult(rxpins, failData);
    CHECK_EQUAL(TM_PASS, result);
    CHECK_EQUAL(0, failData);

    // check user data
    serdesPM->ReadProperty(UTL_SERDES_PR_EYE_MEASURE_READ_RESULT, rxpins, eyeMeasureStruct); 
    CHECK_CLOSE(oldTimeData, timeDataReadback[1], 1e-6);
    CHECK_CLOSE(oldLevelData, levelDataReadback[1], 1e-6);

    CHECK_CLOSE(timeData, timeDataReadback[2], 1e-6);
    CHECK_CLOSE(levelData, levelDataReadback[2], 1e-6);

    // Step_5: clears EyeMeasure setup when both TimeArray and LevelArray are UTL_VOID, otherwise throws error
    SERDES.SetupEyeMeasure(rxpins, timeData, UTL_VOID);
    SERDES.Stop("Sequence_1");
    SERDES.Start("Sequence_1", false);

    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, levelData);
    SERDES.Stop("Sequence_1");
    SERDES.Start("Sequence_1", false);

    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);
    SERDES.Stop("Sequence_1");
    SERDES.Start("Sequence_1", false);

    // check user data
    serdesPM->ReadProperty(UTL_SERDES_PR_EYE_MEASURE_READ_RESULT, rxpins, eyeMeasureStruct); 
    CHECK_EQUAL(0, numTimeReadback);
    CHECK_EQUAL(0, numLevelReadback);

    int xdim = 11, ydim=25;
    FloatM1D timeMaskN(xdim*ydim);
    FloatM1D levelMaskN(xdim*ydim);
    for(int x(0), i(0); x<xdim; ++x)
        for(int y(0); y<ydim; ++y, ++i) {
            levelMaskN.SetValue(i, (x*-0.1)+0.5); // Volt hi to low to match print method.
            timeMaskN .SetValue(i, (y*0.05)-0.1); // Time -10% to 110% left to right to match print method.
        }
    SERDES.SetupEyeMeasure(rxpins, timeMaskN, levelMaskN);
    SERDES.Stop("Sequence_1");
    SERDES.Start("Sequence_1", false);
    result = SERDES.WaitForSequenceResult("Sequence_1", TM_FAIL);
    CHECK_EQUAL(result, TMResultM(TM_FAIL)); // Expect pass&Fail counts.
    UnsignedM2D eyeMaskRslt(rxpins.GetNumPins(), 0);
    SERDES.ReadEyeMeasureResult(rxpins, eyeMaskRslt);
    CHECK_EQUAL(eyeMaskRslt.GetSize(1), xdim*ydim); // Expect matching error counts.
    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "EyeMeasureShmoo: After EyeMask scan");
    }
    serdesPM->ReadProperty(UTL_SERDES_PR_EYE_MEASURE_READ_RESULT, rxpins, eyeMeasureStruct); 
    int expSize(ydim*xdim);
    CHECK_EQUAL(expSize, numTimeReadback);
    CHECK_EQUAL(expSize, numLevelReadback);

    // Negative test for exceeding the UI limit
    timeMaskN.SetValue (0, -0.06);
    SERDES.SetupEyeMeasure(rxpins, timeMaskN, levelMaskN); // -ve

    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);
    serdesPM->ReadProperty(UTL_SERDES_PR_EYE_MEASURE_READ_RESULT, rxpins, eyeMeasureStruct); 
    CHECK_EQUAL(0, numTimeReadback);
    CHECK_EQUAL(0, numLevelReadback);

    // Test scan interface.
    FloatM1D strLev(1, -0.5);
    FloatM1D stpLev(1,  0.5);
    FloatM1D strTim(1, -0.1);
    FloatM1D stpTim(1,  1.1);
    FloatM1D numTim(1, ydim);
    FloatM1D numLev(1, xdim);
    SERDES.SetupEyeMeasure(rxpins, strTim, stpTim, numTim, strLev, stpLev, numLev);

    SERDES.Stop("Sequence_1");
    SERDES.Start("Sequence_1", false);
    result = SERDES.WaitForSequenceResult("Sequence_1", TM_FAIL);
    CHECK_EQUAL(result, TMResultM(TM_FAIL)); // Expect pass&Fail counts.
    UnsignedM2D eyeScanRslt(rxpins.GetNumPins(), 0);
    SERDES.ReadEyeMeasureResult(rxpins, eyeScanRslt);
    CHECK_EQUAL(eyeScanRslt.GetSize(1), xdim*ydim); // Expect matching error counts.

    serdesPM->ReadProperty(UTL_SERDES_PR_EYE_MEASURE_READ_RESULT, rxpins, eyeMeasureStruct); 
    CHECK_EQUAL(ydim, numTimeReadback);
    CHECK_EQUAL(xdim, numLevelReadback);

    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "EyeMeasureShmoo: After EyeScan");
    }

    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);
    SERDES.Stop("Sequence_1");
    SERDES.Start("Sequence_1", false);

    serdesPM->ReadProperty(UTL_SERDES_PR_EYE_MEASURE_READ_RESULT, rxpins, eyeMeasureStruct); 
    CHECK_EQUAL(0, numTimeReadback);
    CHECK_EQUAL(0, numLevelReadback);
}
#endif

#if ENABLE_BitStreamCapture
TEST(BitStreamCapture)
{ 
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing BitStream Capture               " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    PinML pins = "AllPins";
    CHECK(pins.Valid());

    PinML txpins = "All_TXp";
    PinML rxpins = "All_RXp";
    PinML rxpins_2 = "port1_RXp + port2_RXp";    // rxpins_2 used to trigger a pin expansion in an error message
    PinML allpins = "All_TXp + All_RXp";

    UTL_DRIVER_MANAGER *driverMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    static UTL_PROPERTY_MANAGER *serdesPM = driverMgr -> GetPropertyManager("serdes");

    // Error check with TX pins, BitStreamCapture is only valid on RX pins
    int numUI(5);
    SERDES.SetupBitStreamCapture(txpins, numUI);
    // Error check with TX & RX pins, BitStreamCapture is only valid on RX pins
    SERDES.SetupBitStreamCapture(pins, numUI);
    // Error check for numUT (valid: 1<=numUI<=512)
    numUI = 520;
    SERDES.SetupBitStreamCapture(rxpins_2, numUI);  // rxpins_2 causes pin expansion in error message

    // Sequence setup
    SERDES.Connect(allpins, SERDES_DCL_TO_DUT);
    enum { BitSize32 = 32 };
    DatasetStruct DS_1("Compare", "", "PRBS15", "COUNT 16"); //16 * 32k = 512kbits.
    StringS dsName("RX_DS1");
    SERDES.DefineDataset(dsName, rxpins, DS_1);

    StringS seqName("RX_Sequence");
    SERDES.DefineSequence(seqName, rxpins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset(seqName, dsName); 
    SERDES.EndSequence(seqName);
    SERDES.Select(seqName);
    SERDES.Prepare();

    // setup all pins to capture 5 numUIs
    numUI=5;
    PinML pins1("port1_R1p + port2_R1p");
    SERDES.SetupBitStreamCapture(pins1, numUI);

    // change 2 pins to have different numUIs
    int numUI_2 =112;
    PinML pins2("port1_R2p + port2_R2p");
    SERDES.SetupBitStreamCapture(pins2, numUI_2);

    // Step_1: Start sequence with different numUIs for 2 set of pins
    SERDES.Start(seqName, false);
    SERDES.WaitForSequenceResult(seqName, TM_PASS);    
    SERDES.Stop(seqName);

    // Step_2: Read BitStreamCapture data
    int numPins=2;
    UnsignedM2D captureData1(numPins, numUI);
    UnsignedM2D expCaptureData1(numPins, numUI);

    // 2.1 Error check for pins that do not have capture setup
    PinML pins3("port1_R3p + port2_R3p");
    SERDES.ReadBitStreamCapture(pins3, captureData1, expCaptureData1);

    // 2.2 Error check for partial pins with capture setup
    PinML pins4("port1_R1p + port2_R3p");
    SERDES.ReadBitStreamCapture(pins4, captureData1, expCaptureData1);

    // 2.3 Error check for pins with different number of numUIs
    PinML pins5("port1_R1p + port2_R2p");
    SERDES.ReadBitStreamCapture(pins5, captureData1, expCaptureData1);

    // Step_3: read pins with numUI=5 and numUI=112 individually, no errors
    SERDES.ReadBitStreamCapture(pins1, captureData1, expCaptureData1);
    CHECK_EQUAL(expCaptureData1, captureData1);

    UnsignedM2D captureData2(numPins, numUI_2);
    UnsignedM2D expCaptureData2(numPins, numUI_2);
    SERDES.ReadBitStreamCapture(pins2, captureData2, expCaptureData2);
    CHECK_EQUAL(expCaptureData2, captureData2);

    // Step_4: Clear setup for 1 pin from pins1 and try to read capture data, should result in error
    SERDES.ClearBitStreamCapture("port1_R1p");
    SERDES.ReadBitStreamCapture(pins1, captureData1, expCaptureData1);
    CHECK_EQUAL(expCaptureData1, captureData1);

    SERDES.ClearBitStreamCapture(rxpins);
    SERDES.Stop(seqName);
    SERDES.DeleteAllWaveforms();
}
#endif

#if ENABLE_AnalogCapture
TEST(AnalogCapture)
{ 
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Analog Capture                  " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    PinML pins = "AllPins";
    CHECK(pins.Valid());

    PinML txpins = "All_TXp";
    PinML rxpins = "All_RXp";
    PinML allpins = "All_TXp + All_RXp";

    UTL_DRIVER_MANAGER *driverMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    static UTL_PROPERTY_MANAGER *serdesPM = driverMgr -> GetPropertyManager("serdes");

    UnsignedS numUI(60);
    FloatS minVod(-0.55);
    FloatS maxVod(+0.55);
    UnsignedS uiOffset(0);

    // Error check with TX pins, Analog Capture is only valid on RX pins
    SERDES.SetupAnalogCapture(txpins, numUI, minVod, maxVod, uiOffset);
    // Error check with TX & RX pins, Analog Capture is only valid on RX pins
    SERDES.SetupAnalogCapture(allpins, numUI, minVod, maxVod, uiOffset);  // using allpins causes pin expansion in error message
    // Error check for numUT (valid: 0<numUI)
    UnsignedS numUI_err = 0;
    SERDES.SetupAnalogCapture(rxpins, numUI_err, minVod, maxVod, uiOffset);
    // Error check for MinVoltage (valid: HELIOS_VOD_MIN<MinVoltage<HELIOS_VOD_MAX)
    FloatS minVod_err = HELIOS_VOD_MIN - 0.1;
    SERDES.SetupAnalogCapture(rxpins, numUI, minVod_err, maxVod, uiOffset);
    // Error check for MinVoltage (valid: HELIOS_VOD_MIN<MaxVoltage<HELIOS_VOD_MAX)
    FloatS maxVod_err = HELIOS_VOD_MAX + 0.1;
    SERDES.SetupAnalogCapture(rxpins, numUI, minVod, maxVod_err, uiOffset);
    // Error check for MaxVoltage > MinVoltage
    minVod_err = maxVod;
    maxVod_err = minVod;
    SERDES.SetupAnalogCapture(rxpins, numUI, minVod_err, maxVod_err, uiOffset);

    // Sequence setup
    SERDES.Connect(allpins, SERDES_DCL_TO_DUT);
    enum { BitSize32 = 32 };
    DatasetStruct DS_1("Compare", "", "PRBS13", "COUNT 16"); //16 * 32k = 512kbits.
    StringS dsName("RX_DS1");
    SERDES.DefineDataset(dsName, rxpins, DS_1);

    StringS seqName("RX_Sequence");
    SERDES.DefineSequence(seqName, rxpins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset(seqName, dsName); 
    SERDES.EndSequence(seqName);
    SERDES.Select(seqName);
    SERDES.Prepare();

    // setup all pins to capture 5 numUIs
    numUI = 5;
    PinML pins1("port1_R1p + port2_R1p");
    SERDES.SetupAnalogCapture(pins1, numUI, minVod, maxVod, uiOffset);

    // change 2 pins to have different numUIs
    numUI = 112;
    PinML pins2("port1_R2p + port2_R2p");
    SERDES.SetupAnalogCapture(pins2, numUI, minVod, maxVod, uiOffset);

    // Step_1: Start sequence with different numUIs for 2 set of pins
    SERDES.Start(seqName, false);
    SERDES.WaitForSequenceResult(seqName, TM_PASS);    
    SERDES.Stop(seqName);

    // Step_2: Read Analog Capture data
    int numPins=2;
    int numSamples = 4096;
    FloatM2D captureData1(numPins, numSamples, 0);
    FloatM2D expCaptureData1(numPins, numSamples,  0);
    FloatM1D sampleInterval(numPins, 0.0);
    FloatM1D expSampleInterval(numPins, 0);

    // 2.1 Error check for pins that do not have capture setup
    PinML pins3("port1_R3p + port2_R3p");
    SERDES.ReadAnalogCapture(pins3, captureData1, sampleInterval, expCaptureData1, expSampleInterval);

    // 2.2 Error check for partial pins with capture setup
    PinML pins4("port1_R1p + port2_R3p");
    SERDES.ReadAnalogCapture(pins4, captureData1, sampleInterval, expCaptureData1, expSampleInterval);

    // 2.3 Error check for pins with different number of numUIs
    PinML pins5("port1_R1p + port2_R2p");
    SERDES.ReadAnalogCapture(pins5, captureData1, sampleInterval, expCaptureData1, expSampleInterval);

    // Step_3: read pins with numUI=5 and numUI=112 individually, no errors
    SERDES.ReadAnalogCapture(pins1, captureData1, sampleInterval, expCaptureData1, expSampleInterval);

    numSamples = 4096*2;
    FloatM2D captureData2(numPins, numSamples, 0);
    FloatM2D expCaptureData2(numPins, numSamples,  0);
    SERDES.ReadAnalogCapture(pins2, captureData2, sampleInterval, expCaptureData2, expSampleInterval);

    // Step_4: Clear setup for 1 pin from pins1 and try to read capture data, should result in error
    SERDES.ClearAnalogCapture("port1_R1p");
    SERDES.ReadAnalogCapture(pins1, captureData1, sampleInterval, expCaptureData1, expSampleInterval);

    SERDES.ClearAnalogCapture(rxpins);
    SERDES.DeleteAllWaveforms();


    // Run Analog Capture on K28.5 (no testing, added for GCOV) --------------------------------------------
    // Stand alone test from the previous unit-test code above
    DatasetStruct DStruct_2   ("Compare", "", "K28_5", "COUNT 16, TRACK ON");
    SERDES.DefineDataset      ("DSet_2", rxpins, DStruct_2);
    SERDES.DefineSequence     ("RX_Sequence", rxpins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset         ("RX_Sequence", "DSet_2");
    SERDES.EndSequence        ("RX_Sequence");

    SERDES.SetupAnalogCapture (rxpins, numUI, minVod, maxVod_err, uiOffset);
    SERDES.Select             ("RX_Sequence");
    SERDES.Prepare();
    SERDES.Start              ("RX_Sequence", false);
    SERDES.DeleteSequence     ("RX_Sequence");
    SERDES.ClearAnalogCapture (rxpins);


    // Run Analog Capture on User Defined Data (no testing, added for GCOV) --------------------------------
    // Stand alone test from the previous unit-test code above
    UnsignedS2D PatData (rxpins.GetNumPins(), 2);
    PatData[0][0] = 0x2b936;
    PatData[1][0] = 0x2c946;
    PatData[2][0] = 0x2d956;
    PatData[3][0] = 0x2e966;
    PatData[0][1] = 0x5b939;
    PatData[1][1] = 0x5c949;
    PatData[2][1] = 0x5d959;
    PatData[3][1] = 0x5e969;
    StringS1D Instruction (0);
    DatasetStruct DStruct_3   ("Compare", "SRAM", "", "COUNT 1024, TRACK ON");
    SERDES.DefineDataset      ("DSet_3", rxpins, DStruct_3, PatData, Instruction);
    SERDES.DefineSequence     ("RX_Sequence", rxpins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset         ("RX_Sequence", "DSet_3");
    SERDES.EndSequence        ("RX_Sequence");

    SERDES.SetupAnalogCapture (rxpins, numUI, minVod, maxVod_err, uiOffset);
    SERDES.Select             ("RX_Sequence");
    SERDES.Prepare();
    SERDES.Start              ("RX_Sequence", false);
    SERDES.DeleteSequence     ("RX_Sequence");
    SERDES.ClearAnalogCapture (rxpins);

    SERDES.DeleteAllWaveforms();

}
#endif

namespace {
void performPatTest(int runcount) {
    std::cout << std::endl << "----------------------------------------" << std::endl;
    if (runcount > 0)  
        std::cout              << "Re-running User Pattern Test (20Bit per Symbol) " << std::endl;
    else
        std::cout              << "Performing User Pattern Test (20Bit per Symbol) " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    PinML txpins("All_TX");
    PinML rxpins("All_RX");
    PinML allpins(txpins+rxpins);

    enum { BitSize20 = 20 };
    Cosmos::CpuTickTime tagSetup0;
    SERDES.SetVswing(txpins, 0.8);  // VSwing   = 800mV
    SERDES.SetVod   (rxpins, 0.0);  // VThresh  = 0.0V
    SERDES.Connect(allpins, SERDES_DCL_TO_DUT);

    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), 0);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), 0);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), 0);
    SERDES.SetEqualization(rxpins, 0);
    Cosmos::CpuTickTime tagSetup1;

    Cosmos::CpuTickTime tagSeq0;
    int expSymCount = 4224; // Must match compare count value.
    DatasetStruct TxPat_201("Drive",   "SRAM", "", "COUNT 128");
    DatasetStruct TxPat_20b("Drive",   "SRAM", "", "COUNT 128, RPT INF");
    DatasetStruct RxPat_20b("Compare", "SRAM", "", "COUNT 4224");
    StringS1D pinstr(0);

    PinML allTx("All_TXp");
    PinML allRx("All_RXp");
    UnsignedS1D dpat(1);
    dpat[0] = 0xfac14; // 10Bit-K28p5 pat with Pos+Neg disparity  = 20bits total
    SERDES.DeleteSequence("SeqTX_Com");
    SERDES.DefineDataset("AllTx_Com_Pat20b", allTx, TxPat_20b, dpat, pinstr);
    SERDES.DeleteSequence("SeqRX_Com");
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
    SERDES.DeleteSequence("SeqTX_UPort");
    SERDES.DefineDataset("P1Tx_Uniq_Pat201", port1Tx, TxPat_201, p1Pat, pinstr);
    SERDES.DefineDataset("P1Tx_Uniq_Pat20b", port1Tx, TxPat_20b, p1Pat, pinstr);
    SERDES.DeleteSequence("SeqRX_UPort");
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
    SERDES.DeleteSequence("SeqTX_Uniq");
    SERDES.DefineDataset("AllTx_Uniq_Pat20b", allTx, TxPat_20b, allPat, pinstr);
    SERDES.DeleteSequence("SeqRX_Uniq");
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
    SERDES.AddDataset("SeqTX_UPort", "P1Tx_Uniq_Pat201"); 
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
    Cosmos::CpuTickTime tagLoad1;
    SERDES.Prepare();
    Cosmos::CpuTickTime tagLoad2;

    std::cout<<" UserPat20Times: Setup="<<Cosmos::SecondsValue(tagSetup1.time(tagSetup0))
             <<" SeqDefine="<<Cosmos::SecondsValue(tagSeq1.time(tagSeq0))
             <<" SeqSelect="<<Cosmos::SecondsValue(tagLoad1.time(tagLoad0))
             <<" SeqLoad="<<Cosmos::SecondsValue(tagLoad2.time(tagLoad1))
             <<std::endl;
}
}

#if ENABLE_UserPat20Test
TEST(UserPat20Test)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Performing Pat20 test " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    // Establish a new PatternSetup ("PrbsBasicSetup") with a slot data rate 1.2GHz
    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup prbsSetup ("PrbsBasicSetup");
    CHECK(prbsSetup.Valid());

    performPatTest(0);

    Cosmos::CpuTickTime tagP0;
    SERDES.Start("SeqTX_Uniq", false); // Start transmitter (immediate).
    TMResultM t1txstat = SERDES.WaitForSequenceResult("SeqTX_Uniq", TM_PASS); // Assure started before moving on.
    SERDES.Start("SeqRX_Uniq", false); // Start reciever checking (immediate).
    TMResultM t1rxstat = SERDES.WaitForSequenceResult("SeqRX_Uniq", TM_PASS); // Start reciever checking (immediate).
    Cosmos::CpuTickTime tagP1;
    //FIXME SERDES.Start("SeqTX_UPort", false); // Start transmitter (immediate).
    //TMResultM t2txstat = SERDES.WaitForSequenceResult("SeqTX_UPort", TM_PASS); // Assure started before moving on.
    //FIXME SERDES.Start("SeqRX_UPort", false); // Start reciever checking (immediate).
    //TMResultM t2rxstat = SERDES.WaitForSequenceResult("SeqRX_UPort", TM_PASS); // Start reciever checking (immediate).
    Cosmos::CpuTickTime tagP2;
    SERDES.Start("SeqTX_Com", false); // Start transmitter (immediate).
    TMResultM t3txstat = SERDES.WaitForSequenceResult("SeqTX_Com", TM_PASS); // Assure started before moving on.
    SERDES.Start("SeqRX_Com", false); // Start reciever checking (immediate).
    TMResultM t3rxstat = SERDES.WaitForSequenceResult("SeqRX_Com", TM_PASS); // Start reciever checking (immediate).
    Cosmos::CpuTickTime tagP3;

    CHECK_EQUAL(t1txstat, TMResultM(TM_PASS));
    CHECK_EQUAL(t1rxstat, TMResultM(TM_PASS));
    //CHECK_EQUAL(t2txstat, TMResultM(TM_PASS));
    //CHECK_EQUAL(t2rxstat, TMResultM(TM_PASS));
    CHECK_EQUAL(t3txstat, TMResultM(TM_PASS));
    CHECK_EQUAL(t3rxstat, TMResultM(TM_PASS));

    PinML allpins("AllPins");
    SerdesAlarmsM1D expAlarms(allpins.GetNumPins(), SERDES_ALARM_NONE);
    SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(allpins);
    CHECK_EQUAL(tstAlarms, expAlarms);

    PinML rppins("All_RXp");
    UnsignedM1D expECntM1D(rppins.GetNumPins(), 0);
    UnsignedM1D errCount(rppins.GetNumPins(), 0);
    SERDES.ReadCounter(rppins, SERDES_FAIL_COUNTER, errCount, 0);
    CHECK_EQUAL(errCount, expECntM1D); 
    std::cout<<" Run1="<<Cosmos::SecondsValue(tagP1.time(tagP0))
             <<" Run2="<<Cosmos::SecondsValue(tagP2.time(tagP1))
             <<" Run3="<<Cosmos::SecondsValue(tagP3.time(tagP2))
             <<std::endl;

    Core::Resource allPinsRsrc("HSI2x");
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    SV3DResourceConverter lanes(allPinsRsrc);
    for(Core::SegmentRsrcIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
        reg.setResource(*laneItr); // Read all lanes for each segment.
        unsigned int bertDur(reg.read(HELIOS::SV3D::BRT_SST_DUR));
        //CHECK_EQUAL(expTCount, bertDur);
    }
}
#endif

#if ENABLE_UserPat20Test1
TEST(UserPat20Test1)
{
    if (!(Cosmos::EnvAccess::getInt("HELIOS_DRIVER_DEBUG") & 0x00100))
        return; // Crash test to check for Sequence redefintion crash errors.

    return;  // Crash test, skip for now.
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Performing Pat20 test (again)" << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup prbsSetup ("PrbsBasicSetup");
    CHECK(prbsSetup.Valid());

    performPatTest(1);

    Cosmos::CpuTickTime tagP0;
    SERDES.Start("SeqTX_Uniq", false); // Start transmitter (immediate).
    TMResultM t1txstat = SERDES.WaitForSequenceResult("SeqTX_Uniq", TM_PASS); // Assure started before moving on.
    SERDES.Start("SeqRX_Uniq", false); // Start reciever checking (immediate).
    TMResultM t1rxstat = SERDES.WaitForSequenceResult("SeqRX_Uniq", TM_PASS); // Start reciever checking (immediate).
    Cosmos::CpuTickTime tagP1;
    //FIXME SERDES.Start("SeqTX_UPort", false); // Start transmitter (immediate).
    //TMResultM t2txstat = SERDES.WaitForSequenceResult("SeqTX_UPort", TM_PASS); // Assure started before moving on.
    //FIXME SERDES.Start("SeqRX_UPort", false); // Start reciever checking (immediate).
    //TMResultM t2rxstat = SERDES.WaitForSequenceResult("SeqRX_UPort", TM_PASS); // Start reciever checking (immediate).
    Cosmos::CpuTickTime tagP2;
    SERDES.Start("SeqTX_Com", false); // Start transmitter (immediate).
    TMResultM t3txstat = SERDES.WaitForSequenceResult("SeqTX_Com", TM_PASS); // Assure started before moving on.
    SERDES.Start("SeqRX_Com", false); // Start reciever checking (immediate).
    TMResultM t3rxstat = SERDES.WaitForSequenceResult("SeqRX_Com", TM_PASS); // Start reciever checking (immediate).
    Cosmos::CpuTickTime tagP3;

    CHECK_EQUAL(t1txstat, TMResultM(TM_PASS));
    CHECK_EQUAL(t1rxstat, TMResultM(TM_PASS));
    //CHECK_EQUAL(t2txstat, TMResultM(TM_PASS));
    //CHECK_EQUAL(t2rxstat, TMResultM(TM_PASS));
    CHECK_EQUAL(t3txstat, TMResultM(TM_PASS));
    CHECK_EQUAL(t3rxstat, TMResultM(TM_PASS));

    PinML allpins("AllPins");
    SerdesAlarmsM1D expAlarms(allpins.GetNumPins(), SERDES_ALARM_NONE);
    SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(allpins);
    CHECK_EQUAL(tstAlarms, expAlarms);

    PinML rppins("All_RXp");
    UnsignedM1D expECntM1D(rppins.GetNumPins(), 0);
    UnsignedM1D errCount(rppins.GetNumPins(), 0);
    SERDES.ReadCounter(rppins, SERDES_FAIL_COUNTER, errCount, 0);
    CHECK_EQUAL(errCount, expECntM1D); 
    std::cout<<" Run1="<<Cosmos::SecondsValue(tagP1.time(tagP0))
             <<" Run2="<<Cosmos::SecondsValue(tagP2.time(tagP1))
             <<" Run3="<<Cosmos::SecondsValue(tagP3.time(tagP2))
             <<std::endl;
}
#endif

#if ENABLE_UserPat20Test2
TEST(UserPat20Test2)
{
    if (!(Cosmos::EnvAccess::getInt("HELIOS_DRIVER_DEBUG") & 0x00100))
        return; // Crash test to check for Sequence redefintion crash errors.

    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Performing Pat20 test (again)" << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup prbsSetup ("PrbsBasicSetup");
    CHECK(prbsSetup.Valid());

    performPatTest(2);

    Cosmos::CpuTickTime tagP0;
    SERDES.Start("SeqTX_Uniq", false); // Start transmitter (immediate).
    TMResultM t1txstat = SERDES.WaitForSequenceResult("SeqTX_Uniq", TM_PASS); // Assure started before moving on.
    SERDES.Start("SeqRX_Uniq", false); // Start reciever checking (immediate).
    TMResultM t1rxstat = SERDES.WaitForSequenceResult("SeqRX_Uniq", TM_PASS); // Start reciever checking (immediate).
    Cosmos::CpuTickTime tagP1;
    //FIXME SERDES.Start("SeqTX_UPort", false); // Start transmitter (immediate).
    //TMResultM t2txstat = SERDES.WaitForSequenceResult("SeqTX_UPort", TM_PASS); // Assure started before moving on.
    //FIXME SERDES.Start("SeqRX_UPort", false); // Start reciever checking (immediate).
    //TMResultM t2rxstat = SERDES.WaitForSequenceResult("SeqRX_UPort", TM_PASS); // Start reciever checking (immediate).
    Cosmos::CpuTickTime tagP2;
    SERDES.Start("SeqTX_Com", false); // Start transmitter (immediate).
    TMResultM t3txstat = SERDES.WaitForSequenceResult("SeqTX_Com", TM_PASS); // Assure started before moving on.
    SERDES.Start("SeqRX_Com", false); // Start reciever checking (immediate).
    TMResultM t3rxstat = SERDES.WaitForSequenceResult("SeqRX_Com", TM_PASS); // Start reciever checking (immediate).
    Cosmos::CpuTickTime tagP3;

    CHECK_EQUAL(t1txstat, TMResultM(TM_PASS));
    CHECK_EQUAL(t1rxstat, TMResultM(TM_PASS));
    //CHECK_EQUAL(t2txstat, TMResultM(TM_PASS));
    //CHECK_EQUAL(t2rxstat, TMResultM(TM_PASS));
    CHECK_EQUAL(t3txstat, TMResultM(TM_PASS));
    CHECK_EQUAL(t3rxstat, TMResultM(TM_PASS));

    PinML allpins("AllPins");
    SerdesAlarmsM1D expAlarms(allpins.GetNumPins(), SERDES_ALARM_NONE);
    SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(allpins);
    CHECK_EQUAL(tstAlarms, expAlarms);

    PinML rppins("All_RXp");
    UnsignedM1D expECntM1D(rppins.GetNumPins(), 0);
    UnsignedM1D errCount(rppins.GetNumPins(), 0);
    SERDES.ReadCounter(rppins, SERDES_FAIL_COUNTER, errCount, 0);
    CHECK_EQUAL(errCount, expECntM1D); 
    std::cout<<" Run1="<<Cosmos::SecondsValue(tagP1.time(tagP0))
             <<" Run2="<<Cosmos::SecondsValue(tagP2.time(tagP1))
             <<" Run3="<<Cosmos::SecondsValue(tagP3.time(tagP2))
             <<std::endl;
}
#endif

#if ENABLE_MultiSegTxPatTest1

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

        std::cout<<" Pat:size= "<<pat.GetSize()
                 <<" "<<pat.GetSize(0)
                 <<" "<<pat.GetSize(1)
                 <<" "<<pat.GetSize(2)
                 <<" Seed=0x"<<std::hex<<seed
                 <<" end=0x"<<val<<std::dec
                 <<std::endl;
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

TEST(MultiSegTxPatTest1)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Performing Multi-segment test" << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup prbsSetup ("PrbsBasicSetup");
    CHECK(prbsSetup.Valid());

    PinML txpins("All_TX");
    PinML rxpins("All_RX");
    PinML allpins(txpins+rxpins);
    SERDES.SetVswing(txpins, 0.8);  // VSwing   = 800mV
    SERDES.SetVod   (rxpins, 0.0);  // VThresh  = 0.0V
    SERDES.Connect(allpins, SERDES_DCL_TO_DUT);
    SERDES.SetDriveMode(allpins,SERDES_DRV_MODE_PAT);
    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);
    SERDES.SetCompareMode(rxpins, SERDES_CMP_MODE_OFF);

    SERDES.DeleteAllSequences(); // Assure we are starting from a clean pattern state.
    SERDES.DeleteAllWaveforms();

    //---------------------------------------------------------------------------------
    DatasetStruct TxTogS ("Drive", "", "TOGGLE", "COUNT 1");  // 10bit
    DatasetStruct TxTog1 ("Drive", "", "TOGGLE", "COUNT 1, RPT 410");  // 10bit * 410
    DatasetStruct TxTog2 ("Drive", "", "TOGGLE", "COUNT 1, RPT 494");  // 10bit * 494
    DatasetStruct TxSLock("Drive", "", "", "COUNT 2, RPT 8");    // 10bit * 16 
    DatasetStruct TxUDat1("Drive", "", "", "COUNT 1");         // 1 - 10bit user data symbol
    DatasetStruct TxUDatE("Drive", "", "", "");                // 10bitx2 user data as given (even number)
    DatasetStruct TxTail ("Drive", "", "", "RPT INF");         // 10bitx2 Rpt tail data for padding.
    StringS1D pinstr(0);

    PinML allTx("All_TXp");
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

    SERDES.DefineSequence("MultiSegTX1_10B", allTx, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset ("MultiSegTX1_10B", "LockOnClk1");
    SERDES.AddDataset ("MultiSegTX1_10B", "LockOnSym");
    SERDES.AddDataset ("MultiSegTX1_10B", "GenIdleP");
    SERDES.AddDataset ("MultiSegTX1_10B", "GenK27n7");
    SERDES.AddDataset ("MultiSegTX1_10B", "TxSendData1");
    SERDES.AddDataset ("MultiSegTX1_10B", "GenK29p7");
    SERDES.AddDataset ("MultiSegTX1_10B", "GenIdleN");
    SERDES.AddDataset ("MultiSegTX1_10B", "EndIdle");
    SERDES.EndSequence("MultiSegTX1_10B");

    SERDES.DefineSequence("MultiSegTX1a_10B", allTx, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset ("MultiSegTX1a_10B", "LockOnClk2");
    SERDES.AddDataset ("MultiSegTX1a_10B", "LockOnSym");
    SERDES.AddDataset ("MultiSegTX1a_10B", "GenIdleP");
    SERDES.AddDataset ("MultiSegTX1a_10B", "GenK27n7");
    SERDES.AddDataset ("MultiSegTX1a_10B", "TxSendData1");
    SERDES.AddDataset ("MultiSegTX1a_10B", "GenK29p7");
    SERDES.AddDataset ("MultiSegTX1a_10B", "GenIdleN");
    SERDES.AddDataset ("MultiSegTX1a_10B", "EndIdle");
    SERDES.EndSequence("MultiSegTX1a_10B");

    SERDES.DefineSequence("MultiSegTX2_10B", allTx, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset ("MultiSegTX2_10B", "LockOnClk1");
    SERDES.AddDataset ("MultiSegTX2_10B", "LockOnSym");
    SERDES.AddDataset ("MultiSegTX2_10B", "GotoIdle");
    SERDES.AddDataset ("MultiSegTX2_10B", "GenIdleP");
    SERDES.AddDataset ("MultiSegTX2_10B", "GenK27n7");
    SERDES.AddDataset ("MultiSegTX2_10B", "TxSendData2");
    SERDES.AddDataset ("MultiSegTX2_10B", "GenK29p7");
    SERDES.AddDataset ("MultiSegTX2_10B", "GenIdleN");
    SERDES.AddDataset ("MultiSegTX2_10B", "EndIdle");
    SERDES.EndSequence("MultiSegTX2_10B");

    SERDES.DefineSequence("MultiSegTX3_10B", allTx, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset ("MultiSegTX3_10B", "LockOnClk2"); // Toggle pat, n transitions.
    SERDES.AddDataset ("MultiSegTX3_10B", "LockOnSym"); // 8syms +/-Disp
    SERDES.AddDataset ("MultiSegTX3_10B", "GenIdleP"); // 1sym +disp
    SERDES.AddDataset ("MultiSegTX3_10B", "GenK27n7"); // 1sym -disp
    SERDES.AddDataset ("MultiSegTX3_10B", "TxSendData3"); // Even # syms, end on -disp
    SERDES.AddDataset ("MultiSegTX3_10B", "GenK29p7"); // 1sym +disp
    SERDES.AddDataset ("MultiSegTX3_10B", "GenIdleN"); // 1sym -disp
    SERDES.AddDataset ("MultiSegTX3_10B", "EndIdle");  // Rpt +/- disp
    SERDES.EndSequence("MultiSegTX3_10B");

    SERDES.DefineSequence("MultiSegTX4_10B", allTx, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset ("MultiSegTX4_10B", "Tog10Bit"); // Toggle pat, n transitions.
    SERDES.AddDataset ("MultiSegTX4_10B", "Tog10Bit"); // Toggle pat, n transitions.
    SERDES.AddDataset ("MultiSegTX4_10B", "GenIdleP"); // 1sym +disp
    SERDES.AddDataset ("MultiSegTX4_10B", "GenK27n7"); // 1sym -disp
    SERDES.AddDataset ("MultiSegTX4_10B", "GenIdleP"); // 1sym +disp
    SERDES.AddDataset ("MultiSegTX4_10B", "GenIdleN"); // 1sym -disp
    SERDES.AddDataset ("MultiSegTX4_10B", "GenK29p7"); // 1sym +disp
    SERDES.AddDataset ("MultiSegTX4_10B", "GenIdleN"); // 1sym -disp
    SERDES.AddDataset ("MultiSegTX4_10B", "EndIdle");  // Rpt +/- disp
    SERDES.EndSequence("MultiSegTX4_10B");

    SERDES.Select("MultiSegTX1_10B");
    SERDES.Select("MultiSegTX1a_10B");
    SERDES.Select("MultiSegTX2_10B");
    SERDES.Select("MultiSegTX3_10B");
    SERDES.Select("MultiSegTX4_10B");
    SERDES.Prepare();

    //---------------------------------------------------------------------------------
    SERDES.Start("MultiSegTX1_10B", false); // Start transmitter (immediate).
    TMResultM seq1stat = SERDES.WaitForSequenceResult("MultiSegTX1_10B", TM_PASS); // Assure started before moving on.

    SERDES.Start("MultiSegTX2_10B", false); // Start transmitter (immediate).
    TMResultM seq2stat = SERDES.WaitForSequenceResult("MultiSegTX2_10B", TM_PASS); // Assure started before moving on.

    SERDES.Start("MultiSegTX3_10B", false); // Start transmitter (immediate).
    TMResultM seq3stat = SERDES.WaitForSequenceResult("MultiSegTX3_10B", TM_PASS); // Assure started before moving on.

    SERDES.Start("MultiSegTX4_10B", false); // Start transmitter (immediate).
    TMResultM seq4stat = SERDES.WaitForSequenceResult("MultiSegTX4_10B", TM_PASS); // Assure started before moving on.

    CHECK_EQUAL(seq1stat, TMResultM(TM_PASS));
    CHECK_EQUAL(seq2stat, TMResultM(TM_PASS));
    CHECK_EQUAL(seq3stat, TMResultM(TM_PASS));
    CHECK_EQUAL(seq4stat, TMResultM(TM_PASS));

    SerdesAlarmsM1D expAlarms(allpins.GetNumPins(), SERDES_ALARM_NONE);
    SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(allpins);
    CHECK_EQUAL(tstAlarms, expAlarms);
}
#endif

#if ENABLE_PrbsSeqExpand
TEST(PrbsSeqExpand)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Performing Prbs seq expansion test" << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup prbsSetup ("PrbsBasicSetup");
    CHECK(prbsSetup.Valid());

    PinML txpins("All_TX");
    PinML rxpins("All_RX");
    PinML allpins(txpins+rxpins);
    SERDES.SetVswing(txpins, 0.8);  // VSwing   = 800mV
    SERDES.SetVod   (rxpins, 0.0);  // VThresh  = 0.0V
    SERDES.Connect(allpins, SERDES_DCL_TO_DUT);
    SERDES.SetDriveMode(allpins,SERDES_DRV_MODE_PAT);
    SERDES.SetupEyeMeasure(rxpins, UTL_VOID, UTL_VOID);
    SERDES.SetCompareMode(rxpins, SERDES_CMP_MODE_PATTERN);

    SERDES.DeleteAllSequences(); // Assure we are starting from a clean pattern state.
    SERDES.DeleteAllWaveforms();

    int symSize=127; // 2^7-1
    DatasetStruct TxDS("Drive", "", "PRBS7", "COUNT 64");
    DatasetStruct TxDRpt("Drive", "", "PRBS7", "COUNT 1, RPT INF");
    DatasetStruct RxDS("Compare", "", "PRBS7", "COUNT 64");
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

    //---------------------------------------------------------------------------------
    SERDES.Start("TX_BISeq", false); // Start transmitter builtin pattern
    TMResultM txWaitStatus = SERDES.WaitForSequenceResult("TX_BISeq", TM_PASS); // Assure started before moving on.

    SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
    TMResultM rxWaitStatus = SERDES.WaitForSequenceResult("RX_Sequence", TM_PASS); // Start reciever checking (immediate).
    SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(allpins);
    SerdesAlarmsM1D expAlarms(allpins.GetNumPins(), SERDES_ALARM_NONE);
    CHECK_EQUAL(expAlarms, tstAlarms);
    CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);
    CHECK_EQUAL(TMResultM(TM_PASS), rxWaitStatus);

    SERDES.Start("TX_ExpSeq", false); // Start transmitter builtin pattern
    txWaitStatus = SERDES.WaitForSequenceResult("TX_ExpSeq", TM_PASS); // Assure started before moving on.
    SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
    rxWaitStatus = SERDES.WaitForSequenceResult("RX_Sequence", TM_PASS); // Start reciever checking (immediate).
    tstAlarms = SERDES.ReadAlarms(allpins);
    CHECK_EQUAL(expAlarms, tstAlarms);
    CHECK_EQUAL(TMResultM(TM_PASS), txWaitStatus);
    CHECK_EQUAL(TMResultM(TM_PASS), rxWaitStatus);
}
#endif

struct data_rate_T {
    int test_num;
    std::string name;
    Cosmos::long64 data_rate;
};

static struct data_rate_T data_rate_expect[] = {
    { 0, "port1_T1p.site1", 0x0000000d38e35f40ULL },   // ivalue: 56,789,000,000, fvalue: 5678.9MHz
    { 0, "port1_T1p.site7", 0x0000000d38e35f40ULL },   // 
    { 0, "port2_T1p.site1", 0x0000000d38f2a180ULL },   // ivalue: 56,790,000,000, fvalue: 5679.0MHz
    { 0, "port2_T1p.site7", 0x0000000d38f2a180ULL },   // 
    { 1, "port1_T1p.site1", 0x0000001cf20ca800ULL },   // ivalue: 124,320,000,000, fvalue: 12.432GHz
    { 1, "port1_T1p.site7", 0x0000001cf20ca800ULL },   // 
    { 1, "port2_T1p.site1", 0x0000001dcd650000ULL },   // ivalue: 128,000,000,000, fvalue: 12.8GHz
    { 1, "port2_T1p.site7", 0x0000001dcd650000ULL },
};

static bool CheckDataRateValue (int test_num, const Core::ResourceItem &laneItem, Cosmos::long64 data_rate_value)
{
    Cosmos::long64 data_mask(0xffffffff00000000ULL); // SimMode currently only returns upper 32bits.

    for (int ii = 0; ii < (sizeof(data_rate_expect) / sizeof(data_rate_expect[0])); ++ii) {
        
        if (test_num == data_rate_expect[ii].test_num) {
            Core::Resource expectRsrc(data_rate_expect[ii].name);
            const Core::ResourceItem &expectLaneItem(SV3DResourceConverter(expectRsrc).getFirstResourceItem());
            if (expectLaneItem.getRsrcNum() == laneItem.getRsrcNum()) {
                if (((data_rate_value ^ data_rate_expect[ii].data_rate) & data_mask) == 0) {
                    return true;
                }
                else {
                    data_rate_value &= data_mask;
                    Cosmos::long64 expVal(data_rate_expect[ii].data_rate & data_mask);
                    std::cout << "    DataRate failure for test number: " << test_num 
                        << ", RsrcNum: " << laneItem.getRsrcNum()
                        << ", data rate value of: " << data_rate_value
                        << " (0x" << std::hex << data_rate_value << ")"
                        << " does not match the expected data rate of: " << std::dec << expVal
                        << " (0x" << std::hex << expVal << ")"
                        << std::dec << std::endl;
                    return false;
                }
            }
        }
    }
    data_rate_value &= data_mask;
    std::cout << "    DataRate failure for test number: " << test_num 
              << ", RsrcNum: " << laneItem.getRsrcNum() 
              << ", data rate value of: " << data_rate_value
              << " (0x" << std::hex << data_rate_value << ")"
              << " entry was not found in the expected list." 
              << std::dec << std::endl;

    return false;
}

#if ENABLE_DataRate
TEST(DataRate)
{
    // Objects:  PatternSetup: PSetup1
    //           Adapterboard: my_lb2

    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing DataRate                        " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    // The "my_lb2" load board is used to validate different data rates on different ports. Since only one
    // data rate is allowed per board, the loadboard is using: Port1 is on slots 0/1 and Port2 is on slots 2/3.
    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb2", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("my_lb2") );
    }

    UnitTestSetupObjects setup_object1 ("PSetup1");
    CHECK(setup_object1.Valid());
    UTL::PatternSetup psetup1 ("PSetup1");
    CHECK(psetup1.Valid());

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    int num_rows = psetup1.GetNumberOfInstrumentRows();
    Core::Resource helios_pins("PHX_HSI2x");

    // Perform the actual test
    bool result = true;
    for (int row = 0; row < num_rows; ++row) {
        InstrumentRowInfo instr_row = psetup1.GetInstrumentRowInfo(row);
        utl_IPinML ipins = UTL_GetInternalPinML(instr_row.InstrumentPins);
        ipins.FilterToTesterBusRsrc(helios_pins);
        SV3DResourceConverter lanes(ipins.GetFilteredTesterBusResource());
        for (Core::SegmentRsrcIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
            reg.setResource(laneItr.getFirstResourceItem());
            Cosmos::ulong64 data_rate_value = reg.read64 (HELIOS::SV3D::SYS_DATA_RATE);
            result &= CheckDataRateValue (0, laneItr.getFirstResourceItem(), data_rate_value);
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

    // Establish a new PatternSetup ("Psetup2") with new data rate values 
    UnitTestSetupObjects setup_object2 ("PSetup2");
    CHECK(setup_object2.Valid());
    UTL::PatternSetup psetup2 ("PSetup2");
    CHECK(psetup2.Valid());

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    int num_rows = psetup2.GetNumberOfInstrumentRows();
    Core::Resource helios_pins("PHX_HSI2x");

    // Perform the actual test
    bool result = true;
    for (int row = 0; row < num_rows; ++row) {
        InstrumentRowInfo instr_row = psetup2.GetInstrumentRowInfo(row);
        utl_IPinML ipins = UTL_GetInternalPinML(instr_row.InstrumentPins);
        ipins.FilterToTesterBusRsrc(helios_pins);
        SV3DResourceConverter lanes(ipins.GetFilteredTesterBusResource());
        for (Core::SegmentRsrcIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
            reg.setResource(laneItr.getFirstResourceItem());
            Cosmos::ulong64 data_rate_value = reg.read64 (HELIOS::SV3D::SYS_DATA_RATE);
            result &= CheckDataRateValue (1, laneItr.getFirstResourceItem(), data_rate_value);
        }
    }
    CHECK (result == true);

    // Check the DCV interface for controlling the data-rate
    PinML pins ("port1_T1p + port2_T1p");
    FloatM1D value (pins.GetNumPins(), 5678.9e+6);
    const utl_IPinML ipins = UTL_GetInternalPinML(pins);

    HSI2x_DRIVER * hsi2xDriver(HSI2x_DRIVER::getInstance());

    bool status = hsi2xDriver->SetDataRate (ipins, value);
    CHECK (status == true);

    result = true;
    SV3DResourceConverter lanes(ipins.GetFilteredTesterBusResource());
    for (Core::SegmentRsrcIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
        reg.setResource(laneItr.getFirstResourceItem());
        Cosmos::ulong64 data_rate_value = reg.read64 (HELIOS::SV3D::SYS_DATA_RATE);
        result &= CheckDataRateValue (0, laneItr.getFirstResourceItem(), data_rate_value);
    }
    CHECK (result == true);

    value.SetValue (0, 12.4320e+9); // value for port1_T1p
    value.SetValue (1, 12.8e+9);    // value for port2_T1p

    status = hsi2xDriver->SetDataRate (ipins, value);
    CHECK (status == true);

    FloatM1D value_readback (pins.GetNumPins(), 0);
    status = hsi2xDriver->GetDataRate (ipins, value_readback);
    CHECK (status == true);

    result = true;
    
    for (Core::SegmentRsrcIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
        reg.setResource(laneItr.getFirstResourceItem());
        Cosmos::ulong64 data_rate_value = reg.read64 (HELIOS::SV3D::SYS_DATA_RATE);
        result &= CheckDataRateValue (1, laneItr.getFirstResourceItem(), data_rate_value);
    }
    CHECK (result == true);
}

TEST(DataRateNegTest)
{ 
    // Objects:  PatternSetup: PSetup2
    //           Adapterboard: my_lb

    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing DataRate Neg Test               " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    // The "my_lb" load board & "PatSetup1" are used to trigger an error by the helios-timing-interpreter. Helios
    // supports a single period per board. This test is attemps to set two different period values on the same
    // board (which generates an error)

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("my_lb") );
    }

    // Establish a new PatternSetup ("Psetup2") with new data rate values 
    UnitTestSetupObjects setup_object ("PSetup2");  // triggers the expected error condition (see comment above)
    CHECK(setup_object.Valid());
}

TEST(DataRateMinMaxTest)
{ 
    // Objects:  PatternSetup: MinMaxDataRateSetup

    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing DataRate Neg Min/Max Limit      " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    UnitTestSetupObjects setup_object ("MinMaxDataRateSetup", "BasicSerdesTests");
    CHECK(setup_object.Valid());

    Search data_rate_search;
    Axis data_rate_axis = Axis::Find("DataRateAxis");
    CHECK(data_rate_axis.Valid());
    data_rate_search.SetAxis (data_rate_axis);

    data_rate_search.ExecuteStep (399);        // triggers an error; exceeds min
    data_rate_search.ExecuteStep (400);        // min limit
    data_rate_search.ExecuteStep (12800);      // max limit
    data_rate_search.ExecuteStep (12801);      // triggers an error; exceeds max
    data_rate_search.Restore (false);
}
#endif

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

bool CheckReadStatus (PinML pins, StringS message, SerdesStatusM1D values, SerdesStatusM1D expected_values) {
    bool ret = true;
    if (values != expected_values) {
        ret = false;
        char buff[1024];
        for (int ii=0; ii<pins.GetNumPins(); ii++) {
            SiteIter site_iter = ActiveSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (values[site_iter.GetValue()][ii] != expected_values[site_iter.GetValue()][ii]) {
                    sprintf (buff, "*ERROR*");
                }
                else {
                    sprintf (buff, "       ");
                }
                printf ("%s %s readStatus pin:     %10s, site: %d, expected mode: %s, actual mode: %s\n", 
                        (const char *)message,
                        buff,
                        (const char *)pins[ii].GetName(),
                        site_iter.GetValue(),
                        GetReadStatusName (expected_values[site_iter.GetValue()][ii]),
                        GetReadStatusName (values[site_iter.GetValue()][ii]));
            }
        }
    }
    return ret;
}


#if ENABLE_Timeout
TEST(TimeoutTest)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Timeout                         " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    FloatS timeout1(2.0);
    SERDES.SetTimeout(timeout1);
    FloatS timeout2 = SERDES.GetTimeout();
    CHECK(timeout1 == timeout2);
    
    // Negative test should give constraint error
    SERDES.SetTimeout(300);

}
#endif

#if ENABLE_ReadStatus
TEST(ReadStatus)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing ReadStatus                   " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup prbsSetup ("PrbsBasicSetup");
    CHECK(prbsSetup.Valid());

    PinML AllPins ("AllPins");
    PinML All_TX ("All_TX");
    PinML All_RX ("All_RX");
    
    CHECK(AllPins.Valid());
    CHECK(All_TX.Valid());
    CHECK(All_RX.Valid());

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::Resource allPinsRsrc("HSI2x");

    // Need to start a sequence so pins are marked as started otherwise the Rx status will just be SERDES_STATUS_IDLE.
    // Connect and run all lanes and then stop all lanes 
    // So all the status registers are in a known state.
    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT);
    PinML txPins (All_TX);
    PinML rxPins (All_RX);

    // Common to TX and RX Sequence
    StringS patName("TOGGLE");
    bool LB_Invert(true);
    UnsignedM2D failData;
    enum { BitSize32 = 32 };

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

    // prepare sequences
    SERDES.Select(txSeqName);
    SERDES.Select(rxSeqName);
    SERDES.Prepare();

    SERDES.Start(txSeqName, false); // start immdeiate

    SERDES.Start(rxSeqName, false);
    SERDES.WaitForSequenceResult(rxSeqName, TM_PASS);  

    //WriteHW Registers to different values. 
    SV3DResourceConverter lanes(allPinsRsrc);
    for(Core::SegmentRsrcIter laneItr(lanes); !laneItr.atEnd(); ++laneItr) {
        reg.setResource(*laneItr);
        reg.write(HELIOS::SV3D::RX_CDR_STAT, 0xCCCC); // 0 is error condition, ch 1,2,5,6,9,10,13,14,17,18,21,22,25,26,29,30
        reg.write(HELIOS::SV3D::BRT_SYNC_RSLT, 0x3333); // 0 is error condition.
    }

    // Go thru pins and calculate expected data
    int numPins(AllPins.GetNumPins());
    int rxType(UTL_RESOURCE_MANAGER::instance()->GetHardwareType (Helios::UTL_HWTYPE_HSI2x_RX));
    utl_IPinML ipins(UTL_GetInternalPinML(AllPins));
    SerdesStatusM1D expIStat(numPins, SERDES_STATUS_HOME_KEEP_ALIVE); // Tx channels default to HKA
    for(utl_IPinMLIter pItr = ipins.Begin(); !pItr.End(); pItr++) {    
        int pinIndex((*pItr).GetPinIndex());
        if (pItr->GetHardwareType() == rxType) {
            int chanNum(pItr->GetBoardChannel());
            if ((chanNum == 1) || (chanNum == 2) || (chanNum == 5) || (chanNum == 6) ||
                (chanNum == 9) || (chanNum == 10) || (chanNum == 13) || (chanNum == 14) ||
                (chanNum == 17) || (chanNum == 18) || (chanNum == 21) || (chanNum == 22) ||
                (chanNum == 25) || (chanNum == 26) || (chanNum == 29) || (chanNum == 30)) {
                expIStat[(*pItr).GetSite()][pinIndex] = SERDES_STATUS_CLOCK_DATA_RECOVERY;
            }
            else {
                expIStat[(*pItr).GetSite()][pinIndex] = SERDES_STATUS_SYNC_KEY_TIMEOUT;
            }   
        }
    }
    // SerdesStatusM1D initStatus = SERDES.ReadStatus(AllPins, ExpIStat);
    SerdesStatusM1D initStatus = SERDES.ReadStatus(AllPins, UTL_VOID);
    bool result = CheckReadStatus (AllPins, "", initStatus, expIStat);
    CHECK(result);
  
    // Cannot test HW_STAT register. FExx registers not supported in the simulator.

    //cleanup
    SERDES.Disconnect(AllPins, SERDES_DCL_TO_DUT);
    SERDES.StopAll();
    SERDES.Stop(rxSeqName);
    SERDES.Stop(txSeqName);
    SERDES.DeleteSequence(rxSeqName);
    SERDES.DeleteSequence(txSeqName);

}
#endif

// THIS TEST CHANGES THE DEFAULT LOADBOARD
// ANY TESTS ADDED AFTER THIS TEST SHOULD LOAD THE CORRECT LOADBOARD
#if ENABLE_Triggers
TEST(Triggers)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Test Triggers                           " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    Loadboard* lb = (Loadboard *)TR_FindSymbol("SyncTriggerLB", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("SyncTriggerLB") );
    }

    // Triggers only apply to TX pins.

    PinM port1_T1p ("port1_T1p");
    PinM port2_T1p ("port2_T1p");
    PinM port2_R4p ("port2_R4p");
    PinML AllPort1 ("AllPort1");
    PinML AllPort2 ("AllPort2");
    PinML All_TX ("All_TX");
    PinML All_RX ("All_RX");
    PinML port1_TX ("port1_TX");
    PinML port2_TX ("port2_TX");
    PinML port1_RX ("port1_RX");
    PinML port2_RX ("port2_RX");
    PinML port1_TX_Less ("port1_TX - port1_T1p - port1_T1n");
    PinML AllPins = "AllPins";
    PinML TwoPorts = "port1_T1p + port2_T1p";
    CHECK(port1_T1p.Valid());
    CHECK(port2_T1p.Valid());
    CHECK(port2_R4p.Valid());
    CHECK(port1_TX.Valid()); 
    CHECK(port2_TX.Valid()); 
    CHECK(port1_RX.Valid()); 
    CHECK(port2_RX.Valid()); 
    CHECK(port1_TX_Less.Valid()); 
    CHECK(AllPins.Valid());
    CHECK(AllPort1.Valid());
    CHECK(AllPort2.Valid());
    CHECK(All_TX.Valid());
    CHECK(All_RX.Valid());
    CHECK(TwoPorts.Valid());

    // Setup objects for test.
    UnitTestSetupObjects setupObjects("SerdesSyncTable");
    CHECK(setupObjects.Valid());

    // Check default trigger states
    std::cout  << "    Test AllPins Default Triggers" << std::endl;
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

    // Connect port1_T1p
    std::cout  << "    Test All_TX Triggers" << std::endl;
    SYS.ConnectSyncRef("SysTrigTx", "SysTrigTxRef");
    SERDES.ConnectTrigger(port1_T1p, "SysTrigTxRef");

    // All port1_TX should be connected
    std::cout  << "    Test port1_TX Triggers" << std::endl;
    ConnectStateM1D expectTXConnectStates (port1_TX.GetNumPins(), CONNECT_ON);
    ConnectStateM1D txConnectStates;
    txConnectStates = SERDES.GetTriggerConnectState(port1_TX);
    result = checkTriggerConnectStates (testResults_, m_details, port1_TX, txConnectStates, expectTXConnectStates);
    CHECK(result);

    // All port2_TX should be disconnected
    std::cout  << "    Test port2_TX Triggers" << std::endl;
    ConnectStateM1D expectTXDisconnectStates (port2_TX.GetNumPins(), CONNECT_OFF);
    ConnectStateM1D txDisconnectStates;
    txDisconnectStates = SERDES.GetTriggerConnectState(port2_TX);
    result = checkTriggerConnectStates (testResults_, m_details, port2_TX, txDisconnectStates, expectTXDisconnectStates);
    CHECK(result);

    // All RX should be disconnected
    std::cout  << "    Test All_RX Triggers" << std::endl;
    ConnectStateM1D expectRXConnectStates (All_RX.GetNumPins(), CONNECT_OFF);
    ConnectStateM1D rxConnectStates;
    rxConnectStates = SERDES.GetTriggerConnectState(All_RX);
    result = checkTriggerConnectStates (testResults_, m_details, All_RX, rxConnectStates, expectRXConnectStates);
    CHECK(result);

    // Check the Trigger sync ref's
    {
        std::cout  << "    Test Trigger SyncRef" << std::endl;
        StringS singleTriggerSyncRef;
        StringS1D triggerSyncRefs;
        singleTriggerSyncRef = SERDES.GetTriggerSyncRef (port1_T1p);
        result = checkSyncRefValue (testResults_, m_details, port1_T1p, singleTriggerSyncRef, "SysTrigTxRef");
        CHECK(result);
        singleTriggerSyncRef = SERDES.GetTriggerSyncRef (port2_T1p);
        result = checkSyncRefValue (testResults_, m_details, port2_T1p, singleTriggerSyncRef, "");
        CHECK(result);
        triggerSyncRefs = SERDES.GetTriggerSyncRef (port1_TX);
        StringS1D expectTxTriggerSyncRefs (port1_TX.GetNumPins(), "SysTrigTxRef");
        result = checkSyncRefValues (testResults_, m_details, port1_TX, triggerSyncRefs, expectTxTriggerSyncRefs);
        CHECK(result);
        triggerSyncRefs = SERDES.GetTriggerSyncRef (port2_TX);
        StringS1D expectTxTriggerSyncRefs2 (port2_TX.GetNumPins(), "");
        result = checkSyncRefValues (testResults_, m_details, port2_TX, triggerSyncRefs, expectTxTriggerSyncRefs2);
        CHECK(result);
    }

    // register read ipinmlIter
    {
        std::cout  << "    Test Trigger Reg Readback" << std::endl;
        int expected_val = 0x41100;  // From trigger driver with syncline = 0;
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        utl_IPinML ipins = UTL_GetInternalPinML(TwoPorts);
        IntM1D rdVals1(ipins.GetNumPins(), 0);
        IntM1D expectedVal(ipins.GetNumPins(), expected_val);
        utl_IPinMLIter pItr(ipins.Begin()); 
        utl_IRWIntM1DIter viter1(rdVals1, pItr); 
        utl_IRWIntM1DIter viter2(expectedVal, pItr); 
        int count = 0;
        for(; !pItr.End(); pItr++) {
            int pinIndex = (*pItr).GetPinIndex();
            reg.setResource(pItr->GetTesterBusResourceItem());
            int val = reg.read(PHX_HSI2x::SEG1::HS2::TRIG_CSR);
            *viter1 = val;
            if (pinIndex > 0) {
                *viter2 = 0;
            }
            // std::cout << hex << pinIndex << " " << count << " utl_iPinMLIter Trig Val = " << val << "  " << pItr->GetPinName() << " Site:" << pItr->GetSite() << std::endl;
            count ++;
        }
        bool ok = CheckRegisterReadsHex (TwoPorts, "", expectedVal, rdVals1);
        CHECK(ok);
    }

    SYS.DisconnectSyncRef("SysTrigTx");
    SERDES.DisconnectTrigger(port1_T1p);
    {
        StringS1D triggerSyncRefs;
        ConnectStateM1D connectStates = SERDES.GetTriggerConnectState (AllPins);
        ConnectStateM1D expectDisconnectStates (AllPins.GetNumPins(), CONNECT_OFF);
        result = checkTriggerConnectStates (testResults_, m_details, AllPins, connectStates, expectDisconnectStates);
        CHECK(result);
        triggerSyncRefs = SERDES.GetTriggerSyncRef (AllPins);
        StringS1D expectTxTriggerSyncRefs (AllPins.GetNumPins(), "");
        result = checkSyncRefValues (testResults_, m_details, AllPins, triggerSyncRefs, expectTxTriggerSyncRefs);
        CHECK(result);
    }

    // Connect port2_T1p
    std::cout  << "    Test port2_TX1 Pin Triggers" << std::endl;
    SYS.ConnectSyncRef("SysTrigTx2", "SysTrigTx2Ref");
    SERDES.ConnectTrigger(port2_T1p, "SysTrigTx2Ref");


    // All port2_TX should be connected
    std::cout  << "    Test port2_TX Triggers" << std::endl;
    ConnectStateM1D expectTX2ConnectStates (port2_TX.GetNumPins(), CONNECT_ON);
    txConnectStates = SERDES.GetTriggerConnectState(port2_TX);
    result = checkTriggerConnectStates (testResults_, m_details, port2_TX, txConnectStates, expectTX2ConnectStates);
    CHECK(result);

    // All port1_TX should be disconnected
    std::cout  << "    Test port1_TX Triggers" << std::endl;
    ConnectStateM1D expectTX1DisconnectStates (port1_TX.GetNumPins(), CONNECT_OFF);
    txDisconnectStates = SERDES.GetTriggerConnectState(port1_TX);
    result = checkTriggerConnectStates (testResults_, m_details, port1_TX, txDisconnectStates, expectTX1DisconnectStates);
    CHECK(result);

    // All RX should be disconnected
    std::cout  << "    Test All_RX Triggers" << std::endl;
    rxConnectStates = SERDES.GetTriggerConnectState(All_RX);
    result = checkTriggerConnectStates (testResults_, m_details, All_RX, rxConnectStates, expectRXConnectStates);
    CHECK(result);


    // Check the Trigger sync ref's
    {
        std::cout  << "    Test Trigger SyncRef" << std::endl;
        StringS singleTriggerSyncRef;
        StringS1D triggerSyncRefs;
        singleTriggerSyncRef = SERDES.GetTriggerSyncRef (port2_T1p);
        result = checkSyncRefValue (testResults_, m_details, port2_T1p, singleTriggerSyncRef, "SysTrigTx2Ref");
        CHECK(result);
        singleTriggerSyncRef = SERDES.GetTriggerSyncRef (port1_T1p);
        result = checkSyncRefValue (testResults_, m_details, port1_T1p, singleTriggerSyncRef, "");
        CHECK(result);
        triggerSyncRefs = SERDES.GetTriggerSyncRef (port1_TX);
        StringS1D expectTxTriggerSyncRefs (port1_TX.GetNumPins(), "");
        result = checkSyncRefValues (testResults_, m_details, port1_TX, triggerSyncRefs, expectTxTriggerSyncRefs);
        CHECK(result);
        triggerSyncRefs = SERDES.GetTriggerSyncRef (port2_TX);
        StringS1D expectTxTriggerSyncRefs2 (port2_TX.GetNumPins(), "SysTrigTx2Ref");
        result = checkSyncRefValues (testResults_, m_details, port2_TX, triggerSyncRefs, expectTxTriggerSyncRefs2);
        CHECK(result);
    }

    // register read ipinmlIter
    {
        std::cout  << "    Test Trigger Reg Readback" << std::endl;
        int expected_val = 0x41100;  // From trigger driver with syncline = 0;
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        utl_IPinML ipins = UTL_GetInternalPinML(TwoPorts);
        IntM1D rdVals1(ipins.GetNumPins(), 0);
        IntM1D expectedVal(ipins.GetNumPins(), expected_val);
        utl_IPinMLIter pItr(ipins.Begin()); 
        utl_IRWIntM1DIter viter1(rdVals1, pItr); 
        utl_IRWIntM1DIter viter2(expectedVal, pItr); 
        int count = 0;
        for(; !pItr.End(); pItr++) {
            int pinIndex = (*pItr).GetPinIndex();
            reg.setResource(pItr->GetTesterBusResourceItem());
            int val = reg.read(PHX_HSI2x::SEG1::HS2::TRIG_CSR);
            *viter1 = val;
            if (pinIndex == 0) {
                *viter2 = 0;
            }
            // std::cout << hex << pinIndex << " " << count << " utl_iPinMLIter Trig Val = " << val << "  " << pItr->GetPinName() << " Site:" << pItr->GetSite() << std::endl;
            count ++;
        }
        bool ok = CheckRegisterReadsHex (TwoPorts, "", expectedVal, rdVals1);
        CHECK(ok);
    }


    std::cout  << "    Test Disconnect port2_TX Pin Triggers" << std::endl;
    SYS.DisconnectSyncRef("SysTrigTx2");
    SERDES.DisconnectTrigger(port2_T1p);
    {
        StringS1D triggerSyncRefs;
        ConnectStateM1D connectStates = SERDES.GetTriggerConnectState (AllPins);
        ConnectStateM1D expectDisconnectStates (AllPins.GetNumPins(), CONNECT_OFF);
        result = checkTriggerConnectStates (testResults_, m_details, AllPins, connectStates, expectDisconnectStates);
        CHECK(result);
        triggerSyncRefs = SERDES.GetTriggerSyncRef (AllPins);
        StringS1D expectTxTriggerSyncRefs (AllPins.GetNumPins(), "");
        result = checkSyncRefValues (testResults_, m_details, AllPins, triggerSyncRefs, expectTxTriggerSyncRefs);
        CHECK(result);
    }

    // Negative Test connecting RX pin should give error.
    SERDES.ConnectTrigger("port1_T1p + port2_R4p", "SysTrigBothRef");

    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT); // to get past connect error

    // Negative Test for no Active Hw Trigger 
    DatasetStruct TxPrbs15("Drive", "", "PRBS15", "COUNT 1024"); 
    SERDES.DefineDataset("TX_PRBS15", port1_T1p, TxPrbs15);
    SERDES.DefineSequence("TX_Sequence", port1_T1p, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset("TX_Sequence", "TX_PRBS15"); 
    SERDES.EndSequence("TX_Sequence");
    SERDES.Select("TX_Sequence");
    SERDES.Prepare();
    SERDES.Start("TX_Sequence", true);
    SERDES.DeleteAllWaveforms();
}
#endif
// THE ABOVE TEST CHANGED THE DEFAULT LOADBOARD
// ANY TESTS ADDED BELOW THIS TEST SHOULD LOAD THE CORRECT LOADBOARD

// THIS TEST CHANGES THE DEFAULT LOADBOARD
// ANY TESTS ADDED AFTER THIS TEST SHOULD LOAD THE CORRECT LOADBOARD
#if ENABLE_DUTTriggers
TEST(DUTTriggers)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Test DUT Triggers                           " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    Loadboard* lb = (Loadboard *)TR_FindSymbol("SyncTriggerLB", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("SyncTriggerLB") );
    }

    // Triggers only apply to TX pins.

    PinM port1_T1p ("port1_T1p");
    PinM port2_T1p ("port2_T1p");
    PinM port2_R4p ("port2_R4p");
    PinML AllPort1 ("AllPort1");
    PinML AllPort2 ("AllPort2");
    PinML All_TX ("All_TX");
    PinML All_RX ("All_RX");
    PinML port1_TX ("port1_TX");
    PinML port2_TX ("port2_TX");
    PinML port1_RX ("port1_RX");
    PinML port2_RX ("port2_RX");
    PinML port1_TX_Less ("port1_TX - port1_T1p - port1_T1n");
    PinML AllPins = "AllPins";
    PinML TwoPorts = "port1_T1p + port2_T1p";
    CHECK(port1_T1p.Valid());
    CHECK(port2_T1p.Valid());
    CHECK(port2_R4p.Valid());
    CHECK(port1_TX.Valid()); 
    CHECK(port2_TX.Valid()); 
    CHECK(port1_RX.Valid()); 
    CHECK(port2_RX.Valid()); 
    CHECK(port1_TX_Less.Valid()); 
    CHECK(AllPins.Valid());
    CHECK(AllPort1.Valid());
    CHECK(AllPort2.Valid());
    CHECK(All_TX.Valid());
    CHECK(All_RX.Valid());
    CHECK(TwoPorts.Valid());

    // Setup objects for test.
    UnitTestSetupObjects setupObjects("SerdesSyncTable");
    CHECK(setupObjects.Valid());

    // Check default trigger states
    std::cout  << "    Test AllPins Default Triggers (CONNECT_OFF)" << std::endl;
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

    // Connect port1_T1p
    std::cout  << "    Test All_TX Triggers" << std::endl;
    SYS.ConnectSyncRef("SysTrigTx", "SysTrigTxRef");
    std::cout  << "    Connect port1_TX Triggers" << std::endl;
    SERDES.ConnectTrigger(port1_T1p, "SysTrigTxRef");

    // All port1_TX should be connected
    std::cout  << "    Test port1_TX Triggers (CONNECT_ON)" << std::endl;
    ConnectStateM1D expectTXConnectStates (port1_TX.GetNumPins(), CONNECT_ON);
    ConnectStateM1D txConnectStates;
    txConnectStates = SERDES.GetTriggerConnectState(port1_TX);
    result = checkTriggerConnectStates (testResults_, m_details, port1_TX, txConnectStates, expectTXConnectStates);
    CHECK(result);

    // All port2_TX should be disconnected
    std::cout  << "    Test port2_TX Triggers (CONNECT_OFF)" << std::endl;
    ConnectStateM1D expectTXDisconnectStates (port2_TX.GetNumPins(), CONNECT_OFF);
    ConnectStateM1D txDisconnectStates;
    txDisconnectStates = SERDES.GetTriggerConnectState(port2_TX);
    result = checkTriggerConnectStates (testResults_, m_details, port2_TX, txDisconnectStates, expectTXDisconnectStates);
    CHECK(result);

    // All RX should be disconnected
    std::cout  << "    Test All_RX Triggers (CONNECT_OFF)" << std::endl;
    ConnectStateM1D expectRXConnectStates (All_RX.GetNumPins(), CONNECT_OFF);
    ConnectStateM1D rxConnectStates;
    rxConnectStates = SERDES.GetTriggerConnectState(All_RX);
    result = checkTriggerConnectStates (testResults_, m_details, All_RX, rxConnectStates, expectRXConnectStates);
    CHECK(result);

    // Check the Trigger sync ref's
    {
        std::cout  << "    Test Trigger SyncRef" << std::endl;
        StringS singleTriggerSyncRef;
        StringS1D triggerSyncRefs;
        singleTriggerSyncRef = SERDES.GetTriggerSyncRef (port1_T1p);
        result = checkSyncRefValue (testResults_, m_details, port1_T1p, singleTriggerSyncRef, "SysTrigTxRef");
        CHECK(result);
        singleTriggerSyncRef = SERDES.GetTriggerSyncRef (port2_T1p);
        result = checkSyncRefValue (testResults_, m_details, port2_T1p, singleTriggerSyncRef, "");
        CHECK(result);
        triggerSyncRefs = SERDES.GetTriggerSyncRef (port1_TX);
        StringS1D expectTxTriggerSyncRefs (port1_TX.GetNumPins(), "SysTrigTxRef");
        result = checkSyncRefValues (testResults_, m_details, port1_TX, triggerSyncRefs, expectTxTriggerSyncRefs);
        CHECK(result);
        triggerSyncRefs = SERDES.GetTriggerSyncRef (port2_TX);
        StringS1D expectTxTriggerSyncRefs2 (port2_TX.GetNumPins(), "");
        result = checkSyncRefValues (testResults_, m_details, port2_TX, triggerSyncRefs, expectTxTriggerSyncRefs2);
        CHECK(result);
    }

    // register read ipinmlIter
    {
        std::cout  << "    Test Trigger Reg Readback" << std::endl;
        int expected_val = 0x41100;  // From trigger driver with syncline = 0;
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        utl_IPinML ipins = UTL_GetInternalPinML(TwoPorts);
        IntM1D rdVals1(ipins.GetNumPins(), 0);
        IntM1D expectedVal(ipins.GetNumPins(), expected_val);
        utl_IPinMLIter pItr(ipins.Begin()); 
        utl_IRWIntM1DIter viter1(rdVals1, pItr); 
        utl_IRWIntM1DIter viter2(expectedVal, pItr); 
        int count = 0;
        for(; !pItr.End(); pItr++) {
            int pinIndex = (*pItr).GetPinIndex();
            reg.setResource(pItr->GetTesterBusResourceItem());
            int val = reg.read(PHX_HSI2x::SEG1::HS2::TRIG_CSR);
            *viter1 = val;
            if (pinIndex > 0) {
                *viter2 = 0;
            }
            count ++;
        }
        bool ok = CheckRegisterReadsHex (TwoPorts, "", expectedVal, rdVals1);
        CHECK(ok);
    }

    // Connect port1_T1p to DUT, overrides pin trigger
    std::cout  << "    Connect port1_TX DUT Triggers" << std::endl;
    SERDES.ConnectDUTTrigger(port1_T1p, SERDES_TRIGGER_FALLING);

    // All port1_TX should be connected
    std::cout  << "    Test port1_TX DUT Triggers (CONNECT_ON)" << std::endl;
    txConnectStates = SERDES.GetTriggerConnectState(port1_TX);
    result = checkTriggerConnectStates (testResults_, m_details, port1_TX, txConnectStates, expectTXConnectStates);
    CHECK(result);

    // Check the Trigger sync ref's
    {
        std::cout  << "    Test Trigger SyncRef" << std::endl;
        StringS singleTriggerSyncRef;
        StringS1D triggerSyncRefs;
        singleTriggerSyncRef = SERDES.GetTriggerSyncRef (port1_T1p);
        result = checkSyncRefValue (testResults_, m_details, port1_T1p, singleTriggerSyncRef, "");
        CHECK(result);
        singleTriggerSyncRef = SERDES.GetTriggerSyncRef (port2_T1p);
        result = checkSyncRefValue (testResults_, m_details, port2_T1p, singleTriggerSyncRef, "");
        CHECK(result);
        triggerSyncRefs = SERDES.GetTriggerSyncRef (port1_TX);
        StringS1D expectTxTriggerSyncRefs (port1_TX.GetNumPins(), "");
        result = checkSyncRefValues (testResults_, m_details, port1_TX, triggerSyncRefs, expectTxTriggerSyncRefs);
        CHECK(result);
        triggerSyncRefs = SERDES.GetTriggerSyncRef (port2_TX);
        StringS1D expectTxTriggerSyncRefs2 (port2_TX.GetNumPins(), "");
        result = checkSyncRefValues (testResults_, m_details, port2_TX, triggerSyncRefs, expectTxTriggerSyncRefs2);
        CHECK(result);
    }

    // register read ipinmlIter
    {
        std::cout  << "    Test Trigger Reg Readback" << std::endl;
        int expected_val = 0x40000;  // DUT trigger
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        utl_IPinML ipins = UTL_GetInternalPinML(TwoPorts);
        IntM1D rdVals1(ipins.GetNumPins(), 0);
        IntM1D expectedVal(ipins.GetNumPins(), expected_val);
        utl_IPinMLIter pItr(ipins.Begin()); 
        utl_IRWIntM1DIter viter1(rdVals1, pItr); 
        utl_IRWIntM1DIter viter2(expectedVal, pItr); 
        int count = 0;
        for(; !pItr.End(); pItr++) {
            int pinIndex = (*pItr).GetPinIndex();
            reg.setResource(pItr->GetTesterBusResourceItem());
            int val = reg.read(PHX_HSI2x::SEG1::HS2::TRIG_CSR);
            *viter1 = val;
            if (pinIndex > 0) {
                *viter2 = 0;
            }
            count ++;
        }
        bool ok = CheckRegisterReadsHex (TwoPorts, "", expectedVal, rdVals1);
        CHECK(ok);
    }

    // Connect port2_T1p
    std::cout  << "    Test port2_TX1 Pin Triggers" << std::endl;
    SYS.ConnectSyncRef("SysTrigTx2", "SysTrigTx2Ref");
    std::cout  << "    Connect port2_TX DUT Triggers" << std::endl;
    SERDES.ConnectDUTTrigger(port2_T1p, SERDES_TRIGGER_FALLING);

    // All port2_TX should be connected
    std::cout  << "    Test port2_TX DUT Triggers (CONNECT_ON)" << std::endl;
    ConnectStateM1D expectTX2ConnectStates (port2_TX.GetNumPins(), CONNECT_ON);
    txConnectStates = SERDES.GetTriggerConnectState(port2_TX);
    result = checkTriggerConnectStates (testResults_, m_details, port2_TX, txConnectStates, expectTX2ConnectStates);
    CHECK(result);

    // All port1_TX should be still connected 
    std::cout  << "    Test port1_TX Triggers (CONNECT_ON)" << std::endl;
    ConnectStateM1D expectTX1DisconnectStates (port1_TX.GetNumPins(), CONNECT_ON);
    txDisconnectStates = SERDES.GetTriggerConnectState(port1_TX);
    result = checkTriggerConnectStates (testResults_, m_details, port1_TX, txDisconnectStates, expectTX1DisconnectStates);
    CHECK(result);

    // All RX should be disconnected
    std::cout  << "    Test All_RX Triggers (CONNECT_OFF)" << std::endl;
    rxConnectStates = SERDES.GetTriggerConnectState(All_RX);
    result = checkTriggerConnectStates (testResults_, m_details, All_RX, rxConnectStates, expectRXConnectStates);
    CHECK(result);

    // Check the Trigger sync ref's
    {
        std::cout  << "    Test Trigger SyncRef" << std::endl;
        StringS singleTriggerSyncRef;
        StringS1D triggerSyncRefs;
        singleTriggerSyncRef = SERDES.GetTriggerSyncRef (port2_T1p);
        result = checkSyncRefValue (testResults_, m_details, port2_T1p, singleTriggerSyncRef, "");
        CHECK(result);
        singleTriggerSyncRef = SERDES.GetTriggerSyncRef (port1_T1p);
        result = checkSyncRefValue (testResults_, m_details, port1_T1p, singleTriggerSyncRef, "");
        CHECK(result);
        triggerSyncRefs = SERDES.GetTriggerSyncRef (port1_TX);
        StringS1D expectTxTriggerSyncRefs (port1_TX.GetNumPins(), "");
        result = checkSyncRefValues (testResults_, m_details, port1_TX, triggerSyncRefs, expectTxTriggerSyncRefs);
        CHECK(result);
        triggerSyncRefs = SERDES.GetTriggerSyncRef (port2_TX);
        StringS1D expectTxTriggerSyncRefs2 (port2_TX.GetNumPins(), "");
        result = checkSyncRefValues (testResults_, m_details, port2_TX, triggerSyncRefs, expectTxTriggerSyncRefs2);
        CHECK(result);
    }

    // register read ipinmlIter
    {
        std::cout  << "    Test Trigger Reg Readback" << std::endl;
        int expected_val = 0x40000;  // DUT trigger
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        utl_IPinML ipins = UTL_GetInternalPinML(TwoPorts);
        IntM1D rdVals1(ipins.GetNumPins(), 0);
        IntM1D expectedVal(ipins.GetNumPins(), expected_val);
        utl_IPinMLIter pItr(ipins.Begin()); 
        utl_IRWIntM1DIter viter1(rdVals1, pItr); 
        utl_IRWIntM1DIter viter2(expectedVal, pItr); 
        int count = 0;
        for(; !pItr.End(); pItr++) {
            int pinIndex = (*pItr).GetPinIndex();
            reg.setResource(pItr->GetTesterBusResourceItem());
            int val = reg.read(PHX_HSI2x::SEG1::HS2::TRIG_CSR);
            *viter1 = val;
            count ++;
        }
        bool ok = CheckRegisterReadsHex (TwoPorts, "", expectedVal, rdVals1);
        CHECK(ok);
    }

    std::cout  << "    Test Disconnect port2_TX Pin Triggers" << std::endl;
    SYS.DisconnectSyncRef("SysTrigTx2");
    SERDES.DisconnectTrigger(port2_T1p);
    {
        StringS1D triggerSyncRefs;
        ConnectStateM1D expectTX1ConnectStates (port1_TX.GetNumPins(), CONNECT_ON);
        ConnectStateM1D txConnectStates;
        txConnectStates = SERDES.GetTriggerConnectState(port1_TX);
        result = checkTriggerConnectStates (testResults_, m_details, port1_TX, txConnectStates, expectTX1ConnectStates);
        CHECK(result);

        ConnectStateM1D expectTX2DisconnectStates (port2_TX.GetNumPins(), CONNECT_OFF);
        ConnectStateM1D tx2DisconnectStates;
        tx2DisconnectStates = SERDES.GetTriggerConnectState(port2_TX);
        result = checkTriggerConnectStates (testResults_, m_details, port2_TX, tx2DisconnectStates, expectTX2DisconnectStates);
        CHECK(result);

        triggerSyncRefs = SERDES.GetTriggerSyncRef (AllPins);
        StringS1D expectTxTriggerSyncRefs (AllPins.GetNumPins(), "");
        result = checkSyncRefValues (testResults_, m_details, AllPins, triggerSyncRefs, expectTxTriggerSyncRefs);
        CHECK(result);
    }

    std::cout  << "    Test Disconnect port1_TX Pin Triggers" << std::endl;
    SYS.DisconnectSyncRef("SysTrigTx");
    SERDES.DisconnectTrigger(port1_T1p);
    {
        StringS1D triggerSyncRefs;
        ConnectStateM1D connectStates = SERDES.GetTriggerConnectState (AllPins);
        ConnectStateM1D expectDisconnectStates (AllPins.GetNumPins(), CONNECT_OFF);
        result = checkTriggerConnectStates (testResults_, m_details, AllPins, connectStates, expectDisconnectStates);
        CHECK(result);
        triggerSyncRefs = SERDES.GetTriggerSyncRef (AllPins);
        StringS1D expectTxTriggerSyncRefs (AllPins.GetNumPins(), "");
        result = checkSyncRefValues (testResults_, m_details, AllPins, triggerSyncRefs, expectTxTriggerSyncRefs);
        CHECK(result);
    }

    // Negative Tests
    std::cout  << "    Negative Tests" << std::endl;

    // Invalid Event
    SERDES.ConnectDUTTrigger("port1_T1p", SERDES_TRIGGER_RISING);

    // connecting RX pin should give error.
    SERDES.ConnectDUTTrigger("port1_T1p + port2_R4p", SERDES_TRIGGER_FALLING);

    SERDES.Connect(AllPins, SERDES_DCL_TO_DUT); // to get past connect error

    // Negative Test for no Active Hw Trigger 
    DatasetStruct TxPrbs15("Drive", "", "PRBS15", "COUNT 1024"); 
    SERDES.DefineDataset("TX_PRBS15", port1_T1p, TxPrbs15);
    SERDES.DefineSequence("TX_Sequence", port1_T1p, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset("TX_Sequence", "TX_PRBS15"); 
    SERDES.EndSequence("TX_Sequence");
    SERDES.Select("TX_Sequence");
    SERDES.Prepare();
    SERDES.Start("TX_Sequence", true);
    SERDES.DeleteAllWaveforms();
}
#endif
// THE ABOVE TEST CHANGED THE DEFAULT LOADBOARD
// ANY TESTS ADDED BELOW THIS TEST SHOULD LOAD THE CORRECT LOADBOARD

// THIS TEST CHANGES THE DEFAULT LOADBOARD
// ANY TESTS ADDED AFTER THIS TEST SHOULD LOAD THE CORRECT LOADBOARD
#if ENABLE_PinTypeNegTest
TEST(PinTypeNegTest)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Test PinTypeNegativeTest                " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    Loadboard* lb = (Loadboard *)TR_FindSymbol("PinTypeNegTestLB", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        // Setting the ActiveLoadboard causes the serdes pintype interpreter to be called.
        // This is a negative test to verify the interpreter error messages come out and are 
        // accounted for in the TestHeliosEUT.err file.
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("PinTypeNegTestLB") );
    }
}
#endif
// THE ABOVE TEST CHANGED THE DEFAULT LOADBOARD
// ANY TESTS ADDED BELOW THIS TEST SHOULD LOAD THE CORRECT LOADBOARD

// THIS TEST CHANGES THE DEFAULT LOADBOARD
// ANY TESTS ADDED AFTER THIS TEST SHOULD LOAD THE CORRECT LOADBOARD
#if ENABLE_MinMaxConstraintTest
TEST(MinMaxConstraintTest)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Test MinMaxConstraintTest                " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    // load the constraint loadboard which has some serdes pin using a constraint pintype.
    Loadboard* lb = (Loadboard *)TR_FindSymbol("MinMaxConstraintTestLB", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == "MinMaxConstraintTestLB" );
    }

    PinM port1_T1p = "port1_T1p";
    PinM port1_R1p = "port1_R1p";
    PinM port2_T1p = "port2_T1p"; // user constraint
    PinM port2_R1p = "port2_R1p"; // user constraint
    CHECK(port1_T1p.Valid());
    CHECK(port1_R1p.Valid());
    CHECK(port2_T1p.Valid());
    CHECK(port2_R1p.Valid());


//
//  Stand alone EUT environment not supporting user constraint. So, EUT uses hardware constraint
//  HUT uses user constraint if any.
    double vswing_min, vswing_max, vod_min, vod_max;
    if (isEUT) { 
        // hw constraints
        vswing_min = HELIOS_VSWING_MIN;
        vswing_max = HELIOS_VSWING_MAX;
        vod_min = HELIOS_VOD_MIN;
        vod_max = HELIOS_VOD_MAX;
    }
    else {
        // user constraints from PinType in uno file.
        vswing_min = 0.0275;
        vswing_max = 0.95;
        vod_min = -0.45;
        vod_max = 0.48;
    }
    std::cout << "  Test VSwing MinMaxConstraint " << std::endl;
    FloatS minConstraintS;
    FloatS maxConstraintS;
    // check hw constraints
    SERDES.GetConstraints(port1_T1p, SERDES_CONSTR_VSWING, maxConstraintS, minConstraintS);
    bool result = CheckConstraint(port1_T1p, "Min", HELIOS_VSWING_MIN, minConstraintS);
    CHECK(result);
    result = CheckConstraint(port1_T1p, "Max", HELIOS_VSWING_MAX, maxConstraintS);
    CHECK(result);

    // check user constraints
    SERDES.GetConstraints(port2_T1p, SERDES_CONSTR_VSWING, maxConstraintS, minConstraintS);
    result = CheckConstraint(port2_T1p, "Min", vswing_min, minConstraintS);
    CHECK(result);
    result = CheckConstraint(port2_T1p, "Max", vswing_max, maxConstraintS);
    CHECK(result);

    std::cout << "  Test Vod MinMaxConstraint " << std::endl;
    // check hw constraints
    SERDES.GetConstraints(port1_R1p, SERDES_CONSTR_VOD, maxConstraintS, minConstraintS);
    result = CheckConstraint(port1_R1p, "Min", HELIOS_VOD_MIN, minConstraintS);
    CHECK(result);
    result = CheckConstraint(port1_R1p, "Max", HELIOS_VOD_MAX, maxConstraintS);
    CHECK(result);
    // check user constraints
    SERDES.GetConstraints(port2_R1p, SERDES_CONSTR_VOD, maxConstraintS, minConstraintS);
    result = CheckConstraint(port2_R1p, "Min", vod_min, minConstraintS);
    CHECK(result);
    result = CheckConstraint(port2_R1p, "Max", vod_max, maxConstraintS);
    CHECK(result);
}
#endif
// THE ABOVE TEST CHANGED THE DEFAULT LOADBOARD
// ANY TESTS ADDED BELOW THIS TEST SHOULD LOAD THE CORRECT LOADBOARD

// THIS TEST CHANGES THE DEFAULT LOADBOARD
// ANY TESTS ADDED AFTER THIS TEST SHOULD LOAD THE CORRECT LOADBOARD
#if ENABLE_FanOutTest
TEST(FanOut)
{ 
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing FanOut Modes                    " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    Loadboard* lb = (Loadboard *)TR_FindSymbol("FanOutTestLB", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("FanOutTestLB") );
    }

    SERDES.Connect("Fanout_All", SERDES_DCL_TO_DUT);

    enum { BitSize20 = 20 };

    {
        std::cout << "X2Mode - Too many streams" << std::endl;

        PinML txpins("Pin_T1p + Pin_T2p + Pin_T3p + Pin_T8p + Pin_T9p + Pin_T10p + Pin_T14p + Pin_T15p + Pin_T17p + Pin_T18p + Pin_T20p + Pin_T23p + Pin_T25p + Pin_T26p + Pin_T29p + Pin_T31p + Pin_T21p");

        // PatternSetup Object
        UnitTestSetupObjects baseSetup ("FanOutX2Setup");
        CHECK(baseSetup.Valid());

        UnsignedS2D SymbolData(txpins.GetNumPins(), 1);
        SymbolData[0][0] = 0x5197a; 
        SymbolData[1][0] = 0x5298a; 
        SymbolData[2][0] = 0x5399a; 
        SymbolData[3][0] = 0x549aa; 
        SymbolData[4][0] = 0x559ba; 
        SymbolData[5][0] = 0x569ca; 
        SymbolData[6][0] = 0x579da; 
        SymbolData[7][0] = 0x589ea; 
        SymbolData[8][0] = 0x589ec; 
        SymbolData[9][0] = 0x6197a; 
        SymbolData[10][0] = 0x6298a; 
        SymbolData[11][0] = 0x6399a; 
        SymbolData[12][0] = 0x649aa; 
        SymbolData[13][0] = 0x659ba; 
        SymbolData[14][0] = 0x669ca; 
        SymbolData[15][0] = 0x679da; 
        SymbolData[16][0] = 0x689ea; 

        StringS1D SymbolInstr (txpins.GetNumPins(), "");
        DatasetStruct TxStruct("Drive",   "SRAM", "", "COUNT 128, RPT INF");
        SERDES.DefineDataset("TX_DS", txpins, TxStruct, SymbolData, SymbolInstr);
        SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_NONE, BitSize20); 
        SERDES.AddDataset("TX_Sequence", "TX_DS"); 
        SERDES.EndSequence("TX_Sequence");

        SERDES.Select("TX_Sequence");
        SERDES.Prepare();

        SERDES.Start("TX_Sequence", false);

        SERDES.DeleteAllWaveforms();
    }

    {
        std::cout << "X2Mode - Map" << std::endl;

        PinML txpins("Pin_T1p + Pin_T2p + Pin_T3p + Pin_T8p + Pin_T9p + Pin_T10p + Pin_T14p + Pin_T15p + Pin_T17p + Pin_T18p + Pin_T20p + Pin_T23p + Pin_T25p + Pin_T26p + Pin_T29p + Pin_T31p");

        // PatternSetup Object
        UnitTestSetupObjects baseSetup ("FanOutX2Setup");
        CHECK(baseSetup.Valid());

        UnsignedS2D SymbolData(txpins.GetNumPins(), 1);
        SymbolData[0][0] = 0x5197a; 
        SymbolData[1][0] = 0x5298a; 
        SymbolData[2][0] = 0x5399a; 
        SymbolData[3][0] = 0x549aa; 
        SymbolData[4][0] = 0x559ba; 
        SymbolData[5][0] = 0x569ca; 
        SymbolData[6][0] = 0x579da; 
        SymbolData[7][0] = 0x589ea; 
        SymbolData[8][0] = 0x589ec; 
        SymbolData[9][0] = 0x6197a; 
        SymbolData[10][0] = 0x6298a; 
        SymbolData[11][0] = 0x6399a; 
        SymbolData[12][0] = 0x649aa; 
        SymbolData[13][0] = 0x659ba; 
        SymbolData[14][0] = 0x669ca; 
        SymbolData[15][0] = 0x679da; 

        StringS1D SymbolInstr (txpins.GetNumPins(), "");
        DatasetStruct TxStruct("Drive",   "SRAM", "", "COUNT 128, RPT INF");
        SERDES.DefineDataset("TX_DS", txpins, TxStruct, SymbolData, SymbolInstr);
        SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_NONE, BitSize20); 
        SERDES.AddDataset("TX_Sequence", "TX_DS"); 
        SERDES.EndSequence("TX_Sequence");

        SERDES.Select("TX_Sequence");
        SERDES.Prepare();

        SERDES.Start("TX_Sequence", false);
        CHECK_EQUAL(SERDES_STATUS_HOME_KEEP_ALIVE, SERDES.ReadStatus(txpins, UTL_VOID)); 

        SERDES.DeleteAllWaveforms();
    }

    {
        std::cout << "X4Mode - Too many streams" << std::endl;

        PinML txpins("Pin_T1p + Pin_T2p + Pin_T3p + Pin_T6p + Pin_T7p + Pin_T17p + Pin_T18p + Pin_T21p + Pin_T20p");

        // PatternSetup Object
        UnitTestSetupObjects baseSetup ("FanOutX4Setup");
        CHECK(baseSetup.Valid());

        UnsignedS2D SymbolData(txpins.GetNumPins(), 1);
        SymbolData[0][0] = 0x5197a; 
        SymbolData[1][0] = 0x5298a; 
        SymbolData[2][0] = 0x5399a; 
        SymbolData[3][0] = 0x549aa; 
        SymbolData[4][0] = 0x559ba; 
        SymbolData[5][0] = 0x569ca; 
        SymbolData[6][0] = 0x579da; 
        SymbolData[7][0] = 0x589ea; 
        SymbolData[8][0] = 0x589ec; 

        StringS1D SymbolInstr (txpins.GetNumPins(), "");
        DatasetStruct TxStruct("Drive",   "SRAM", "", "COUNT 128, RPT INF");
        SERDES.DefineDataset("TX_DS", txpins, TxStruct, SymbolData, SymbolInstr);
        SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_NONE, BitSize20); 
        SERDES.AddDataset("TX_Sequence", "TX_DS"); 
        SERDES.EndSequence("TX_Sequence");

        SERDES.Select("TX_Sequence");
        SERDES.Prepare();

        SERDES.Start("TX_Sequence", false);
        CHECK_EQUAL(SERDES_STATUS_HOME_KEEP_ALIVE, SERDES.ReadStatus(txpins, UTL_VOID)); 

        SERDES.DeleteAllWaveforms();
    }

    {
        std::cout << "X4Mode - Map" << std::endl;

        PinML txpins("Pin_T1p + Pin_T2p + Pin_T3p + Pin_T6p + Pin_T7p + Pin_T17p + Pin_T18p + Pin_T21p");

        // PatternSetup Object
        UnitTestSetupObjects baseSetup ("FanOutX4Setup");
        CHECK(baseSetup.Valid());

        UnsignedS2D SymbolData(txpins.GetNumPins(), 1);
        SymbolData[0][0] = 0x5197a; 
        SymbolData[1][0] = 0x5298a; 
        SymbolData[2][0] = 0x5399a; 
        SymbolData[3][0] = 0x549aa; 
        SymbolData[4][0] = 0x559ba; 
        SymbolData[5][0] = 0x569ca; 
        SymbolData[6][0] = 0x579da; 
        SymbolData[7][0] = 0x589ea; 

        StringS1D SymbolInstr (txpins.GetNumPins(), "");
        DatasetStruct TxStruct("Drive",   "SRAM", "", "COUNT 128, RPT INF");
        SERDES.DefineDataset("TX_DS", txpins, TxStruct, SymbolData, SymbolInstr);
        SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_NONE, BitSize20); 
        SERDES.AddDataset("TX_Sequence", "TX_DS"); 
        SERDES.EndSequence("TX_Sequence");

        SERDES.Select("TX_Sequence");
        SERDES.Prepare();

        SERDES.Start("TX_Sequence", false);
        CHECK_EQUAL(SERDES_STATUS_HOME_KEEP_ALIVE, SERDES.ReadStatus(txpins, UTL_VOID)); 

        SERDES.DeleteAllWaveforms();
    }

    {
        std::cout << "X8Mode - Too many streams" << std::endl;

        PinML txpins("Pin_T1p + Pin_T2p + Pin_T3p + Pin_T6p + Pin_T7p");

        // PatternSetup Object
        UnitTestSetupObjects baseSetup ("FanOutX8Setup");
        CHECK(baseSetup.Valid());

        UnsignedS2D SymbolData(txpins.GetNumPins(), 1);
        SymbolData[0][0] = 0x5197a; 
        SymbolData[1][0] = 0x5298a; 
        SymbolData[2][0] = 0x5399a; 
        SymbolData[3][0] = 0x549aa; 
        SymbolData[4][0] = 0x559ba; 

        StringS1D SymbolInstr (txpins.GetNumPins(), "");
        DatasetStruct TxStruct("Drive",   "SRAM", "", "COUNT 128, RPT INF");
        SERDES.DefineDataset("TX_DS", txpins, TxStruct, SymbolData, SymbolInstr);
        SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_NONE, BitSize20); 
        SERDES.AddDataset("TX_Sequence", "TX_DS"); 
        SERDES.EndSequence("TX_Sequence");

        SERDES.Select("TX_Sequence");
        SERDES.Prepare();

        SERDES.Start("TX_Sequence", false);
        CHECK_EQUAL(SERDES_STATUS_HOME_KEEP_ALIVE, SERDES.ReadStatus(txpins, UTL_VOID)); 

        SERDES.DeleteAllWaveforms();
    }

    {
        std::cout << "X8Mode - Map" << std::endl;

        PinML txpins("Pin_T1p + Pin_T2p + Pin_T17p + Pin_T18p");

        // PatternSetup Object
        UnitTestSetupObjects baseSetup ("FanOutX8Setup");
        CHECK(baseSetup.Valid());

        UnsignedS2D SymbolData(txpins.GetNumPins(), 1);
        SymbolData[0][0] = 0x5197a; 
        SymbolData[1][0] = 0x5298a; 
        SymbolData[2][0] = 0x5197a; //0x5399a;  
        SymbolData[3][0] = 0x549aa; 

        StringS1D SymbolInstr (txpins.GetNumPins(), "");
        DatasetStruct TxStruct("Drive",   "SRAM", "", "COUNT 128, RPT INF");
        SERDES.DefineDataset("TX_DS", txpins, TxStruct, SymbolData, SymbolInstr);
        SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_NONE, BitSize20); 
        SERDES.AddDataset("TX_Sequence", "TX_DS"); 
        SERDES.EndSequence("TX_Sequence");

        SERDES.Select("TX_Sequence");
        SERDES.Prepare();

        SERDES.Start("TX_Sequence", false);

        SERDES.DeleteAllWaveforms();
    }

    SERDES.Disconnect("Fanout_All", SERDES_DCL_TO_DUT);

}
#endif



// THIS TEST CHANGES THE DEFAULT LOADBOARD
// ANY TESTS ADDED AFTER THIS TEST SHOULD LOAD THE CORRECT LOADBOARD
#if ENABLE_TXOnlyPinsTest
TEST(TXOnlyPinsTest)
{ 
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing TX Only Pins Loadboard          " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    Loadboard* lb = (Loadboard *)TR_FindSymbol ("TXOnlyPins", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard ((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("TXOnlyPins") );
    }

    PinML txpins("All_TX");
    SERDES.Connect (txpins, SERDES_DCL_TO_DUT); 


    // All the following API's should quietly ignore calls to APIs that only support RX pins
    SERDES.SetVod (txpins, 123e-3);
    SERDES.SetEqualization (txpins, 0.1, 2.0);

    // The following API is silent. This behavior needs to be reviewed (HZ 7-6-18)
    SERDES.SetCompareMode (txpins, SERDES_CMP_MODE_PATTERN);
    SERDES.SetLoadMode (txpins, SERDES_LD_MODE_OFF);

    // The following API's will generate a run-time fault for misuse of Tx/Rx pins
    FloatM1D timeData(txpins.GetNumPins(), 0.45);
    FloatM1D levelData(txpins.GetNumPins(), 0.3);
    SERDES.SetupEyeMeasure (txpins, timeData, levelData);


    SERDES.Disconnect ("All_TX", SERDES_DCL_TO_DUT); 
}
#endif



// THIS TEST CHANGES THE DEFAULT LOADBOARD
// ANY TESTS ADDED AFTER THIS TEST SHOULD LOAD THE CORRECT LOADBOARD
#if ENABLE_RXOnlyPinsTest
TEST(RXOnlyPinsTest)
{ 
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing RX Only Pins Loadboard          " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    Loadboard* lb = (Loadboard *)TR_FindSymbol ("RXOnlyPins", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard ((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("RXOnlyPins") );
    }

    UnitTestSetupObjects baseSetup ("PatSetupRx");


    PinML rxpins("All_RX");
    SERDES.Connect (rxpins, SERDES_DCL_TO_DUT); 


    // All the following API's should quietly ignore calls to APIs that only support TX pins
    SERDES.SetVcom                  (rxpins, 123e-3);
    SERDES.SetVswing                (rxpins, 124e-3);
    SERDES.SetEmphasis              (rxpins, 0.1);
    SERDES.SetEmphasis              (rxpins, SERDES_EMPHASIS_PRE_TAP,    0.1 );
    SERDES.SetEmphasis              (rxpins, SERDES_EMPHASIS_POST_TAP1, -0.2 );
    SERDES.SetEmphasis              (rxpins, SERDES_EMPHASIS_POST_TAP2,  0.3 );
    SERDES.SetJitterAmplitude       (rxpins, 0.231);
    SERDES.SetJitterFrequency       (rxpins, 25.8e3);
    SERDES.SetRandomJitterAmplitude (rxpins, 0.543);

    // The following APIs are silent. This behavior needs to be reviewed (HZ 7-6-18)
    SERDES.SetDriveOffset           (rxpins, 200e-12);
    SERDES.SetDriveMode             (rxpins, SERDES_DRV_MODE_LOW);
    SERDES.SetCommonMode            (rxpins, SERDES_COM_MODE_ON);
    SERDES.SetJitterMode            (rxpins, SERDES_JT_MODE_ON);


    SERDES.Disconnect ("All_RX", SERDES_DCL_TO_DUT); 
}
#endif


#if ENABLE_FixtureCalibration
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

static double getDecimationLSB (double dataRate)
{
    int dataRatio = 0;
    if      ((dataRate) > 6400) dataRatio =  1;
    else if ((dataRate) > 3200) dataRatio =  2;
    else if ((dataRate) > 1600) dataRatio =  4;
    else if ((dataRate) >  800) dataRatio =  8;
    else                        dataRatio = 16;

    return (1 / (double)dataRate) / dataRatio;
}


bool checkCalValues(const PinML& txpins)
{
    IMPORT_UT_CONTEXT();
    
    bool status = true;
    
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
        laneValue1[*siteIter] = 400e-12 * ii++;
        laneValue2[*siteIter] = 888e-12 * ii++;
    }

    for (int ii=0; ii<txpins.GetNumPins(); ++ii) {
        if ((txpins[ii].GetName() == StringS("port1_T2p")) || (txpins[ii].GetName() == StringS("port1_T2n")))
            driveDelay.SetValue(ii, laneValue1);
        if ((txpins[ii].GetName() == StringS("port2_T4p")) || (txpins[ii].GetName() == StringS("port2_T4n")))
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
    Axis data_rate_axis = Axis::Find("DataRateAxis");
    CHECK(data_rate_axis.Valid());
    data_rate_search.SetAxis (data_rate_axis);

    const int numDataRates = 10;
    int dataRates [numDataRates] = { 550, 540, 900, 800, 801, 1601, 1600, 11800, 2500, 12800 };

    for (int ii = 0; ii < numDataRates; ++ii) {
        data_rate_search.ExecuteStep (dataRates[ii]);      // set the new data rate using the search object
        SERDES.SetDriveOffset(txpins, driveDelay);         // causes the back-end of commit-data-rate to occur and sets delay values on different resources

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

        double decimationLSB = getDecimationLSB (dataRates[ii]) * 1e-6;
        std::cout << "FixtureCal Check - data-rate: " << Cosmos::RealValue((dataRates[ii] * 1e6), "bps") << ", ui: " << Cosmos::SecondsValue(1/(dataRates[ii] * 1e6));
        std::cout << ", decimation lsb: " << Cosmos::SecondsValue(decimationLSB);
        std::cout << ", max fixture calibration value: " << Cosmos::SecondsValue(max);
        std::cout << ", max fixture lane: " << maxRsrc << " (index " << ii << ")";
        std::cout << std::endl;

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
    return status;
}


TEST(FixtureCalibration)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Fixture Calibration                     " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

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
    UnitTestSetupObjects setup_object ("MinMaxDataRateSetup", "BasicSerdesTests");
    CHECK(setup_object.Valid());
    PinML txpins = "All_TX";

    // Execute fixture calibration via the SERDES API
    StringS CalibrationFile ("HSI2xFunctionalEUT");
    BoolS LoadFromFile (false);

    TMResultM result = UTL_CalibrateFixture(txpins, CalibrationFile, LoadFromFile);
    CHECK(result == TM_PASS);
    
    status = checkCalValues(txpins);
    CHECK (status == true);


    lb = (Loadboard *)TR_FindSymbol("FixtureCalAdapt2", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("FixtureCalAdapt2") );
    }

    TMResultM resultM;
    resultM = SERDES.CalibrateFixture(txpins, CalibrationFile, LoadFromFile);
    CHECK(resultM == TM_PASS);

    // status = checkCalValues(txpins);
    //CHECK (status == true);

    // Fixture Calibration - Negative test (validate of error message for "Read" as TDR is not supported).
    PinML neg_test_pins = "FixCalPin_P + FixCalPin_N";
    resultM = SERDES.CalibrateFixture(neg_test_pins, CalibrationFile, LoadFromFile);
    CHECK(resultM == TM_PASS);  // generic driver returns PASS as it does not get result information from the physical driver

}
#endif 

#if ENABLE_SetInstrumentMode
TEST(SetInstrumentMode)
{
    std::cout << std::endl << "--------------------------------------------------" << std::endl;
    std::cout              << "Test SetInstrumentMode     " << std::endl;
    std::cout              << "--------------------------------------------------" << std::endl;

    Loadboard * lb = (Loadboard *)TR_FindSymbol("my_lb", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("my_lb") );
    } 
    
    PinML txPPins = "All_TXp"; 
    PinML txNPins = "All_TXn";
    PinML rxPins = "All_RX";


    //set CPHY mode and then set DIFF mode
    
    SERDES.SetInstrumentMode(txPPins, "HSI2:EXT_PIN:C_PHY");
    StringM1D cPHYMode(txPPins.GetNumPins(),"HSI2:EXT_PIN:C_PHY");
    CHECK_EQUAL(cPHYMode,SERDES.GetInstrumentMode(txPPins, "HSI2:EXT_PIN"));
    CHECK_EQUAL(cPHYMode,SERDES.GetInstrumentMode(txNPins, "HSI2:EXT_PIN"));


    SERDES.SetInstrumentMode(txPPins, "HSI2:EXT_PIN:DIFF");
    StringM1D diffMode(txPPins.GetNumPins(),"HSI2:EXT_PIN:DIFF");
    CHECK_EQUAL(diffMode, SERDES.GetInstrumentMode(txPPins, "HSI2:EXT_PIN"));
    CHECK_EQUAL(diffMode, SERDES.GetInstrumentMode(txNPins, "HSI2:EXT_PIN"));

    //mixed mode case
    StringM1D mixedMode(txPPins.GetNumPins(), "HSI2:EXT_PIN:C_PHY");    
    mixedMode.SetValue(0, "HSI2:EXT_PIN:DIFF");
    mixedMode.SetValue(1, "HSI2:EXT_PIN:DIFF");
    mixedMode.SetValue(2, "HSI2:EXT_PIN:DIFF");
    mixedMode.SetValue(3, "HSI2:EXT_PIN:DIFF");
    mixedMode.SetValue(4, "HSI2:EXT_PIN:DIFF");
    SERDES.SetInstrumentMode(txPPins, mixedMode);
    CHECK_EQUAL(mixedMode, SERDES.GetInstrumentMode(txPPins, "HSI2:EXT_PIN"));
    CHECK_EQUAL(mixedMode, SERDES.GetInstrumentMode(txNPins, "HSI2:EXT_PIN"));

    //N pins
    SERDES.SetInstrumentMode(txNPins, "HSI2:EXT_PIN:C_PHY");
    StringM1D cPHYModeN(txNPins.GetNumPins(),"HSI2:EXT_PIN:C_PHY");
    CHECK_EQUAL(cPHYModeN,SERDES.GetInstrumentMode(txNPins, "HSI2:EXT_PIN"));
    CHECK_EQUAL(cPHYModeN,SERDES.GetInstrumentMode(txPPins, "HSI2:EXT_PIN"));

    SERDES.SetInstrumentMode(txNPins, "HSI2:EXT_PIN:DIFF");
    StringM1D diffModeN(txNPins.GetNumPins(),"HSI2:EXT_PIN:DIFF");
    CHECK_EQUAL(diffModeN,SERDES.GetInstrumentMode(txNPins, "HSI2:EXT_PIN"));
    CHECK_EQUAL(diffModeN,SERDES.GetInstrumentMode(txPPins, "HSI2:EXT_PIN"));


    //RX pins
    SERDES.SetInstrumentMode(rxPins, "HSI2:EXT_PIN:C_PHY");
    SERDES.GetInstrumentMode(txPPins, "HSI2:EXT_PIN"); 

    //error
    SERDES.SetInstrumentMode(txPPins, "HSI2:EXT_PIN:MIN");
    SERDES.SetInstrumentMode(txPPins, "HSI2:ABC:DIFF");     // should not error

    lb = (Loadboard *)TR_FindSymbol("CalFileErrorLB", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("CalFileErrorLB") );
    }

    PinML errCPhy = "errCPhy";
    PinML errDiff = "errDiff";

    SERDES.SetInstrumentMode(errCPhy, "HSI2:EXT_PIN:C_PHY");
    SERDES.SetInstrumentMode(errDiff, "HSI2:EXT_PIN:DIFF");

    // restore default loadboard
    lb = (Loadboard *)TR_FindSymbol("my_lb", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("my_lb") );
    }  
        
    SERDES.SetInstrumentMode("AllPins", "HSI2:EXT_PIN:DIFF");
}
#endif




// THIS TEST SHOULD BE LAST TEST IN THIS FILE.  THIS TEST CAUSES FATAL ERROR.
// ANY TESTS ADDED AFTER THIS TEST WILL NOT GET EXECUTED
#if ENABLE_MixedSerdesInstruments
TEST(MixedSerdesInstruments)
{


    std::cout << std::endl << "--------------------------------------------------" << std::endl;
    std::cout              << "Test MixedSerdesInstruments   " << std::endl;
    std::cout              << "--------------------------------------------------" << std::endl;

    // load the constraint loadboard which has some serdes pin using a constraint pintype.
    Loadboard* lb = (Loadboard *)TR_FindSymbol("MixedSerdesInstrumentsLB", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("MixedSerdesInstrumentsLB") );
    }

    // PatternSetup Object
    UnitTestSetupObjects baseSetup ("PrbsBasicSetup");
    CHECK(baseSetup.Valid());

    // Pins to use
    PinML HSI2xTX    = "port1_T1p + port1_T2p + port2_T1p";
    PinML HSI1xTX    = "port2_T2p";
    PinML HSIOTX     = "port2_T3p + port2_T4p";

    // HSI2X + HSI1x + HSIO
    PinML MixTX      = "port1_T1p + port1_T2p + port2_T1p + port2_T2p + port2_T4p"; 
    PinML MixTX2     = "port2_T4p + port2_T2p + port1_T1p + port1_T2p + port2_T1p";
    PinML MixRX      = "port1_R1p + port1_R2p + port2_R1p + port2_R2p + port2_R4p";
    PinML MixRX2     = "port2_R4p + port2_R2p + port1_R1p + port1_R2p + port2_R1p";

    // HSI2X + HSIO
    PinML Mix_HSI2X_HSIO_TX      = "port1_T1p + port1_T2p + port2_T1p + port2_T4p";
    PinML Mix_HSI2X_HSIO_TX2     = "port2_T4p + port1_T1p + port1_T2p + port2_T1p";
    PinML Mix_HSI2X_HSIO_RX      = "port1_R1p + port1_R2p + port2_R1p + port2_R4p";
    PinML Mix_HSI2X_HSIO_RX2     = "port2_R4p + port1_R1p + port1_R2p + port2_R1p";

    // HSI2X + HSI1x
    PinML Mix_HSI2X_HSI1X_TX      = "port1_T1p + port1_T2p + port2_T1p + port2_T2p"; 
    PinML Mix_HSI2X_HSI1X_TX2     = "port2_T2p + port1_T1p + port1_T2p + port2_T1p";
    PinML Mix_HSI2X_HSI1X_RX      = "port1_R1p + port1_R2p + port2_R1p + port2_R2p";
    PinML Mix_HSI2X_HSI1X_RX2     = "port2_R2p + port1_R1p + port1_R2p + port2_R1p";

    PinML Mix_Null_HSI2X_TX  = "port1_T1p + port1_T4p + port2_T1p";

    CHECK(HSI2xTX.Valid());
    CHECK(HSI1xTX.Valid());
    CHECK(HSIOTX.Valid());
    CHECK(Mix_HSI2X_HSIO_TX.Valid());
    CHECK(Mix_HSI2X_HSI1X_TX.Valid());
    CHECK(Mix_Null_HSI2X_TX.Valid());

    FloatM1D expValue(MixTX.GetNumPins(), 0);
    FloatM1D actualValue(MixTX.GetNumPins(), 0);
    FloatM1D setValue(MixTX.GetNumPins(), 0);
    FloatM1D expValue2(MixTX2.GetNumPins(), 0);
    FloatM1D actualValue2(MixTX2.GetNumPins(), 0);

    // Section_1: Levels

    // Vih
    expValue = HELIOS_LEVEL_DEFAULT;
    expValue.SetValue(4, 0.1); // HSIO pin default value
    actualValue = SERDES.GetVih(MixTX);
    CHECK_EQUAL(expValue, actualValue);
    //CheckValue (MixTX, "GetVih()", actualValue, expValue);

    expValue2 = HELIOS_LEVEL_DEFAULT;
    expValue2.SetValue(0, 0.1); // HSIO pin default value
    actualValue2 = SERDES.GetVih(MixTX2);
    CHECK_EQUAL(expValue2, actualValue2);

    // Vil
    expValue = HELIOS_LEVEL_DEFAULT;
    expValue.SetValue(4, 0.0); // HSIO pin default value
    actualValue = SERDES.GetVil(MixTX);
    CHECK_EQUAL(expValue, actualValue);

    expValue2 = HELIOS_LEVEL_DEFAULT;
    expValue2.SetValue(0, 0.0); // HSIO pin default value
    actualValue2 = SERDES.GetVil(MixTX2);
    CHECK_EQUAL(expValue2, actualValue2);

    SERDES.SetVihVil(MixTX2, 1.3, 0.8);

    // Vih
    expValue = HELIOS_LEVEL_DEFAULT;
    expValue.SetValue(4, 1.3);
    actualValue = SERDES.GetVih(MixTX);
    CHECK_EQUAL(expValue, actualValue);

    expValue2 = HELIOS_LEVEL_DEFAULT;
    expValue2.SetValue(0, 1.3);
    actualValue2 = SERDES.GetVih(MixTX2);
    CHECK_EQUAL(expValue2, actualValue2);

    // Vil
    expValue = HELIOS_LEVEL_DEFAULT;
    expValue.SetValue(4, 0.8);
    actualValue = SERDES.GetVil(MixTX);
    CHECK_EQUAL(expValue, actualValue);

    expValue2 = HELIOS_LEVEL_DEFAULT;
    expValue2.SetValue(0, 0.8);
    actualValue2 = SERDES.GetVil(MixTX2);
    CHECK_EQUAL(expValue2, actualValue2);

    // Vob
    expValue = HELIOS_LEVEL_DEFAULT;
    expValue.SetValue(4, 0.0); // HSIO pin default value
    actualValue = SERDES.GetVob(MixTX);
    CHECK_EQUAL(expValue, actualValue);

    expValue2 = HELIOS_LEVEL_DEFAULT;
    expValue2.SetValue(0, 0.0); // HSIO pin default value
    actualValue2 = SERDES.GetVob(MixTX2);
    CHECK_EQUAL(expValue2, actualValue2);

    SERDES.SetVob(MixTX2, 1.0);

    expValue = HELIOS_LEVEL_DEFAULT;
    expValue.SetValue(4, 1.0);
    actualValue = SERDES.GetVob(MixTX);
    CHECK_EQUAL(expValue, actualValue);

    expValue2 = HELIOS_LEVEL_DEFAULT;
    expValue2.SetValue(0, 1.0);
    actualValue2 = SERDES.GetVob(MixTX2);
    CHECK_EQUAL(expValue2, actualValue2);

    // Vcom
    expValue = HELIOS_VCOM_DEFAULT;
    expValue.SetValue(4, 0.0); // HSIO pin default value
    actualValue = SERDES.GetVcom(MixTX);
    CHECK_EQUAL(expValue, actualValue);

    expValue2 = HELIOS_VCOM_DEFAULT;
    expValue2.SetValue(0, 0.0); // HSIO pin default value
    actualValue2 = SERDES.GetVcom(MixTX2);
    CHECK_EQUAL(expValue2, actualValue2);

    SERDES.SetVcom(MixTX2, 2.4);  // fail test as HSI2x Vcom range 0-1.2V

    expValue = HELIOS_VCOM_DEFAULT;
    expValue.SetValue(4, 2.4); // HSIO
    actualValue = SERDES.GetVcom(MixTX);
    CHECK_EQUAL(expValue, actualValue);

    setValue = 1.2;
    setValue.SetValue(0, 2.4); // HSIO
    setValue.SetValue(1, 1.1); // HSI1x

    SERDES.SetVcom(MixTX2, setValue);  // pass test

    expValue2 = 1.2;
    expValue2.SetValue(0, 2.4); // HSIO
    expValue2.SetValue(1, HELIOS_VCOM_DEFAULT); // HSI1x

    actualValue2 = SERDES.GetVcom(MixTX2);
    CHECK_EQUAL(expValue2, actualValue2);
    
    // Vswing
    expValue = HELIOS_VSWING_DEFAULT;
    expValue.SetValue(4, UTL_VOID_VALUE); // HSIO pin default value
    actualValue = SERDES.GetVswing(MixTX);
    // CHECK_EQUAL(expValue, actualValue);  -- fails due to SPR 171936

    expValue2 = HELIOS_VSWING_DEFAULT;
    expValue2.SetValue(0, UTL_VOID_VALUE); // HSIO pin default value
    actualValue2 = SERDES.GetVswing(MixTX2);
    CHECK_EQUAL(expValue2, actualValue2);

    SERDES.SetVswing(MixTX2, 0.7);

    expValue = 0.7;
    expValue.SetValue(4, UTL_VOID_VALUE); // HSIO
    actualValue = SERDES.GetVswing(MixTX);
    // CHECK_EQUAL(expValue, actualValue);  -- fails due to SPR 171936

    expValue2 = 0.7;
    expValue2.SetValue(0, UTL_VOID_VALUE); // HSIO
    actualValue2 = SERDES.GetVswing(MixTX2);
    CHECK_EQUAL(expValue2, actualValue2);

    // Emphasis
    expValue = HELIOS_EMPHASIS_DEFAULT;
    expValue.SetValue(4, 0.0); // HSIO pin default value
    actualValue = SERDES.GetEmphasis(MixTX);
    CHECK_EQUAL(expValue, actualValue);

    expValue2 = HELIOS_EMPHASIS_DEFAULT;
    expValue2.SetValue(0, 0.0); // HSIO pin default value
    actualValue2 = SERDES.GetEmphasis(MixTX2);
    CHECK_EQUAL(expValue2, actualValue2);

    setValue = 0.8;
    setValue.SetValue(0, 1.0); // HSIO pin value 
    setValue.SetValue(1, 0.7); // HSI1x pin value 
    SERDES.SetEmphasis(MixTX2, setValue);

    expValue = 0.8;
    expValue.SetValue(4, 1.0); // HSIO
    expValue.SetValue(3, 0.7); // HSI1x
    actualValue = SERDES.GetEmphasis(MixTX);
    CHECK_EQUAL(expValue, actualValue);

    expValue2 = 0.8;
    expValue2.SetValue(0, 1.0); // HSIO
    expValue2.SetValue(1, 0.7); // HSI1x
    actualValue2 = SERDES.GetEmphasis(MixTX2);
    CHECK_EQUAL(expValue2, actualValue2);

    // Vref
    expValue = HELIOS_LEVEL_DEFAULT;
    expValue.SetValue(4, 0.0); // HSIO pin default value
    actualValue = SERDES.GetVref(MixRX);
    CHECK_EQUAL(expValue, actualValue);

    expValue2 = HELIOS_LEVEL_DEFAULT;
    expValue2.SetValue(0, 0.0); // HSIO pin default value
    actualValue2 = SERDES.GetVref(MixRX2);
    CHECK_EQUAL(expValue2, actualValue2);

    SERDES.SetVref(MixRX2, 1.2);

    expValue = HELIOS_LEVEL_DEFAULT;
    expValue.SetValue(4, 1.2); // HSIO

    actualValue = SERDES.GetVref(MixRX);
    CHECK_EQUAL(expValue, actualValue);

    expValue2 = HELIOS_LEVEL_DEFAULT;
    expValue2.SetValue(0, 1.2); // HSIO
    actualValue2 = SERDES.GetVref(MixRX2);
    CHECK_EQUAL(expValue2, actualValue2);

    // Vod
    expValue = HELIOS_VOD_DEFAULT;
    expValue.SetValue(4, 0.0); // HSIO pin default value
    actualValue = SERDES.GetVod(MixRX);
    CHECK_EQUAL(expValue, actualValue);

    expValue2 = HELIOS_VOD_DEFAULT;
    expValue2.SetValue(0, 0.0); // HSIO pin default value
    actualValue2 = SERDES.GetVod(MixRX2);
    CHECK_EQUAL(expValue2, actualValue2);

    setValue = 0.43;
    setValue.SetValue(0, 1.2); // HSIO pin value
    setValue.SetValue(1, 0.23); // HSI1x pin value
    SERDES.SetVod(MixRX2, setValue);

    expValue = 0.43;
    expValue.SetValue(4, 1.2); // HSIO 
    expValue.SetValue(3, 0.23); // HSI1x
    actualValue = SERDES.GetVod(MixRX);
    CHECK_EQUAL(expValue, actualValue);

    expValue2 = 0.43;
    expValue2.SetValue(0, 1.2); // HSIO
    expValue2.SetValue(1, 0.23); // HSI1x
    actualValue2 = SERDES.GetVod(MixRX2);
    CHECK_EQUAL(expValue2, actualValue2);

    // Equalization
    expValue = HELIOS_EQUALIZATION_DEFAULT;
    expValue.SetValue(4, 0.0); // HSIO pin default value
    actualValue = SERDES.GetEqualization(MixRX);
    CHECK_EQUAL(expValue, actualValue);

    expValue2 = HELIOS_EQUALIZATION_DEFAULT;
    expValue2.SetValue(0, 0.0); // HSIO pin default value
    actualValue2 = SERDES.GetEqualization(MixRX2);
    CHECK_EQUAL(expValue2, actualValue2);

    setValue = 0.7;
    setValue.SetValue(0, 0.5); // HSIO pin value
    setValue.SetValue(1, 0.3); // HSI1x pin value
    SERDES.SetEqualization(MixRX2, setValue);

    expValue = 0.7;
    expValue.SetValue(4, 0.5); // HSIO
    expValue.SetValue(3, 0.3); // HSI1x
    actualValue = SERDES.GetEqualization(MixRX);
    CHECK_EQUAL(expValue, actualValue);

    expValue2 = 0.7;
    expValue2.SetValue(0, 0.5); // HSIO
    expValue2.SetValue(1, 0.3); // HSI1x
    actualValue2 = SERDES.GetEqualization(MixRX2);
    CHECK_EQUAL(expValue2, actualValue2);

    enum { BitSize32 = 32, BitSize10 = 10 };
    DatasetStruct TxPrbs15("Drive",   "", "PRBS15", "COUNT 64, RPT INF"); // PRBS15 = 2^15 = 32768 bit

    // Make the sequence for HSI2x pins.
    // Define a new Dataset and Sequence.
    SERDES.DefineDataset("TX_DS1", HSI2xTX, TxPrbs15);
    SERDES.DefineSequence("SeqTX_1", HSI2xTX, SERDES_DISPARITY_NONE, BitSize32); 
    SERDES.AddDataset("SeqTX_1", "TX_DS1"); 
    SERDES.EndSequence("SeqTX_1");

    // Use the same sequence for HISO instead of HSI2x.  Should be ok.
    // Need to define a new Dataset otherwise need to delete the sequence.
    // This test is to make sure the exising Sequence can switch from all helios pins to all hsio pins.
    SERDES.DefineDataset("TX_DS1a", HSIOTX, TxPrbs15);
    SERDES.DefineSequence("SeqTX_1", HSIOTX, SERDES_DISPARITY_NONE, BitSize10); 
    SERDES.AddDataset("SeqTX_1", "TX_DS1a"); 
    SERDES.EndSequence("SeqTX_1");

    // Make the sequence for HSI2x pins.
    // Need to define a new Dataset otherwise need to delete the sequence.
    // This test is to make sure the exising Sequence can switch from all hsio pins to all helios pins.
    SERDES.DefineDataset("TX_DS1b", HSI2xTX, TxPrbs15);
    SERDES.DefineSequence("SeqTX_1", HSI2xTX, SERDES_DISPARITY_NONE, BitSize32);       
    SERDES.AddDataset("SeqTX_1", "TX_DS1b"); 
    SERDES.EndSequence("SeqTX_1");

   // This test should work.  There are NULL pintypes in the PinML which should be filtered out 
    // in the DefineSequence physical driver.
    SERDES.DefineDataset("TX_DS2", Mix_Null_HSI2X_TX, TxPrbs15);
    SERDES.DefineSequence("SeqTX_2", Mix_Null_HSI2X_TX, SERDES_DISPARITY_NONE, BitSize32); 
    SERDES.AddDataset("SeqTX_2", "TX_DS2"); 
    SERDES.EndSequence("SeqTX_2");

    // This test should give error message about duplicate dataset defintions
    // DefineSequence physical driver.
//     SERDES.DefineDataset("TX_DS5", "port1_T1p", TxPrbs15); // Mix of HSI2x & HSI1x
//     SERDES.DefineDataset("TX_DS5", "port1_T2p", TxPrbs15); // Mix of HSI2x & HSI1x
//     SERDES.DefineSequence("SeqTX_5", "port1_T1p + port1_T2p", SERDES_DISPARITY_NONE, BitSize32); 
//     SERDES.AddDataset("SeqTX_5", "TX_DS5"); 
//     SERDES.EndSequence("SeqTX_5");

    // This test should give error message about mixed instruments in the DefineDataset
    // DefineSequence physical driver.
    SERDES.DefineDataset("TX_DS4", "port1_T1p + port1_T2p + port2_T1p + port2_TXp", TxPrbs15); // Mix of HSI2x & HSI1x


    // This test should give error message about mixed instruments in the 
    // DefineSequence physical driver.
    SERDES.DefineDataset("TX_DS3", "port1_T1p + port1_T2p + port2_T1p + port2_T4p", TxPrbs15); // Mix of HSI2x & HSIO
    SERDES.DefineSequence("SeqTX_3", "port1_T1p + port1_T2p + port2_T1p + port2_T4p", SERDES_DISPARITY_NONE, BitSize32); 
    SERDES.AddDataset("SeqTX_3", "TX_DS3"); 
    SERDES.EndSequence("SeqTX_3");

}
#endif
// THE ABOVE TEST CAUSES FATAL ERROR.
// ANY TESTS ADDED AFTER THIS TEST WILL NOT GET EXECUTED
