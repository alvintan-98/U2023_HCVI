////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren
// Module:      FixtureCalSupportSUT.cpp
//
// Description:
//  Software unit test for testing FixtureCalSupport methods.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxSutMacros.h>
#include <UTL_FixtureCalSupport.h>


#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif

#include <UTL_ModelInterface.h>



TEST(MergeSingleInstrument)

{

    {
	// Test GX OnlY
	LTXC::UTLFixtureCalSupport calSupport;
	std::map <std::string, std::vector<fixutureCalRequirements>> requiredPhases;
	std::vector<fixutureCalRequirements> mergedOrderedTasks;
	
	std::vector reqTaskList = {FixtureCalRemoveDUT, FixtureCalPreTDR, FixtureCalExecuteTDR, FixtureCalPostTDR, FixtureCalRemoveLB, FixtureCalReplaceLB, FixtureCalLoadToHW,  FixtureCalCheckErrors, FixtureCalReplaceDUT};
	requiredPhases["GX1"] = reqTaskList;
	
	bool mergeStatus = calSupport.createMergedOrderedTasks(requiredPhases, mergedOrderedTasks);
	CHECK_EQUAL(true, mergeStatus);
	CHECK(reqTaskList == mergedOrderedTasks);
	
	std::map<fixutureCalRequirements,bool> mergedConditions;
	std::map<fixutureCalRequirements,bool> expectedConditions;
	expectedConditions[FixtureCalRemoveDUT] = true;
	expectedConditions[FixtureCalPreTDR] = true;
	expectedConditions[FixtureCalExecuteTDR] = true;
	expectedConditions[FixtureCalPostTDR] = true;
	expectedConditions[FixtureCalLoadToHW] = true;
	expectedConditions[FixtureCalCheckErrors] = true;
	expectedConditions[FixtureCalReplaceDUT] = true;
	expectedConditions[FixtureCalPreTDRNoLB] = true;
	expectedConditions[FixtureCalRemoveLB] = false;
	expectedConditions[FixtureCalExecuteTDRNoLB] = true;
	expectedConditions[FixtureCalReplaceLB] = false;
	expectedConditions[FixtureCalPostTDRNoLB] = true;
	
    }
    
    {
	// Test MP OnlY
	LTXC::UTLFixtureCalSupport calSupport;
	std::map <std::string, std::vector<fixutureCalRequirements>> requiredPhases;
	std::vector<fixutureCalRequirements> mergedOrderedTasks;

	std::vector<fixutureCalRequirements> reqTaskList = {FixtureCalRemoveDUT, FixtureCalPreTDRNoLB, FixtureCalRemoveLB, FixtureCalExecuteTDRNoLB, FixtureCalReplaceLB, FixtureCalPostTDRNoLB, FixtureCalLoadToHW,  FixtureCalCheckErrors, FixtureCalReplaceDUT};
	requiredPhases["MP1"] = reqTaskList;
	
	bool mergeStatus = calSupport.createMergedOrderedTasks(requiredPhases, mergedOrderedTasks);
	CHECK_EQUAL(true, mergeStatus);
	CHECK(reqTaskList == mergedOrderedTasks);
	
	std::map<fixutureCalRequirements,bool> mergedConditions;
	std::map<fixutureCalRequirements,bool> expectedConditions;
	expectedConditions[FixtureCalRemoveDUT] = true;
	expectedConditions[FixtureCalPreTDR] = true;
	expectedConditions[FixtureCalExecuteTDR] = true;
	expectedConditions[FixtureCalPostTDR] = true;
	expectedConditions[FixtureCalLoadToHW] = true;
	expectedConditions[FixtureCalCheckErrors] = true;
	expectedConditions[FixtureCalReplaceDUT] = true;
	expectedConditions[FixtureCalPreTDRNoLB] = true;
	expectedConditions[FixtureCalRemoveLB] = true;
	expectedConditions[FixtureCalExecuteTDRNoLB] = true;
	expectedConditions[FixtureCalReplaceLB] = true;
	expectedConditions[FixtureCalPostTDRNoLB] = true;
    }

    {
	// Test D96 OnlY
	LTXC::UTLFixtureCalSupport calSupport;
	std::map <std::string, std::vector<fixutureCalRequirements>> requiredPhases;
	std::vector<fixutureCalRequirements> mergedOrderedTasks;
	std::vector<fixutureCalRequirements> reqTaskList = {FixtureCalRemoveDUT, FixtureCalExecuteTDR, FixtureCalRemoveLB, FixtureCalReplaceLB, FixtureCalLoadToHW,  FixtureCalCheckErrors, FixtureCalReplaceDUT};
	requiredPhases["D96"] = reqTaskList;
	
	bool mergeStatus = calSupport.createMergedOrderedTasks(requiredPhases, mergedOrderedTasks);
	CHECK_EQUAL(true, mergeStatus);
	CHECK(reqTaskList == mergedOrderedTasks);
	
	std::map<fixutureCalRequirements,bool> mergedConditions;
	std::map<fixutureCalRequirements,bool> expectedConditions;
	expectedConditions[FixtureCalRemoveDUT] = true;
	expectedConditions[FixtureCalPreTDR] = true;
	expectedConditions[FixtureCalExecuteTDR] = true;
	expectedConditions[FixtureCalPostTDR] = true;
	expectedConditions[FixtureCalLoadToHW] = true;
	expectedConditions[FixtureCalCheckErrors] = true;
	expectedConditions[FixtureCalReplaceDUT] = true;
	expectedConditions[FixtureCalPreTDRNoLB] = true;
	expectedConditions[FixtureCalRemoveLB] = false;
	expectedConditions[FixtureCalExecuteTDRNoLB] = true;
	expectedConditions[FixtureCalReplaceLB] = false;
	expectedConditions[FixtureCalPostTDRNoLB] = true;
    }
    
    {
	// Test HSI OnlY
	LTXC::UTLFixtureCalSupport calSupport;
	std::map <std::string, std::vector<fixutureCalRequirements>> requiredPhases;
	std::vector<fixutureCalRequirements> mergedOrderedTasks;

	std::vector reqTaskList = {FixtureCalRemoveDUT, FixtureCalExecuteTDR, FixtureCalRemoveLB, FixtureCalReplaceLB, FixtureCalLoadToHW, FixtureCalCheckErrors, FixtureCalReplaceDUT};
	requiredPhases["GX1"] = reqTaskList;
	
	bool mergeStatus = calSupport.createMergedOrderedTasks(requiredPhases, mergedOrderedTasks);
	CHECK_EQUAL(true, mergeStatus);
	CHECK(reqTaskList == mergedOrderedTasks);
	
	std::map<fixutureCalRequirements,bool> mergedConditions;
	std::map<fixutureCalRequirements,bool> expectedConditions;
	expectedConditions[FixtureCalRemoveDUT] = false;
	expectedConditions[FixtureCalPreTDR] = true;
	expectedConditions[FixtureCalExecuteTDR] = true;
	expectedConditions[FixtureCalPostTDR] = true;
	expectedConditions[FixtureCalLoadToHW] = true;
	expectedConditions[FixtureCalCheckErrors] = true;
	expectedConditions[FixtureCalReplaceDUT] = false;
	expectedConditions[FixtureCalPreTDRNoLB] = true;
	expectedConditions[FixtureCalRemoveLB] = false;
	expectedConditions[FixtureCalExecuteTDRNoLB] = true;
	expectedConditions[FixtureCalReplaceLB] = false;
	expectedConditions[FixtureCalPostTDRNoLB] = true;
	
    }
}




