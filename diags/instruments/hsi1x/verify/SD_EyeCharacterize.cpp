//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2019 by Xcerra, Milpitas, California.                               //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    Xcerra reserves all rights, title and interest with respect to copying,       //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: SD_EyeCharacterize.cpp
// Created: July 1, 2019
// Description:
//             Implementation of SD_EyeCharacterize functions.
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iomanip>
#include <stdio.h>
#include <iostream>
#include <string>
#include <fstream>
#include <Unison.h>  //For PinML, etc.
#include "dev/DcvTaskBase.h"
#include "SD_EyeCharacterize.h"
#include "dev/TaskFactory.h"
#include "UDSTask.h"
#include "SD1_Verify_TestID_Registry.h"
#include "../check/SD1_Check_TestID_Registry.h"
#include "UDSDiagSupport.h"

#include "genericDlog.h"                             // for GenericDlog

#include "testerbus/manager/TesterBusIf.h"           // for getThreadInfo()
#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()
#include "core/testerbus/manager/InstrumentTable.h"  // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "instrument_generic/generic/Instrument.h"   // for LTXC::Core::Resource
#include "testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "dev/PinGroupFilter.h"

#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "XDB/Phoenix/derived/registers/CPIN_ONLY.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"

#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI1X.h"

#include "cosmlib/numeric/EngValue.h"
#include "config/phx_hsi1x/HeliosGlobals.h"
#include "support_lib/helios_sv3/helios.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"

#include "dev/UTLDriver.h"
#include "dev/UTLDriverManager.h"

#include "cosmlib/time/CpuTickTime.h"
#include "../common/SD1_DiagUtil.h"

#include "UnisonPlugin.h"
#include <vector>

using namespace     LTXC;
using namespace     DCV;
using namespace     LTXC::Core;
using namespace LTXC::HELIOS::SV3D;

using Helios::SV3DResourceConverter;

#define ID_FOR_CHANNEL                  1
#define NO_FINGER_BOARD_CHECK           0
#define NEW_MAP                         1
#define EYE_MEAS_DBG                    0
#define EYE_HEIGHT_CHECK_POINT_COUNT    20
#define CWLEE_TEMP_FIX_1                0
#define CWLEE_TEMP_FIX_2                1
#define CONTINUE_POINTS_OF_EYE_LEFT     10

#include <iostream>
#include <iomanip>

namespace
{
    int     _verbose(0);
    int     v_count(0);
    int     checker(0);
    bool    displayEye(false);
    bool    prbsEnable(false);
    bool    usingCDR(false);
    bool    mod_temp_enable(false);
    bool    c_and_d_check(false);
    bool    is_sim(false);
    int     fingerType(0);
    double  vswing(400.0); // unit in mV

    //********************************************************
    // How the emphasis is calculated?
    //
    //  For Pre emphasis:
    //  int getHwVal (double val) const {
    //      double resolution = 1.0/15;
    //      double trans = 1.0;
    //      double new_val =  fabs(val);
    //      for (int ii=16; ii>0; ii--) {
    //          trans = trans - resolution;
    //          if (new_val > trans)  {
    //              int ret_val = ( (val<0) ? (ii-1)*(-1) : (ii-1) );
    //              return ret_val;
    //          }
    //      }
    //      return 0;
    //  }
    //  
    //
    //  For Post TAP1 emphasis:
    //  int getHwVal (double val) const {
    //      double resolution = 1.0/31;
    //      double trans = 1.0;
    //      double new_val =  fabs(val);
    //      for (int ii=32; ii>0; ii--) {
    //          trans = trans - resolution;
    //          if (new_val > trans)  {
    //              int ret_val = ii-1;
    //              return ret_val;
    //          }
    //      }
    //      return 0;
    //  }
    //
    //
    //  For Post TAP2 emphasis:
    //  int getHwVal (double val) const {
    //      double resolution = 1.0/15;
    //      double trans = 1.0;
    //      double new_val =  fabs(val);
    //      for (int ii=16; ii>0; ii--) {
    //          trans = trans - resolution;
    //          if (new_val > trans)  {
    //              int ret_val = ( (val<0) ? (ii-1)*(-1) : (ii-1) );
    //              return ret_val;
    //          }
    //      }
    //      return 0;
    //  }
    //********************************************************
    // 400Mbps 00 00 00
    // 4.0Gbps 00 04 00
    // 8.0Gbps F1 1F 0F
    // 12.8Gbps ? ? ?   (CWLEE)
    double emphasis_800mv_pre[4]    = { 0.0,    0.0,   -1.0,   0.0 };
    double emphasis_800mv_post1[4]  = { 0.0,   -0.125, -1.0,   0.0 };
    double emphasis_800mv_post2[4]  = { 0.0,    0.0,    0.95,  0.0 };

    int map00_count = 24;
    int map01_count = 4;
    int map02_count = 4;
    int tx0_map0[]  = {1,  2,  3,  6, 7, 8, 9, 10, 11, 12, 14, 15, 17, 18, 20, 21, 23, 24, 25, 26, 27, 28, 29, 31};
    int rx0_map0[]  = {1,  2,  3,  6, 7, 8, 9, 10, 11, 12, 14, 15, 17, 18, 20, 21, 23, 24, 25, 26, 27, 28, 29, 31};
    int tx0_map1[]  = {4, 13, 19, 30};
    int rx0_map1[]  = {6, 11, 23, 27};
    int tx0_map2[]  = {5, 16, 22, 32};
    int rx0_map2[]  = {6, 11, 23, 27};

    int map10_count = 8;
    int map11_count = 8;
    int map12_count = 16;
#   if (NEW_MAP)
    int tx1_map0[] = { 1,  2,  5,  7,  9, 11, 12, 15, 17, 21, 22, 24, 25, 27, 28, 31};  // Group A
    int rx1_map0[] = {12, 15,  9, 14,  6,  8,  2,  3, 28, 31, 25, 23, 26, 20, 21, 18};
    int tx1_map1[] = {17, 21, 22, 24, 25, 27, 28, 31};  // Group A
    int rx1_map1[] = {28, 31, 25, 23, 26, 20, 21, 18};
    int tx1_map2[] = { 3,  4,  6,  8, 10, 13, 14, 16, 18, 19, 20, 23, 26, 29, 30, 32};  // Group B
    int rx1_map2[] = {12, 11, 10, 14,  6,  8,  7,  1, 28, 27, 26, 29, 24, 23, 20, 17};
#   else
    int tx1_map0[] = {3,  5,  6, 10, 12, 13, 15, 16, 20, 22, 23, 25, 28, 29, 31, 32}; //Group A
    int rx1_map0[] = {12, 9, 10, 14,  2,  8,  3,  1, 28, 25, 29, 20, 21, 26, 18, 17};
    int tx1_map1[] = {1,  2,  4,  7,  8,  9, 11, 14, 17, 18, 19, 21, 24, 26, 27, 30}; //Group B
    int rx1_map1[] = {9, 12, 11, 15,  8, 14,  6,  7, 25, 26, 27, 28, 31, 24, 23, 20};
    int tx1_map2[] = {};
    int rx1_map2[] = {};
#   endif // NEW_MAP

    int tx_map0[32];
    int rx_map0[32];
    int tx_map1[32];
    int rx_map1[32];
    int tx_map2[32];
    int rx_map2[32];
    int map0_count = 0;
    int map1_count = 0;
    int map2_count = 0;

    std::map<int, double> pinSyncLevelLow;
    std::map<int, double> pinSyncLevelHigh;
    std::map<int, double> pinSyncLevelCenter;

    // char file_name[256] = "/csc/proj/Phoenix/948-1720-01_Helios1x/preemph_char/preemph_values_HSI1x_sn8190_modu_sn39-0229.csv";
    const char *xml_file(0);
    char file_name[256];

    //**************************************************************
    // The limits for Eye Opening Vrf
    //**************************************************************
    double eye_phs_vrf_expect[4] = { 2250.0e-12, 200.0e-12,  87.5e-12, 48.0e-12};
    double eye_phs_vrf_hi_lim[4] = { 2500.0e-12, 250.0e-12, 125.0e-12, 80.0e-12};
    double eye_phs_vrf_lo_lim[4] = { 2000.0e-12, 150.0e-12,  55.0e-12, 40.0e-12};
    double eye_lvl_vrf_expect[4] = { 0.360, 0.300, 0.200, 0.240};
    double eye_lvl_vrf_hi_lim[4] = { 0.600, 0.500, 0.400, 0.400};
    double eye_lvl_vrf_lo_lim[4] = { 0.320, 0.200, 0.100, 0.144};

    typedef Cosmos::ManagedObjectVector<Core::HwRegisterStatus> BusyFlagTable; 

    int hi_freq     = SD1DcvUtil::hi_freq;

    int start_index = 0;
    int end_index   = hi_freq;

    int freq(-1);

    std::string namePath [] = {"", " AC path"};

    struct freqInfo
    {
        std::string     freqName;
        double          freqVal; // unit in Mbps
    };

    struct freqInfo flist[4] =
    {
#if (!CWLEE_TEMP_FIX_1)
        { "400 Mbps",     400.0},
        { "4.0 Gbps",    4000.0},
#else
        { "1.0 Gbps",    1000.0},
        { "6.0 Gbps",    6000.0},
#endif
        { "8.0 Gbps",    8000.0},
        { "12.8 Gbps",  12800.0}
    };

    UiScanControl scanControl;
    PhaseECountMap uiWalkResults;

    std::string GetSetupFilePath(const std::string &instrument, const std::string &name)
    {
        std::string fileName = name;
        std::vector<std::string> PatternPath = UTL::Plugin::GetDiagnosticTaskPaths(instrument);
        if(PatternPath.size())
        {
            if(fileName.empty()) return PatternPath[0]+ "/"; 
            fileName = (PatternPath[0] + "/" + fileName);
            return fileName;
        }
        return "";
    }

    static Core::HwStatus::TagPtr getBusyTag(Core::Register &reg, unsigned int udly)
    {
        Core::HwStatus::TagPtr tag(reg.getTag(0)); // 20ms time-out for this level of delay.
        tag->append(Core::HwStatus::Event(reg.getStatusItem("SV3D_BUSY"), Core::HwStatus::IsClear), 20000);
        return tag;
    }

    // lanes must be pushed into hwc by a caller
    static void progReg(Core::HWContext &hwc, unsigned int rAddr, int rVal)
    {
        Core::Register &reg(hwc.getRegister()); 
        for(Core::SegmentRsrcIter segLaneItr(hwc.getResource()); !segLaneItr.atEnd(); ++segLaneItr)
        {
            reg.setResource(*segLaneItr);
            reg.write(rAddr, rVal);
            hwc.usDelay() |= getBusyTag(reg, 0).get();
        }
    }

