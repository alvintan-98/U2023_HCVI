/*************************************************************************\
* (c) Copyright 2022-2022, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_KelvinCircuitTest.cpp
//
// Purpose:
// 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_KelvinCircuitTest.h"
#include "VI100_SCPI.h"
#include "config/phx_vi100/VI100Globals.h"
#include "UDSDiagSupport.h"
#include "genericDlog.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "support_lib/vi100/config/vi100CommonUtil.h"
#include "../../common/VI100_DiagUtil.h"
#include "../../check/VI100_Check_TestID_Registry.h"
#include "include/DCVBase.h"
#include "cosmlib/numeric/EngValue.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "system/diag/SYSTEMDiag.h"
#include "support_lib/vi100/sharkfin/vi100Sharkfin.h"
#include "DcvMeter.h"
#include <string.h>
#include <ctime>
#include "dev/PinGroupFilter.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace DCV;
using namespace DCVAPI;
using namespace VI100SHARKFIN;
using namespace std;
//=============================================================================

//=============================================================================
LTXC::DCVAPI::DiagStatus VI100_KelvinCircuitTest::Execute(const utl_IPinML& iPins)
{
    struct kelvinCircuitStruct
    {
        int idx;
        double expectedValue;
        int chABIdx;
        string kelvinHi;
        string kelvinLow;

        // Constructor
        kelvinCircuitStruct(
                int idx,
                double expectedValue,
                int chABIdx,
                string kelvinHi,
                string kelvinLow) :
            idx(idx),
            expectedValue(expectedValue),
            chABIdx(chABIdx),
            kelvinHi(kelvinHi),
            kelvinLow(kelvinLow)
        {}
    };
    
    std::vector<kelvinCircuitStruct> kelvinCircuitStructs = {
        //  idx   expectedValue  chABIdx              kelvinHi                   kelvinLow
        //  ---   -------------  -------    -----------------------------  ------------------------
        {    1,            0.2,       0,          "Kelvin Hi:Connected A",       "Kelvin Low:Connected" },
        {    2,            0.2,       1,          "Kelvin Hi:Connected B",       "Kelvin Low:Connected" },
        {    3,          0.392,       0,         "Kelvin Hi:Disconnected",       "Kelvin Low:Connected" },
      //{    4,          0.202,       0,         "Kelvin Hi:Disconnected",       "Kelvin Low:Connected" },
      //{    5,          0.202,       0,         "Kelvin Hi:Disconnected",       "Kelvin Low:Connected" },
        {    6,          0.392,       0,       "Kelvin Hi:Connected A HF",       "Kelvin Low:Connected" },
        {    7,          0.392,       0,       "Kelvin Hi:Connected A HS",       "Kelvin Low:Connected" },
        {    8,          0.392,       1,       "Kelvin Hi:Connected B HF",       "Kelvin Low:Connected" },
        {    9,          0.392,       1,       "Kelvin Hi:Connected B HS",       "Kelvin Low:Connected" },
        {   10,          0.392,       0,          "Kelvin Hi:Connected A",    "Kelvin Low:Disconnected" },
        {   11,          0.392,       1,          "Kelvin Hi:Connected B",    "Kelvin Low:Disconnected" },
        {   12,          0.585,       0,         "Kelvin Hi:Disconnected",    "Kelvin Low:Disconnected" },
      //{   13,          0.204,       0,         "Kelvin Hi:Disconnected",    "Kelvin Low:Disconnected" },
      //{   14,          0.204,       0,         "Kelvin Hi:Disconnected",    "Kelvin Low:Disconnected" },
        
        {   15,            0.2,       0,          "Kelvin Hi:Connected A",       "Kelvin Low:Connected" },
        {   16,            0.2,       1,          "Kelvin Hi:Connected B",       "Kelvin Low:Connected" },
        {   17,          0.392,       0,    "Kelvin Hi:Disconnected A HF",       "Kelvin Low:Connected" },
        {   18,          0.392,       0,    "Kelvin Hi:Disconnected A HS",       "Kelvin Low:Connected" },
        {   19,          0.392,       1,    "Kelvin Hi:Disconnected B HF",       "Kelvin Low:Connected" },
        {   20,          0.392,       1,    "Kelvin Hi:Disconnected B HS",      " Kelvin Low:Connected" },
        {   21,          0.392,       0,          "Kelvin Hi:Connected A",    "Kelvin Low:Disconnected" },
        {   22,          0.392,       1,          "Kelvin Hi:Connected B",    "Kelvin Low:Disconnected" },
        {   23,          0.392,       0,    "Kelvin Hi:Disconnected SF A", "Kelvin Low:Disconnected SF" },
        {   24,          0.392,       0,    "Kelvin Hi:Disconnected SF B", "Kelvin Low:Disconnected SF" },

        {   25,          0.585,       0,          "Kelvin Hi:Connected A",    "Kelvin Low:Disconnected" },
        {   26,          0.585,       0,          "Kelvin Hi:Connected A",    "Kelvin Low:Disconnected" },
        {   27,          0.585,       1,          "Kelvin Hi:Connected B",    "Kelvin Low:Disconnected" },
        {   28,          0.585,       1,          "Kelvin Hi:Connected B",    "Kelvin Low:Disconnected" },
        {   29,          0.585,       0,    "Kelvin Hi:Disconnected SF A", "Kelvin Low:Disconnected SF" },
        {   30,          0.585,       1,    "Kelvin Hi:Disconnected SF B", "Kelvin Low:Disconnected SF" },
    };
    
    StringS sharkfinRly[8][2] = {
        { "K21,U8", "K22,U10"},
        { "K23,U8", "K24,U10"},
        {"K25,U12", "K26,U14"},
        { "K7,U12",  "K9,U14"},
        {"K11,U16", "K13,U18"},
        {"K17,U16", "K19,U18"},
        {"K37,U20", "K38,U22"},
        {"K39,U20", "K40,U22"},
    };
    
    bool   testPassed      {true};
    // verbose-0 show log of the scope measurement
    //        -1 show log of the sharkfin
    //        -2 show log of the scope
    int    verbose         {0};
    // Default(0) to run all testpoint.
    int    selectedTpIdx   {0};
    int    measAvgSamples  {2048};

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DiagSupportLib::GetCharParameter("Verbose",           verbose);
    DiagSupportLib::GetCharParameter("TestPointIdx",      selectedTpIdx);
    DiagSupportLib::GetCharParameter("MeasAvgSamples",    measAvgSamples);

    // Initialize the VI100 ===
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);

    VI100_DcvUtil::SafeMode(viAiPins);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
    VI.SetMeasureSamples(viAPins, measAvgSamples);
    VI.SetTimeout(measAvgSamples * 5e-6 * 1.25);//slowest sampling rate and 25% headroom

    // Sharkfin setup ===
    int sharkfinDutPwrDly = 1e+6;
    int sharkfinRlyDly    = 3e+3;
    if(VI100_DcvUtil::isSim()) {
        sharkfinDutPwrDly = 1;
        sharkfinRlyDly    = 1;
    }

    PinGroupFilter filtGrpBy1(viAiPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int thisCage = (*cageItr).first;//use cage # to know what thctl to control
        const utl_IPinML thisCageiPinML = ((*cageItr).second);//this contains all the pins for this cage

        VI100Sharkfin sharkfinObj;
        bool enableSharkfinTrace {false};
        if (verbose >= 1)
            enableSharkfinTrace = true;

        if (thisCage == 0) {
            sharkfinObj.SharkfinI2CConfig(enableSharkfinTrace);
            sharkfinObj.SharkfinDutPowerEnable();
        }
        else {
            sharkfinObj.SharkfinI2CConfig(enableSharkfinTrace, 32);
            sharkfinObj.SharkfinDutPowerEnable(32);
        }
        Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
        sharkfinObj.SharkfinReset();
        
        for(utl_IPinMLIter pinItr = thisCageiPinML.Begin(); !pinItr.End(); ++pinItr) {
            PinM msrPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
            utl_IPinML msriPin(UTL_GetInternalPinML(msrPin));
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel() + 1;
            int sharkfinRlyIdx = (chan-1) / 4;
            
            sharkfinObj.SharkfinRelayClearAll();
            StringS sharkfinChRly("ChRly");
            sharkfinObj.SharkfinGroupAdd(sharkfinChRly);
            sharkfinObj.SharkfinGroupSet(sharkfinChRly);
            
            sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
            Cosmos::MicroSecDelay::wait(sharkfinRlyDly);

            double mvTolerance(0.0);
            double dummyVar(0.0);
            DiagSupportLib::GetTaskLimits("MvTolerance", dummyVar, dummyVar, mvTolerance, 0.0, 0.0, 0.0);
            
            for(auto tp : kelvinCircuitStructs) {
                if (selectedTpIdx > 0 && (selectedTpIdx != tp.idx))
                    continue;

                VI100_DcvUtil::SafeMode(msriPin);
                if(tp.idx == 1) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LS, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_CLOSE);
                }
                else if(tp.idx == 2) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::B_HF | VI100_DcvUtil::B_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LS, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_CLOSE);
                }
                else if(tp.idx == 3) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LS | VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_CLOSE);
                }
                else if(tp.idx == 4) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LS, VI100_DcvUtil::CONNECT);
                }
                else if(tp.idx == 5) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::B_HF | VI100_DcvUtil::B_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LS, VI100_DcvUtil::CONNECT);
                }
                else if(tp.idx == 6) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LS | VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_CLOSE);
                }
                else if(tp.idx == 7) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LS | VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_CLOSE);
                }
                else if(tp.idx == 8) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::B_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LS | VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_CLOSE);
                }
                else if(tp.idx == 9) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::B_HF | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LS | VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_CLOSE);
                }
                else if(tp.idx == 10) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LS | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_CLOSE);
                }
                else if(tp.idx == 11) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::B_HF | VI100_DcvUtil::B_HS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LS | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_CLOSE);
                }
                else if(tp.idx == 12) {
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LS | VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_CLOSE);
                }
                else if(tp.idx == 13) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LS, VI100_DcvUtil::CONNECT);
                }
                else if(tp.idx == 14) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::B_HF | VI100_DcvUtil::B_HS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LS, VI100_DcvUtil::CONNECT);
                }
                else if(tp.idx == 15) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_CLOSE);
                }
                else if(tp.idx == 16) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::B_HF | VI100_DcvUtil::B_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_CLOSE);
                }
                else if(tp.idx == 17) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_CLOSE);
                }
                else if(tp.idx == 18) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_CLOSE);
                }
                else if(tp.idx == 19) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::B_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_CLOSE);
                }
                else if(tp.idx == 20) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::B_HF | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_CLOSE);
                }
                else if(tp.idx == 21) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_CLOSE);
                }
                else if(tp.idx == 22) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::B_HF | VI100_DcvUtil::B_HS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_CLOSE);
                }
                else if(tp.idx == 23) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::CONNECT);
                }
                else if(tp.idx == 24) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::B_HF | VI100_DcvUtil::B_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::CONNECT);
                }
                else if(tp.idx == 25) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_CLOSE);
                }
                else if(tp.idx == 26) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_CLOSE);
                }
                else if(tp.idx == 27) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::B_HF, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_CLOSE);
                }
                else if(tp.idx == 28) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::B_HS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_CLOSE);
                }
                else if(tp.idx == 29) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::CONNECT);
                }
                else if(tp.idx == 30) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::B_HF | VI100_DcvUtil::B_HS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::CONNECT);
                }
                
                sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                if(verbose > 0) {
                    sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                    std::cout << std::endl;
                }

                FloatM1D vMeasAverageAdc(1);
                FloatM   vMeasSim      (0.0);
                double iForce(0.00001);

                VI.SetBandwidth(msrPin, VI100_DcvUtil::BW5k);
                VI.SetMeasureVRange(msrPin, VI100_DcvUtil::r1p25V);
                VI.SetClampsV(msrPin, 1, -1);
                VI.ForceI(msrPin, iForce, VI100_DcvUtil::r50uA);
                VI.Gate(msrPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                VI.MeasureVAverage(msrPin, vMeasAverageAdc, vMeasSim);
                
                std::stringstream DlogMsg;
                int measureDlogId(tp.idx*1000);
                double loLim = tp.expectedValue - tp.expectedValue * mvTolerance;
                double hiLim = tp.expectedValue + tp.expectedValue * mvTolerance;
                if(tp.idx == 13 || tp.idx == 14) {
                    loLim = tp.expectedValue - tp.expectedValue * 0.04;
                    hiLim = tp.expectedValue + tp.expectedValue * 0.04;
                }
                
                if(VI100_DcvUtil::isSim())
                    vMeasAverageAdc[SITE_1][0] = tp.expectedValue;
                DlogMsg.str("");
                DlogMsg << "Test Item: " << tp.idx << " ADC FI = " << std::setprecision(1) << Cosmos::AmperageValue(iForce) << " " << tp.kelvinHi << "   " << tp.kelvinLow;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId + 20,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ vMeasAverageAdc[SITE_1][0],
                    /* expected */ tp.expectedValue,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                
                VI.ForceI(msrPin, 0, VI100_DcvUtil::r50uA);
                VI.Gate(msrPin, VI_GATE_OFF_HIZ);
                VI100_DcvUtil::SafeMode(msriPin);
                VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::IO_RLY_ALL, VI100_DcvUtil::DISCONNECT);

                // Reset rLoad relay (Set as open)
                sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_OPEN);
                sharkfinObj.SharkfinRelaySet(RLY_OPEN);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
            } // testPoint loop

            VI100_DcvUtil::SafeMode(viAPins);
            VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::IO_RLY_ALL, VI100_DcvUtil::DISCONNECT);

            sharkfinObj.SharkfinReset();
        } // utl_IPinMLIter

        if (thisCage == 0)
            sharkfinObj.SharkfinDutPowerDisable();
        else
            sharkfinObj.SharkfinDutPowerDisable(32);
        Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
    } // cageItr
    
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_KelvinCircuitTest::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
