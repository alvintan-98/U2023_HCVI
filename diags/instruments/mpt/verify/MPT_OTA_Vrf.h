//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2014 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Description:
//             Class defintion for MPT instrument OTA verification
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once
#include "instruments/mpt/verify/MPT_TVerBase.h"
#include "include/user/UnisonDiag.h"

class MPT_OTA_Vrf : public MPT_TVerBase
{
 private:
    enum {
	statsPerPin = 0,
	statsPerPort
    };

    class testParams {
    public:
	int testType;
	int testFreq;
	int testSwing;
	int driveMode;
	bool clockPins;
	bool dumpRaw;
	bool dumpStats;
	int statsType;  //per-port or per-pin
	
	testParams()
	{
	    testType = -100;
	    testFreq = -1;
	    testSwing = -1;
	    driveMode = -1;
	    clockPins = false;
	    dumpRaw = false;
	    dumpStats = false;
	    statsType = statsPerPin;
	}
    };

     typedef struct
    {
	signed int firstNotAllFAIL;    //first delay setting where not all FAIL seen
	signed int f2p_halfFailPoint;  //first delay setting where 1/2 PASS / FAIL seen
	signed int firstAllPASS;       //first delay setting where all PASS seen
	signed int firstNotAllPASS;
	signed int p2f_halfFailPoint;

    } searchVals;

    typedef std::map<int, searchVals> searchInfo;  //per-port
    typedef std::map<int, searchInfo> searchInfoFreq;    //per freq
    searchInfoFreq firstPassToggle;    //per freq / port
    searchInfoFreq firstPassToggleDly; //per freq / port
    searchInfoFreq firstPassPrbs;      //per freq / port
    searchInfoFreq firstPassPrbsOffs;  //per freq / port
    searchInfoFreq perPinInfoToggle;   //per pin / port
    searchInfoFreq perPinInfoPrbs;     //per pin / port

    std::map<int, searchInfoFreq> perVSwngPortInfo;  //per level setup
    std::map<int, searchInfoFreq> perVSwngPinInfo;
    std::map<int, searchInfoFreq>::iterator portDatItr;
    std::map<int, searchInfoFreq>::iterator pinDatItr;

    void initSearchVals(int testFreq, searchInfoFreq &info);

    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML& iPins);
    virtual void TaskCleanup(const utl_IPinML& iPins);

    void verifyEyeWidths(const utl_IPinML& iPins);
    void verifyDelays(const utl_IPinML& iPins, bool clockPins);
    void measItem(const utl_IPinML& iPins, int measType, int testSwing, int testFreq, bool clockPins, int driveMode, int partialPatNum = -1);
//    void measItem(const utl_IPinML& iPins, bool clockPins, int driveMode, testParams tParams, int partialPatNum = -1);

    void getPortNums(int patNum, int &txPortNum, int &rxPortNum);
    void buildPortPinGroups(const utl_IPinML &iPins, PinML &portPinsML,
			    PinML &txPinsML, int txPort,
			    PinML &rxPinsML, int rxPort);

    void setupPinLevels(const utl_IPinML& iPins, const PinML& txPins, const PinML& rxPins, int vSwing, int driveMode);
    void setupPinModes(const utl_IPinML& iPins, const PinML& txPins, const PinML& rxPins, int driveMode);
    void searchPattern(const utl_IPinML& iiPins, const utl_IPinML& portPins,
		       const utl_IPinML& txPins, const utl_IPinML& rxPins,
		       std::string &patFile, std::string &seqName,
		       searchInfoFreq &firstPass, searchInfoFreq &perPinFiInfo,
		       int testType, int freqNum, bool overridePer = false);

    void applyLoopbackFixtureCal(const utl_IPinML& iPins);

    void dumpCharInfo(const utl_IPinML& iPins, searchInfoFreq &perPortInfo, searchInfoFreq &perPinFiInfo, testParams &dumpParams, bool writeToFile = false);

    void calcStatsSingle(const utl_IPinML& iPins, searchInfoFreq &perPortInfo, searchInfoFreq &perPinFiInfo, testParams &dumpParams);
    void calcStats(const utl_IPinML& iPins, searchInfoFreq &perPortInfo, searchInfoFreq &perPinFiInfo, testParams &dumpParams);

    double getEyeClosureLimit(int vSwingVal, int testFreq);

 public:
    MPT_OTA_Vrf();
    virtual ~MPT_OTA_Vrf() {};
};