    // Read module temperaturea (testPins is limited to one board)
    static double readModTemperature(const utl_IPinML & testPins)
    {
        Core::HWContext &hwc=Core::TesterBusIf().getThreadInfo().getHWContext();
        Core::Register &reg(hwc.getRegister());  //Used for register access
        const SV3DResourceConverter allLanes(testPins.GetFilteredTesterBusResource());

        double modTemp(0.0);

        for(Core::SlotRsrcIter slotLaneItr(allLanes); !slotLaneItr.atEnd(); ++slotLaneItr)
        {
            reg.setResource(*slotLaneItr);

            unsigned long long temperature = reg.read64(GBL_TEMP);
            unsigned long modTempInt = static_cast<unsigned long> (temperature >> 32);

            modTemp = modTempInt;
            break;
        }  //slot loop
        return modTemp; 
    }

    static int searchRxChannel(int rx_chan, int relay_state)
    {
        int *tx_p    = 0;
        int *rx_p    = 0;
        int  count   = 0;
        int  tx_chan = -1;

        if (relay_state == 0)
        {
            tx_p  = tx_map0; 
            rx_p  = rx_map0;
            count = sizeof(tx_map0) / sizeof(int);
        }
        else if (relay_state == 1) 
        {
            tx_p  = tx_map1; 
            rx_p  = rx_map1;
            count = sizeof(tx_map1) / sizeof(int);
        }
        else if (relay_state == 2) 
        {
            tx_p  = tx_map2; 
            rx_p  = rx_map2;
            count = sizeof(tx_map2) / sizeof(int);
        }

        for (int n = 0; n < count; n++)
        {
            if (*(rx_p + n) == rx_chan)
            {
                tx_chan = *(tx_p + n);
                break;
            }
        }
        return(tx_chan);
    }

};  // end of namespace

//Vod Sync Search Ver5
static void findLevelSync(
    PinML & rxpPinsSync,
    double tLow,
    double tHigh,
    double vLow,
    double vHigh,
    int debugToolEnable = 0)
{

    std::map<int, int> pinGoodSyncCount;
//    std::map<int, double> pinSyncLevelLow;
//    std::map<int, double> pinSyncLevelHigh;
    std::map<int, std::vector<int>> displaySyncLevelSearch;
    std::map<int, bool> statusSync;

    PinML syncPin = rxpPinsSync;
    double vStepSize = .010;
    int vStep = (vHigh*1000 - vLow*1000)/(vStepSize*1000) + 1;
    double syncLevel = 0.0;

    for (int idxTry = 0; idxTry < vStep; idxTry++) {

        if (syncPin.GetNumPins() < 1 )
            break;

        utl_IPinML iRxppins  = UTL_GetInternalPinML(syncPin);
        const Core::Resource measPinRsrc(iRxppins.GetFilteredTesterBusResource());

        FloatM1D     timeStart(syncPin.GetNumPins(), tLow);
        FloatM1D     timeStop(syncPin.GetNumPins(),  tHigh);
        UnsignedM1D    timePoint(syncPin.GetNumPins(), 2);
        FloatM1D     voltStart(syncPin.GetNumPins(), vLow);
        FloatM1D     voltStop(syncPin.GetNumPins(),  vHigh);
        UnsignedM1D    voltPoint(syncPin.GetNumPins(), 2);

        syncLevel = vLow + vStepSize*idxTry;

        ///std::cout << "Vod level " << syncLevel << std::endl;

        SERDES.SetVod(syncPin, syncLevel);

        SERDES.SetupEyeMeasure(syncPin, UTL_VOID, UTL_VOID); // clear the eye measurement before setup
        SERDES.SetupEyeMeasure(syncPin, timeStart, timeStop, timePoint, voltStart, voltStop, voltPoint);


        SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
        TMResultM stat = SERDES.WaitForSequenceResult("RX_Sequence", TM_FAIL); // Start reciever checking (immediate).

        UnsignedM2D    eyeData;

        TMResultM result = SERDES.ReadEyeMeasureResult(syncPin, eyeData);

        SerdesStatusM1D expReadStatus(syncPin.GetNumPins(), SERDES_STATUS_IDLE);
        SerdesStatusM1D readStatus = SERDES.ReadStatus(syncPin, expReadStatus);

        SERDES.Stop("TX_Sequence");
        stat = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.
        SERDES.Stop("RX_Sequence");
        stat = SERDES.WaitForSequenceResult("RX_Sequence", TM_FAIL); // Start reciever checking (immediate).


        SERDES.Start("TX_Sequence", false); // Start transmitter (immediate).


        int pin = 0;
        for(Core::RsrcItemIter rItr(measPinRsrc); !rItr.atEnd(); ++rItr)   // channel loops
        {
            int chanId = rItr->getInstrRelativeId()%32;
            utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
            int pgid = pinRec.GetPgid();
            PinML rxpPin = UTL_GetPinMLFromPgid(pgid);

            int syncAtLevel = 0;

            if(idxTry == 0) { //if first run
                pinGoodSyncCount[chanId] = 0;
                pinSyncLevelLow[chanId] = 0.0;
                pinSyncLevelHigh[chanId] = 0.0;
                statusSync[chanId] = false;
            }
            bool statSync = statusSync[chanId];
            int pinSyncs = pinGoodSyncCount[chanId];
            
            if (readStatus[SITE_1][pin] != SERDES_STATUS_SYNC_KEY_TIMEOUT)
            {
                pinSyncs++;
                syncAtLevel = 1;
                ///std::cout << rxpPin << " found sync level at " << syncLevel << " sync number " << pinSyncs << std::endl;

                if( pinSyncs == 1){ //save first sync 
                    pinSyncLevelLow[chanId] = syncLevel;
                    pinSyncLevelHigh[chanId] = syncLevel;
                    statusSync[chanId] = true;
                }

                if(statSync && pinSyncs >= 1){ //only if first sync attemp did not work
                    pinSyncLevelHigh[chanId] = syncLevel;
                }


                pinGoodSyncCount[chanId] = pinSyncs;

            } 
            else if (statSync && pinSyncs > 0) { //at least one sync; probably edge of eye; remove pin from search
                statusSync[chanId] = false;
                ///syncPin -= rxpPin;
            }

            displaySyncLevelSearch[chanId].push_back(syncAtLevel);

            pin++;
        }
        ///std::cout << "Current PinML " << syncPin << std::endl;
    }
    
    
    utl_IPinML iRxppins  = UTL_GetInternalPinML(rxpPinsSync);
    const Core::Resource measPinRsrc(iRxppins.GetFilteredTesterBusResource());
    FloatM1D finalVodLevel(rxpPinsSync.GetNumPins(), 0.0);

    int pin = 0;
    for(Core::RsrcItemIter rItr(measPinRsrc); !rItr.atEnd(); ++rItr, pin++)   // channel loops
    {
        int chanId = rItr->getInstrRelativeId()%32;
        utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
        int pgid = pinRec.GetPgid();
        PinML rxpPin = UTL_GetPinMLFromPgid(pgid);

        double pinLevel = (pinSyncLevelHigh[chanId] + pinSyncLevelLow[chanId])/2;

        pinSyncLevelCenter[chanId] = pinLevel;

        finalVodLevel[SITE_1][pin] = pinLevel;

        if (debugToolEnable & 0x1) {
            std::cout << " Current Pin " << rxpPin << "final (mean) vod Level at " << pinLevel << std::endl;
            std::cout << " Sync Level High = " << pinSyncLevelHigh[chanId] << " Sync Level Low = " << pinSyncLevelLow[chanId] << std::endl;
        }

        if (debugToolEnable & 0x2) {
            //Display Level Sync Scan
            int adjChan = chanId+1;
            printf("(RX%d) Sync Per Level \n", adjChan);
            vector<int> chanResult(displaySyncLevelSearch[chanId]);

            for (int idxLevel = 0; idxLevel < vStep; idxLevel++) {

                int vlevel = (vLow + vStepSize*idxLevel)*1000;

                printf("%5dmV | %d \n", vlevel, chanResult[idxLevel]);
            }
            printf("\n");
        }
    }

    SERDES.SetVod(rxpPinsSync, finalVodLevel);
}

