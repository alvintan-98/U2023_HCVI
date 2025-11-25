#pragma once
/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//        Thor DCV Library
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

/// A name space to differentiate between vendors
namespace LTXC {

typedef std::vector<unsigned long> RFFreqList;
typedef std::map<UnsignedS, RFFreqList> CalibrationList;
typedef std::map<unsigned long, FloatS1D> SParamList;
typedef std::map<unsigned long, FloatS> ScalarLossList;

class ThorDCV { 
    private:
        ThorDCV();
        SoltMath &SOLTMATH;
        ThorRF & THORRF;
        StringS thorDCVVersion;
        std::string installThorCfgPath;
        bool firstResetSwCounterSmc;
        bool enableResetSwCounterSmc;

        CalibrationList hprfScalarCalList, rxScalarCalList, trxScalarCalList, hprfOnePortCalList, trxOnePortCalList, hprfTrxTwoPortsCalList[4], trxHprfTwoPortsCalList[4];
        RFFreqList calFreqList;
        ThorRFPowerMeter powerMeter;
        SParamList throughSParamList, shortReflCoefList, openReflCoefList;
        ScalarLossList throughLossList;

        void PrintDatalogHeader() const;
        BoolS promptYesNo(const StringS &message) const;
        StringS promptYesNoRedo(const StringS &message) const;
        ThorPortS GetThorPort(const ThorPortTypeS &portType, const UnsignedS &portIndex) const;
        BoolS BailOut(const StringS &userMessage) const;
        TMResultM HPRF_TRXCheck(const ThorPortS &hprtPort, const ThorPortS &trxPort) const;
        TMResultM TRX_RXCheck(const ThorPortS &trxPort, const ThorPortS &rxPort) const;
        TMResultM HPRF_RXCheck(const ThorPortS &hprfPort, const ThorPortS &rxPort) const;
        StringS StripWhiteSpace(const StringS &inString) const;
        StringS1D Tokenize(const StringS &inString, boost::char_separator<char> sep) const;
        BoolS ReadConfigFile(const BoolS &debug = false);
        BoolS ScalarSourceCalibration(const ThorPortS &thorPort);
        BoolS ScalarMeasureCalibration(const ThorPortS &thorPort);
        SParamList ReadSParamFile(const StringS &fileName);
        BoolS OnePortVectorCalibration(const ThorPortS &thorPort);
        BoolS TwoPortsVectorCalibration(const ThorPortS &thorPort1, const ThorPortS &thorPort2);
        BoolS SaveCalfactors(const TMResultM &result);
        BoolS CompressASCIIToBinary(const StringS &fileName, const TMResultS &result) const;
        TMResultM ScalarSourceVerify(const ThorPortS &thorPort);
        TMResultM ScalarMeasureVerify(const ThorPortS &thorPort);
        TMResultM ShortVerify(const ThorPortS &thorPort);
        TMResultM OpenVerify(const ThorPortS &thorPort);
        TMResultM LoadVerify(const ThorPortS &thorPort);
        TMResultM OnePortVectorVerify(const ThorPortS &thorPort);
        TMResultM IsolationVerify(const ThorPortS &thorPort1, const ThorPortS &thorPort2);
        TMResultM ThroughVerify(const ThorPortS &thorPort1, const ThorPortS &thorPort2);
        TMResultM TwoPortsVectorVerify(const ThorPortS &thorPort1, const ThorPortS &thorPort2);
        TMResultM HarmonicsPathPCBCheck(const UnsignedS &portIndex);
        TMResultM RXPathPCBCheck(const ThorPortS &rxPort);
        TMResultM TRXPathPCBCheck(const ThorPortS &trxPort);
    public:
        static ThorDCV *getInstance();
        StringS getThorDCVVersion() const;
        BoolM Initialize(BoolS loadCalFiles = false);
        TMResultM Checker();
        TMResultM Calibrate();
        TMResultM Verify();
        TMResultM PCBChecker();
        TMResultM ResetRelayCounter();
        TMResultM ResetSwitchCounter(int rackNum /* 1-2 */, int enclosureNum /* 1-4 */, int switchNum /* 1-3 */, int resetValue = 0);
        TMResultM DisplaySwitchCounter(int rackNum /* 1-2 */, int enclosureNum /* 1-4 */, int switchNum /* 1-3 */);
        const std::string & getInstallThorCfgPath() const;
        void setFirstResetSwCounterSmc(bool flag);
        bool getFirstResetSwCounterSmc() const;
        void setEnableResetSwCounterSmc(bool flag);
        bool getEnableResetSwCounterSmc() const;
};

}; // namespace LTXC
