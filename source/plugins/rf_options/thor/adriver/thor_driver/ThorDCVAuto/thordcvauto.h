#pragma once
/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//        Thor DCV Autocal Library
//        Author: Ricky Setiawan
//        Release: 20200729
//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include <boost/tokenizer.hpp>
#include <boost/algorithm/string/trim.hpp>
#include <boost/filesystem.hpp>
#include "Unison.h"
#include <algorithm>
#include <dirent.h>
#include "include/thor.h"
#include "thor_driver/Thor/thor.h"
#include "thor_driver/NRP/thorpmeter.h"
#include "thor_driver/SOLTMath/soltmath.h"

#include "rf_lb_main.h"
#include "thorautoadapter.h"
#include "rf_thor_dio.h"
#include "dio_manager.h"
#include "rf_lb_thor.h"
#include "thor_cal_connections.h"
#include "GNUplotSV.h"                  // for GNUPlotSV

/// A name space to differentiate between vendors
namespace LTXC {

typedef std::vector<unsigned long> RFFreqList;
typedef std::map<UnsignedS, RFFreqList> CalibrationList;
typedef std::map<unsigned long, FloatS1D> SParamList;
typedef std::map<unsigned long, FloatS> ScalarLossList;

class ThorDCVAuto { 
    public:
        struct plotStruct
        {
            StringS   name;
            StringS   xLabel;
            StringS   yLabel;
            StringS   plotLimitString; 
            StringS1D plotLables;
            FloatS2D  plotArray;
        };

        struct TestPins {
           std::string thorEnable;
           std::string srcHp;
           std::string srcLp;
           std::string measA;
           std::string measB;
       };

    private:
        ThorDCVAuto();
        ~ThorDCVAuto();
        SoltMath & SOLTMATH;
        ThorRF & THORRF;
        RFS::LB_THOR *ThorLb;
        DIO_MANAGER *DIOMANAGER;
        THOR_CAL_CONNECTIONS *THORAUTOCONNECTIONS;
        //ThorAutoAdapter & THORAUTOADAPTER;
        StringS thorDCVAutoVersion;
        std::string installThorCfgPath;
        bool firstResetSwCounterSmc;
        bool enableResetSwCounterSmc;
        
        plotStruct plotInfoVerify[6];
        FloatS2D verifyData;
        FloatS2D verifyLowLimit;
        FloatS2D verifyHighLimit;
        bool plotEnabled;



        CalibrationList hprfScalarCalList, rxScalarCalList, trxScalarCalList, hprfOnePortCalList, trxOnePortCalList, hprfTrxTwoPortsCalList[4], trxHprfTwoPortsCalList[4];
        RFFreqList calFreqList;
        ThorRFPowerMeter powerMeter;
        SParamList throughSParamList, shortReflCoefList, openReflCoefList;
        ScalarLossList throughLossList;
        
        IntS OpenCommunication(const SITE& site) const;
        IntS CloseCommunication() const;
        void PrintDatalogHeader() const;
        ThorPortS GetThorPort(const ThorPortTypeS &portType, const UnsignedS &portIndex) const;
        BoolS BailOut(const StringS &userMessage) const; 
        BoolS HighPowerSafetyCheck(const ThorPortS &hprfPort) const;
        TMResultM HPRF_TRXCheck(const ThorPortS &hprtPort, const ThorPortS &trxPort) const;
        TMResultM HPRF_RXCheck(const ThorPortS &hprfPort, const ThorPortS &rxPort) const;
        StringS StripWhiteSpace(const StringS &inString) const;
        StringS1D Tokenize(const StringS &inString, boost::char_separator<char> sep) const;
        BoolS ReadConfigFile(const BoolS &debug = false);
        void ScalarSourceCalibration(const ThorPortS &thorPort);
        void ScalarMeasureCalibration(const ThorPortS &thorPort);
        SParamList ReadSParamFile(const StringS &fileName); // This will be removed later
        void OnePortVectorCalibration(const ThorPortS &thorPort);
        void TwoPortsVectorCalibration(const ThorPortS &thorPort1, const ThorPortS &thorPort2);
        BoolS SaveCalfactors(const TMResultM &result);
        BoolS CompressASCIIToBinary(const StringS &fileName, const TMResultS &result) const;
        TMResultM ResetHPRF1();
        TMResultM ScalarSourceVerify(const ThorPortS &thorPort);
        TMResultM ScalarMeasureVerify(const ThorPortS &thorPort);
        TMResultM ShortVerify(const ThorPortS &thorPort);
        TMResultM OpenVerify(const ThorPortS &thorPort);
        TMResultM LoadVerify(const ThorPortS &thorPort);
        TMResultM OnePortVectorVerify(const ThorPortS &thorPort);
        TMResultM IsolationVerify(const ThorPortS &thorPort1, const ThorPortS &thorPort2);
        TMResultM ThroughVerify(const ThorPortS &thorPort1, const ThorPortS &thorPort2);
        TMResultM TwoPortsVectorVerify(const ThorPortS &thorPort1, const ThorPortS &thorPort2);
        void SetDefaultFreqList();
        void SortFreqList();
        
    public:
        static ThorDCVAuto *getInstance();
        static void SetDcvTestPins(ThorRF & THORRF, int rackNum /* 1-2 */, int enclosureNum /* 1-4 */);
        static BoolS PromptYesNo(const StringS &message); 
        static StringS PromptYesNoRedo(const StringS &message); // This will be removed later
        static void PlotData(plotStruct plotInfo);
        static ThorDCVAuto::TestPins GetDcvTestPins(int rackNum /* 1-2 */, int enclosureNum /* 1-4 */);

        StringS getThorDCVAutoVersion() const;
        BoolM Initialize(BoolS loadCalFiles = false);
        TMResultM Checker(const SITE &site);
        TMResultM Calibrate(const SITE &site);
        TMResultM Verify(const SITE &site);
        TMResultM ResetSwitchCounter(int rackNum /* 1-2 */, int enclosureNum /* 1-4 */, int switchNum /* 1-3 */, int resetValue=0);
        TMResultM DisplaySwitchCounter(int rackNum /* 1-2 */, int enclosureNum /* 1-4 */, int switchNum /* 1-3 */);
        const std::string & getInstallThorCfgPath() const;
        void setFirstResetSwCounterSmc(bool flag);
        bool getFirstResetSwCounterSmc() const;
        void setEnableResetSwCounterSmc(bool flag);
        bool getEnableResetSwCounterSmc() const;

};

}; // namespace LTXC