LTXC::DCVAPI::DiagStatus SD_EyeCharacterize::testLVDSPerBoard(const utl_IPinML& iPins, int start_relay_state, int end_relay_state)
{
    bool    internalFbrd = false;
    int     tmpInt       = 0;
    int     numPaths     = 1;

    is_sim = LTXC::Core::TesterBusIf().isSimMode();

    bool isHsi1x = SD1DcvUtil::IsHSI1x(iPins);

    SD1DcvUtil::buildTestSlot(iPins);

    int freqStart = 0;
    int freqEnd = 3;
    int rxDcGainStart = 0;
    int rxDcGainEnd = 4;
    int rxEqualizStart = 0;
    int rxEqualizEnd = 15;
    int txPreEmphStart = 0;
    int txPreEmphEnd = 9;
    int txPost1EmphStart = 0;
    int txPost1EmphEnd = 9;
    int txPost2EmphStart = 0;
    int txPost2EmphEnd = 9;
    int vodSyncDebug = 0;
    bool txEyeDatalogEnable = false;
    bool txRunAllChanAtOnce = false;
    bool rxCharEnable = false;
    bool txCharEnable = false;
    int rxMode = 1;//1 override 2: offset
    int txMode = 2;//1 ovveride 2: offset
    bool vodSyncEnable = true;
    double vodSyncSearchStart = -0.100;
    double vodSyncSearchEnd = 0.100;
    bool rxDisplayLogs = true;
    bool displaySetting = false;
    bool overrideLBCheck = false;
    
    int settingStrTestId = 0;
    char rxSettingStr[255] = "";
    char txSettingStr[255] = "";
    int txrxMode = 0x0;
    
    
    DiagSupportLib::GetCharParameter("FreqStart", freqStart);
    DiagSupportLib::GetCharParameter("FreqEnd", freqEnd);
    DiagSupportLib::GetCharParameter("RxCharEnable", rxCharEnable);
    DiagSupportLib::GetCharParameter("RxMode", rxMode); //mode determines if dc gain and equalization are overriden(1) or shifted(2) based on xml file
    DiagSupportLib::GetCharParameter("RxDisplayLogs", rxDisplayLogs); //obtain and display additional data such as height and vod sync level
    DiagSupportLib::GetCharParameter("RxDcGainStart", rxDcGainStart);
    DiagSupportLib::GetCharParameter("RxDcGainEnd", rxDcGainEnd);
    DiagSupportLib::GetCharParameter("RxEqualizStart", rxEqualizStart);
    DiagSupportLib::GetCharParameter("RxEqualizEnd", rxEqualizEnd);
    DiagSupportLib::GetCharParameter("TxCharEnable", txCharEnable);
    DiagSupportLib::GetCharParameter("TxMode", txMode); //mode determines if pre, post1, post2 emphasis are overriden(1) or shifted(2) based on xml file
    DiagSupportLib::GetCharParameter("TxPreEmphStart", txPreEmphStart);
    DiagSupportLib::GetCharParameter("TxPreEmphEnd", txPreEmphEnd);
    DiagSupportLib::GetCharParameter("TxPost1EmphStart", txPost1EmphStart);
    DiagSupportLib::GetCharParameter("TxPost1EmphEnd", txPost1EmphEnd);
    DiagSupportLib::GetCharParameter("TxPost2EmphStart", txPost2EmphStart);
    DiagSupportLib::GetCharParameter("TxPost2EmphEnd", txPost2EmphEnd);
    DiagSupportLib::GetCharParameter("TxEyeDatalogEnable", txEyeDatalogEnable); //this will datalog eye measurements from the rx side
    DiagSupportLib::GetCharParameter("TxRunAllChanAtOnce", txRunAllChanAtOnce); //run all tx channels at once (useful for scope measurements)
    DiagSupportLib::GetCharParameter("VodSyncEnable", vodSyncEnable); //enable search for optimal vod sync level before eye measure
    DiagSupportLib::GetCharParameter("VodSyncSearchStart", vodSyncSearchStart);
    DiagSupportLib::GetCharParameter("VodSyncSearchEnd", vodSyncSearchEnd);
    DiagSupportLib::GetCharParameter("VodSyncDebug", vodSyncDebug); //display additional data about the vod sync level search
    DiagSupportLib::GetCharParameter("OverrideLBCheck", overrideLBCheck); //override loadboard check
    DiagSupportLib::GetCharParameter("DisplaySetting", displaySetting); //display setting on the xml file and the analog values that will go to driver
    
    c_and_d_check |= (rxDisplayLogs && rxCharEnable);
    
    if(!rxCharEnable){
        rxDcGainStart = 0;
        rxDcGainEnd = 0;
        rxEqualizStart = 0;
        rxEqualizEnd = 0;
    }
    
    if(!txCharEnable){
        txPreEmphStart = 0;
        txPreEmphEnd = 0;
        txPost1EmphStart = 0;
        txPost1EmphEnd = 0;
        txPost2EmphStart = 0;
        txPost2EmphEnd = 0;
    }

    if (!DiagSupportLib::GetCharParameter("FreqSel", freq))
    {
        freq = -1;
    }

    bool breakBeforeMeas = false;
    DiagSupportLib::GetCharParameter("BreakBeforeMeas", breakBeforeMeas);

    bool    enableTool = true;
    DiagSupportLib::GetCharParameter("EnableTool", enableTool);

    if (isHsi1x)
    {
        vswing = 0.8;
        hi_freq = 2;
    }
    else
    {
        DiagSupportLib::GetCharParameter("VSwing", vswing);
        vswing = vswing / 1000.0;
        hi_freq = 3;
        if (checker == 1)
            numPaths = 2; //DC and AC paths
        else
            numPaths = 1; //DC path only
    }

    if (fingerType != 0)
    {
        if (enableTool)
        {
            start_index = 3;
            end_index   = 3;
        }
        else
        {
            DCV::GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Tool programs are not available now.", "");
            return DCVAPI::DIAGSTATUS_DONE;
        }
    }
    else
    {
        if (freq == -1)
        {
            start_index = freqStart;
            end_index   = freqEnd;
        }
        else
        {
            start_index = freq;
            end_index   = freq;
        }
    }

    DiagSupportLib::GetCharParameter("InternalFbrd", internalFbrd);
    if (internalFbrd == true)
    {
        end_relay_state = 1;
    }
    DiagSupportLib::GetCharParameter("DisplayEye",  displayEye);
    DiagSupportLib::GetCharParameter("PrbsEnable",  prbsEnable);
    DiagSupportLib::GetCharParameter("XmlFile",     xml_file);
    if (strlen(xml_file) == 0)
    {
        std::string name = GetSetupFilePath("hsi1x", "emph_gain_equ.xml");
        strcpy(file_name, name.c_str());
    }
    else
    {
        strcpy(file_name, xml_file);
    }

    // std::cout << "CWLEE file name=" << file_name << std::endl;

    if (DiagSupportLib::GetCharParameter("Verbose", tmpInt))
    {
        _verbose = tmpInt;
    }
    else
    {
        _verbose = 0;
    }

    // Check all needed finger boards
    if (fingerType == 0)
    {
        if (!overrideLBCheck){
        if ((!internalFbrd)&&(!is_sim))
        {
            if (!SD1DcvUtil::FingerBoardCheck(iPins))
            {
                return DCVAPI::DIAGSTATUS_DONE;
            }
        }
        }
    }

    //*************************************************************
    // Maps to handle 32x24 loopback
    //*************************************************************
    if (fingerType == 0)
    {
        for (int n = 0; n < map00_count; n++)
        {
            tx_map0[n] = tx0_map0[n];
            rx_map0[n] = rx0_map0[n];
        }
        for (int n = 0; n < map01_count; n++)
        {
            tx_map1[n] = tx0_map1[n];
            rx_map1[n] = rx0_map1[n];
        }
        for (int n = 0; n < map02_count; n++)
        {
            tx_map2[n] = tx0_map2[n];
            rx_map2[n] = rx0_map2[n];
        }

        map0_count = map00_count;
        map1_count = map01_count;
        map2_count = map02_count;
    }
    else
    {
        for (int n = 0; n < map10_count; n++)
        {
            tx_map0[n] = tx1_map0[n];
            rx_map0[n] = rx1_map0[n];
        }
        for (int n = 0; n < map11_count; n++)
        {
            tx_map1[n] = tx1_map1[n];
            rx_map1[n] = rx1_map1[n];
        }
        for (int n = 0; n < map12_count; n++)
        {
            tx_map2[n] = tx1_map2[n];
            rx_map2[n] = rx1_map2[n];
        }

        map0_count = map10_count;
        map1_count = map11_count;
        map2_count = map12_count;
    }

    if (checker != 2)
    {
        DiagSupportLib::GetTaskLimits("400MPHLIMITS",
            /* outputs  */ eye_phs_vrf_expect[0], eye_phs_vrf_lo_lim[0], eye_phs_vrf_hi_lim[0],
            /* defaults */ eye_phs_vrf_expect[0], eye_phs_vrf_lo_lim[0], eye_phs_vrf_hi_lim[0]);
        DiagSupportLib::GetTaskLimits("4GPHLIMITS",
            /* outputs  */ eye_phs_vrf_expect[1], eye_phs_vrf_lo_lim[1], eye_phs_vrf_hi_lim[1],
            /* defaults */ eye_phs_vrf_expect[1], eye_phs_vrf_lo_lim[1], eye_phs_vrf_hi_lim[1]);
        DiagSupportLib::GetTaskLimits("8GPHLIMITS",
            /* outputs  */ eye_phs_vrf_expect[2], eye_phs_vrf_lo_lim[2], eye_phs_vrf_hi_lim[2],
            /* defaults */ eye_phs_vrf_expect[2], eye_phs_vrf_lo_lim[2], eye_phs_vrf_hi_lim[2]);
        DiagSupportLib::GetTaskLimits("12P8GPHLIMITS",
            /* outputs  */ eye_phs_vrf_expect[3], eye_phs_vrf_lo_lim[3], eye_phs_vrf_hi_lim[3],
            /* defaults */ eye_phs_vrf_expect[3], eye_phs_vrf_lo_lim[3], eye_phs_vrf_hi_lim[3]);
        if (checker == 0)
        {
            DiagSupportLib::GetTaskLimits("400MLVLIMITS",
                /* outputs  */ eye_lvl_vrf_expect[0], eye_lvl_vrf_lo_lim[0], eye_lvl_vrf_hi_lim[0],
                /* defaults */ eye_lvl_vrf_expect[0], eye_lvl_vrf_lo_lim[0], eye_lvl_vrf_hi_lim[0]);
            DiagSupportLib::GetTaskLimits("4GLVLIMITS",
                /* outputs  */ eye_lvl_vrf_expect[1], eye_lvl_vrf_lo_lim[1], eye_lvl_vrf_hi_lim[1],
                /* defaults */ eye_lvl_vrf_expect[1], eye_lvl_vrf_lo_lim[1], eye_lvl_vrf_hi_lim[1]);
            DiagSupportLib::GetTaskLimits("8GLVLIMITS",
                /* outputs  */ eye_lvl_vrf_expect[2], eye_lvl_vrf_lo_lim[2], eye_lvl_vrf_hi_lim[2],
                /* defaults */ eye_lvl_vrf_expect[2], eye_lvl_vrf_lo_lim[2], eye_lvl_vrf_hi_lim[2]);
            DiagSupportLib::GetTaskLimits("12P8GLVLIMITS",
                /* outputs  */ eye_lvl_vrf_expect[3], eye_lvl_vrf_lo_lim[3], eye_lvl_vrf_hi_lim[3],
                /* defaults */ eye_lvl_vrf_expect[3], eye_lvl_vrf_lo_lim[3], eye_lvl_vrf_hi_lim[3]);
        }
    }

    Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
    Core::Register &reg(hwc.getRegister());  //Used for register access
    Core::Resource allRsrc(iPins.GetFilteredTesterBusResource());
    const SV3DResourceConverter allLanes(allRsrc);

    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    Core::Resource allHsi1xRsrc(Helios::UTL_INSTR_NAME_HSI1x);
    allHsi1xRsrc &= allRsrc;
    if (allHsi1xRsrc.any())
        dvrMgr->GetDriver("HSI1x")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
    Core::Resource allHsi2xRsrc(Helios::UTL_INSTR_NAME_HSI2x);
    allHsi2xRsrc &= allRsrc;
    if (allHsi2xRsrc.any())
        dvrMgr->GetDriver("HSI2x")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);

    for (int dcGainIdx = rxDcGainStart; dcGainIdx <= rxDcGainEnd; dcGainIdx++) {
    for (int rxEqualizIdx = rxEqualizStart; rxEqualizIdx <= rxEqualizEnd; rxEqualizIdx++) {
    
    if(rxCharEnable){
        std::string modeDesc = (rxMode == 2) ? "Offset" : "Overwrite";
        settingStrTestId = dcGainIdx*1000000 + rxEqualizIdx*50000;
        sprintf(rxSettingStr, " {%s value DC Gain = %d dB  Equalization = %d dB }", modeDesc.c_str(), dcGainIdx*2, rxEqualizIdx);
        txrxMode |= 0x1*(rxMode&0xF);
    }
    
    for (int preEmphIdx = txPreEmphStart; preEmphIdx <= txPreEmphEnd; preEmphIdx++) {
    for (int post1EmphIdx = txPost1EmphStart; post1EmphIdx <= txPost1EmphEnd; post1EmphIdx++) {
    for (int post2EmphIdx = txPost2EmphStart; post2EmphIdx <= txPost2EmphEnd; post2EmphIdx++) {
    
    if(txCharEnable){
        std::string modeDesc = (txMode == 2) ? "Offset" : "Overwrite";
        settingStrTestId = preEmphIdx*64000 - post1EmphIdx*2000 + post2EmphIdx*0;
        sprintf(txSettingStr, " {%s value Pre-Emphasis = %d  Post1-Emphasis = %d  Post2-Emphasis = %d }", modeDesc.c_str(), preEmphIdx, post1EmphIdx, post2EmphIdx);
        txrxMode |= 0x10*(txMode&0xF);
    }

    if (!isHsi1x)
    {

        std::string fname(file_name);
        if (!SD1DcvUtil::updateEmphGainEqu(fname, displaySetting, txrxMode, preEmphIdx, post1EmphIdx, post2EmphIdx, dcGainIdx, rxEqualizIdx))
        {
            GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 0,"Failed to parse setup data file.","");
            return DCVAPI::DIAGSTATUS_DONE;
        }
    }

    for (int idxPath = 0; idxPath < numPaths; idxPath++) //loop DC and AC paths
    {

        //***************************************************************************
        // Loop on different frequencies
        //***************************************************************************
        for (int freq_select = start_index; freq_select <= end_index; freq_select++)
        {
            double  freq_val = 0.0;
            int     freq_use = 0;

            if (!isHsi1x && checker == 1 && idxPath == 1 && freq_select > 0) { //Eye Open Chk (AC path) only at 400Mbps
                continue;
            }

            if (freq_select >= 4)
            {
                freq_val = freq_select;
                freq_use = 0;
            }
            else
            {
                freq_val = flist[freq_select].freqVal;
                freq_use = freq_select;
            }
            // printf("CWLEE Freq_select=%d Freq_use=%d\n", freq_select, freq_use);
    
            PinML txppins;
            PinML txnpins;
            PinML rxppins;
            PinML rxnpins;

            if (txRunAllChanAtOnce) {
                start_relay_state = 0;
                end_relay_state = 1;
            }

            for (int relay_state = start_relay_state; relay_state < end_relay_state; relay_state++)
            {
            int map_count(0);
            switch (relay_state)
            {
                case 0:
                    map_count = map0_count;
                    break;
                case 1:
                    map_count = map1_count;
                    break;
                case 2:
                    map_count = map2_count;
                    break;
            }
    
            if (map_count == 0) 
            {
                continue;
            }
    
            switch (relay_state)
            {
                case 0:
                    SD1DcvUtil::buildChannelGroups(iPins, freq_use, txppins, txnpins, rxppins, rxnpins, tx_map0, rx_map0, map_count);
                    if (fingerType == 0)
                    {
                        if (!is_sim) SD1DcvUtil::SetupSwitchKF(iPins, 1);
                    }
                    break;
                case 1:
                    SD1DcvUtil::buildChannelGroups(iPins, freq_use, txppins, txnpins, rxppins, rxnpins, tx_map1, rx_map1, map_count);
                    if (fingerType == 0)
                    {
                        if (!is_sim) SD1DcvUtil::SetupSwitchKF(iPins, 2);
                    }
                    break;
                case 2:
                default:
                    SD1DcvUtil::buildChannelGroups(iPins, freq_use, txppins, txnpins, rxppins, rxnpins, tx_map2, rx_map2, map_count);
                    if (fingerType == 0)
                    {
                        if (!is_sim) SD1DcvUtil::SetupSwitchKF(iPins, 3);
                    }
                    break;
            }

            if (txRunAllChanAtOnce) {

                PinGroupFilter filtGrpTxP(iPins, 128, 0.25, 0);
                txppins = UTL_GetPinMLFromPgid(filtGrpTxP.PinMLGroup().GetPgid());
    
                PinGroupFilter filtGrpTxN(iPins, 128, 0.25, 2);
                txnpins = UTL_GetPinMLFromPgid(filtGrpTxN.PinMLGroup().GetPgid());
            }

            PinML txpins(txppins + txnpins);
            PinML rxpins(rxppins + rxnpins);
            PinML allpins(txpins+rxpins);
    
            if ((txpins.GetNumPins() == 0) || (rxpins.GetNumPins() == 0))
            {
                continue;
            }
    
            utl_IPinML iTxpins   = UTL_GetInternalPinML(txpins);
            utl_IPinML iRxpins   = UTL_GetInternalPinML(rxpins);
            utl_IPinML iRxppins  = UTL_GetInternalPinML(rxppins);
            utl_IPinML itestpins = UTL_GetInternalPinML(allpins);
    
            const Core::Resource measPinRsrc(iRxppins.GetFilteredTesterBusResource());
            const SV3DResourceConverter measLanes(measPinRsrc);
    
            SERDES.Initialize(allpins);
    
            enum { BitSize32 = 32 };
            SerdesAlarmsM1D expAlarms(allpins.GetNumPins(), SERDES_ALARM_NONE);
            SerdesAlarmsM1D initAlarms = SERDES.ReadAlarms(allpins);
    
            SD1DcvUtil::setBaseFreq(iPins, freq_val);

            if (!isHsi1x && checker != 0) {
                SD1DcvUtil::writeSwingDefaultCaltoHwTempRegs(iPins, false);
                SD1DcvUtil::setSV3DCalModeState(iPins, SV3D_SWING, 1);
                SD1DcvUtil::writeVodDefaultCaltoHwTempRegs(iPins, false);
                SD1DcvUtil::setSV3DCalModeState(iPins, SV3D_VOD, 1);
            }

            SERDES.SetVod   (rxpins, 0.00);    // VThresh = 0.0V
    
            if (idxPath == 1) {
                SERDES.Connect(allpins, SERDES_DCL_AC_TO_DUT);
            } else {
                SERDES.Connect(allpins, SERDES_DCL_TO_DUT);
            }
            if (!isHsi1x)
            {

                if (breakBeforeMeas)
                    SD1DcvUtil::setupLaneCompensation(txppins, rxppins,
                                    relay_state, freq_select, freq_use, vswing, true);
                else
                    SD1DcvUtil::setupLaneCompensation(txppins, rxppins,
                                    relay_state, freq_select, freq_use, vswing, false);
            }
            else
            {
                FloatM1D equal(iRxpins.GetNumPins(), 0.0);
                FloatM1D gain(iRxpins.GetNumPins(), 2.0);
    
                if (freq_use == 1)       // 4 Gbps
                {
                    int rx_idx = 0;
                 for (utl_IPinMLIter pinIter(iRxpins.Begin()); !pinIter.End(); ++pinIter)
                    {
                        int chan_id = pinIter->GetBoardChannel();
    
                        switch (chan_id)
                        {
                            case 6:
                            case 7:
                            case 9:
                            case 11:
                            case 12:
                            case 23:
                            case 27:
                                equal[SITE_1][rx_idx] = 2.0 / 15.0;
                                break;
                            default:
                                break;
                        }
    
                        rx_idx++;
                    }
                }
                else if (freq_use == 2)       // 8 Gbps
                {
                    int rx_idx = 0;
                 for (utl_IPinMLIter pinIter(iRxpins.Begin()); !pinIter.End(); ++pinIter)
                    {
                        int chan_id = pinIter->GetBoardChannel();
    
                        switch (chan_id)
                        {
                            case 11:
                                if (relay_state == 2)
                                    equal[SITE_1][rx_idx] = 4.0 / 15.0;
                                else
                                    equal[SITE_1][rx_idx] = 2.0 / 15.0;
                                break;
                            case 3:
                            case 4:
                            case 5:
                            case 6:
                            case 12:
                            case 13:
                            case 15:
                            case 19:
                            case 20:
                            case 22:
                            case 23:
                            case 27:
                            case 28:
                            case 30:
                            case 32:
                                equal[SITE_1][rx_idx] = 2.0 / 15.0;
                                break;
                            case 8:
                            case 16:
                            case 18:
                            case 31:
                                equal[SITE_1][rx_idx] = 4.0 / 15.0;
                                break;
                            default:
                                break;
                        }
                        rx_idx++;
                    }
                }
                else if (freq_use == 3)       // 12.8 Gbps
                {
                    int rx_idx = 0;
                 for (utl_IPinMLIter pinIter(iRxpins.Begin()); !pinIter.End(); ++pinIter)
                    {
                        equal[SITE_1][rx_idx] = 1.0;
                        rx_idx++;
                    }
                }
    
    
                SERDES.SetVswing(txpins, vswing);   // VSwing  = 800mV
    
                // Setup the compensation of the transmitting lane
                SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP),   emphasis_800mv_pre[freq_use]);
                SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), emphasis_800mv_post1[freq_use]);
                SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), emphasis_800mv_post2[freq_use]);
    
                SERDES.SetEqualization(rxpins, equal, gain);   // Equalization & gain
            }   // isHsi1x
    
            SERDES.DeleteAllWaveforms();
            SERDES.DeleteAllSequences();
    
            // Cosmos::CpuTickTime tagSeq0;
            DatasetStruct TxDStruct_prbs("Drive",   "", "PRBS7",  "COUNT 64,  RPT INF");
            DatasetStruct RxDStruct_prbs_sys("Compare", "", "PRBS7",  "COUNT 4124 TRACK OFF");
            DatasetStruct RxDStruct_prbs_cdr("Compare", "", "PRBS7",  "COUNT 4124 TRACK ON");
    
            DatasetStruct TxDStruct_togg("Drive",   "", "TOGGLE", "COUNT 64,  RPT INF");
            DatasetStruct RxDStruct_togg_sys("Compare", "", "TOGGLE", "COUNT 4124 TRACK OFF");
            DatasetStruct RxDStruct_togg_cdr("Compare", "", "TOGGLE", "COUNT 4124 TRACK ON");
    
            utl_IPinML txipins(UTL_GetInternalPinML(txpins));
            UTL::PinML hsi1xTxPins;
            UTL::PinML hsi2xTxPins;
            SD1DcvUtil::getPinMLFromIPinMLForHsix(txipins, hsi1xTxPins, hsi2xTxPins);
    
            utl_IPinML rxipins(UTL_GetInternalPinML(rxpins));
            UTL::PinML hsi1xRxPins;
            UTL::PinML hsi2xRxPins;
            SD1DcvUtil::getPinMLFromIPinMLForHsix(rxipins, hsi1xRxPins, hsi2xRxPins);
    
            if (hsi1xTxPins.GetNumPins() > 0) {
                if (prbsEnable)
                    SERDES.DefineDataset("TX_DataSetHsi1x", hsi1xTxPins, TxDStruct_prbs);
                else
                    SERDES.DefineDataset("TX_DataSetHsi1x", hsi1xTxPins, TxDStruct_togg);
                SERDES.DefineSequence("TX_Sequence", hsi1xTxPins, SERDES_DISPARITY_NONE, BitSize32);
                SERDES.AddDataset("TX_Sequence", "TX_DataSetHsi1x");
                SERDES.EndSequence("TX_Sequence");
            }
            if (hsi2xTxPins.GetNumPins() > 0) {
                if (prbsEnable)
                    SERDES.DefineDataset("TX_DataSetHsi2x", hsi2xTxPins, TxDStruct_prbs);
                else
                    SERDES.DefineDataset("TX_DataSetHsi2x", hsi2xTxPins, TxDStruct_togg);
                SERDES.DefineSequence("TX_Sequence", hsi2xTxPins, SERDES_DISPARITY_NONE, BitSize32);
                SERDES.AddDataset("TX_Sequence", "TX_DataSetHsi2x");
                SERDES.EndSequence("TX_Sequence");
            }
    
            if (hsi1xRxPins.GetNumPins() > 0)
            {
                if (prbsEnable)
                {
                    if (usingCDR)
                    {
                        SERDES.DefineDataset("RX_DataSetHsi1x", hsi1xRxPins, RxDStruct_prbs_cdr);
                    }
                    else
                    {
                        SERDES.DefineDataset("RX_DataSetHsi1x", hsi1xRxPins, RxDStruct_prbs_sys);
                    }
                }
                else
                {
                    if (usingCDR)
                    {
                        SERDES.DefineDataset("RX_DataSetHsi1x", hsi1xRxPins, RxDStruct_togg_cdr);
                    }
                    else
                    {
                        SERDES.DefineDataset("RX_DataSetHsi1x", hsi1xRxPins, RxDStruct_togg_sys);
                    }
                }
                SERDES.DefineSequence("RX_Sequence", hsi1xRxPins, SERDES_DISPARITY_NONE, BitSize32);
                SERDES.AddDataset("RX_Sequence", "RX_DataSetHsi1x");
                SERDES.EndSequence("RX_Sequence");
            }
            if (hsi2xRxPins.GetNumPins() > 0)
            {
                if (prbsEnable)
                {
                    if (usingCDR)
                    {
                        SERDES.DefineDataset("RX_DataSetHsi2x", hsi2xRxPins, RxDStruct_prbs_cdr);
                    }
                    else
                    {
                        SERDES.DefineDataset("RX_DataSetHsi2x", hsi2xRxPins, RxDStruct_prbs_sys);
                    }
                }
                else
                {
                    if (usingCDR)
                    {
                        SERDES.DefineDataset("RX_DataSetHsi2x", hsi2xRxPins, RxDStruct_togg_cdr);
                    }
                    else
                    {
                        SERDES.DefineDataset("RX_DataSetHsi2x", hsi2xRxPins, RxDStruct_togg_sys);
                    }
                }
                SERDES.DefineSequence("RX_Sequence", hsi2xRxPins, SERDES_DISPARITY_NONE, BitSize32);
                SERDES.AddDataset("RX_Sequence", "RX_DataSetHsi2x");
                SERDES.EndSequence("RX_Sequence");
            }
            // Cosmos::CpuTickTime tagSeq1;
    
            SERDES.Select("TX_Sequence");
            SERDES.Select("RX_Sequence");
    
            SERDES.Prepare();
    
            // Cosmos::CpuTickTime tagLoad0;
            SERDES.Stop("TX_Sequence");
            SERDES.Stop("RX_Sequence");
            // Cosmos::CpuTickTime tagLoad1;
    
            // Cosmos::CpuTickTime tagTx0;
            SERDES.Start("TX_Sequence", false); // Start transmitter (immediate).
            TMResultM ttxstat = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.
    
            // ========= LoadBoard Setup =========
            Cosmos::ArrayOfInt invSet(4);
    
            //****************************************************
            // This section will be used for old finger card only.
            //****************************************************
            if (prbsEnable)
            {
                invSet[0] = 0x01000000;
                invSet[1] = 0x00000000;
                invSet[2] = 0x00000000;
                invSet[3] = 0x00000000;
            }
            else
            {
                invSet[0] = 0x00010101;
                invSet[1] = 0x01010101;
                invSet[2] = 0x01010101;
                invSet[3] = 0x01010101;
            }
            //****************************************************
            // End of the old finger card section
            //****************************************************
    
            // setup loopback after starting TX.  Tx setup could clear out prior settings.
            for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
                reg.setResource(*segLaneItr);
                reg.write(HELIOS::SV3D::DCV_LPBK_EN, 0);
                if (!internalFbrd)
                {
                    reg.write(HELIOS::SV3D::RX_POL_INV, 0);   // DIsable invert
                }
                else
                {
                    reg.dmaWrite(HELIOS::SV3D::TX_POL_INV, invSet); // Manually set Tx invert to match screwed up loadboard after SERDES.Start(TX)
                }
            }
    
            // ========= LoadBoard Setup =========
    
            // Cosmos::CpuTickTime tagRx0;
    
            SV3DResourceConverter mLanes(UTL_GetInternalPinML(rxpins).GetFilteredTesterBusResource());
            Core::HWContext::ResourcePusher pushIt(hwc, mLanes);
    
            progReg(hwc, HELIOS::SV3D::RX_PHS_DELAY, 0); //Write the PhaseDelay value.
            progReg(hwc, HELIOS::SV3D::RX_CDR_PATH,  1); // RX-Clock Path: rxEye = Measure path
            hwc.usDelay().wait(); // Wait to settle.
    
            if (checker == 1)   // Eye open check
            {
                if (freq_use == 0)
                {
                    if (isHsi1x)
                    {
                        scanControl.posEye  =  400000;
                        scanControl.negEye  = -400000;
                    }
                    else
                    {
                        scanControl.posEye  =  180000;
                        scanControl.negEye  = -180000;
                    }
                }
                else
                {
                    scanControl.posEye  =  350000;
                    scanControl.negEye  = -350000;
                }
            }
            else if (checker == 2)  // DUT/IO
            {
                scanControl.posEye  =  200000;
                scanControl.negEye  = -200000;
            }
            else    // Eye open verify
            {
    
                if (c_and_d_check)
                {
                    switch(freq_select)
                    {
                        case 0: scanControl.posEye  =  600000;
                                scanControl.negEye  = -600000;
                                break;
                        case 1: scanControl.posEye  =  550000;
                                scanControl.negEye  = -550000;
                                break;
                        case 2: scanControl.posEye  =  450000;
                                scanControl.negEye  = -450000;
                                break;
                        case 3: scanControl.posEye  =  300000;
                                scanControl.negEye  = -300000;
                                break;
                    }
                }
                else
                {
                    scanControl.posEye  =  350000;
                    scanControl.negEye  = -350000;
                }
            }
    
            if (checker == 2)   // DUT IO
            {
                scanControl.eyeStep =   20000;
            }
            else
            {
                scanControl.eyeStep =   10000;
            }
            v_count = (scanControl.posEye - scanControl.negEye) / scanControl.eyeStep + 1;
            Cosmos::CpuTickTime tv4;
    
            double    time_hi    = PHASE_HIGH_HSI1;
            double    time_lo    = PHASE_LOW_HSI1;
            int       time_point = PHASE_COUNT_HSI1;
      
            if (!isHsi1x)
            {
                switch (freq_use)
                {
                    case 0: 
                        time_hi    = PHASE_HIGH_HSI2_400M;
                        time_lo    = PHASE_LOW_HSI2_400M;
                        break;
                    case 1:
                        time_hi    = PHASE_HIGH_HSI2_4G;
                        time_lo    = PHASE_LOW_HSI2_4G;
                        break;
                    case 2:
                        time_hi    = PHASE_HIGH_HSI2_8G;
                        time_lo    = PHASE_LOW_HSI2_8G;
                        break;
                    case 3:
                        time_hi    = PHASE_HIGH_HSI2_12G;
                        time_lo    = PHASE_LOW_HSI2_12G;
                        break;
                    default:
                        break;
                }
                time_point = 400;
            }
    
            double  levelHigh       = scanControl.posEye /1000000.0;
            double  levelLow        = scanControl.negEye /1000000.0;
            int     levelPoint      = (scanControl.posEye - scanControl.negEye) / (scanControl.eyeStep) + 1 ;
    
            scanControl.dataRate    = 1000000.0 * freq_val;
            scanControl.uiSize      = 1.0 / scanControl.dataRate;
    
            double  phsHigh         = scanControl.uiSize * time_hi;
            double  phsLow          = scanControl.uiSize * time_lo;
            int     phsPoint        = time_point;
    
            scanControl.posPhs     = phsHigh / 1.0e-15;    
            scanControl.negPhs     = phsLow  / 1.0e-15;    
            scanControl.phsStep    = (phsHigh - phsLow) / 1.0e-15 / time_point;
    
            if (relay_state == start_relay_state)
            {
                std::cout<<std::endl
                         <<" DataRate="<<Cosmos::RealValue(scanControl.dataRate, "bps")
                         <<",  UiSize="<<Cosmos::SecondsValue(scanControl.uiSize)
                         <<",  StepSize= "<<Cosmos::SecondsValue(scanControl.phsStep*1e-15)
                         <<",  numPoints="<<time_point
                         <<std::endl;
            }
    
            // printf("Volt_start=%e volt_stop=%e points=%d\n", levelLow, levelHigh, levelPoint);
            // printf("phs_start=%e phs_stop=%e points=%d\n", phsLow, phsHigh, phsPoint);

            if(txCharEnable){
            GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, txSettingStr,""); //allow 
                if(!txEyeDatalogEnable){
                SERDES.Stop("TX_Sequence");
                ttxstat = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.
                continue; //do not get rx eye data and return to beginning of freq loop
                }
            }
            
            if(vodSyncEnable){
                if (!isHsi1x) { //find sync level for small eyes away from 0V level
                    findLevelSync(rxppins, time_lo, time_hi, vodSyncSearchStart, vodSyncSearchEnd, vodSyncDebug);
                }
            }

            FloatM1D     timeStart(rxppins.GetNumPins(), time_lo);
            FloatM1D     timeStop(rxppins.GetNumPins(),  time_hi);
            UnsignedM1D    timePoint(rxppins.GetNumPins(), phsPoint);
            FloatM1D     voltStart(rxppins.GetNumPins(), levelLow);
            FloatM1D     voltStop(rxppins.GetNumPins(),  levelHigh);
            UnsignedM1D    voltPoint(rxppins.GetNumPins(), levelPoint);
    
            SERDES.SetupEyeMeasure(rxppins, UTL_VOID, UTL_VOID); // clear the eye measurement before setup
            SERDES.SetupEyeMeasure(rxppins, timeStart, timeStop, timePoint, voltStart, voltStop, voltPoint);
    
            if (breakBeforeMeas)
            {
                DCV::GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Point to check up all settings.", "");
            }
    
            SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
            TMResultM trxstat = SERDES.WaitForSequenceResult("RX_Sequence", TM_FAIL); // Start reciever checking (immediate).
    
            UnsignedM2D    eyeData;
        
            TMResultM result = SERDES.ReadEyeMeasureResult(rxppins, eyeData);
    
            SERDES.Stop("TX_Sequence");
            ttxstat = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.
            SERDES.Stop("RX_Sequence");
            trxstat = SERDES.WaitForSequenceResult("RX_Sequence", TM_FAIL); // Start reciever checking (immediate).
    
            SerdesStatusM1D expReadStatus(rxppins.GetNumPins(), SERDES_STATUS_IDLE);
            SerdesStatusM1D readStatus = SERDES.ReadStatus(rxppins, expReadStatus);
    
            // printf("Num of Points=%d\n", eyeData.GetSize(1));
            // printf("Num of Pins=%d\n", eyeData.GetSize(2));
        
            if (rxppins.GetNumPins() != eyeData.GetSize(2) || levelPoint * phsPoint != eyeData.GetSize(1)) {
                std::cout << "Error: incorrect eye measure data"
                    << ": NumPins=" << rxppins.GetNumPins()
                    << ", EyeDataPinSize=" << eyeData.GetSize(2)
                    << ", levelPoint=" << levelPoint
                    << ", phsPoint=" << phsPoint
                    << ", EyeMeasDataSize=" << eyeData.GetSize(1)
                    << std::endl;
            }
    
            if (displayEye)
            {
                int pin = 0;
                for(Core::RsrcItemIter rItr(measPinRsrc); !rItr.atEnd(); ++rItr)   // channel loops
                {
                    int     chan_id     = rItr->getInstrRelativeId();

                    if (freq_use >= 4)
                    {
                        printf("(%d Mbps : TX%d/RX%d)", freq_use,
                            searchRxChannel(chan_id - 32 + 1, relay_state), chan_id - 32 + 1);
                    }
                    else
                    {
                        printf("(%s : TX%d/RX%d)", flist[freq_use].freqName.c_str(),
                            searchRxChannel(chan_id - 32 + 1, relay_state), chan_id - 32 + 1);
                    }
    
                    int index = 0;
                    printf("\n");
                    for (int v = 0; v < levelPoint; v++)
                    {
                        printf("%5dmV |", (scanControl.eyeStep * (levelPoint - v) + scanControl.negEye - scanControl.eyeStep) / 1000); 
    
                        for (int t = 0; t < phsPoint; t++)
                        {
                            unsigned int const eyeVal(eyeData[SITE_1][pin][index]);
    
    #                       if EYE_MEAS_DBG
                            std::cout << "1. begin"
                                      << ": PinDataSize=" << eyeData.GetSize(2)
                                      << ", pin=" << pin
                                      << ", MeasDataSize=" << eyeData.GetSize(1)
                                      << ", phsPoint=" << phsPoint
                                      << ", levelPoint=" << levelPoint
                                      << ", v=" << v
                                      << ", t=" << t
                                      << ", index=" << index
                                      << ", eyeVal=0x" << std::hex << eyeVal << std::dec
                                      << std::endl;
    #                       endif
                            if      (eyeVal ==  0) printf("*");
                            else if (eyeVal <= 20) printf(".");    
                            else if (eyeVal <= 80) printf("#");    
                            else                   printf(" ");
                                                   index++;
    #                       if EYE_MEAS_DBG
                            std::cout << "1. end" << std::endl;
    #                       endif
                        }
                        printf("\n");
                        if (v == (levelPoint - 1))
                        {
                            printf("        +");
                            for (int t = 0; t < phsPoint; t++)
                            {
                                if ((t == 0) || (t %10))
                                    printf("-");
                                else
                                    printf("+");
                            }
                            printf("\n");
                        }
                    }
                    printf("\n\n\n\n");
                    pin++;
                }
            }

            double modTemp(0.0);
            if (mod_temp_enable)
            {
                int slot = measPinRsrc.getSlotId();
                modTemp = readModTemperature(iPins);

                DCV::GenericDlog::DLog(0, slot, 0, modTemp, 35.0, 0.0, 70.0,
                                DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DEGREE, "SVD3 Module Board Temperature");
            }
    
    
            Cosmos::CpuTickTime tv5;
            SERDES.SetVod   (rxpins, 0.00);    // VThresh = 0.0V
           
            int pindex = 0;
            for(Core::RsrcItemIter rItr(measPinRsrc); !rItr.atEnd(); ++rItr)   // channel loops
            {
                int     slot_id     = rItr->getSlotId();
                int     chan_id     = rItr->getInstrRelativeId();
    
                int search    = 0;
                int eye_start = -1; 
                int eye_end   = -1;
                bool valid    = true;;

                char lanePairTxRx[128] = "";
                if(rxCharEnable || vodSyncEnable){
                    sprintf(lanePairTxRx ,"(%s : TX%d/RX%d)", flist[freq_use].freqName.c_str(),
                        searchRxChannel(chan_id - 32 + 1, relay_state), chan_id - 32 + 1);
                }
                std::string lanePair(lanePairTxRx);
                std::string rxConfig(rxSettingStr);
                std::string txConfig(txSettingStr);
                std::string eyeSettingStr(lanePair + rxConfig + txConfig);

                // Find proper searching starting point
                for (int t = search; t < phsPoint; t++)
                {
                    valid = true;
                    for (int v = 0; v < levelPoint; v++)
                    {
                        int const dataIdx(phsPoint * v + t);
                        unsigned int eyeVal(eyeData[SITE_1][pindex][dataIdx]);
    
    #                   if EYE_MEAS_DBG
                        std::cout << "2. begin"
                                  << ": PinDataSize=" << eyeData.GetSize(2)
                                  << ", pindex=" << pindex
                                  << ", MeasDataSize=" << eyeData.GetSize(1)
                                  << ", phsPoint=" << phsPoint
                                  << ", levelPoint=" << levelPoint
                                  << ", search=" << search
                                  << ", v=" << v
                                  << ", t=" << t
                                  << ", (phsPoint * v + t)=" << dataIdx
                                  << ", eyeVal=0x" << std::hex << eyeVal << std::dec
                                  << std::endl;
    #                   endif
                        if (valid && (eyeVal == 0))
                        {
                            valid = false;
                            break;
                        }
    #                   if EYE_MEAS_DBG
                        std::cout << "2. end" << std::endl;
    #                   endif
                    }
                    if (valid)
                    {
                        search = t + 1;
                        break;
                    }
                }
    
                if ((!valid) || (search >= phsPoint))
                {
                    if (!is_sim)
                        GenericDlog::DLogFailMessage(slot_id, searchRxChannel(chan_id - 32 + 1, relay_state),
                                            0,"There is no eye found.","");
                        pindex++;
                    continue;
                }
    
    #           if EYE_MEAS_DBG
                printf("Search point before eye searchStart=%d for s%dc%d\n", search, slot_id,
                                        searchRxChannel(chan_id - 32 + 1, relay_state));
    #           endif   // EYE_MEAS_DBG
    
                // Search for the eye start point
                for (int t = search; t < phsPoint; t++)
                {

                    valid = false;
    
                    for (int v = 0; v < levelPoint; v++)
                    {
                        int const dataIdx(phsPoint * v + t);
                        unsigned int const eyeVal(eyeData[SITE_1][pindex][dataIdx]);
    
    #                   if EYE_MEAS_DBG
                        std::cout << "3. begin"
                                  << ": PinDataSize=" << eyeData.GetSize(2)
                                  << ", pindex=" << pindex
                                  << ", MeasDataSize=" << eyeData.GetSize(1)
                                  << ", phsPoint=" << phsPoint
                                  << ", levelPoint=" << levelPoint
                                  << ", search=" << search
                                  << ", v=" << v
                                  << ", t=" << t
                                  << ", (phsPoint * v + t)=" << dataIdx
                                  << ", eyeVal=0x" << std::hex << eyeVal << std::dec
                                  << std::endl;
    #                   endif       //EYE_MEAS_DBG
    
                        if (eyeVal == 0)
                        {
    #                       if (CWLEE_TEMP_FIX_2)

                            valid = true;
                            for (int mp = 1; mp < CONTINUE_POINTS_OF_EYE_LEFT; mp++)
                            {
                                int dataIdx = phsPoint * v + (t + mp);
                                if (dataIdx >= eyeData.GetSize(1) || eyeData[SITE_1][pindex][dataIdx] != 0)
                                {
                                    valid = false;
                                    break;
                                }
                            }
                            if (valid == true)
                            {
                                break;
                            }
    
    #                       else    // CWLEE_TEMP_FIX_2
    
                            int const dataIdx1(phsPoint * v + (t + 1));
                            int const dataIdx2(phsPoint * v + (t + 2));
                            int const dataIdx3(phsPoint * v + (t + 3));
                            int const dataIdx4(phsPoint * v + (t + 4));
    
    #                       if EYE_MEAS_DBG
                            {
                                std::cout << "3.1. begin:"
                                      << ": PinDataSize=" << eyeData.GetSize(2)
                                      << ", pindex=" << pindex
                                      << ", MeasDataSize=" << eyeData.GetSize(1)
                                      << ", v=" << v
                                      << ", t=" << t
                                      << ", (phsPoint * v + (t + 1))=" << dataIdx1
                                      << ", (phsPoint * v + (t + 2))=" << dataIdx2
                                      << ", (phsPoint * v + (t + 3))=" << dataIdx3
                                      << ", (phsPoint * v + (t + 4))=" << dataIdx4;
                        
                                if (dataIdx1 < eyeData.GetSize(1))
                                    std::cout << ", eyeVal1=" << eyeData[SITE_1][pindex][dataIdx1];
                                if (dataIdx2 < eyeData.GetSize(1))
                                    std::cout << ", eyeVal2=" << eyeData[SITE_1][pindex][dataIdx2];
                                if (dataIdx3 < eyeData.GetSize(1))
                                    std::cout << ", eyeVal3=" << eyeData[SITE_1][pindex][dataIdx3];
                                if (dataIdx4 < eyeData.GetSize(1))
                                    std::cout << ", eyeVal4=" << eyeData[SITE_1][pindex][dataIdx4];
                                std::cout << std::endl;
                            }
    #                       endif       // EYE_MEAS_DBG
    
                            if (   (dataIdx1 < eyeData.GetSize(1) && eyeData[SITE_1][pindex][dataIdx1] == 0)
                                && (dataIdx2 < eyeData.GetSize(1) && eyeData[SITE_1][pindex][dataIdx2] == 0)
                                && (dataIdx3 < eyeData.GetSize(1) && eyeData[SITE_1][pindex][dataIdx3] == 0)
                                && (dataIdx4 < eyeData.GetSize(1) && eyeData[SITE_1][pindex][dataIdx4] == 0))
                            {
                                valid = true;
                                break;
                            }
    #                       if EYE_MEAS_DBG
                            {
                                std::cout << "3.1. end" << std::endl;
                            }
    #                       endif
    
    #                       endif // CWLEE_TEMP_FIX_2
    
                        }   // end if (eyeVal == 0)
    
    #                   if EYE_MEAS_DBG
                        {
                            std::cout << "3. end" << std::endl;
                        }
    #                   endif
    
                    }
                    if (valid)
                    {
                        eye_start = t;
                        search    = t + 1;
                        break;
                    }
                }
            
                if (eye_start == -1)
                {
                    if (!is_sim)
                        GenericDlog::DLogFailMessage(slot_id, searchRxChannel(chan_id - 32 + 1, relay_state), 
                                            0,"There is no eye start found.","");
                    pindex++;
                    continue;
                }
    
    #           if EYE_MEAS_DBG
                {
                    printf("Search point before eye searchEnd=%d for s%dc%d\n", search, slot_id,
                                    searchRxChannel(chan_id - 32 + 1, relay_state));
                }
    #           endif 
    
                // Search for the eye end point
                for (int t = search; t < phsPoint; t++)
                {
                    valid = false;
                    for (int v = 0; v < levelPoint; v++)
                    {
                        int const dataIdx(phsPoint * v + t);
                        unsigned int const eyeVal(eyeData[SITE_1][pindex][dataIdx]);
    #                   if EYE_MEAS_DBG
                        {
                            std::cout << "4. begin"
                                      << ": PinDataSize=" << eyeData.GetSize(2)
                                      << ", pindex=" << pindex
                                      << ", MeasDataSize=" << eyeData.GetSize(1)
                                      << ", phsPoint=" << phsPoint
                                      << ", levelPoint=" << levelPoint
                                      << ", search=" << search
                                      << ", v=" << v
                                      << ", t=" << t
                                      << ", (phsPoint * v + t)=" << dataIdx
                                      << ", eyeVal=0x" << std::hex << eyeVal << std::dec
                                      << std::endl;
                        }
    #                   endif
                        if (eyeVal == 0)
                        {
                            valid = true;
                            break;
                        }
                        else
                        {
                            int const dataIdx1(phsPoint * v + (t + 1));
                            int const dataIdx2(phsPoint * v + (t + 2));
    #                       if EYE_MEAS_DBG
                            {
                                std::cout << "4.1. begin:"
                                          << ": PinDataSize=" << eyeData.GetSize(2)
                                          << ", pindex=" << pindex
                                          << ", MeasDataSize=" << eyeData.GetSize(1)
                                          << ", v=" << v
                                          << ", t=" << t
                                          << ", (phsPoint * v + (t + 1))=" << dataIdx1
                                          << ", (phsPoint * v + (t + 2))=" << dataIdx2;
                                                     
                                if (dataIdx1 < eyeData.GetSize(1))
                                    std::cout << ", eyeVal1=" << eyeData[SITE_1][pindex][dataIdx1];
                                if (dataIdx2 < eyeData.GetSize(1))
                                    std::cout << ", eyeVal2=" << eyeData[SITE_1][pindex][dataIdx2];
                                std::cout << std::endl;
                            }
    #                       endif
                            if ((dataIdx1 < eyeData.GetSize(1) && eyeData[SITE_1][pindex][dataIdx1] == 0) ||
                                (dataIdx2 < eyeData.GetSize(1) && eyeData[SITE_1][pindex][dataIdx2] == 0))
                            {
                                valid = true;
                                break;
                            }
    #                       if EYE_MEAS_DBG
                            {
                                std::cout << "4.1. end" << std::endl;
                            }
    #                       endif
                        }
    #                   if EYE_MEAS_DBG
                        std::cout << "4. end" << std::endl;
    #                   endif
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
                    if (!is_sim)
                        GenericDlog::DLogFailMessage(slot_id, searchRxChannel(chan_id - 32 + 1, relay_state), 
                                            0,"There is no eye end found.","");
                    pindex++;
                    continue;
                }
                else
                {
                    if ((checker == 1) && (freq_use == 0))
                    {
                        int    lo_side     = false;
                        int    hi_side     = false;
                        int    count        = 0;
                        std::string height_comment = "Eye open height checking" + namePath[idxPath];
                        for (int ph = eye_start; ph <= eye_end; ph++)
                        {
                            int dataIdx(phsPoint * 0 + ph);
                            unsigned int const data(eyeData[SITE_1][pindex][dataIdx]);
                            if (data == 0)   count++;
                            else             count = 0;
                            if (count >=  EYE_HEIGHT_CHECK_POINT_COUNT)
                            {
                                lo_side = true;
                                break;
                            }
                        }
                        count = 0;
                        for (int ph = eye_start; ph <= eye_end; ph++)
                        {
                            int dataIdx(phsPoint * (levelPoint - 1) + ph);
                            unsigned int const data(eyeData[SITE_1][pindex][dataIdx]);
                            if (data == 0)   count++;
                            else             count = 0;
                            if (count >=  EYE_HEIGHT_CHECK_POINT_COUNT)
                            {
                                hi_side = true;
                                break;
                            }
                        }
    
                        if (hi_side && lo_side)
                        {
                            GenericDlog::DLog(10000 * idxPath + 200 * freq_use + 18, slot_id, 
                            searchRxChannel(chan_id - 32 + 1, relay_state),
                                1, 1, 1, 1, 
                                DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, height_comment.c_str());
                        }
                        else
                        {
                            GenericDlog::DLog(10000 * idxPath + 200 * freq_use + 18, slot_id, 
                            searchRxChannel(chan_id - 32 + 1, relay_state),
                                0, 1, 1, 1, 
                                DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, height_comment.c_str());
                        }
                    }
                }
    
                if (checker == 2) // DUT I/O
                {
                    int connect = 1;
                    if ((eye_end - eye_start) * scanControl.phsStep * 1.0e-15 < 20.0e-12) connect = 0;
    
                    char dutio_comment[128];
                    if (freq_select >= 4)
                    {
                        sprintf(dutio_comment, "(TX%d/RX%d)%d Mbps",
                                searchRxChannel(chan_id - 32 + 1, relay_state),
                                chan_id - 32 + 1, freq_select);
                    }
                    else
                    {
                        sprintf(dutio_comment, "(TX%d/RX%d)%s",
                                searchRxChannel(chan_id - 32 + 1, relay_state),
                                chan_id - 32 + 1,
                                flist[freq_use].freqName.c_str());
                    }
                    GenericDlog::DLog(200 * freq_use + 20, slot_id, 
                          searchRxChannel(chan_id - 32 + 1, relay_state),
                          is_sim ? 1 : connect, 1, 1, 1, 
                          DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, dutio_comment);
                }
                else
                {
                    char width_comment[128];
            
                    if (freq_select >= 4)
                    {
                        sprintf(width_comment, "(TX%d/RX%d)Eye width for %d Mbps %s%s ", 
                            searchRxChannel(chan_id - 32 + 1, relay_state),
                            chan_id - 32 + 1,
                            freq_select, namePath[idxPath].c_str(), eyeSettingStr.c_str());
                    }
                    else
                    {
                        sprintf(width_comment, "(TX%d/RX%d)Eye width for %s%s%s", 
                            searchRxChannel(chan_id - 32 + 1, relay_state),
                            chan_id - 32 + 1,
                            flist[freq_use].freqName.c_str(), namePath[idxPath].c_str(), eyeSettingStr.c_str());
                    }
    
    #               if (ID_FOR_CHANNEL)
                    GenericDlog::DLog(10000 * idxPath + 500 * freq_use + 40 + settingStrTestId +
                            searchRxChannel(chan_id - 32 + 1, relay_state),
                            slot_id,
    #               else
                    GenericDlog::DLog(10000 * idxPath + 200 * freq_use + 20, slot_id,
    #               endif
                            searchRxChannel(chan_id - 32 + 1, relay_state),
                            is_sim ? eye_phs_vrf_expect[freq_use] : ((scanControl.phsStep * (eye_end - eye_start)) * 1.0e-15),
                            eye_phs_vrf_expect[freq_select],
                            eye_phs_vrf_lo_lim[freq_select],
                            TR_NO_FLOAT,
                            DCV::DLOG_SCALE_PICO,
                            DCV::DLOG_UNIT_SEC, width_comment );
    
                    if ((checker == 0) && (c_and_d_check))
                    {
                        int eye_y_search = -1;
                        int eye_y_start  = -1;
                        int eye_y_end    = -1;
                        int eye_mid      = eye_start + (eye_end - eye_start) / 2;
    
                        for (int v = 0; v < levelPoint; v++)
                        {
                            int dataIdx = phsPoint * v + eye_mid;
                            unsigned int eyeVal(eyeData[SITE_1][pindex][dataIdx]);
                            if (eyeVal != 0) continue;
    
                            if (eyeData[SITE_1][pindex][phsPoint * (v + 1) + eye_mid] == 0)
                            {
                                eye_y_start  = v;
                                eye_y_search = v + 1;
                                break;
                            }
                        }
                        if (eye_y_search != -1)
                        {
                            for (int v = eye_y_search; v < levelPoint; v++)
                            {
                                int dataIdx = phsPoint * v + eye_mid;
                                unsigned int eyeVal(eyeData[SITE_1][pindex][dataIdx]);
                                if (eyeVal != 0)
                                {
                                    eye_y_end = v - 1;
                                    break;
                                }
                            }
    
                            if (eye_y_end != -1)
                            {
                                double step = ((double)scanControl.eyeStep) / 1000.0;
                                double base = ((double)scanControl.posEye)  / 1000.0;

                                if(!rxCharEnable){

                                GenericDlog::DLog(500 * freq_use + 80 + 
                                            searchRxChannel(chan_id - 32 + 1, relay_state),
                                            slot_id,
                                            searchRxChannel(chan_id - 32 + 1, relay_state),
                                            eye_mid, 
                                            TR_NO_INT,
                                            TR_NO_INT,
                                            TR_NO_INT,
                                            DCV::DLOG_SCALE_NONE,
                                            DCV::DLOG_UNIT_INT, "Center of the eye." );
    
                                GenericDlog::DLog(500 * freq_use + 120 + 
                                            searchRxChannel(chan_id - 32 + 1, relay_state),
                                            slot_id,
                                            searchRxChannel(chan_id - 32 + 1, relay_state),
                                            (base - step * eye_y_start) * 0.001,
                                            TR_NO_FLOAT,
                                            TR_NO_FLOAT,
                                            TR_NO_FLOAT,
                                            DCV::DLOG_SCALE_AUTO,
                                            DCV::DLOG_UNIT_VOLT, "Point C." );
    
                                GenericDlog::DLog(500 * freq_use + 160 + 
                                            searchRxChannel(chan_id - 32 + 1, relay_state),
                                            slot_id,
                                            searchRxChannel(chan_id - 32 + 1, relay_state),
                                            (base - step * eye_y_end) * 0.001,
                                            TR_NO_FLOAT,
                                            TR_NO_FLOAT,
                                            TR_NO_FLOAT,
                                            DCV::DLOG_SCALE_AUTO,
                                            DCV::DLOG_UNIT_VOLT, "Point D." );

                                } else {//eye height rxchar version
                                
                                double pointC = (base - step * eye_y_start) * 0.001;
                                double pointD = (base - step * eye_y_end) * 0.001;
                                double eyeHeight = pointC - pointD;
                                
                                
                                std::string pointCDlogMsg =  "Point C." + eyeSettingStr;
                                GenericDlog::DLog(500 * freq_use + 50*2 + settingStrTestId +
                                            searchRxChannel(chan_id - 32 + 1, relay_state),
                                            slot_id,
                                            searchRxChannel(chan_id - 32 + 1, relay_state),
                                            pointC,
                                            TR_NO_FLOAT,
                                            TR_NO_FLOAT,
                                            TR_NO_FLOAT,
                                            DCV::DLOG_SCALE_AUTO,
                                            DCV::DLOG_UNIT_VOLT, pointCDlogMsg.c_str() );
                                
                                
                                std::string pointDDlogMsg =  "Point D." + eyeSettingStr;
                                GenericDlog::DLog(500 * freq_use + 50*3 + settingStrTestId +
                                            searchRxChannel(chan_id - 32 + 1, relay_state),
                                            slot_id,
                                            searchRxChannel(chan_id - 32 + 1, relay_state),
                                            pointD,
                                            TR_NO_FLOAT,
                                            TR_NO_FLOAT,
                                            TR_NO_FLOAT,
                                            DCV::DLOG_SCALE_AUTO,
                                            DCV::DLOG_UNIT_VOLT, pointDDlogMsg.c_str() );
                                
                                
                                std::string eyeHeightDlogMsg =  "eye height " + eyeSettingStr;
                                GenericDlog::DLog(500 * freq_use + 50*4 + settingStrTestId +
                                            searchRxChannel(chan_id - 32 + 1, relay_state),
                                            slot_id,
                                            searchRxChannel(chan_id - 32 + 1, relay_state),
                                            eyeHeight,
                                            TR_NO_FLOAT,
                                            TR_NO_FLOAT,
                                            TR_NO_FLOAT,
                                            DCV::DLOG_SCALE_AUTO,
                                            DCV::DLOG_UNIT_VOLT, eyeHeightDlogMsg.c_str() );
                                 
                                }

                                // printf("Eye center=%d base=%f step=%f start=%d end=%d\n", eye_mid, base, step, eye_y_start, eye_y_end);
                                // printf("Point C = %f mV\n", base - step * eye_y_start);
                                // printf("Point D = %f mV\n", base - step * eye_y_end  );
                            }
                            else
                            {
                                printf("Can not find valid eye height C for channel %d.\n", chan_id);
                            }
                        }
                        else
                        {
                            printf("Can not find valid eye height D for channel %d.\n", chan_id);
                        }

                        if(vodSyncEnable){
                        
                            std::string pinSyncLevelLowDlogMsg = "eye sync low level" + eyeSettingStr;
                            GenericDlog::DLog(500 * freq_use + 50*5 + settingStrTestId +
                                        searchRxChannel(chan_id - 32 + 1, relay_state),
                                        slot_id,
                                        searchRxChannel(chan_id - 32 + 1, relay_state),
                                        pinSyncLevelLow[chan_id%32], 
                                        TR_NO_FLOAT,
                                        TR_NO_FLOAT,
                                        TR_NO_FLOAT,
                                        DCV::DLOG_SCALE_NONE,
                                        DCV::DLOG_UNIT_VOLT, pinSyncLevelLowDlogMsg.c_str());  
                            
                            
                            std::string pinSyncLevelHighDlogMsg = "eye sync high level" + eyeSettingStr;
                            GenericDlog::DLog(500 * freq_use + 50*6 + settingStrTestId +
                                        searchRxChannel(chan_id - 32 + 1, relay_state),
                                        slot_id,
                                        searchRxChannel(chan_id - 32 + 1, relay_state),
                                        pinSyncLevelHigh[chan_id%32],  
                                        TR_NO_FLOAT,
                                        TR_NO_FLOAT,
                                        TR_NO_FLOAT,
                                        DCV::DLOG_SCALE_NONE,
                                        DCV::DLOG_UNIT_VOLT, pinSyncLevelHighDlogMsg.c_str());  
                            
                            
                            std::string pinSyncLevelCenterDlogMsg = "eye sync center level" + eyeSettingStr;
                            GenericDlog::DLog(500 * freq_use + 50*7 + settingStrTestId +
                                        searchRxChannel(chan_id - 32 + 1, relay_state),
                                        slot_id,
                                        searchRxChannel(chan_id - 32 + 1, relay_state),
                                        pinSyncLevelCenter[chan_id%32], 
                                        TR_NO_FLOAT,
                                        TR_NO_FLOAT,
                                        TR_NO_FLOAT,
                                        DCV::DLOG_SCALE_NONE,
                                        DCV::DLOG_UNIT_VOLT, pinSyncLevelCenterDlogMsg.c_str()); 
                        }

                    }
                }
    
                pindex++;
            }   // end of for(Core::RsrcItemIter rItr ...    // channel loops
            
            progReg(hwc, HELIOS::SV3D::RX_PHS_DELAY,  0); //Write the PhaseDelay value.

            if (!isHsi1x && checker != 0) {
                SD1DcvUtil::setSV3DCalModeState(iPins, SV3D_SWING, 0);
                SD1DcvUtil::setSV3DCalModeState(iPins, SV3D_VOD, 0);
            }

            SERDES.Disconnect(allpins, SERDES_DCL_TO_DUT);

            }   // end of relay_state  
    
        }   // end of Frequency loop

    } //end of Paths loop

    } //preEmphIdx end
    } //post1EmphIdx end
    } //post2EmphIdx end
    } //rxEqualizIdx end
    } //dcGainIdx end

    return DCVAPI::DIAGSTATUS_DONE;
}

 // make it run per slot