TEST(MergeMultipleInstruments)
{
    {
	// Test GX and D96
	LTXC::UTLFixtureCalSupport calSupport;
	std::map <std::string, std::vector<fixutureCalRequirements>> requiredPhases;
	std::vector<fixutureCalRequirements> mergedOrderedTasks;
	
	std::vector gx1ReqTaskList = {FixtureCalRemoveDUT, FixtureCalPreTDR, FixtureCalExecuteTDR, FixtureCalPostTDR, FixtureCalRemoveLB, FixtureCalReplaceLB, FixtureCalLoadToHW,  FixtureCalCheckErrors, FixtureCalReplaceDUT};
	requiredPhases["GX1"] = gx1ReqTaskList;

	std::vector<fixutureCalRequirements> d96ReqTaskList = {FixtureCalRemoveDUT, FixtureCalExecuteTDR, FixtureCalRemoveLB, FixtureCalReplaceLB, FixtureCalLoadToHW,  FixtureCalCheckErrors, FixtureCalReplaceDUT};
	requiredPhases["D96"] = d96ReqTaskList;
	
	bool mergeStatus = calSupport.createMergedOrderedTasks(requiredPhases, mergedOrderedTasks);
	CHECK_EQUAL(true, mergeStatus);
	CHECK(gx1ReqTaskList == mergedOrderedTasks);
	
	std::map<fixutureCalRequirements,bool> mergedConditions;
	std::map<fixutureCalRequirements,bool> expectedConditions;
	expectedConditions[FixtureCalRemoveDUT] = true;
	expectedConditions[FixtureCalPreTDR] = true;
	expectedConditions[FixtureCalExecuteTDR] = true;
	expectedConditions[FixtureCalPostTDR] = true;
	expectedConditions[FixtureCalLoadToHW] = true;
	expectedConditions[FixtureCalCheckErrors] = true;
	expectedConditions[FixtureCalReplaceDUT] = true;
	expectedConditions[FixtureCalPreTDRNoLB] = true;
	expectedConditions[FixtureCalRemoveLB] = false;
	expectedConditions[FixtureCalExecuteTDRNoLB] = true;
	expectedConditions[FixtureCalReplaceLB] = false;
	expectedConditions[FixtureCalPostTDRNoLB] = true;
    }
    
    {
	// Test GX and MP
	LTXC::UTLFixtureCalSupport calSupport;
	std::map <std::string, std::vector<fixutureCalRequirements>> requiredPhases;
	std::vector<fixutureCalRequirements> mergedOrderedTasks;

	std::vector<fixutureCalRequirements> mp1ReqTaskList = {FixtureCalRemoveDUT, FixtureCalPreTDRNoLB, FixtureCalRemoveLB, FixtureCalExecuteTDRNoLB, FixtureCalReplaceLB, FixtureCalPostTDRNoLB, FixtureCalLoadToHW,  FixtureCalCheckErrors, FixtureCalReplaceDUT};
	requiredPhases["MP1"] = mp1ReqTaskList;

	std::vector gx1ReqTaskList = {FixtureCalRemoveDUT, FixtureCalPreTDR, FixtureCalExecuteTDR, FixtureCalPostTDR, FixtureCalRemoveLB, FixtureCalReplaceLB, FixtureCalLoadToHW,  FixtureCalCheckErrors, FixtureCalReplaceDUT};
	requiredPhases["GX1"] = gx1ReqTaskList;

	std::vector<fixutureCalRequirements> expectedOrderedTasks = {FixtureCalRemoveDUT, FixtureCalPreTDRNoLB, FixtureCalPreTDR, FixtureCalExecuteTDR, FixtureCalPostTDR, FixtureCalRemoveLB, FixtureCalExecuteTDRNoLB, FixtureCalReplaceLB, FixtureCalPostTDRNoLB, FixtureCalLoadToHW,  FixtureCalCheckErrors, FixtureCalReplaceDUT};

	
	bool mergeStatus = calSupport.createMergedOrderedTasks(requiredPhases, mergedOrderedTasks);
	CHECK_EQUAL(true, mergeStatus);
	CHECK(expectedOrderedTasks == mergedOrderedTasks);
	
	std::map<fixutureCalRequirements,bool> mergedConditions;
	std::map<fixutureCalRequirements,bool> expectedConditions;
	expectedConditions[FixtureCalRemoveDUT] = true;
	expectedConditions[FixtureCalPreTDR] = true;
	expectedConditions[FixtureCalExecuteTDR] = true;
	expectedConditions[FixtureCalPostTDR] = true;
	expectedConditions[FixtureCalLoadToHW] = true;
	expectedConditions[FixtureCalCheckErrors] = true;
	expectedConditions[FixtureCalReplaceDUT] = true;
	expectedConditions[FixtureCalPreTDRNoLB] = true;
	expectedConditions[FixtureCalRemoveLB] = true;
	expectedConditions[FixtureCalExecuteTDRNoLB] = true;
	expectedConditions[FixtureCalReplaceLB] = true;
	expectedConditions[FixtureCalPostTDRNoLB] = true;
    }
	
    {
	// Test GX, D96 and HSI
	LTXC::UTLFixtureCalSupport calSupport;
	std::map <std::string, std::vector<fixutureCalRequirements>> requiredPhases;
	std::vector<fixutureCalRequirements> mergedOrderedTasks;
	
	std::vector gx1ReqTaskList = {FixtureCalRemoveDUT, FixtureCalPreTDR, FixtureCalExecuteTDR, FixtureCalPostTDR, FixtureCalRemoveLB, FixtureCalReplaceLB, FixtureCalLoadToHW,  FixtureCalCheckErrors, FixtureCalReplaceDUT};
	requiredPhases["GX1"] = gx1ReqTaskList;

	std::vector<fixutureCalRequirements> d96ReqTaskList = {FixtureCalRemoveDUT, FixtureCalExecuteTDR, FixtureCalRemoveLB, FixtureCalReplaceLB, FixtureCalLoadToHW,  FixtureCalCheckErrors, FixtureCalReplaceDUT};
	requiredPhases["D96"] = d96ReqTaskList;

	std::vector<fixutureCalRequirements> hsiReqTaskList = {FixtureCalRemoveDUT, FixtureCalExecuteTDR, FixtureCalRemoveLB, FixtureCalReplaceLB, FixtureCalLoadToHW,  FixtureCalCheckErrors, FixtureCalReplaceDUT};
	requiredPhases["HSI"] = hsiReqTaskList;
	
	bool mergeStatus = calSupport.createMergedOrderedTasks(requiredPhases, mergedOrderedTasks);
	CHECK_EQUAL(true, mergeStatus);
	CHECK(gx1ReqTaskList == mergedOrderedTasks);
	
	std::map<fixutureCalRequirements,bool> mergedConditions;
	std::map<fixutureCalRequirements,bool> expectedConditions;
	expectedConditions[FixtureCalRemoveDUT] = true;
	expectedConditions[FixtureCalPreTDR] = true;
	expectedConditions[FixtureCalExecuteTDR] = true;
	expectedConditions[FixtureCalPostTDR] = true;
	expectedConditions[FixtureCalLoadToHW] = true;
	expectedConditions[FixtureCalCheckErrors] = true;
	expectedConditions[FixtureCalReplaceDUT] = true;
	expectedConditions[FixtureCalPreTDRNoLB] = true;
	expectedConditions[FixtureCalRemoveLB] = false;
	expectedConditions[FixtureCalExecuteTDRNoLB] = true;
	expectedConditions[FixtureCalReplaceLB] = false;
	expectedConditions[FixtureCalPostTDRNoLB] = true;
    }

    {
	// Test MP and HSI
	LTXC::UTLFixtureCalSupport calSupport;
	std::map <std::string, std::vector<fixutureCalRequirements>> requiredPhases;
	std::vector<fixutureCalRequirements> mergedOrderedTasks;

	std::vector<fixutureCalRequirements> mp1ReqTaskList = {FixtureCalRemoveDUT, FixtureCalPreTDRNoLB, FixtureCalRemoveLB, FixtureCalExecuteTDRNoLB, FixtureCalReplaceLB, FixtureCalPostTDRNoLB, FixtureCalLoadToHW,  FixtureCalCheckErrors, FixtureCalReplaceDUT};
	requiredPhases["MP1"] = mp1ReqTaskList;

	std::vector<fixutureCalRequirements> hsiReqTaskList = {FixtureCalRemoveDUT, FixtureCalExecuteTDR, FixtureCalRemoveLB, FixtureCalReplaceLB, FixtureCalLoadToHW,  FixtureCalCheckErrors, FixtureCalReplaceDUT};
	requiredPhases["HSI"] = hsiReqTaskList;
	
	std::vector<fixutureCalRequirements> expectedOrderedTasks = {FixtureCalRemoveDUT, FixtureCalPreTDRNoLB, FixtureCalExecuteTDR, FixtureCalRemoveLB, FixtureCalExecuteTDRNoLB, FixtureCalReplaceLB, FixtureCalPostTDRNoLB, FixtureCalLoadToHW,  FixtureCalCheckErrors, FixtureCalReplaceDUT};

	
	bool mergeStatus = calSupport.createMergedOrderedTasks(requiredPhases, mergedOrderedTasks);
	CHECK_EQUAL(true, mergeStatus);
	CHECK(expectedOrderedTasks == mergedOrderedTasks);
	
	std::map<fixutureCalRequirements,bool> mergedConditions;
	std::map<fixutureCalRequirements,bool> expectedConditions;
	expectedConditions[FixtureCalRemoveDUT] = true;
	expectedConditions[FixtureCalPreTDR] = true;
	expectedConditions[FixtureCalExecuteTDR] = true;
	expectedConditions[FixtureCalPostTDR] = true;
	expectedConditions[FixtureCalLoadToHW] = true;
	expectedConditions[FixtureCalCheckErrors] = true;
	expectedConditions[FixtureCalReplaceDUT] = true;
	expectedConditions[FixtureCalPreTDRNoLB] = true;
	expectedConditions[FixtureCalRemoveLB] = true;
	expectedConditions[FixtureCalExecuteTDRNoLB] = true;
	expectedConditions[FixtureCalReplaceLB] = true;
	expectedConditions[FixtureCalPostTDRNoLB] = true;
    }

{
	// Test GX, MP, D96, and HSI
	LTXC::UTLFixtureCalSupport calSupport;
	std::map <std::string, std::vector<fixutureCalRequirements>> requiredPhases;
	std::vector<fixutureCalRequirements> mergedOrderedTasks;

	std::vector<fixutureCalRequirements> mp1ReqTaskList = {FixtureCalRemoveDUT, FixtureCalPreTDRNoLB, FixtureCalRemoveLB, FixtureCalExecuteTDRNoLB, FixtureCalReplaceLB, FixtureCalPostTDRNoLB, FixtureCalLoadToHW,  FixtureCalCheckErrors, FixtureCalReplaceDUT};
	requiredPhases["MP1"] = mp1ReqTaskList;

	std::vector gx1ReqTaskList = {FixtureCalRemoveDUT, FixtureCalPreTDR, FixtureCalExecuteTDR, FixtureCalPostTDR, FixtureCalRemoveLB, FixtureCalReplaceLB, FixtureCalLoadToHW,  FixtureCalCheckErrors, FixtureCalReplaceDUT};
	requiredPhases["GX1"] = gx1ReqTaskList;

	std::vector<fixutureCalRequirements> d96ReqTaskList = {FixtureCalRemoveDUT, FixtureCalExecuteTDR, FixtureCalRemoveLB, FixtureCalReplaceLB, FixtureCalLoadToHW,  FixtureCalCheckErrors, FixtureCalReplaceDUT};
	requiredPhases["D96"] = d96ReqTaskList;
	
	std::vector<fixutureCalRequirements> hsiReqTaskList = {FixtureCalRemoveDUT, FixtureCalExecuteTDR, FixtureCalRemoveLB, FixtureCalReplaceLB, FixtureCalLoadToHW,  FixtureCalCheckErrors, FixtureCalReplaceDUT};
	requiredPhases["HSI"] = hsiReqTaskList;

	std::vector<fixutureCalRequirements> expectedOrderedTasks = {FixtureCalRemoveDUT, FixtureCalPreTDRNoLB, FixtureCalPreTDR, FixtureCalExecuteTDR, FixtureCalPostTDR, FixtureCalRemoveLB, FixtureCalExecuteTDRNoLB, FixtureCalReplaceLB, FixtureCalPostTDRNoLB, FixtureCalLoadToHW,  FixtureCalCheckErrors, FixtureCalReplaceDUT};

	
	bool mergeStatus = calSupport.createMergedOrderedTasks(requiredPhases, mergedOrderedTasks);
	CHECK_EQUAL(true, mergeStatus);
	CHECK(expectedOrderedTasks == mergedOrderedTasks);
	
	std::map<fixutureCalRequirements,bool> mergedConditions;
	std::map<fixutureCalRequirements,bool> expectedConditions;
	expectedConditions[FixtureCalRemoveDUT] = true;
	expectedConditions[FixtureCalPreTDR] = true;
	expectedConditions[FixtureCalExecuteTDR] = true;
	expectedConditions[FixtureCalPostTDR] = true;
	expectedConditions[FixtureCalLoadToHW] = true;
	expectedConditions[FixtureCalCheckErrors] = true;
	expectedConditions[FixtureCalReplaceDUT] = true;
	expectedConditions[FixtureCalPreTDRNoLB] = true;
	expectedConditions[FixtureCalRemoveLB] = true;
	expectedConditions[FixtureCalExecuteTDRNoLB] = true;
	expectedConditions[FixtureCalReplaceLB] = true;
	expectedConditions[FixtureCalPostTDRNoLB] = true;
    }
    

}


SIMPLE_RUN_ALL();