LTXC::DCVAPI::DiagStatus SD_EyeCharacterize::Execute(const utl_IPinML& iPins)
{   
    int     start_relay_state   = 0;
    int     end_relay_state     = 3;

    if (!DiagSupportLib::GetCharParameter("Checker", checker))
    {
        checker = 2;    // DUT I/O as the default
    }

    DiagSupportLib::GetCharParameter("UsingCDR", usingCDR);
    DiagSupportLib::GetCharParameter("DispModTemp", mod_temp_enable);
    DiagSupportLib::GetCharParameter("DispEyeHeight", c_and_d_check);

    DiagSupportLib::GetCharParameter("FingerType", fingerType);
    if (fingerType == 1)
    {
        start_relay_state   = 0;
        end_relay_state     = 2;
    }
    else if (fingerType == 2)
    {
        start_relay_state   = 2;
        end_relay_state     = 3;
    }

    if (checker == 1)
    {
        DCV::GenericDlog::useRegistry(SD1_ck_Registry);
        GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    }
    else if (checker == 2)
    {
        DCV::GenericDlog::useRegistry(SD1_ck_Registry);
        if (fingerType == 0)
        {    
            DCV::GenericDlog::DLogTestTitle("DUT IO Chk");
        }
        else if (fingerType == 1)
        {    
            DCV::GenericDlog::DLogTestTitle("Data Rate 12.8 Gbps Chk (Type A Finger)");
        }
        else
        {    
            DCV::GenericDlog::DLogTestTitle("Data Rate 12.8 Gbps Chk (Type B Finger)");
        }
    }
    else if (checker == 10)
    {
        DCV::GenericDlog::useRegistry(SD1_ck_Registry);
        GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    }
    else
    {
        DCV::GenericDlog::useRegistry(SD1_vrf_Registry);
        GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    }
     
    PinGroupFilter filterAllPinPerSlot(iPins, 1);		 // Select all channels on the slot
    SlotIPinMLMap allPinPerSlotMap(filterAllPinPerSlot.SlotPinMLGroupMap());
    for (SlotIPinMLMap::iterator slotItr = allPinPerSlotMap.begin(); slotItr!= allPinPerSlotMap.end(); slotItr++ )
    {
        testLVDSPerBoard ( slotItr->second, start_relay_state, end_relay_state);
    }

    return DCVAPI::DIAGSTATUS_DONE;
}


void SD_EyeCharacterize::TaskCleanup(const utl_IPinML& iPins)
{
    PinML hsi1xPins;
    PinML hsi2xPins;
    SD1DcvUtil::getPinMLFromIPinMLForHsix(iPins, hsi1xPins, hsi2xPins);
    utl_IPinML iPinsHsi2x(UTL_GetInternalPinML(hsi2xPins));
    SD1DcvUtil::setSV3DCalModeState(iPinsHsi2x, SV3D_SWING, 0);
    SD1DcvUtil::setSV3DCalModeState(iPinsHsi2x, SV3D_VOD, 0);
}
