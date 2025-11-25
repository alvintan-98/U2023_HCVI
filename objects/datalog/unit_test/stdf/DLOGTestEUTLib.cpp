////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Mark Deome
// Module:  DLOGTestEUTLib.cpp
//
////////////////////////////////////////////////////////////////////////////////
#undef TC
#include <boost/assign/list_of.hpp>
#include <boost/array.hpp>
#include <boost/timer/timer.hpp>

#include <RunTimeData.hxx>
#include <WaferDescriptor.hxx>
#include <unit_test/LtxSutMacros.h>
#include <UTL_UTest.h>
#include <Unison.h>
#include <UtlDatalogMethod.h>
#include <UtlDatalogData.h>
#include "UTL_LimitTable.h"
#include <cmath>


const char *PBin1 = "Pass_10MHz";
const char *PBin2 = "Pass_1MHz";
const char *FBin1 = "Fail_Pat1";
const char *FBin2 = "Fail_Pat2";
const char *FBin3 = "Fail_Auto";

// ***************************************************************************** 

class DlogEUT : public DatalogMethod
{
public:
    DlogEUT();
    virtual ~DlogEUT()	{ }

    static int CallCnt;
    static const DatalogBaseUserData *LastPtr;
    static const DatalogBaseUserData *LastValidPtr;
private:
    DatalogData *EV(const DatalogBaseUserData *);
    DatalogData *PT(const DatalogBaseUserData *);
    DatalogData *PTA(const DatalogBaseUserData *);
    DatalogData *FT(const DatalogBaseUserData *);
    DatalogData *TXT(const DatalogBaseUserData *);
    DatalogData *GEN(const DatalogBaseUserData *);
};

int DlogEUT::CallCnt = 0;
const DatalogBaseUserData *DlogEUT::LastPtr = NULL;
const DatalogBaseUserData *DlogEUT::LastValidPtr = NULL;

DlogEUT::DlogEUT() : DatalogMethod("Filter1")
{
    RegisterEvent(DatalogMethod::GetSystemEventName(DatalogMethod::StartOfTest), &DlogEUT::EV);
    RegisterEvent(DatalogMethod::GetSystemEventName(DatalogMethod::EndOfTest), &DlogEUT::EV);
    RegisterEvent(DatalogMethod::GetSystemEventName(DatalogMethod::ParametricTest), &DlogEUT::PT);
    RegisterEvent(DatalogMethod::GetSystemEventName(DatalogMethod::ParametricTestArray), &DlogEUT::PTA);
    RegisterEvent(DatalogMethod::GetSystemEventName(DatalogMethod::FunctionalTest), &DlogEUT::FT);
    RegisterEvent(DatalogMethod::GetSystemEventName(DatalogMethod::Text), &DlogEUT::TXT);
    RegisterEvent(DatalogMethod::GetSystemEventName(DatalogMethod::Generic), &DlogEUT::GEN);
}

// ***************************************************************************** 

DatalogData *DlogEUT::EV(const DatalogBaseUserData *rec)
{
    DlogEUT::CallCnt++;
    DlogEUT::LastPtr = rec;
    return NULL;
}

// ***************************************************************************** 

class DD_PT : public DatalogData
{
public:
    DD_PT(const UTL::DatalogParametric &rec)
    {
        Rec = rec;
        ++Count;
    }
    ~DD_PT()
    {
    }

    static UTL::DatalogParametric Rec;
    static size_t Count;
private:
    virtual void Format(const char*, bool, std::ostream&)	{ }
};

UTL::DatalogParametric DD_PT::Rec;
size_t DD_PT::Count = 0;

DatalogData *DlogEUT::PT(const DatalogBaseUserData *rec)
{
    DlogEUT::CallCnt++;
    if (rec != NULL) {
	DlogEUT::LastPtr = rec;
	const DatalogParametric *Rec = dynamic_cast<const DatalogParametric *>(rec);
	if (Rec != NULL) {
	    DlogEUT::LastValidPtr = rec;
	    return new DD_PT(*Rec);
	}
    }
    return NULL;
}

// ***************************************************************************** 

class DD_PTA : public DatalogData
{
public:
    DD_PTA(const UTL::DatalogParametricArray &rec)
    {
	Rec = rec;
    }
    ~DD_PTA()
    {
    }

    static UTL::DatalogParametricArray Rec;
private:
    virtual void Format(const char*, bool, std::ostream&)	{ }
};

UTL::DatalogParametricArray DD_PTA::Rec;

DatalogData *DlogEUT::PTA(const DatalogBaseUserData *rec)
{
    DlogEUT::CallCnt++;
    if (rec != NULL) {
	DlogEUT::LastPtr = rec;
	const DatalogParametricArray *Rec = dynamic_cast<const DatalogParametricArray *>(rec);
	if (Rec != NULL) {
	    DlogEUT::LastValidPtr = rec;
	    return new DD_PTA(*Rec);
	}
    }
    return NULL;
}

// ***************************************************************************** 

class DD_FT : public DatalogData
{
public:
    DD_FT(const UTL::DatalogFunctional &rec)
    {
	Rec = rec;
    }
    ~DD_FT()
    {
    }

    static UTL::DatalogFunctional Rec;
private:
    virtual void Format(const char*, bool, std::ostream&)	{ }
};

UTL::DatalogFunctional DD_FT::Rec;

DatalogData *DlogEUT::FT(const DatalogBaseUserData *rec)
{
    DlogEUT::CallCnt++;
    if (rec != NULL) {
	DlogEUT::LastPtr = rec;
	const DatalogFunctional *Rec = dynamic_cast<const DatalogFunctional *>(rec);
	if (Rec != NULL) {
	    DlogEUT::LastValidPtr = rec;
	    return new DD_FT(*Rec);
	}
    }
    return NULL;
}

// ***************************************************************************** 

class DD_TXT : public DatalogData
{
public:
    DD_TXT(const UTL::DatalogText &rec)
    {
	Rec = rec;
    }
    ~DD_TXT()
    {
    }

    static UTL::DatalogText Rec;
private:
    virtual void Format(const char*, bool, std::ostream&)	{ }
};

UTL::DatalogText DD_TXT::Rec;

DatalogData *DlogEUT::TXT(const DatalogBaseUserData *rec)
{
    DlogEUT::CallCnt++;
    if (rec != NULL) {
	DlogEUT::LastPtr = rec;
	const DatalogText *Rec = dynamic_cast<const DatalogText *>(rec);
	if (Rec != NULL) {
	    DlogEUT::LastValidPtr = rec;
	    return new DD_TXT(*Rec);
	}
    }
    return NULL;
}

// ***************************************************************************** 

class DD_GEN : public DatalogData
{
public:
    DD_GEN(const UTL::DatalogGeneric &rec)
    {
	Rec = rec;
    }
    ~DD_GEN()
    {
    }

    static UTL::DatalogGeneric Rec;
private:
    virtual void Format(const char*, bool, std::ostream&)	{ }
};

UTL::DatalogGeneric DD_GEN::Rec;

DatalogData *DlogEUT::GEN(const DatalogBaseUserData *rec)
{
    DlogEUT::CallCnt++;
    if (rec != NULL) {
	DlogEUT::LastPtr = rec;
	const DatalogGeneric *Rec = dynamic_cast<const DatalogGeneric *>(rec);
	if (Rec != NULL) {
	    DlogEUT::LastValidPtr = rec;
	    return new DD_GEN(*Rec);
	}
    }
    return NULL;
}

static DlogEUT *Dlog1 = NULL;

// ***************************************************************************** 

static EVO_Flow *ActiveFlow = NULL;

bool GetBinResults(EVO_Bin *s1, EVO_Bin *s2)
{
    if ((ActiveFlow != NULL) && (ActiveFlow -> GetBin(SITE_1) == s1) && (ActiveFlow -> GetBin(SITE_2) == s2))
	return true;
    return false;
}

void SetBinResults(EVO_Bin *s1, EVO_Bin *s2)
{
    if (ActiveFlow != NULL) {
    	ActiveFlow -> PutBin(s1, SITE_1);
    	ActiveFlow -> PutBin(s2, SITE_2);
    }
}

void ClearBlockTestNumbers()
{
    UTL_UTest *utest = TR_FindTestGroupUTest("LTETest");
    if (utest) {
	utest->ClearTestNumbers();
    }   

    utest = TR_FindTestGroupUTest("CharTestGroup");
    if (utest)
	utest->ClearTestNumbers();
}

// ***************************************************************************** 

TEST(SetupFlowNode)
{
    // Create a active test block
    EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "LTETest");  
    flowNode->CreateTestGroup();

    UTL_UTest *utest = TR_FindTestGroupUTest("LTETest");
    utest->AppendBlock()->SetTitle("B1");
    UUT_Block *block = utest->GetBlock(0);
    ev_RunTime.RegisterTestBlock(block);
}

// ***************************************************************************** 

TEST(DlogSingleFloat)
{
    ClearBlockTestNumbers();
    int ii = 0;
    {
	ActiveFlow = (EVO_Flow *)EV_CURTP -> GetActiveNewFlow();
    	PatternSetup s1 = RunTime.GetActivePatternSetup();
	if (Dlog1 == NULL) {				// Install our test datalogger
	    Dlog1 = new DlogEUT();
	    UTLDatalogMethod::InstallDatalogMethod(0, "Filter1", *Dlog1, true, true);
	    CHECK(UTLDatalogMethod::DatalogMethodInstalled(0) == true);
	}
	DlogEUT::CallCnt = 0;
	int call_cnt = 0;				// Working variables
	PinML ALLP("AllPins");
	CHECK(ALLP.Valid());
	PinML PGA("ChanA");
	CHECK(PGA.Valid());
	PinML PGB("ChanB");
	CHECK(PGB.Valid());
	PinML PGC("ChanC");
	CHECK(PGC.Valid());
	PinML PGD("ChanD");
	CHECK(PGD.Valid());
	EVO_Bin *PBin1Obj = (EVO_Bin *)TR_FindSymbol(PBin1, EV_BIN);
	CHECK(PBin1Obj != NULL);
	EVO_Bin *PBin2Obj = (EVO_Bin *)TR_FindSymbol(PBin2, EV_BIN);
	CHECK(PBin2Obj != NULL);
	EVO_Bin *FBin1Obj = (EVO_Bin *)TR_FindSymbol(FBin1, EV_BIN);
	CHECK(FBin1Obj != NULL);
	EVO_Bin *FBin2Obj = (EVO_Bin *)TR_FindSymbol(FBin2, EV_BIN);
	CHECK(FBin2Obj != NULL);
	EVO_Bin *FBin3Obj = (EVO_Bin *)TR_FindSymbol(FBin3, EV_BIN);
	CHECK(FBin3Obj != NULL);
	EV_CURTP -> SetMajorId(1000);

							// Test DLOG ON
	EV_CURTP -> SetDlogFilter(EV_FILTER_ON);	
	UTLDatalogMethod::EnableDatalogMethod(0, true, false);		// enable our datalog
	CHECK(DlogEUT::CallCnt == call_cnt++);
							// Start of Test
	UTLDatalogMethod::DoStartOfTest();
	CHECK(DlogEUT::CallCnt == call_cnt++);		// Will verify that StartOfTest callback was called on DlogEUT
							// End of Test
	UTLDatalogMethod::DoEndOfTest();
	CHECK(DlogEUT::CallCnt == call_cnt++);		// Will verify that EndOfTest  callback was called on DlogEUT
							// ParametricTest
	TMResultM TR(TM_FAIL);
	BoolM ORFail(false);
	SetBinResults(NULL, NULL);
	CHECK(GetBinResults(NULL, NULL) == true);

	FloatM FVal(5);
							// FloatM no pins - Pass
	SetBinResults(NULL, NULL);
	ORFail = false;
	TR = DLOG.Value(FVal, FloatM(2), FloatM(8), "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PT::Rec.GetPins().Valid() == false);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Pass1");
	CHECK(DD_PT::Rec.GetTestID() == 1010);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::Test) == FVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit) == FloatM(2));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit) == FloatM(8));
							// FloatM no pins - Fail Low
	SetBinResults(NULL, NULL);
	FVal = 5;
	ORFail = false;
	TR = DLOG.Value(FVal, FloatM(6), UTL_VOID, "A", "Fail1", FBin1, ORFail, 20);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PT::Rec.GetPins().Valid() == false);
	CHECK(DD_PT::Rec.GetUnits() == "A");
	CHECK(DD_PT::Rec.GetComment() == "Fail1");
	CHECK(DD_PT::Rec.GetTestID() == 1020);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::Test) == FVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit) == FloatM(6));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == false);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit) == UTL_VOID);
							// FloatM no pins - Fail High
	SetBinResults(NULL, NULL);
	FVal = 5;
	ORFail = false;
	TR = DLOG.Value(FVal, UTL_VOID, FloatM(4), "A", "Fail2", FBin2, ORFail, 30);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PT::Rec.GetPins().Valid() == false);
	CHECK(DD_PT::Rec.GetUnits() == "A");
	CHECK(DD_PT::Rec.GetComment() == "Fail2");
	CHECK(DD_PT::Rec.GetTestID() == 1030);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::Test) == FVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == false);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit) == UTL_VOID);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit) == FloatM(4));
							// FloatM no pins - Pass and Fail
	SetBinResults(NULL, NULL);
	ORFail = false;
	FVal = 5;
	FVal[SITE_1] = 9;
	TR = DLOG.Value(FVal, FloatM(2), FloatM(8), "V", "Fail3", FBin3, ORFail, 40);
	CHECK(TR[SITE_1] == TM_FAIL);
	CHECK(TR[SITE_2] == TM_PASS);
	CHECK(ORFail[SITE_1] == true);
	CHECK(ORFail[SITE_2] == false);
	CHECK(GetBinResults(FBin3Obj, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PT::Rec.GetPins().Valid() == false);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Fail3");
	CHECK(DD_PT::Rec.GetTestID() == 1040);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::Test) == FVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit) == FloatM(2));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit) == FloatM(8));
							// FloatM with pins - Pass
	SetBinResults(NULL, NULL);
	FVal = 5;
	ORFail = false;
	TR = DLOG.Value(PGA, FVal, FloatM(2), FloatM(8), "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PT::Rec.GetPins() == PGA);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Pass1");
	CHECK(DD_PT::Rec.GetTestID() == 1010);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::Test) == FVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit) == FloatM(2));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit) == FloatM(8));
							// FloatM with pins - Fail Low
	SetBinResults(NULL, NULL);
	FVal = 5;
	ORFail = false;
	TR = DLOG.Value(PGC, FVal, FloatM(3), UTL_VOID, "A", "Fail1", FBin1, ORFail, 20, ER_FAIL);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PT::Rec.GetPins() == PGC);
	CHECK(DD_PT::Rec.GetUnits() == "A");
	CHECK(DD_PT::Rec.GetComment() == "Fail1");
	CHECK(DD_PT::Rec.GetTestID() == 1020);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::Test) == FVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit) == FloatM(3));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == false);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit) == UTL_VOID);
							// FloatM with pins - Fail High
	SetBinResults(NULL, NULL);
	FVal = 5;
	ORFail = false;
	TR = DLOG.Value(ALLP, FVal, UTL_VOID, FloatM(7), "A", "Fail2", FBin2, ORFail, 30, ER_FAIL);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PT::Rec.GetPins() == ALLP);
	CHECK(DD_PT::Rec.GetUnits() == "A");
	CHECK(DD_PT::Rec.GetComment() == "Fail2");
	CHECK(DD_PT::Rec.GetTestID() == 1030);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::Test) == FVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == false);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit) == UTL_VOID);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit) == FloatM(7));
							// FloatM with pins - Pass and Fail
	SetBinResults(NULL, NULL);
	ORFail = false;
	FVal = 5;
	FVal[SITE_1] = 9;
	TR = DLOG.Value(PGB, FVal, FloatM(2), FloatM(8), "V", "Fail3", FBin3, ORFail, 40);
	CHECK(TR[SITE_1] == TM_FAIL);
	CHECK(TR[SITE_2] == TM_PASS);
	CHECK(ORFail[SITE_1] == true);
	CHECK(ORFail[SITE_2] == false);
	CHECK(GetBinResults(FBin3Obj, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PT::Rec.GetPins() == PGB);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Fail3");
	CHECK(DD_PT::Rec.GetTestID() == 1040);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::Test) == FVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit) == FloatM(2));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit) == FloatM(8));

							// Test DLOG FAIL
	EV_CURTP -> SetDlogFilter(EV_FILTER_FAIL_ONLY);
	UTLDatalogMethod::EnableDatalogMethod(0, true, true);		// enable our datalog
							// FloatM no pins - Pass
	SetBinResults(NULL, NULL);
	FVal = 5;
	ORFail = false;
	TR = DLOG.Value(FVal, FloatM(2), FloatM(8), "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// FloatM no pins - Fail Low
	SetBinResults(NULL, NULL);
	FVal = 5;
	ORFail = false;
	TR = DLOG.Value(FVal, FloatM(6), UTL_VOID, "A", "Fail1", FBin1, ORFail, 20);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PT::Rec.GetPins().Valid() == false);
	CHECK(DD_PT::Rec.GetUnits() == "A");
	CHECK(DD_PT::Rec.GetComment() == "Fail1");
	CHECK(DD_PT::Rec.GetTestID() == 1020);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::Test) == FVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit) == FloatM(6));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == false);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit) == UTL_VOID);
							// FloatM no pins - Fail High
	SetBinResults(NULL, NULL);
	FVal = 5;
	ORFail = false;
	TR = DLOG.Value(FVal, UTL_VOID, FloatM(4), "A", "Fail2", FBin2, ORFail, 30);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PT::Rec.GetPins().Valid() == false);
	CHECK(DD_PT::Rec.GetUnits() == "A");
	CHECK(DD_PT::Rec.GetComment() == "Fail2");
	CHECK(DD_PT::Rec.GetTestID() == 1030);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::Test) == FVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == false);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit) == UTL_VOID);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit) == FloatM(4));
							// FloatM no pins - Pass
	SetBinResults(NULL, NULL);
	FVal = 5;
	ORFail = false;
	TR = DLOG.Value(FVal, FloatM(2), FloatM(8), "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// FloatM no pins - Pass and Fail
	SetBinResults(NULL, NULL);
	ORFail = false;
	FVal = 5;
	FVal[SITE_1] = 9;
	TR = DLOG.Value(FVal, FloatM(2), FloatM(8), "V", "Fail3", FBin3, ORFail, 40);
	CHECK(TR[SITE_1] == TM_FAIL);
	CHECK(TR[SITE_2] == TM_PASS);
	CHECK(ORFail[SITE_1] == true);
	CHECK(ORFail[SITE_2] == false);
	CHECK(GetBinResults(FBin3Obj, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PT::Rec.GetPins().Valid() == false);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Fail3");
	CHECK(DD_PT::Rec.GetTestID() == 1040);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::Test) == FVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit) == FloatM(2));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit) == FloatM(8));
							// FloatM no pins - Pass
	SetBinResults(NULL, NULL);
	FVal = 5;
	ORFail = false;
	TR = DLOG.Value(FVal, FloatM(2), FloatM(8), "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);


							// Test DLOG OFF
	EV_CURTP -> SetDlogFilter(EV_FILTER_OFF);
	UTLDatalogMethod::EnableDatalogMethod(0, false, true);		// disable our datalog
							// FloatM no pins - Pass
	SetBinResults(NULL, NULL);
	ORFail = false;
	TR = DLOG.Value(FVal, FloatM(2), FloatM(8), "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// FloatM no pins - Fail Low
	SetBinResults(NULL, NULL);
	FVal = 5;
	ORFail = false;
	TR = DLOG.Value(FVal, FloatM(6), UTL_VOID, "A", "Fail1", FBin1, ORFail, 20);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// FloatM with pins - Fail Low
	SetBinResults(NULL, NULL);
	FVal = 5;
	ORFail = false;
	TR = DLOG.Value(PGC, FVal, FloatM(3), UTL_VOID, "A", "Fail1", FBin1, ORFail, 20, ER_FAIL);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// FloatM with array of pins - Fail High
	SetBinResults(NULL, NULL);
	FVal = 5;
	ORFail = false;
	TR = DLOG.Value(PGC, FVal, UTL_VOID, FloatM(7), "A", "Fail2", FBin2, ORFail, 30, ER_FAIL);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// FloatM no pins - Pass and Fail
	SetBinResults(NULL, NULL);
	ORFail = false;
	FVal = 5;
	FVal[SITE_1] = 9;
	TR = DLOG.Value(FVal, FloatM(2), FloatM(8), "V", "Fail3", FBin3, ORFail, 40);
	CHECK(TR[SITE_1] == TM_FAIL);
	CHECK(TR[SITE_2] == TM_PASS);
	CHECK(ORFail[SITE_1] == true);
	CHECK(ORFail[SITE_2] == false);
	CHECK(GetBinResults(FBin3Obj, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);

        
							// Invalid bin
	SetBinResults(NULL, NULL);
	ORFail = false;
	FVal = 5;
	FVal[SITE_1] = 9;
	TR = DLOG.Value(FVal, FloatM(2), FloatM(8), "V", "Invalid binning test", "InvalidBin", ORFail, 40);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == false);
     }
    // Check Registering of Test Numbers
    UUT_Block *block = ev_RunTime.GetActiveTestBlock();
    CHECK(block);
    if (block != NULL) {
	UTL_UTest* utest = block->GetParent();
	CHECK(utest);
	if (utest != NULL) {
	    CHECK_EQUAL(4, utest->GetTestNumbers().size());
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(1010));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(1020));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(1030));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(1040));
	}
    }
}

// ***************************************************************************** 

TEST(DlogSingleInt)
{
    int ii = 0;
    {
	ActiveFlow = (EVO_Flow *)EV_CURTP -> GetActiveNewFlow();
    	PatternSetup s1 = RunTime.GetActivePatternSetup();
	if (Dlog1 == NULL) {				// Install our test datalogger
	    Dlog1 = new DlogEUT();
	    UTLDatalogMethod::InstallDatalogMethod(0, "Filter1", *Dlog1, true, true);
	    CHECK(UTLDatalogMethod::DatalogMethodInstalled(0) == true);
	}
	DlogEUT::CallCnt = 0;
	int call_cnt = 0;				// Working variables
	PinML ALLP("AllPins");
	CHECK(ALLP.Valid());
	PinML PGA("ChanA");
	CHECK(PGA.Valid());
	PinML PGB("ChanB");
	CHECK(PGB.Valid());
	PinML PGC("ChanC");
	CHECK(PGC.Valid());
	PinML PGD("ChanD");
	CHECK(PGD.Valid());
	EVO_Bin *PBin1Obj = (EVO_Bin *)TR_FindSymbol(PBin1, EV_BIN);
	CHECK(PBin1Obj != NULL);
	EVO_Bin *PBin2Obj = (EVO_Bin *)TR_FindSymbol(PBin2, EV_BIN);
	CHECK(PBin2Obj != NULL);
	EVO_Bin *FBin1Obj = (EVO_Bin *)TR_FindSymbol(FBin1, EV_BIN);
	CHECK(FBin1Obj != NULL);
	EVO_Bin *FBin2Obj = (EVO_Bin *)TR_FindSymbol(FBin2, EV_BIN);
	CHECK(FBin2Obj != NULL);
	EVO_Bin *FBin3Obj = (EVO_Bin *)TR_FindSymbol(FBin3, EV_BIN);
	CHECK(FBin3Obj != NULL);
	EV_CURTP -> SetMajorId(2000);

							// Test DLOG ON
	EV_CURTP -> SetDlogFilter(EV_FILTER_ON);	
	UTLDatalogMethod::EnableDatalogMethod(0, true, false);		// enable our datalog
	CHECK(DlogEUT::CallCnt == call_cnt++);
							// Start of Test
	UTLDatalogMethod::DoStartOfTest();
	CHECK(DlogEUT::CallCnt == call_cnt++);		// Will verify that StartOfTest callback was called on DlogEUT
							// End of Test
	UTLDatalogMethod::DoEndOfTest();
	CHECK(DlogEUT::CallCnt == call_cnt++);		// Will verify that EndOfTest  callback was called on DlogEUT
							// ParametricTest
	TMResultM TR(TM_FAIL);
	BoolM ORFail(false);
	SetBinResults(NULL, NULL);
	CHECK(GetBinResults(NULL, NULL) == true);

	IntM IVal(5);
							// IntM no pins - Pass
	SetBinResults(NULL, NULL);
	ORFail = false;
	TR = DLOG.Value(IVal, IntM(2), IntM(8), "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_INT);
	CHECK(DD_PT::Rec.GetPins().Valid() == false);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Pass1");
	CHECK(DD_PT::Rec.GetTestID() == 2010);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::Test) == IVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit) == IntM(2));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit) == IntM(8));
							// IntM no pins - Fail Low
	SetBinResults(NULL, NULL);
	IVal = 5;
	ORFail = false;
	TR = DLOG.Value(IVal, IntM(6), UTL_VOID, "A", "Fail1", FBin1, ORFail, 20);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_INT);
	CHECK(DD_PT::Rec.GetPins().Valid() == false);
	CHECK(DD_PT::Rec.GetUnits() == "A");
	CHECK(DD_PT::Rec.GetComment() == "Fail1");
	CHECK(DD_PT::Rec.GetTestID() == 2020);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::Test) == IVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit) == IntM(6));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == false);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit) == UTL_VOID);
							// IntM no pins - Fail High
	SetBinResults(NULL, NULL);
	IVal = 5;
	ORFail = false;
	TR = DLOG.Value(IVal, UTL_VOID, IntM(4), "A", "Fail2", FBin2, ORFail, 30);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_INT);
	CHECK(DD_PT::Rec.GetPins().Valid() == false);
	CHECK(DD_PT::Rec.GetUnits() == "A");
	CHECK(DD_PT::Rec.GetComment() == "Fail2");
	CHECK(DD_PT::Rec.GetTestID() == 2030);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::Test) == IVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == false);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit) == UTL_VOID);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit) == IntM(4));
							// IntM no pins - Pass and Fail
	SetBinResults(NULL, NULL);
	ORFail = false;
	IVal = 5;
	IVal[SITE_1] = 9;
	TR = DLOG.Value(IVal, IntM(2), IntM(8), "V", "Fail3", FBin3, ORFail, 40);
	CHECK(TR[SITE_1] == TM_FAIL);
	CHECK(TR[SITE_2] == TM_PASS);
	CHECK(ORFail[SITE_1] == true);
	CHECK(ORFail[SITE_2] == false);
	CHECK(GetBinResults(FBin3Obj, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_INT);
	CHECK(DD_PT::Rec.GetPins().Valid() == false);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Fail3");
	CHECK(DD_PT::Rec.GetTestID() == 2040);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::Test) == IVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit) == IntM(2));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit) == IntM(8));
							// IntM with pins - Pass
	SetBinResults(NULL, NULL);
	IVal = 5;
	ORFail = false;
	TR = DLOG.Value(PGA, IVal, IntM(2), IntM(8), "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_INT);
	CHECK(DD_PT::Rec.GetPins() == PGA);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Pass1");
	CHECK(DD_PT::Rec.GetTestID() == 2010);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::Test) == IVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit) == IntM(2));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit) == IntM(8));
							// IntM with pins - Fail Low
	SetBinResults(NULL, NULL);
	IVal = 5;
	ORFail = false;
	TR = DLOG.Value(PGC, IVal, IntM(3), UTL_VOID, "A", "Fail1", FBin1, ORFail, 20, ER_FAIL);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_INT);
	CHECK(DD_PT::Rec.GetPins() == PGC);
	CHECK(DD_PT::Rec.GetUnits() == "A");
	CHECK(DD_PT::Rec.GetComment() == "Fail1");
	CHECK(DD_PT::Rec.GetTestID() == 2020);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::Test) == IVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit) == IntM(3));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == false);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit) == UTL_VOID);
							// IntM with array of pins - Fail High
	SetBinResults(NULL, NULL);
	IVal = 5;
	ORFail = false;
	TR = DLOG.Value(ALLP, IVal, UTL_VOID, IntM(7), "A", "Fail2", FBin2, ORFail, 30, ER_FAIL);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_INT);
	CHECK(DD_PT::Rec.GetPins() == ALLP);
	CHECK(DD_PT::Rec.GetUnits() == "A");
	CHECK(DD_PT::Rec.GetComment() == "Fail2");
	CHECK(DD_PT::Rec.GetTestID() == 2030);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::Test) == IVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == false);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit) == UTL_VOID);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit) == IntM(7));
							// IntM with array of pins - Pass and Fail
	SetBinResults(NULL, NULL);
	ORFail = false;
	IVal = 5;
	IVal[SITE_1] = 9;
	TR = DLOG.Value(PGB, IVal, IntM(2), IntM(8), "V", "Fail3", FBin3, ORFail, 40);
	CHECK(TR[SITE_1] == TM_FAIL);
	CHECK(TR[SITE_2] == TM_PASS);
	CHECK(ORFail[SITE_1] == true);
	CHECK(ORFail[SITE_2] == false);
	CHECK(GetBinResults(FBin3Obj, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_INT);
	CHECK(DD_PT::Rec.GetPins() == PGB);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Fail3");
	CHECK(DD_PT::Rec.GetTestID() == 2040);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::Test) == IVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit) == IntM(2));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit) == IntM(8));

							// Test DLOG FAIL
	EV_CURTP -> SetDlogFilter(EV_FILTER_FAIL_ONLY);
	UTLDatalogMethod::EnableDatalogMethod(0, true, true);		// enable our datalog
							// IntM no pins - Pass
	SetBinResults(NULL, NULL);
	IVal = 5;
	ORFail = false;
	TR = DLOG.Value(IVal, IntM(2), IntM(8), "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// IntM no pins - Fail Low
	SetBinResults(NULL, NULL);
	IVal = 5;
	ORFail = false;
	TR = DLOG.Value(IVal, IntM(6), UTL_VOID, "A", "Fail1", FBin1, ORFail, 20);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_INT);
	CHECK(DD_PT::Rec.GetPins().Valid() == false);
	CHECK(DD_PT::Rec.GetUnits() == "A");
	CHECK(DD_PT::Rec.GetComment() == "Fail1");
	CHECK(DD_PT::Rec.GetTestID() == 2020);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::Test) == IVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit) == IntM(6));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == false);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit) == UTL_VOID);
							// IntM no pins - Fail High
	SetBinResults(NULL, NULL);
	IVal = 5;
	ORFail = false;
	TR = DLOG.Value(IVal, UTL_VOID, IntM(4), "A", "Fail2", FBin2, ORFail, 30);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_INT);
	CHECK(DD_PT::Rec.GetPins().Valid() == false);
	CHECK(DD_PT::Rec.GetUnits() == "A");
	CHECK(DD_PT::Rec.GetComment() == "Fail2");
	CHECK(DD_PT::Rec.GetTestID() == 2030);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::Test) == IVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == false);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit) == UTL_VOID);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit) == IntM(4));
							// IntM no pins - Pass
	SetBinResults(NULL, NULL);
	IVal = 5;
	ORFail = false;
	TR = DLOG.Value(IVal, IntM(2), IntM(8), "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// IntM no pins - Pass and Fail
	SetBinResults(NULL, NULL);
	ORFail = false;
	IVal = 5;
	IVal[SITE_1] = 9;
	TR = DLOG.Value(IVal, IntM(2), IntM(8), "V", "Fail3", FBin3, ORFail, 40);
	CHECK(TR[SITE_1] == TM_FAIL);
	CHECK(TR[SITE_2] == TM_PASS);
	CHECK(ORFail[SITE_1] == true);
	CHECK(ORFail[SITE_2] == false);
	CHECK(GetBinResults(FBin3Obj, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_INT);
	CHECK(DD_PT::Rec.GetPins().Valid() == false);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Fail3");
	CHECK(DD_PT::Rec.GetTestID() == 2040);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::Test) == IVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit) == IntM(2));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit) == IntM(8));
							// IntM no pins - Pass
	SetBinResults(NULL, NULL);
	IVal = 5;
	ORFail = false;
	TR = DLOG.Value(IVal, IntM(2), IntM(8), "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);


							// Test DLOG OFF
	EV_CURTP -> SetDlogFilter(EV_FILTER_OFF);
	UTLDatalogMethod::EnableDatalogMethod(0, false, true);		// disable our datalog
							// IntM no pins - Pass
	SetBinResults(NULL, NULL);
	ORFail = false;
	TR = DLOG.Value(IVal, IntM(2), IntM(8), "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// IntM no pins - Fail Low
	SetBinResults(NULL, NULL);
	IVal = 5;
	ORFail = false;
	TR = DLOG.Value(IVal, IntM(6), UTL_VOID, "A", "Fail1", FBin1, ORFail, 20);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// IntM with pins - Fail Low
	SetBinResults(NULL, NULL);
	IVal = 5;
	ORFail = false;
	TR = DLOG.Value(PGC, IVal, IntM(3), UTL_VOID, "A", "Fail1", FBin1, ORFail, 20, ER_FAIL);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// IntM with array of pins - Fail High
	SetBinResults(NULL, NULL);
	IVal = 5;
	ORFail = false;
	TR = DLOG.Value(PGC, IVal, UTL_VOID, IntM(7), "A", "Fail2", FBin2, ORFail, 30, ER_FAIL);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// IntM no pins - Pass and Fail
	SetBinResults(NULL, NULL);
	ORFail = false;
	IVal = 5;
	IVal[SITE_1] = 9;
	TR = DLOG.Value(IVal, IntM(2), IntM(8), "V", "Fail3", FBin3, ORFail, 40);
	CHECK(TR[SITE_1] == TM_FAIL);
	CHECK(TR[SITE_2] == TM_PASS);
	CHECK(ORFail[SITE_1] == true);
	CHECK(ORFail[SITE_2] == false);
	CHECK(GetBinResults(FBin3Obj, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
     }
}

// ***************************************************************************** 

TEST(DlogSingleUnsigned)
{
    int ii = 0;
    {
	ActiveFlow = (EVO_Flow *)EV_CURTP -> GetActiveNewFlow();
    	PatternSetup s1 = RunTime.GetActivePatternSetup();
	if (Dlog1 == NULL) {				// Install our test datalogger
	    Dlog1 = new DlogEUT();
	    UTLDatalogMethod::InstallDatalogMethod(0, "Filter1", *Dlog1, true, true);
	    CHECK(UTLDatalogMethod::DatalogMethodInstalled(0) == true);
	}
	DlogEUT::CallCnt = 0;
	int call_cnt = 0;				// Working variables
	PinML ALLP("AllPins");
	CHECK(ALLP.Valid());
	PinML PGA("ChanA");
	CHECK(PGA.Valid());
	PinML PGB("ChanB");
	CHECK(PGB.Valid());
	PinML PGC("ChanC");
	CHECK(PGC.Valid());
	PinML PGD("ChanD");
	CHECK(PGD.Valid());
	EVO_Bin *PBin1Obj = (EVO_Bin *)TR_FindSymbol(PBin1, EV_BIN);
	CHECK(PBin1Obj != NULL);
	EVO_Bin *PBin2Obj = (EVO_Bin *)TR_FindSymbol(PBin2, EV_BIN);
	CHECK(PBin2Obj != NULL);
	EVO_Bin *FBin1Obj = (EVO_Bin *)TR_FindSymbol(FBin1, EV_BIN);
	CHECK(FBin1Obj != NULL);
	EVO_Bin *FBin2Obj = (EVO_Bin *)TR_FindSymbol(FBin2, EV_BIN);
	CHECK(FBin2Obj != NULL);
	EVO_Bin *FBin3Obj = (EVO_Bin *)TR_FindSymbol(FBin3, EV_BIN);
	CHECK(FBin3Obj != NULL);
	EV_CURTP -> SetMajorId(3000);

							// Test DLOG ON
	EV_CURTP -> SetDlogFilter(EV_FILTER_ON);	
	UTLDatalogMethod::EnableDatalogMethod(0, true, false);		// enable our datalog
	CHECK(DlogEUT::CallCnt == call_cnt++);
							// Start of Test
	UTLDatalogMethod::DoStartOfTest();
	CHECK(DlogEUT::CallCnt == call_cnt++);		// Will verify that StartOfTest callback was called on DlogEUT
							// End of Test
	UTLDatalogMethod::DoEndOfTest();
	CHECK(DlogEUT::CallCnt == call_cnt++);		// Will verify that EndOfTest  callback was called on DlogEUT
							// ParametricTest
	TMResultM TR(TM_FAIL);
	BoolM ORFail(false);
	SetBinResults(NULL, NULL);
	CHECK(GetBinResults(NULL, NULL) == true);

	UnsignedM UVal(5);
							// UnsignedM no pins - Pass
	SetBinResults(NULL, NULL);
	ORFail = false;
	TR = DLOG.Value(UVal, UnsignedM(2), UnsignedM(8), "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_UINT);
	CHECK(DD_PT::Rec.GetPins().Valid() == false);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Pass1");
	CHECK(DD_PT::Rec.GetTestID() == 3010);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test) == UVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit) == UnsignedM(2));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit) == UnsignedM(8));
							// UnsignedM no pins - Fail Low
	SetBinResults(NULL, NULL);
	UVal = 5;
	ORFail = false;
	TR = DLOG.Value(UVal, UnsignedM(6), UTL_VOID, "A", "Fail1", FBin1, ORFail, 20);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_UINT);
	CHECK(DD_PT::Rec.GetPins().Valid() == false);
	CHECK(DD_PT::Rec.GetUnits() == "A");
	CHECK(DD_PT::Rec.GetComment() == "Fail1");
	CHECK(DD_PT::Rec.GetTestID() == 3020);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test) == UVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit) == UnsignedM(6));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == false);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit) == UTL_VOID);
							// UnsignedM no pins - Fail High
	SetBinResults(NULL, NULL);
	UVal = 5;
	ORFail = false;
	TR = DLOG.Value(UVal, UTL_VOID, UnsignedM(4), "A", "Fail2", FBin2, ORFail, 30);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_UINT);
	CHECK(DD_PT::Rec.GetPins().Valid() == false);
	CHECK(DD_PT::Rec.GetUnits() == "A");
	CHECK(DD_PT::Rec.GetComment() == "Fail2");
	CHECK(DD_PT::Rec.GetTestID() == 3030);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test) == UVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == false);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit) == UTL_VOID);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit) == UnsignedM(4));
							// UnsignedM no pins - Pass and Fail
	SetBinResults(NULL, NULL);
	ORFail = false;
	UVal = 5;
	UVal[SITE_1] = 9;
	TR = DLOG.Value(UVal, UnsignedM(2), UnsignedM(8), "V", "Fail3", FBin3, ORFail, 40);
	CHECK(TR[SITE_1] == TM_FAIL);
	CHECK(TR[SITE_2] == TM_PASS);
	CHECK(ORFail[SITE_1] == true);
	CHECK(ORFail[SITE_2] == false);
	CHECK(GetBinResults(FBin3Obj, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_UINT);
	CHECK(DD_PT::Rec.GetPins().Valid() == false);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Fail3");
	CHECK(DD_PT::Rec.GetTestID() == 3040);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test) == UVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit) == UnsignedM(2));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit) == UnsignedM(8));
							// UnsignedM with pins - Pass
	SetBinResults(NULL, NULL);
	UVal = 5;
	ORFail = false;
	TR = DLOG.Value(PGA, UVal, UnsignedM(2), UnsignedM(8), "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_UINT);
	CHECK(DD_PT::Rec.GetPins() == PGA);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Pass1");
	CHECK(DD_PT::Rec.GetTestID() == 3010);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test) == UVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit) == UnsignedM(2));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit) == UnsignedM(8));
							// UnsignedM with pins - Fail Low
	SetBinResults(NULL, NULL);
	UVal = 5;
	ORFail = false;
	TR = DLOG.Value(PGC, UVal, UnsignedM(3), UTL_VOID, "A", "Fail1", FBin1, ORFail, 20, ER_FAIL);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_UINT);
	CHECK(DD_PT::Rec.GetPins() == PGC);
	CHECK(DD_PT::Rec.GetUnits() == "A");
	CHECK(DD_PT::Rec.GetComment() == "Fail1");
	CHECK(DD_PT::Rec.GetTestID() == 3020);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test) == UVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit) == UnsignedM(3));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == false);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit) == UTL_VOID);
							// UnsignedM with array of pins - Fail High
	SetBinResults(NULL, NULL);
	UVal = 5;
	ORFail = false;
	TR = DLOG.Value(ALLP, UVal, UTL_VOID, UnsignedM(7), "A", "Fail2", FBin2, ORFail, 30, ER_FAIL);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_UINT);
	CHECK(DD_PT::Rec.GetPins() == ALLP);
	CHECK(DD_PT::Rec.GetUnits() == "A");
	CHECK(DD_PT::Rec.GetComment() == "Fail2");
	CHECK(DD_PT::Rec.GetTestID() == 3030);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test) == UVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == false);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit) == UTL_VOID);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit) == UnsignedM(7));
							// UnsignedM with array of pins - Pass and Fail
	SetBinResults(NULL, NULL);
	ORFail = false;
	UVal = 5;
	UVal[SITE_1] = 9;
	TR = DLOG.Value(PGB, UVal, UnsignedM(2), UnsignedM(8), "V", "Fail3", FBin3, ORFail, 40);
	CHECK(TR[SITE_1] == TM_FAIL);
	CHECK(TR[SITE_2] == TM_PASS);
	CHECK(ORFail[SITE_1] == true);
	CHECK(ORFail[SITE_2] == false);
	CHECK(GetBinResults(FBin3Obj, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_UINT);
	CHECK(DD_PT::Rec.GetPins() == PGB);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Fail3");
	CHECK(DD_PT::Rec.GetTestID() == 3040);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test) == UVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit) == UnsignedM(2));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit) == UnsignedM(8));

							// Test DLOG FAIL
	EV_CURTP -> SetDlogFilter(EV_FILTER_FAIL_ONLY);
	UTLDatalogMethod::EnableDatalogMethod(0, true, true);		// enable our datalog
							// UnsignedM no pins - Pass
	SetBinResults(NULL, NULL);
	UVal = 5;
	ORFail = false;
	TR = DLOG.Value(UVal, UnsignedM(2), UnsignedM(8), "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// UnsignedM no pins - Fail Low
	SetBinResults(NULL, NULL);
	UVal = 5;
	ORFail = false;
	TR = DLOG.Value(UVal, UnsignedM(6), UTL_VOID, "A", "Fail1", FBin1, ORFail, 20);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_UINT);
	CHECK(DD_PT::Rec.GetPins().Valid() == false);
	CHECK(DD_PT::Rec.GetUnits() == "A");
	CHECK(DD_PT::Rec.GetComment() == "Fail1");
	CHECK(DD_PT::Rec.GetTestID() == 3020);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test) == UVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit) == UnsignedM(6));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == false);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit) == UTL_VOID);
							// UnsignedM no pins - Fail High
	SetBinResults(NULL, NULL);
	UVal = 5;
	ORFail = false;
	TR = DLOG.Value(UVal, UTL_VOID, UnsignedM(4), "A", "Fail2", FBin2, ORFail, 30);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_UINT);
	CHECK(DD_PT::Rec.GetPins().Valid() == false);
	CHECK(DD_PT::Rec.GetUnits() == "A");
	CHECK(DD_PT::Rec.GetComment() == "Fail2");
	CHECK(DD_PT::Rec.GetTestID() == 3030);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test) == UVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == false);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit) == UTL_VOID);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit) == UnsignedM(4));
							// UnsignedM no pins - Pass
	SetBinResults(NULL, NULL);
	UVal = 5;
	ORFail = false;
	TR = DLOG.Value(UVal, UnsignedM(2), UnsignedM(8), "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// UnsignedM no pins - Pass and Fail
	SetBinResults(NULL, NULL);
	ORFail = false;
	UVal = 5;
	UVal[SITE_1] = 9;
	TR = DLOG.Value(UVal, UnsignedM(2), UnsignedM(8), "V", "Fail3", FBin3, ORFail, 40);
	CHECK(TR[SITE_1] == TM_FAIL);
	CHECK(TR[SITE_2] == TM_PASS);
	CHECK(ORFail[SITE_1] == true);
	CHECK(ORFail[SITE_2] == false);
	CHECK(GetBinResults(FBin3Obj, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_UINT);
	CHECK(DD_PT::Rec.GetPins().Valid() == false);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Fail3");
	CHECK(DD_PT::Rec.GetTestID() == 3040);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test) == UVal);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit) == UnsignedM(2));
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit) == UnsignedM(8));
							// UnsignedM no pins - Pass
	SetBinResults(NULL, NULL);
	UVal = 5;
	ORFail = false;
	TR = DLOG.Value(UVal, UnsignedM(2), UnsignedM(8), "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);


							// Test DLOG OFF
	EV_CURTP -> SetDlogFilter(EV_FILTER_OFF);
	UTLDatalogMethod::EnableDatalogMethod(0, false, true);		// disable our datalog
							// UnsignedM no pins - Pass
	SetBinResults(NULL, NULL);
	ORFail = false;
	TR = DLOG.Value(UVal, UnsignedM(2), UnsignedM(8), "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// UnsignedM no pins - Fail Low
	SetBinResults(NULL, NULL);
	UVal = 5;
	ORFail = false;
	TR = DLOG.Value(UVal, UnsignedM(6), UTL_VOID, "A", "Fail1", FBin1, ORFail, 20);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// UnsignedM with pins - Fail Low
	SetBinResults(NULL, NULL);
	UVal = 5;
	ORFail = false;
	TR = DLOG.Value(PGC, UVal, UnsignedM(3), UTL_VOID, "A", "Fail1", FBin1, ORFail, 20, ER_FAIL);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// UnsignedM with array of pins - Fail High
	SetBinResults(NULL, NULL);
	UVal = 5;
	ORFail = false;
	TR = DLOG.Value(PGC, UVal, UTL_VOID, UnsignedM(7), "A", "Fail2", FBin2, ORFail, 30, ER_FAIL);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// UnsignedM no pins - Pass and Fail
	SetBinResults(NULL, NULL);
	ORFail = false;
	UVal = 5;
	UVal[SITE_1] = 9;
	TR = DLOG.Value(UVal, UnsignedM(2), UnsignedM(8), "V", "Fail3", FBin3, ORFail, 40);
	CHECK(TR[SITE_1] == TM_FAIL);
	CHECK(TR[SITE_2] == TM_PASS);
	CHECK(ORFail[SITE_1] == true);
	CHECK(ORFail[SITE_2] == false);
	CHECK(GetBinResults(FBin3Obj, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
     }
}

// ***************************************************************************** 

template<class STV, class SV> void SetSV(const SITE site, STV &Val, SV S1, SV S2, SV S3, SV S4)
{
    Val[site][0] = S1;
    Val[site][1] = S2;
    Val[site][2] = S3;
    Val[site][3] = S4;
}

template<class STV, class SV> void SetSV(STV &Val, SV S1, SV S2, SV S3, SV S4)
{
    Val.SetValue(0, S1);
    Val.SetValue(1, S2);
    Val.SetValue(2, S3);
    Val.SetValue(3, S4);
}

bool ORStat(const BoolS1D &Stat, bool s1, bool s2, bool s3, bool s4)
{
    if ((Stat[0] == s1) && (Stat[1] == s2) && (Stat[2] == s3) && (Stat[3] == s4))
	return true;
    return false;
}

// ***************************************************************************** 

TEST(DlogArrayFloat)
{
    ClearBlockTestNumbers();
    int ii = 0;
    {
	ActiveFlow = (EVO_Flow *)EV_CURTP -> GetActiveNewFlow();
    	PatternSetup s1 = RunTime.GetActivePatternSetup();
	if (Dlog1 == NULL) {				// Install our test datalogger
	    Dlog1 = new DlogEUT();
	    UTLDatalogMethod::InstallDatalogMethod(0, "Filter1", *Dlog1, true, true);
	    CHECK(UTLDatalogMethod::DatalogMethodInstalled(0) == true);
	}
	DlogEUT::CallCnt = 0;
	int call_cnt = 0;				// Working variables
	PinML FOURP("FourPins");
	CHECK(FOURP.Valid());
	PinML PGA("ChanA4Pin");
	CHECK(PGA.Valid());
	PinML PGB("ChanB4Pin");
	CHECK(PGB.Valid());
	PinML PGC("ChanC4Pin");
	CHECK(PGC.Valid());
	PinML PGD("ChanD4Pin");
	CHECK(PGD.Valid());
	EVO_Bin *PBin1Obj = (EVO_Bin *)TR_FindSymbol(PBin1, EV_BIN);
	CHECK(PBin1Obj != NULL);
	EVO_Bin *PBin2Obj = (EVO_Bin *)TR_FindSymbol(PBin2, EV_BIN);
	CHECK(PBin2Obj != NULL);
	EVO_Bin *FBin1Obj = (EVO_Bin *)TR_FindSymbol(FBin1, EV_BIN);
	CHECK(FBin1Obj != NULL);
	EVO_Bin *FBin2Obj = (EVO_Bin *)TR_FindSymbol(FBin2, EV_BIN);
	CHECK(FBin2Obj != NULL);
	EVO_Bin *FBin3Obj = (EVO_Bin *)TR_FindSymbol(FBin3, EV_BIN);
	CHECK(FBin3Obj != NULL);
	EV_CURTP -> SetMajorId(1000);

							// Test DLOG ON
	EV_CURTP -> SetDlogFilter(EV_FILTER_ON);	
	UTLDatalogMethod::EnableDatalogMethod(0, true, false);		// enable our datalog
	CHECK(DlogEUT::CallCnt == call_cnt++);
							// Start of Test
	UTLDatalogMethod::DoStartOfTest();
	CHECK(DlogEUT::CallCnt == call_cnt++);		// Will verify that StartOfTest callback was called on DlogEUT
							// End of Test
	UTLDatalogMethod::DoEndOfTest();
	CHECK(DlogEUT::CallCnt == call_cnt++);		// Will verify that EndOfTest  callback was called on DlogEUT
							// ParametricTest
	TMResultM TR(TM_FAIL);
	BoolM1D ORFail(4, false);
	SetBinResults(NULL, NULL);
	CHECK(GetBinResults(NULL, NULL) == true);

	FloatM1D FVal(4, 5);
	FloatM1D LL(4, 2);
	FloatM1D LH(4, 8);
	SetSV(LL, 2, 3, 4, 5);
	SetSV(LH, 4, 5, 6, 7);
							// FloatM1D with pins - Pass
	SetBinResults(NULL, NULL);
	SetSV(FVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(PGA, FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PTA::Rec.GetPins() == PGA);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Pass1");
	CHECK(DD_PTA::Rec.GetTestID() == 1010);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test) == FVal);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit) == LL);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit) == LH);
							// FloatM1D with pins - Fail Low
	SetBinResults(NULL, NULL);
	SetSV(FVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(PGC, FVal, LL, UTL_VOID, "A", "Fail1", FBin1, ORFail, 20, ER_FAIL);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PTA::Rec.GetPins() == PGC);
	CHECK(DD_PTA::Rec.GetUnits() == "A");
	CHECK(DD_PTA::Rec.GetComment() == "Fail1");
	CHECK(DD_PTA::Rec.GetTestID() == 1020);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test) == FVal);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit) == LL);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == false);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit) == UTL_VOID);
							// FloatM1D with pins - Fail High
	SetBinResults(NULL, NULL);
	SetSV(FVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(FOURP, FVal, UTL_VOID, LH, "A", "Fail2", FBin2, ORFail, 30, ER_FAIL);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PTA::Rec.GetPins() == FOURP);
	CHECK(DD_PTA::Rec.GetUnits() == "A");
	CHECK(DD_PTA::Rec.GetComment() == "Fail2");
	CHECK(DD_PTA::Rec.GetTestID() == 1030);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test) == FVal);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == false);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit) == UTL_VOID);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit) == LH);
							// FloatM1D with pins - Pass and Fail
	SetBinResults(NULL, NULL);
	ORFail = false;
	SetSV(FVal, 3, 4, 5, 6);
	SetSV(SITE_1, FVal, 3, 4, 1, 6);
	TR = DLOG.Value(PGB, FVal, LL, LH, "V", "Fail3", FBin3, ORFail, 40);
	CHECK(TR[SITE_1] == TM_FAIL);
	CHECK(TR[SITE_2] == TM_PASS);
	CHECK(ORStat(ORFail[SITE_1], false, false, true, false) == true);
	CHECK(ORFail[SITE_2] == false);
	CHECK(GetBinResults(FBin3Obj, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PTA::Rec.GetPins() == PGB);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Fail3");
	CHECK(DD_PTA::Rec.GetTestID() == 1040);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test) == FVal);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit) == LL);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit) == LH);

							// Test DLOG FAIL
	EV_CURTP -> SetDlogFilter(EV_FILTER_FAIL_ONLY);
	UTLDatalogMethod::EnableDatalogMethod(0, true, true);		// enable our datalog
							// FloatM1D with pins - Pass
	SetBinResults(NULL, NULL);
	SetSV(FVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(PGB, FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// FloatM1D with pins - Fail Low
	SetBinResults(NULL, NULL);
	SetSV(FVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(PGA, FVal, LH, UTL_VOID, "A", "Fail1", FBin1, ORFail, 20);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PTA::Rec.GetPins() == PGA);
	CHECK(DD_PTA::Rec.GetUnits() == "A");
	CHECK(DD_PTA::Rec.GetComment() == "Fail1");
	CHECK(DD_PTA::Rec.GetTestID() == 1020);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test) == FVal);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit) == LH);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == false);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit) == UTL_VOID);
							// FloatM1D with pins - Fail High
	SetBinResults(NULL, NULL);
	SetSV(FVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(UTL_VOID, FVal, UTL_VOID, LL, "A", "Fail2", FBin2, ORFail, 30);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PTA::Rec.GetPins().Valid() == false);
	CHECK(DD_PTA::Rec.GetUnits() == "A");
	CHECK(DD_PTA::Rec.GetComment() == "Fail2");
	CHECK(DD_PTA::Rec.GetTestID() == 1030);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test) == FVal);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == false);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit) == UTL_VOID);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit) == LL);
							// FloatM1D with pins - Pass
	SetBinResults(NULL, NULL);
	SetSV(FVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(PGD, FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// FloatM1D with pins - Pass and Fail
	SetBinResults(NULL, NULL);
	ORFail = false;
	SetSV(FVal, 3, 4, 5, 6);
	SetSV(SITE_1, FVal, 3, 9, 5, 6);
	TR = DLOG.Value(PGB, FVal, LL, LH, "V", "Fail3", FBin3, ORFail, 40);
	CHECK(TR[SITE_1] == TM_FAIL);
	CHECK(TR[SITE_2] == TM_PASS);
	CHECK(ORStat(ORFail[SITE_1], false, true, false, false) == true);
	CHECK(ORFail[SITE_2] == false);
	CHECK(GetBinResults(FBin3Obj, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PTA::Rec.GetPins() == PGB);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Fail3");
	CHECK(DD_PTA::Rec.GetTestID() == 1040);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test) == FVal);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit) == LL);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit) == LH);
							// FloatM1D with pins - Pass
	SetBinResults(NULL, NULL);
	SetSV(FVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(PGC, FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);


							// Test DLOG OFF
	EV_CURTP -> SetDlogFilter(EV_FILTER_OFF);
	UTLDatalogMethod::EnableDatalogMethod(0, false, true);		// disable our datalog
							// FloatM1D with pins - Pass
	SetBinResults(NULL, NULL);
	ORFail = false;
	TR = DLOG.Value(PGA, FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// FloatM1D with pins - Fail Low, expect Fail
	SetBinResults(NULL, NULL);
	SetSV(FVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(PGC, FVal, LH, UTL_VOID, "A", "Fail1", FBin1, ORFail, 20, ER_FAIL);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// FloatM1D with pins - Fail High, expect Fail
	SetBinResults(NULL, NULL);
	SetSV(FVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(FOURP, FVal, UTL_VOID, LL, "A", "Fail2", FBin2, ORFail, 30, ER_FAIL);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// FloatM1D with pins - Pass and Fail
	SetBinResults(NULL, NULL);
	ORFail = false;
	SetSV(FVal, 3, 4, 5, 6);
	FVal[SITE_1] = 1;
	TR = DLOG.Value(UTL_VOID, FVal, LL, LH, "V", "Fail3", FBin3, ORFail, 40);
	CHECK(TR[SITE_1] == TM_FAIL);
	CHECK(TR[SITE_2] == TM_PASS);
	CHECK(ORFail[SITE_1] == true);
	CHECK(ORFail[SITE_2] == false);
	CHECK(GetBinResults(FBin3Obj, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);

							// Invalid bin
	SetBinResults(NULL, NULL);
	ORFail = false;
	SetSV(FVal, 3, 4, 5, 6);
	FVal[SITE_1] = 1;
	TR = DLOG.Value(UTL_VOID, FVal, LL, LH, "V", "Invaid binning test", "InvalidBin", ORFail, 40);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == false);

        // UTL_VOID MinorID
	EV_CURTP->SetDlogFilter(EV_FILTER_ON);	
	UTLDatalogMethod::EnableDatalogMethod(0, true, false); // enable our datalog
	SetBinResults(NULL, NULL);
	SetSV(FVal, 3, 4, 5, 6);
	TR = DLOG.Value(UTL_VOID, FVal, UTL_VOID, LL, "A");
	CHECK_EQUAL(1041, DD_PTA::Rec.GetTestID());
	TR = DLOG.Value(UTL_VOID, FVal, UTL_VOID, LL, "A");
	CHECK_EQUAL(1042, DD_PTA::Rec.GetTestID());
	TR = DLOG.Value(UTL_VOID, FVal, UTL_VOID, LL, "A");
	CHECK_EQUAL(1043, DD_PTA::Rec.GetTestID());
    }

    // Check Registering of Test Numbers
    UUT_Block *block = ev_RunTime.GetActiveTestBlock();
    CHECK(block);
    if (block != NULL) {
	UTL_UTest* utest = block->GetParent();
	CHECK(utest);
	if (utest != NULL) {
	    CHECK_EQUAL(7, utest->GetTestNumbers().size());
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(1010));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(1020));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(1030));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(1040));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(1041));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(1042));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(1043));
	}
    }
}

// ***************************************************************************** 

TEST(DlogArrayInt)
{
    int ii = 0;
    {
	ActiveFlow = (EVO_Flow *)EV_CURTP -> GetActiveNewFlow();
    	PatternSetup s1 = RunTime.GetActivePatternSetup();
	if (Dlog1 == NULL) {				// Install our test datalogger
	    Dlog1 = new DlogEUT();
	    UTLDatalogMethod::InstallDatalogMethod(0, "Filter1", *Dlog1, true, true);
	    CHECK(UTLDatalogMethod::DatalogMethodInstalled(0) == true);
	}
	DlogEUT::CallCnt = 0;
	int call_cnt = 0;				// Working variables
	PinML FOURP("FourPins");
	CHECK(FOURP.Valid());
	PinML PGA("ChanA4Pin");
	CHECK(PGA.Valid());
	PinML PGB("ChanB4Pin");
	CHECK(PGB.Valid());
	PinML PGC("ChanC4Pin");
	CHECK(PGC.Valid());
	PinML PGD("ChanD4Pin");
	CHECK(PGD.Valid());
	EVO_Bin *PBin1Obj = (EVO_Bin *)TR_FindSymbol(PBin1, EV_BIN);
	CHECK(PBin1Obj != NULL);
	EVO_Bin *PBin2Obj = (EVO_Bin *)TR_FindSymbol(PBin2, EV_BIN);
	CHECK(PBin2Obj != NULL);
	EVO_Bin *FBin1Obj = (EVO_Bin *)TR_FindSymbol(FBin1, EV_BIN);
	CHECK(FBin1Obj != NULL);
	EVO_Bin *FBin2Obj = (EVO_Bin *)TR_FindSymbol(FBin2, EV_BIN);
	CHECK(FBin2Obj != NULL);
	EVO_Bin *FBin3Obj = (EVO_Bin *)TR_FindSymbol(FBin3, EV_BIN);
	CHECK(FBin3Obj != NULL);
	EV_CURTP -> SetMajorId(1000);

							// Test DLOG ON
	EV_CURTP -> SetDlogFilter(EV_FILTER_ON);	
	UTLDatalogMethod::EnableDatalogMethod(0, true, false);		// enable our datalog
	CHECK(DlogEUT::CallCnt == call_cnt++);
							// Start of Test
	UTLDatalogMethod::DoStartOfTest();
	CHECK(DlogEUT::CallCnt == call_cnt++);		// Will verify that StartOfTest callback was called on DlogEUT
							// End of Test
	UTLDatalogMethod::DoEndOfTest();
	CHECK(DlogEUT::CallCnt == call_cnt++);		// Will verify that EndOfTest  callback was called on DlogEUT
							// ParametricTest
	TMResultM TR(TM_FAIL);
	BoolM1D ORFail(4, false);
	SetBinResults(NULL, NULL);
	CHECK(GetBinResults(NULL, NULL) == true);

	IntM1D IVal(4, 5);
	IntM1D LL(4, 2);
	IntM1D LH(4, 8);
	SetSV(LL, 2, 3, 4, 5);
	SetSV(LH, 4, 5, 6, 7);
							// IntM1D with pins - Pass
	SetBinResults(NULL, NULL);
	SetSV(IVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(PGA, IVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_INT);
	CHECK(DD_PTA::Rec.GetPins() == PGA);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Pass1");
	CHECK(DD_PTA::Rec.GetTestID() == 1010);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test) == IVal);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit) == LL);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit) == LH);
							// IntM1D with pins - Fail Low
	SetBinResults(NULL, NULL);
	SetSV(IVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(PGC, IVal, LL, UTL_VOID, "A", "Fail1", FBin1, ORFail, 20, ER_FAIL);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_INT);
	CHECK(DD_PTA::Rec.GetPins() == PGC);
	CHECK(DD_PTA::Rec.GetUnits() == "A");
	CHECK(DD_PTA::Rec.GetComment() == "Fail1");
	CHECK(DD_PTA::Rec.GetTestID() == 1020);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test) == IVal);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit) == LL);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == false);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit) == UTL_VOID);
							// IntM1D with pins - Fail High
	SetBinResults(NULL, NULL);
	SetSV(IVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(FOURP, IVal, UTL_VOID, LH, "A", "Fail2", FBin2, ORFail, 30, ER_FAIL);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_INT);
	CHECK(DD_PTA::Rec.GetPins() == FOURP);
	CHECK(DD_PTA::Rec.GetUnits() == "A");
	CHECK(DD_PTA::Rec.GetComment() == "Fail2");
	CHECK(DD_PTA::Rec.GetTestID() == 1030);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test) == IVal);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == false);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit) == UTL_VOID);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit) == LH);
							// IntM1D with pins - Pass and Fail
	SetBinResults(NULL, NULL);
	ORFail = false;
	SetSV(IVal, 3, 4, 5, 6);
	SetSV(SITE_1, IVal, 3, 4, 1, 6);
	TR = DLOG.Value(PGB, IVal, LL, LH, "V", "Fail3", FBin3, ORFail, 40);
	CHECK(TR[SITE_1] == TM_FAIL);
	CHECK(TR[SITE_2] == TM_PASS);
	CHECK(ORStat(ORFail[SITE_1], false, false, true, false) == true);
	CHECK(ORFail[SITE_2] == false);
	CHECK(GetBinResults(FBin3Obj, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_INT);
	CHECK(DD_PTA::Rec.GetPins() == PGB);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Fail3");
	CHECK(DD_PTA::Rec.GetTestID() == 1040);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test) == IVal);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit) == LL);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit) == LH);

							// Test DLOG FAIL
	EV_CURTP -> SetDlogFilter(EV_FILTER_FAIL_ONLY);
	UTLDatalogMethod::EnableDatalogMethod(0, true, true);		// enable our datalog
							// IntM1D with pins - Pass
	SetBinResults(NULL, NULL);
	SetSV(IVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(PGB, IVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// IntM1D with pins - Fail Low
	SetBinResults(NULL, NULL);
	SetSV(IVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(PGA, IVal, LH, UTL_VOID, "A", "Fail1", FBin1, ORFail, 20);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_INT);
	CHECK(DD_PTA::Rec.GetPins() == PGA);
	CHECK(DD_PTA::Rec.GetUnits() == "A");
	CHECK(DD_PTA::Rec.GetComment() == "Fail1");
	CHECK(DD_PTA::Rec.GetTestID() == 1020);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test) == IVal);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit) == LH);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == false);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit) == UTL_VOID);
							// IntM1D with pins - Fail High
	SetBinResults(NULL, NULL);
	SetSV(IVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(UTL_VOID, IVal, UTL_VOID, LL, "A", "Fail2", FBin2, ORFail, 30);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_INT);
	CHECK(DD_PTA::Rec.GetPins().Valid() == false);
	CHECK(DD_PTA::Rec.GetUnits() == "A");
	CHECK(DD_PTA::Rec.GetComment() == "Fail2");
	CHECK(DD_PTA::Rec.GetTestID() == 1030);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test) == IVal);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == false);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit) == UTL_VOID);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit) == LL);
							// IntM1D with pins - Pass
	SetBinResults(NULL, NULL);
	SetSV(IVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(PGD, IVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// IntM1D with pins - Pass and Fail
	SetBinResults(NULL, NULL);
	ORFail = false;
	SetSV(IVal, 3, 4, 5, 6);
	SetSV(SITE_1, IVal, 3, 9, 5, 6);
	TR = DLOG.Value(PGB, IVal, LL, LH, "V", "Fail3", FBin3, ORFail, 40);
	CHECK(TR[SITE_1] == TM_FAIL);
	CHECK(TR[SITE_2] == TM_PASS);
	CHECK(ORStat(ORFail[SITE_1], false, true, false, false) == true);
	CHECK(ORFail[SITE_2] == false);
	CHECK(GetBinResults(FBin3Obj, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_INT);
	CHECK(DD_PTA::Rec.GetPins() == PGB);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Fail3");
	CHECK(DD_PTA::Rec.GetTestID() == 1040);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test) == IVal);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit) == LL);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit) == LH);
							// IntM1D with pins - Pass
	SetBinResults(NULL, NULL);
	SetSV(IVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(PGC, IVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);


							// Test DLOG OFF
	EV_CURTP -> SetDlogFilter(EV_FILTER_OFF);
	UTLDatalogMethod::EnableDatalogMethod(0, false, true);		// disable our datalog
							// IntM1D with pins - Pass
	SetBinResults(NULL, NULL);
	ORFail = false;
	TR = DLOG.Value(PGA, IVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// IntM1D with pins - Fail Low, expect Fail
	SetBinResults(NULL, NULL);
	SetSV(IVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(PGC, IVal, LH, UTL_VOID, "A", "Fail1", FBin1, ORFail, 20, ER_FAIL);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// IntM1D with pins - Fail High, expect Fail
	SetBinResults(NULL, NULL);
	SetSV(IVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(FOURP, IVal, UTL_VOID, LL, "A", "Fail2", FBin2, ORFail, 30, ER_FAIL);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// IntM1D with pins - Pass and Fail
	SetBinResults(NULL, NULL);
	ORFail = false;
	SetSV(IVal, 3, 4, 5, 6);
	IVal[SITE_1] = 1;
	TR = DLOG.Value(UTL_VOID, IVal, LL, LH, "V", "Fail3", FBin3, ORFail, 40);
	CHECK(TR[SITE_1] == TM_FAIL);
	CHECK(TR[SITE_2] == TM_PASS);
	CHECK(ORFail[SITE_1] == true);
	CHECK(ORFail[SITE_2] == false);
	CHECK(GetBinResults(FBin3Obj, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
    }
}

// ***************************************************************************** 

TEST(DlogArrayUnsigned)
{
    int ii = 0;
    {
	ActiveFlow = (EVO_Flow *)EV_CURTP -> GetActiveNewFlow();
    	PatternSetup s1 = RunTime.GetActivePatternSetup();
	if (Dlog1 == NULL) {				// Install our test datalogger
	    Dlog1 = new DlogEUT();
	    UTLDatalogMethod::InstallDatalogMethod(0, "Filter1", *Dlog1, true, true);
	    CHECK(UTLDatalogMethod::DatalogMethodInstalled(0) == true);
	}
	DlogEUT::CallCnt = 0;
	int call_cnt = 0;				// Working variables
	PinML FOURP("FourPins");
	CHECK(FOURP.Valid());
	PinML PGA("ChanA4Pin");
	CHECK(PGA.Valid());
	PinML PGB("ChanB4Pin");
	CHECK(PGB.Valid());
	PinML PGC("ChanC4Pin");
	CHECK(PGC.Valid());
	PinML PGD("ChanD4Pin");
	CHECK(PGD.Valid());
	EVO_Bin *PBin1Obj = (EVO_Bin *)TR_FindSymbol(PBin1, EV_BIN);
	CHECK(PBin1Obj != NULL);
	EVO_Bin *PBin2Obj = (EVO_Bin *)TR_FindSymbol(PBin2, EV_BIN);
	CHECK(PBin2Obj != NULL);
	EVO_Bin *FBin1Obj = (EVO_Bin *)TR_FindSymbol(FBin1, EV_BIN);
	CHECK(FBin1Obj != NULL);
	EVO_Bin *FBin2Obj = (EVO_Bin *)TR_FindSymbol(FBin2, EV_BIN);
	CHECK(FBin2Obj != NULL);
	EVO_Bin *FBin3Obj = (EVO_Bin *)TR_FindSymbol(FBin3, EV_BIN);
	CHECK(FBin3Obj != NULL);
	EV_CURTP -> SetMajorId(1000);

							// Test DLOG ON
	EV_CURTP -> SetDlogFilter(EV_FILTER_ON);	
	UTLDatalogMethod::EnableDatalogMethod(0, true, false);		// enable our datalog
	CHECK(DlogEUT::CallCnt == call_cnt++);
							// Start of Test
	UTLDatalogMethod::DoStartOfTest();
	CHECK(DlogEUT::CallCnt == call_cnt++);		// Will verify that StartOfTest callback was called on DlogEUT
							// End of Test
	UTLDatalogMethod::DoEndOfTest();
	CHECK(DlogEUT::CallCnt == call_cnt++);		// Will verify that EndOfTest  callback was called on DlogEUT
							// ParametricTest
	TMResultM TR(TM_FAIL);
	BoolM1D ORFail(4, false);
	SetBinResults(NULL, NULL);
	CHECK(GetBinResults(NULL, NULL) == true);

	UnsignedM1D UVal(4, 5);
	UnsignedM1D LL(4, 2);
	UnsignedM1D LH(4, 8);
	SetSV(LL, 2, 3, 4, 5);
	SetSV(LH, 4, 5, 6, 7);
							// UnsignedM1D with pins - Pass
	SetBinResults(NULL, NULL);
	SetSV(UVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(PGA, UVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_UINT);
	CHECK(DD_PTA::Rec.GetPins() == PGA);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Pass1");
	CHECK(DD_PTA::Rec.GetTestID() == 1010);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test) == UVal);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit) == LL);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit) == LH);
							// UnsignedM1D with pins - Fail Low
	SetBinResults(NULL, NULL);
	SetSV(UVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(PGC, UVal, LL, UTL_VOID, "A", "Fail1", FBin1, ORFail, 20, ER_FAIL);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_UINT);
	CHECK(DD_PTA::Rec.GetPins() == PGC);
	CHECK(DD_PTA::Rec.GetUnits() == "A");
	CHECK(DD_PTA::Rec.GetComment() == "Fail1");
	CHECK(DD_PTA::Rec.GetTestID() == 1020);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test) == UVal);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit) == LL);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == false);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit) == UTL_VOID);
							// UnsignedM1D with pins - Fail High
	SetBinResults(NULL, NULL);
	SetSV(UVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(FOURP, UVal, UTL_VOID, LH, "A", "Fail2", FBin2, ORFail, 30, ER_FAIL);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_UINT);
	CHECK(DD_PTA::Rec.GetPins() == FOURP);
	CHECK(DD_PTA::Rec.GetUnits() == "A");
	CHECK(DD_PTA::Rec.GetComment() == "Fail2");
	CHECK(DD_PTA::Rec.GetTestID() == 1030);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test) == UVal);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == false);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit) == UTL_VOID);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit) == LH);
							// UnsignedM1D with pins - Pass and Fail
	SetBinResults(NULL, NULL);
	ORFail = false;
	SetSV(UVal, 3, 4, 5, 6);
	SetSV(SITE_1, UVal, 3, 4, 1, 6);
	TR = DLOG.Value(PGB, UVal, LL, LH, "V", "Fail3", FBin3, ORFail, 40);
	CHECK(TR[SITE_1] == TM_FAIL);
	CHECK(TR[SITE_2] == TM_PASS);
	CHECK(ORStat(ORFail[SITE_1], false, false, true, false) == true);
	CHECK(ORFail[SITE_2] == false);
	CHECK(GetBinResults(FBin3Obj, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_UINT);
	CHECK(DD_PTA::Rec.GetPins() == PGB);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Fail3");
	CHECK(DD_PTA::Rec.GetTestID() == 1040);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test) == UVal);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit) == LL);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit) == LH);

							// Test DLOG FAIL
	EV_CURTP -> SetDlogFilter(EV_FILTER_FAIL_ONLY);
	UTLDatalogMethod::EnableDatalogMethod(0, true, true);		// enable our datalog
							// UnsignedM1D with pins - Pass
	SetBinResults(NULL, NULL);
	SetSV(UVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(PGB, UVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// UnsignedM1D with pins - Fail Low
	SetBinResults(NULL, NULL);
	SetSV(UVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(PGA, UVal, LH, UTL_VOID, "A", "Fail1", FBin1, ORFail, 20);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_UINT);
	CHECK(DD_PTA::Rec.GetPins() == PGA);
	CHECK(DD_PTA::Rec.GetUnits() == "A");
	CHECK(DD_PTA::Rec.GetComment() == "Fail1");
	CHECK(DD_PTA::Rec.GetTestID() == 1020);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test) == UVal);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit) == LH);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == false);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit) == UTL_VOID);
							// UnsignedM1D with pins - Fail High
	SetBinResults(NULL, NULL);
	SetSV(UVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(UTL_VOID, UVal, UTL_VOID, LL, "A", "Fail2", FBin2, ORFail, 30);
	CHECK(TR == TM_FAIL);
	CHECK(ORFail == true);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_UINT);
	CHECK(DD_PTA::Rec.GetPins().Valid() == false);
	CHECK(DD_PTA::Rec.GetUnits() == "A");
	CHECK(DD_PTA::Rec.GetComment() == "Fail2");
	CHECK(DD_PTA::Rec.GetTestID() == 1030);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test) == UVal);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == false);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit) == UTL_VOID);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit) == LL);
							// UnsignedM1D with pins - Pass
	SetBinResults(NULL, NULL);
	SetSV(UVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(PGD, UVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// UnsignedM1D with pins - Pass and Fail
	SetBinResults(NULL, NULL);
	ORFail = false;
	SetSV(UVal, 3, 4, 5, 6);
	SetSV(SITE_1, UVal, 3, 9, 5, 6);
	TR = DLOG.Value(PGB, UVal, LL, LH, "V", "Fail3", FBin3, ORFail, 40);
	CHECK(TR[SITE_1] == TM_FAIL);
	CHECK(TR[SITE_2] == TM_PASS);
	CHECK(ORStat(ORFail[SITE_1], false, true, false, false) == true);
	CHECK(ORFail[SITE_2] == false);
	CHECK(GetBinResults(FBin3Obj, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt++);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_UINT);
	CHECK(DD_PTA::Rec.GetPins() == PGB);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Fail3");
	CHECK(DD_PTA::Rec.GetTestID() == 1040);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test) == UVal);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit) == LL);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit) == LH);
							// UnsignedM1D with pins - Pass
	SetBinResults(NULL, NULL);
	SetSV(UVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(PGC, UVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);


							// Test DLOG OFF
	EV_CURTP -> SetDlogFilter(EV_FILTER_OFF);
	UTLDatalogMethod::EnableDatalogMethod(0, false, true);		// disable our datalog
							// UnsignedM1D with pins - Pass
	SetBinResults(NULL, NULL);
	ORFail = false;
	TR = DLOG.Value(PGA, UVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// UnsignedM1D with pins - Fail Low, expect Fail
	SetBinResults(NULL, NULL);
	SetSV(UVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(PGC, UVal, LH, UTL_VOID, "A", "Fail1", FBin1, ORFail, 20, ER_FAIL);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// UnsignedM1D with pins - Fail High, expect Fail
	SetBinResults(NULL, NULL);
	SetSV(UVal, 3, 4, 5, 6);
	ORFail = false;
	TR = DLOG.Value(FOURP, UVal, UTL_VOID, LL, "A", "Fail2", FBin2, ORFail, 30, ER_FAIL);
	CHECK(TR == TM_PASS);
	CHECK(ORFail == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
							// UnsignedM1D with pins - Pass and Fail
	SetBinResults(NULL, NULL);
	ORFail = false;
	SetSV(UVal, 3, 4, 5, 6);
	UVal[SITE_1] = 1;
	TR = DLOG.Value(UTL_VOID, UVal, LL, LH, "V", "Fail3", FBin3, ORFail, 40);
	CHECK(TR[SITE_1] == TM_FAIL);
	CHECK(TR[SITE_2] == TM_PASS);
	CHECK(ORFail[SITE_1] == true);
	CHECK(ORFail[SITE_2] == false);
	CHECK(GetBinResults(FBin3Obj, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt - 1);
    }
}

// ***************************************************************************** 

template<class SVS, class SV>
void SetSVS(SVS &Val, SV S1, SV S2, SV S3, SV S4)
{
    Val[0] = S1;
    Val[1] = S2;
    Val[2] = S3;
    Val[3] = S4;
}

template<class SVS, class SV1, class SV2, class SV3, class SV4>
void SetSVS(SVS &Val, SV1 S1, SV2 S2, SV3 S3, SV4 S4)
{
    Val[0] = S1;
    Val[1] = S2;
    Val[2] = S3;
    Val[3] = S4;
}

// ***************************************************************************** 

TEST(DlogArrayOfFloat)
{
    ClearBlockTestNumbers();
    int ii = 0;
    {
	ActiveFlow = (EVO_Flow *)EV_CURTP -> GetActiveNewFlow();
    	PatternSetup s1 = RunTime.GetActivePatternSetup();
	if (Dlog1 == NULL) {				// Install our test datalogger
	    Dlog1 = new DlogEUT();
	    UTLDatalogMethod::InstallDatalogMethod(0, "Filter1", *Dlog1, true, true);
	    CHECK(UTLDatalogMethod::DatalogMethodInstalled(0) == true);
	}
	DlogEUT::CallCnt = 0;
	int call_cnt = 0;				// Working variables
	PinML PGA("ChanA1Pin");
	CHECK(PGA.Valid());
	PinML PGB("ChanB2Pin");
	CHECK(PGB.Valid());
	PinML PGC("ChanC3Pin");
	CHECK(PGC.Valid());
	PinML PGD("ChanD4Pin");
	CHECK(PGD.Valid());
	// Pin Arrays
	ArrayOfPinML PGA1(4);	SetSVS(PGA1, PGA, PGB, PGC, PGD);
#ifdef BROKEN_TEST
        ArrayOfPinML PGA2(4, PGB);
	ArrayOfPinML PGA3(4);	SetSVS(PGA3, PGA, PGA, PGB, PGB);
#endif
	EVO_Bin *PBin1Obj = (EVO_Bin *)TR_FindSymbol(PBin1, EV_BIN);
	CHECK(PBin1Obj != NULL);
	EVO_Bin *PBin2Obj = (EVO_Bin *)TR_FindSymbol(PBin2, EV_BIN);
	CHECK(PBin2Obj != NULL);
	EVO_Bin *FBin1Obj = (EVO_Bin *)TR_FindSymbol(FBin1, EV_BIN);
	CHECK(FBin1Obj != NULL);
	EVO_Bin *FBin2Obj = (EVO_Bin *)TR_FindSymbol(FBin2, EV_BIN);
	CHECK(FBin2Obj != NULL);
	EVO_Bin *FBin3Obj = (EVO_Bin *)TR_FindSymbol(FBin3, EV_BIN);
	CHECK(FBin3Obj != NULL);
	// Bin name Arrays
	StringS1D PBinArr1(4); 	SetSVS(PBinArr1, PBin1, PBin1, PBin2, PBin2);
	StringS1D FBinArr1(4); 	SetSVS(FBinArr1, FBin1, FBin2, FBin3, PBin2);
	StringS1D FBinArr2(4); 	SetSVS(FBinArr2, FBin2, FBin3, FBin1, PBin2);
	StringS1D FBinArr3(4); 	SetSVS(FBinArr3, FBin3, FBin1, FBin2, PBin2);
	// MinorID Arrays
	IntS1D MID1(4); 	SetSVS(MID1, 10, 20, 30, 40);
	IntS1D MID2(4); 	SetSVS(MID2, 50, 60, 70, 80);
	IntS1D MID3(4); 	SetSVS(MID3, 90, 0, 0, 0);
	IntS1D MID3C(4); 	SetSVS(MID3C, 90, 91, 92, 93);		// Compare auto increment
	// Force Arrays
	ArrayOfFloatM FM1(4);	SetSVS(FM1, 30, 40, 50, 60);		// Should pass
	ArrayOfFloatM FM2(4);	SetSVS(FM2, 30, 10, 50, 60);		// Should fail 1
	ArrayOfFloatM FM3(4);	SetSVS(FM3, 10, 90, 50, 10);		// Should fail 3
	ArrayOfFloatM1D FD1(4);	SetSVS(FD1, FloatM1D(1, 30), FloatM1D(2, 40), FloatM1D(3, 50), FloatM1D(4, 60));		// Should pass
	ArrayOfFloatM1D FD2(4);	SetSVS(FD2, FloatM1D(1, 30), FloatM1D(2, 10), FloatM1D(3, 50), FloatM1D(4, 60));			// Should fail 1
	ArrayOfFloatM1D FD3(4);	SetSVS(FD3, FloatM1D(1, 10), FloatM1D(2, 90), FloatM1D(3, 50), FloatM1D(4, 10));		// Should fail 3
	// Limit Arrays
	ArrayOfFloatM LLM(4);	SetSVS(LLM, 20, 30, 40, 50);
	ArrayOfFloatM LHM(4);	SetSVS(LHM, 40, 50, 60, 70);
	ArrayOfFloatM1D LLD(4);	SetSVS(LLD, FloatM1D(1, 20), FloatM1D(2, 30), FloatM1D(3, 40), FloatM1D(4, 50));
	ArrayOfFloatM1D LHD(4);	SetSVS(LHD, FloatM1D(1, 40), FloatM1D(2, 50), FloatM1D(3, 60), FloatM1D(4, 70));
	ArrayOfBoolM OFM(4, false);
	ArrayOfBoolM1D OFD(4);	SetSVS(OFD, BoolM1D(1, false), BoolM1D(2, false), BoolM1D(3, false), BoolM1D(4, false));
	ArrayOfBoolM1D OFDZ(OFD);
	
	TMResultM TR(TM_FAIL);
	EV_CURTP -> SetMajorId(5000);
	SetBinResults(NULL, NULL);
	CHECK(GetBinResults(NULL, NULL) == true);
							// Test DLOG ON
	EV_CURTP -> SetDlogFilter(EV_FILTER_ON);	
	UTLDatalogMethod::EnableDatalogMethod(0, true, false);		// enable our datalog

									// ArrayOfFloatM
	SetBinResults(NULL, NULL);
	OFM = false;
	TR = DLOG.Value(PGA1, FM1, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFM, MID1);
	CHECK(TR == TM_PASS);
	CHECK(OFM == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 4);	call_cnt += 4;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PT::Rec.GetPins() == PGD);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Pass1");
	CHECK(DD_PT::Rec.GetTestID() == 5040);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::Test) == FM1[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit) == LLM[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit) == LHM[3]);

#ifdef BROKEN_TEST
	SetBinResults(NULL, NULL);
	OFM = false;
	TR = DLOG.Value(PGA2, FM2, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Fail1"), FBinArr1, OFM, MID2);
	CHECK(TR == TM_FAIL);
	CHECK(OFM[0] == false);
	CHECK(OFM[1] == true);
	CHECK(OFM[2] == false);
	CHECK(OFM[3] == false);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 4);	call_cnt += 4;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PT::Rec.GetPins() == PGB);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Fail1");
	CHECK(DD_PT::Rec.GetTestID() == 5080);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::Test) == FM2[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit) == LLM[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit) == LHM[3]);

	SetBinResults(NULL, NULL);
	OFM = false;
	TR = DLOG.Value(PGA3, FM3, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Fail2"), FBinArr3, OFM, MID3);
	CHECK(TR == TM_FAIL);
	CHECK(OFM[0] == true);
	CHECK(OFM[1] == true);
	CHECK(OFM[2] == false);
	CHECK(OFM[3] == true);
	CHECK(GetBinResults(FBin3Obj, FBin3Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 4);	call_cnt += 4;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PT::Rec.GetPins() == PGB);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Fail2");
	CHECK(DD_PT::Rec.GetTestID() == 5093);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::Test) == FM3[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit) == LLM[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit) == LHM[3]);
#endif
									// ArrayOfFloatM1D
	SetBinResults(NULL, NULL);
	OFD = OFDZ;
	TR = DLOG.Value(PGA1, FD1, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFD, MID1);
	CHECK(TR == TM_PASS);
	CHECK(OFD == OFDZ);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 4);	call_cnt += 4;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PTA::Rec.GetPins() == PGD);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Pass1");
	CHECK(DD_PTA::Rec.GetTestID() == 5040);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test) == FD1[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit) == LLD[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit) == LHD[3]);

#ifdef BROKEN_TEST
	SetBinResults(NULL, NULL);
	OFD = OFDZ;
	TR = DLOG.Value(PGA2, FD2, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Fail1"), FBinArr1, OFD, MID2);
	CHECK(TR == TM_FAIL);
	CHECK(OFD[0] == BoolM(false));
	CHECK(OFD[1] == BoolM(true));
	CHECK(OFD[2] == BoolM(false));
	CHECK(OFD[3] == BoolM(false));
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 4);	call_cnt += 4;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PTA::Rec.GetPins() == PGB);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Fail1");
	CHECK(DD_PTA::Rec.GetTestID() == 5080);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test) == FD2[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit) == LLD[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit) == LHD[3]);

	SetBinResults(NULL, NULL);
	OFD = OFDZ;
	TR = DLOG.Value(PGA3, FD3, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Fail2"), FBinArr3, OFD, MID3);
	CHECK(TR == TM_FAIL);
	CHECK(OFD[0] == BoolM(true));
	CHECK(OFD[1] == BoolM(true));
	CHECK(OFD[2] == BoolM(false));
	CHECK(OFD[3] == BoolM(true));
	CHECK(GetBinResults(FBin3Obj, FBin3Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 4);	call_cnt += 4;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PTA::Rec.GetPins() == PGB);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Fail2");
	CHECK(DD_PTA::Rec.GetTestID() == 5093);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test) == FD3[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit) == LLD[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit) == LHD[3]);
									// Generic ArrayOf
	SetBinResults(NULL, NULL);
	OFM = false;
	OFD = OFDZ;
	ArrayOfBasicVar FVB(4);		SetSVS(FVB, FM3[2], FD3[2], FM3[1], FD3[1]);
	ArrayOfBasicVar LLB(4);		SetSVS(LLB, LLM[2], LLD[2], LLM[1], LLD[1]);
	ArrayOfBasicVar LHB(4);		SetSVS(LHB, LHM[2], LHD[2], LHM[1], LHD[1]);
	ArrayOfBasicVar OFB(4);		SetSVS(OFB, OFM[2], OFD[2], OFM[1], OFD[1]);
	TR = DLOG.Value(PGA1, FVB, LLB, LHB, StringS1D(4, "V"), StringS1D(4, "FailB"), FBinArr1, OFB, MID3);
	CHECK(TR == TM_FAIL);
	CHECK(OFB[0].GetBoolM() == BoolM(false));
	CHECK(OFB[1].GetBoolM1D() == BoolM(false));
	CHECK(OFB[2].GetBoolM() == BoolM(true));
	CHECK(OFB[3].GetBoolM1D() == BoolM(true));
	CHECK(GetBinResults(FBin3Obj, FBin3Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 4);	call_cnt += 4;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PT::Rec.GetPins() == PGC);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "FailB");
	CHECK(DD_PT::Rec.GetTestID() == 5092);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::Test) == FM3[1]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit) == LLM[1]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit) == LHM[1]);
	CHECK(DD_PTA::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PTA::Rec.GetPins() == PGD);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "FailB");
	CHECK(DD_PTA::Rec.GetTestID() == 5093);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test) == FD3[1]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit) == LLD[1]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit) == LHD[1]);
#endif

							// Test DLOG FAIL
	EV_CURTP -> SetDlogFilter(EV_FILTER_FAIL_ONLY);
	UTLDatalogMethod::EnableDatalogMethod(0, true, true);		// enable our datalog
									// ArrayOfFloatM
	SetBinResults(NULL, NULL);
	OFM = false;
	TR = DLOG.Value(PGA1, FM1, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFM, MID1);
	CHECK(TR == TM_PASS);
	CHECK(OFM == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt);

#ifdef BROKEN_TEST
	SetBinResults(NULL, NULL);
	OFM = false;
	TR = DLOG.Value(PGA2, FM2, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Fail1"), FBinArr1, OFM, MID2);
	CHECK(TR == TM_FAIL);
	CHECK(OFM[0] == false);
	CHECK(OFM[1] == true);
	CHECK(OFM[2] == false);
	CHECK(OFM[3] == false);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 1);	call_cnt += 1;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PT::Rec.GetPins() == PGB);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Fail1");
	CHECK(DD_PT::Rec.GetTestID() == 5060);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::Test) == FM2[1]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit) == LLM[1]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit) == LHM[1]);

	SetBinResults(NULL, NULL);
	OFM = false;
	TR = DLOG.Value(PGA3, FM3, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Fail2"), FBinArr3, OFM, MID3);
	CHECK(TR == TM_FAIL);
	CHECK(OFM[0] == true);
	CHECK(OFM[1] == true);
	CHECK(OFM[2] == false);
	CHECK(OFM[3] == true);
	CHECK(GetBinResults(FBin3Obj, FBin3Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 3);	call_cnt += 3;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PT::Rec.GetPins() == PGB);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Fail2");
	CHECK(DD_PT::Rec.GetTestID() == 5093);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::Test) == FM3[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit) == LLM[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit) == LHM[3]);
#endif
									// ArrayOfFloatM1D
	SetBinResults(NULL, NULL);
	OFD = OFDZ;
	TR = DLOG.Value(PGA1, FD1, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFD, MID1);
	CHECK(TR == TM_PASS);
	CHECK(OFD == OFDZ);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt);

#ifdef BROKEN_TEST
	SetBinResults(NULL, NULL);
	OFD = OFDZ;
	TR = DLOG.Value(PGA2, FD2, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Fail1"), FBinArr1, OFD, MID2);
	CHECK(TR == TM_FAIL);
	CHECK(OFD[0] == BoolM(false));
	CHECK(OFD[1] == BoolM(true));
	CHECK(OFD[2] == BoolM(false));
	CHECK(OFD[3] == BoolM(false));
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 1);	call_cnt += 1;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PTA::Rec.GetPins() == PGB);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Fail1");
	CHECK(DD_PTA::Rec.GetTestID() == 5060);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test) == FD2[1]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit) == LLD[1]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit) == LHD[1]);

	SetBinResults(NULL, NULL);
	OFD = OFDZ;
	TR = DLOG.Value(PGA3, FD3, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Fail2"), FBinArr3, OFD, MID3);
	CHECK(TR == TM_FAIL);
	CHECK(OFD[0] == BoolM(true));
	CHECK(OFD[1] == BoolM(true));
	CHECK(OFD[2] == BoolM(false));
	CHECK(OFD[3] == BoolM(true));
	CHECK(GetBinResults(FBin3Obj, FBin3Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 3);	call_cnt += 3;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PTA::Rec.GetPins() == PGB);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Fail2");
	CHECK(DD_PTA::Rec.GetTestID() == 5093);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test) == FD3[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit) == LLD[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit) == LHD[3]);
									// Generic ArrayOf
	SetBinResults(NULL, NULL);
	OFM = false;
	OFD = OFDZ;
	SetSVS(FVB, FM3[2], FD3[2], FM3[1], FD3[1]);
	SetSVS(LLB, LLM[2], LLD[2], LLM[1], LLD[1]);
	SetSVS(LHB, LHM[2], LHD[2], LHM[1], LHD[1]);
	SetSVS(OFB, OFM[2], OFD[2], OFM[1], OFD[1]);
	TR = DLOG.Value(PGA1, FVB, LLB, LHB, StringS1D(4, "V"), StringS1D(4, "FailB"), FBinArr1, OFB, MID3);
	CHECK(TR == TM_FAIL);
	CHECK(OFB[0].GetBoolM() == BoolM(false));
	CHECK(OFB[1].GetBoolM1D() == BoolM(false));
	CHECK(OFB[2].GetBoolM() == BoolM(true));
	CHECK(OFB[3].GetBoolM1D() == BoolM(true));
	CHECK(GetBinResults(FBin3Obj, FBin3Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 2);	call_cnt += 2;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PT::Rec.GetPins() == PGC);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "FailB");
	CHECK(DD_PT::Rec.GetTestID() == 5092);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::Test) == FM3[1]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit) == LLM[1]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit) == LHM[1]);
	CHECK(DD_PTA::Rec.GetType() == SV_FLOAT);
	CHECK(DD_PTA::Rec.GetPins() == PGD);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "FailB");
	CHECK(DD_PTA::Rec.GetTestID() == 5093);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test) == FD3[1]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit) == LLD[1]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit) == LHD[1]);
#endif
    }

    // Check Registering of Test Numbers
    UUT_Block *block = ev_RunTime.GetActiveTestBlock();
    CHECK(block);
    if (block != NULL) {
	UTL_UTest* utest = block->GetParent();
	CHECK(utest);
	if (utest != NULL) 
	    {
	    CHECK_EQUAL(4, utest->GetTestNumbers().size());
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(5010));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(5020));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(5030));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(5040));
	}
    }
}

// ***************************************************************************** 

TEST(DlogArrayOfInt)
{
    int ii = 0;
    {
	ActiveFlow = (EVO_Flow *)EV_CURTP -> GetActiveNewFlow();
    	PatternSetup s1 = RunTime.GetActivePatternSetup();
	if (Dlog1 == NULL) {				// Install our test datalogger
	    Dlog1 = new DlogEUT();
	    UTLDatalogMethod::InstallDatalogMethod(0, "Filter1", *Dlog1, true, true);
	    CHECK(UTLDatalogMethod::DatalogMethodInstalled(0) == true);
	}
	DlogEUT::CallCnt = 0;
	int call_cnt = 0;				// Working variables
	PinML PGA("ChanA1Pin");
	CHECK(PGA.Valid());
	PinML PGB("ChanB2Pin");
	CHECK(PGB.Valid());
	PinML PGC("ChanC3Pin");
	CHECK(PGC.Valid());
	PinML PGD("ChanD4Pin");
	CHECK(PGD.Valid());
	// Pin Arrays
	ArrayOfPinML PGA1(4);	SetSVS(PGA1, PGA, PGB, PGC, PGD);

#ifdef BROKEN_TEST
        ArrayOfPinML PGA2(4, PGB);
	ArrayOfPinML PGA3(4);	SetSVS(PGA3, PGA, PGA, PGB, PGB);
#endif
	EVO_Bin *PBin1Obj = (EVO_Bin *)TR_FindSymbol(PBin1, EV_BIN);
	CHECK(PBin1Obj != NULL);
	EVO_Bin *PBin2Obj = (EVO_Bin *)TR_FindSymbol(PBin2, EV_BIN);
	CHECK(PBin2Obj != NULL);
	EVO_Bin *FBin1Obj = (EVO_Bin *)TR_FindSymbol(FBin1, EV_BIN);
	CHECK(FBin1Obj != NULL);
	EVO_Bin *FBin2Obj = (EVO_Bin *)TR_FindSymbol(FBin2, EV_BIN);
	CHECK(FBin2Obj != NULL);
	EVO_Bin *FBin3Obj = (EVO_Bin *)TR_FindSymbol(FBin3, EV_BIN);
	CHECK(FBin3Obj != NULL);
	// Bin name Arrays
	StringS1D PBinArr1(4); 	SetSVS(PBinArr1, PBin1, PBin1, PBin2, PBin2);
	StringS1D FBinArr1(4); 	SetSVS(FBinArr1, FBin1, FBin2, FBin3, PBin2);
	StringS1D FBinArr2(4); 	SetSVS(FBinArr2, FBin2, FBin3, FBin1, PBin2);
	StringS1D FBinArr3(4); 	SetSVS(FBinArr3, FBin3, FBin1, FBin2, PBin2);
	// MinorID Arrays
	IntS1D MID1(4); 	SetSVS(MID1, 10, 20, 30, 40);
	IntS1D MID2(4); 	SetSVS(MID2, 50, 60, 70, 80);
	IntS1D MID3(4); 	SetSVS(MID3, 90, 0, 0, 0);
	IntS1D MID3C(4); 	SetSVS(MID3C, 90, 91, 92, 93);		// Compare auto increment
	// Force Arrays
	ArrayOfIntM FM1(4);	SetSVS(FM1, 30, 40, 50, 60);		// Should pass
	ArrayOfIntM FM2(4);	SetSVS(FM2, 30, 10, 50, 60);		// Should fail 1
	ArrayOfIntM FM3(4);	SetSVS(FM3, 10, 90, 50, 10);		// Should fail 3
	ArrayOfIntM1D FD1(4);	SetSVS(FD1, IntM1D(1, 30), IntM1D(2, 40), IntM1D(3, 50), IntM1D(4, 60));		// Should pass
	ArrayOfIntM1D FD2(4);	SetSVS(FD2, IntM1D(1, 30), IntM1D(2, 10), IntM1D(3, 50), IntM1D(4, 60));			// Should fail 1
	ArrayOfIntM1D FD3(4);	SetSVS(FD3, IntM1D(1, 10), IntM1D(2, 90), IntM1D(3, 50), IntM1D(4, 10));		// Should fail 3
	// Limit Arrays
	ArrayOfIntM LLM(4);	SetSVS(LLM, 20, 30, 40, 50);
	ArrayOfIntM LHM(4);	SetSVS(LHM, 40, 50, 60, 70);
	ArrayOfIntM1D LLD(4);	SetSVS(LLD, IntM1D(1, 20), IntM1D(2, 30), IntM1D(3, 40), IntM1D(4, 50));
	ArrayOfIntM1D LHD(4);	SetSVS(LHD, IntM1D(1, 40), IntM1D(2, 50), IntM1D(3, 60), IntM1D(4, 70));
	ArrayOfBoolM OFM(4, false);
	ArrayOfBoolM1D OFD(4);	SetSVS(OFD, BoolM1D(1, false), BoolM1D(2, false), BoolM1D(3, false), BoolM1D(4, false));
	ArrayOfBoolM1D OFDZ(OFD);
	
	TMResultM TR(TM_FAIL);
	EV_CURTP -> SetMajorId(5000);
	SetBinResults(NULL, NULL);
	CHECK(GetBinResults(NULL, NULL) == true);
							// Test DLOG ON
	EV_CURTP -> SetDlogFilter(EV_FILTER_ON);	
	UTLDatalogMethod::EnableDatalogMethod(0, true, false);		// enable our datalog

									// ArrayOfIntM
	SetBinResults(NULL, NULL);
	OFM = false;
	TR = DLOG.Value(PGA1, FM1, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFM, MID1);
	CHECK(TR == TM_PASS);
	CHECK(OFM == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 4);	call_cnt += 4;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_INT);
	CHECK(DD_PT::Rec.GetPins() == PGD);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Pass1");
	CHECK(DD_PT::Rec.GetTestID() == 5040);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::Test) == FM1[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit) == LLM[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit) == LHM[3]);

#ifdef BROKEN_TEST
	SetBinResults(NULL, NULL);
	OFM = false;
	TR = DLOG.Value(PGA2, FM2, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Fail1"), FBinArr1, OFM, MID2);
	CHECK(TR == TM_FAIL);
	CHECK(OFM[0] == false);
	CHECK(OFM[1] == true);
	CHECK(OFM[2] == false);
	CHECK(OFM[3] == false);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 4);	call_cnt += 4;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_INT);
	CHECK(DD_PT::Rec.GetPins() == PGB);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Fail1");
	CHECK(DD_PT::Rec.GetTestID() == 5080);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::Test) == FM2[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit) == LLM[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit) == LHM[3]);

	SetBinResults(NULL, NULL);
	OFM = false;
	TR = DLOG.Value(PGA3, FM3, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Fail2"), FBinArr3, OFM, MID3);
	CHECK(TR == TM_FAIL);
	CHECK(OFM[0] == true);
	CHECK(OFM[1] == true);
	CHECK(OFM[2] == false);
	CHECK(OFM[3] == true);
	CHECK(GetBinResults(FBin3Obj, FBin3Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 4);	call_cnt += 4;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_INT);
	CHECK(DD_PT::Rec.GetPins() == PGB);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Fail2");
	CHECK(DD_PT::Rec.GetTestID() == 5093);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::Test) == FM3[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit) == LLM[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit) == LHM[3]);
#endif
									// ArrayOfIntM1D
	SetBinResults(NULL, NULL);
	OFD = OFDZ;
	TR = DLOG.Value(PGA1, FD1, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFD, MID1);
	CHECK(TR == TM_PASS);
	CHECK(OFD == OFDZ);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 4);	call_cnt += 4;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_INT);
	CHECK(DD_PTA::Rec.GetPins() == PGD);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Pass1");
	CHECK(DD_PTA::Rec.GetTestID() == 5040);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test) == FD1[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit) == LLD[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit) == LHD[3]);

#ifdef BROKEN_TEST
	SetBinResults(NULL, NULL);
	OFD = OFDZ;
	TR = DLOG.Value(PGA2, FD2, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Fail1"), FBinArr1, OFD, MID2);
	CHECK(TR == TM_FAIL);
	CHECK(OFD[0] == BoolM(false));
	CHECK(OFD[1] == BoolM(true));
	CHECK(OFD[2] == BoolM(false));
	CHECK(OFD[3] == BoolM(false));
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 4);	call_cnt += 4;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_INT);
	CHECK(DD_PTA::Rec.GetPins() == PGB);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Fail1");
	CHECK(DD_PTA::Rec.GetTestID() == 5080);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test) == FD2[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit) == LLD[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit) == LHD[3]);

	SetBinResults(NULL, NULL);
	OFD = OFDZ;
	TR = DLOG.Value(PGA3, FD3, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Fail2"), FBinArr3, OFD, MID3);
	CHECK(TR == TM_FAIL);
	CHECK(OFD[0] == BoolM(true));
	CHECK(OFD[1] == BoolM(true));
	CHECK(OFD[2] == BoolM(false));
	CHECK(OFD[3] == BoolM(true));
	CHECK(GetBinResults(FBin3Obj, FBin3Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 4);	call_cnt += 4;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_INT);
	CHECK(DD_PTA::Rec.GetPins() == PGB);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Fail2");
	CHECK(DD_PTA::Rec.GetTestID() == 5093);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test) == FD3[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit) == LLD[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit) == LHD[3]);
									// Generic ArrayOf
	SetBinResults(NULL, NULL);
	OFM = false;
	OFD = OFDZ;
	ArrayOfBasicVar FVB(4);		SetSVS(FVB, FM3[2], FD3[2], FM3[1], FD3[1]);
	ArrayOfBasicVar LLB(4);		SetSVS(LLB, LLM[2], LLD[2], LLM[1], LLD[1]);
	ArrayOfBasicVar LHB(4);		SetSVS(LHB, LHM[2], LHD[2], LHM[1], LHD[1]);
	ArrayOfBasicVar OFB(4);		SetSVS(OFB, OFM[2], OFD[2], OFM[1], OFD[1]);
	TR = DLOG.Value(PGA1, FVB, LLB, LHB, StringS1D(4, "V"), StringS1D(4, "FailB"), FBinArr1, OFB, MID3);
	CHECK(TR == TM_FAIL);
	CHECK(OFB[0].GetBoolM() == BoolM(false));
	CHECK(OFB[1].GetBoolM1D() == BoolM(false));
	CHECK(OFB[2].GetBoolM() == BoolM(true));
	CHECK(OFB[3].GetBoolM1D() == BoolM(true));
	CHECK(GetBinResults(FBin3Obj, FBin3Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 4);	call_cnt += 4;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_INT);
	CHECK(DD_PT::Rec.GetPins() == PGC);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "FailB");
	CHECK(DD_PT::Rec.GetTestID() == 5092);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::Test) == FM3[1]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit) == LLM[1]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit) == LHM[1]);
	CHECK(DD_PTA::Rec.GetType() == SV_INT);
	CHECK(DD_PTA::Rec.GetPins() == PGD);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "FailB");
	CHECK(DD_PTA::Rec.GetTestID() == 5093);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test) == FD3[1]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit) == LLD[1]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit) == LHD[1]);
#endif

							// Test DLOG FAIL
	EV_CURTP -> SetDlogFilter(EV_FILTER_FAIL_ONLY);
	UTLDatalogMethod::EnableDatalogMethod(0, true, true);		// enable our datalog
									// ArrayOfIntM
	SetBinResults(NULL, NULL);
	OFM = false;
	TR = DLOG.Value(PGA1, FM1, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFM, MID1);
	CHECK(TR == TM_PASS);
	CHECK(OFM == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt);

#ifdef BROKEN_TEST
	SetBinResults(NULL, NULL);
	OFM = false;
	TR = DLOG.Value(PGA2, FM2, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Fail1"), FBinArr1, OFM, MID2);
	CHECK(TR == TM_FAIL);
	CHECK(OFM[0] == false);
	CHECK(OFM[1] == true);
	CHECK(OFM[2] == false);
	CHECK(OFM[3] == false);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 1);	call_cnt += 1;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_INT);
	CHECK(DD_PT::Rec.GetPins() == PGB);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Fail1");
	CHECK(DD_PT::Rec.GetTestID() == 5060);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::Test) == FM2[1]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit) == LLM[1]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit) == LHM[1]);

	SetBinResults(NULL, NULL);
	OFM = false;
	TR = DLOG.Value(PGA3, FM3, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Fail2"), FBinArr3, OFM, MID3);
	CHECK(TR == TM_FAIL);
	CHECK(OFM[0] == true);
	CHECK(OFM[1] == true);
	CHECK(OFM[2] == false);
	CHECK(OFM[3] == true);
	CHECK(GetBinResults(FBin3Obj, FBin3Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 3);	call_cnt += 3;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_INT);
	CHECK(DD_PT::Rec.GetPins() == PGB);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Fail2");
	CHECK(DD_PT::Rec.GetTestID() == 5093);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::Test) == FM3[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit) == LLM[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit) == LHM[3]);
#endif
									// ArrayOfIntM1D
	SetBinResults(NULL, NULL);
	OFD = OFDZ;
	TR = DLOG.Value(PGA1, FD1, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFD, MID1);
	CHECK(TR == TM_PASS);
	CHECK(OFD == OFDZ);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt);

#ifdef BROKEN_TEST
	SetBinResults(NULL, NULL);
	OFD = OFDZ;
	TR = DLOG.Value(PGA2, FD2, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Fail1"), FBinArr1, OFD, MID2);
	CHECK(TR == TM_FAIL);
	CHECK(OFD[0] == BoolM(false));
	CHECK(OFD[1] == BoolM(true));
	CHECK(OFD[2] == BoolM(false));
	CHECK(OFD[3] == BoolM(false));
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 1);	call_cnt += 1;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_INT);
	CHECK(DD_PTA::Rec.GetPins() == PGB);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Fail1");
	CHECK(DD_PTA::Rec.GetTestID() == 5060);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test) == FD2[1]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit) == LLD[1]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit) == LHD[1]);

	SetBinResults(NULL, NULL);
	OFD = OFDZ;
	TR = DLOG.Value(PGA3, FD3, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Fail2"), FBinArr3, OFD, MID3);
	CHECK(TR == TM_FAIL);
	CHECK(OFD[0] == BoolM(true));
	CHECK(OFD[1] == BoolM(true));
	CHECK(OFD[2] == BoolM(false));
	CHECK(OFD[3] == BoolM(true));
	CHECK(GetBinResults(FBin3Obj, FBin3Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 3);	call_cnt += 3;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_INT);
	CHECK(DD_PTA::Rec.GetPins() == PGB);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Fail2");
	CHECK(DD_PTA::Rec.GetTestID() == 5093);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test) == FD3[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit) == LLD[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit) == LHD[3]);
									// Generic ArrayOf
	SetBinResults(NULL, NULL);
	OFM = false;
	OFD = OFDZ;
	SetSVS(FVB, FM3[2], FD3[2], FM3[1], FD3[1]);
	SetSVS(LLB, LLM[2], LLD[2], LLM[1], LLD[1]);
	SetSVS(LHB, LHM[2], LHD[2], LHM[1], LHD[1]);
	SetSVS(OFB, OFM[2], OFD[2], OFM[1], OFD[1]);
	TR = DLOG.Value(PGA1, FVB, LLB, LHB, StringS1D(4, "V"), StringS1D(4, "FailB"), FBinArr1, OFB, MID3);
	CHECK(TR == TM_FAIL);
	CHECK(OFB[0].GetBoolM() == BoolM(false));
	CHECK(OFB[1].GetBoolM1D() == BoolM(false));
	CHECK(OFB[2].GetBoolM() == BoolM(true));
	CHECK(OFB[3].GetBoolM1D() == BoolM(true));
	CHECK(GetBinResults(FBin3Obj, FBin3Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 2);	call_cnt += 2;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_INT);
	CHECK(DD_PT::Rec.GetPins() == PGC);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "FailB");
	CHECK(DD_PT::Rec.GetTestID() == 5092);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::Test) == FM3[1]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit) == LLM[1]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit) == LHM[1]);
	CHECK(DD_PTA::Rec.GetType() == SV_INT);
	CHECK(DD_PTA::Rec.GetPins() == PGD);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "FailB");
	CHECK(DD_PTA::Rec.GetTestID() == 5093);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test) == FD3[1]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit) == LLD[1]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit) == LHD[1]);
#endif
    }
}

// ***************************************************************************** 

TEST(DlogArrayOfUnsigned)
{
    int ii = 0;
    {
	ActiveFlow = (EVO_Flow *)EV_CURTP -> GetActiveNewFlow();
    	PatternSetup s1 = RunTime.GetActivePatternSetup();
	if (Dlog1 == NULL) {				// Install our test datalogger
	    Dlog1 = new DlogEUT();
	    UTLDatalogMethod::InstallDatalogMethod(0, "Filter1", *Dlog1, true, true);
	    CHECK(UTLDatalogMethod::DatalogMethodInstalled(0) == true);
	}
	DlogEUT::CallCnt = 0;
	int call_cnt = 0;				// Working variables
	PinML PGA("ChanA1Pin");
	CHECK(PGA.Valid());
	PinML PGB("ChanB2Pin");
	CHECK(PGB.Valid());
	PinML PGC("ChanC3Pin");
	CHECK(PGC.Valid());
	PinML PGD("ChanD4Pin");
	CHECK(PGD.Valid());
	// Pin Arrays
	ArrayOfPinML PGA1(4);	SetSVS(PGA1, PGA, PGB, PGC, PGD);
#ifdef BROKEN_TEST
	ArrayOfPinML PGA2(4, PGB);
	ArrayOfPinML PGA3(4);	SetSVS(PGA3, PGA, PGA, PGB, PGB);
#endif
	EVO_Bin *PBin1Obj = (EVO_Bin *)TR_FindSymbol(PBin1, EV_BIN);
	CHECK(PBin1Obj != NULL);
	EVO_Bin *PBin2Obj = (EVO_Bin *)TR_FindSymbol(PBin2, EV_BIN);
	CHECK(PBin2Obj != NULL);
	EVO_Bin *FBin1Obj = (EVO_Bin *)TR_FindSymbol(FBin1, EV_BIN);
	CHECK(FBin1Obj != NULL);
	EVO_Bin *FBin2Obj = (EVO_Bin *)TR_FindSymbol(FBin2, EV_BIN);
	CHECK(FBin2Obj != NULL);
	EVO_Bin *FBin3Obj = (EVO_Bin *)TR_FindSymbol(FBin3, EV_BIN);
	CHECK(FBin3Obj != NULL);
	// Bin name Arrays
	StringS1D PBinArr1(4); 	SetSVS(PBinArr1, PBin1, PBin1, PBin2, PBin2);
	StringS1D FBinArr1(4); 	SetSVS(FBinArr1, FBin1, FBin2, FBin3, PBin2);
	StringS1D FBinArr2(4); 	SetSVS(FBinArr2, FBin2, FBin3, FBin1, PBin2);
	StringS1D FBinArr3(4); 	SetSVS(FBinArr3, FBin3, FBin1, FBin2, PBin2);
	// MinorID Arrays
	IntS1D MID1(4); 	SetSVS(MID1, 10, 20, 30, 40);
	IntS1D MID2(4); 	SetSVS(MID2, 50, 60, 70, 80);
	IntS1D MID3(4); 	SetSVS(MID3, 90, 0, 0, 0);
	IntS1D MID3C(4); 	SetSVS(MID3C, 90, 91, 92, 93);		// Compare auto increment
	// Force Arrays
	ArrayOfUnsignedM FM1(4);	SetSVS(FM1, 30, 40, 50, 60);		// Should pass
	ArrayOfUnsignedM FM2(4);	SetSVS(FM2, 30, 10, 50, 60);		// Should fail 1
	ArrayOfUnsignedM FM3(4);	SetSVS(FM3, 10, 90, 50, 10);		// Should fail 3
	ArrayOfUnsignedM1D FD1(4);	SetSVS(FD1, UnsignedM1D(1, 30), UnsignedM1D(2, 40), UnsignedM1D(3, 50), UnsignedM1D(4, 60));		// Should pass
	ArrayOfUnsignedM1D FD2(4);	SetSVS(FD2, UnsignedM1D(1, 30), UnsignedM1D(2, 10), UnsignedM1D(3, 50), UnsignedM1D(4, 60));			// Should fail 1
	ArrayOfUnsignedM1D FD3(4);	SetSVS(FD3, UnsignedM1D(1, 10), UnsignedM1D(2, 90), UnsignedM1D(3, 50), UnsignedM1D(4, 10));		// Should fail 3
	// Limit Arrays
	ArrayOfUnsignedM LLM(4);	SetSVS(LLM, 20, 30, 40, 50);
	ArrayOfUnsignedM LHM(4);	SetSVS(LHM, 40, 50, 60, 70);
	ArrayOfUnsignedM1D LLD(4);	SetSVS(LLD, UnsignedM1D(1, 20), UnsignedM1D(2, 30), UnsignedM1D(3, 40), UnsignedM1D(4, 50));
	ArrayOfUnsignedM1D LHD(4);	SetSVS(LHD, UnsignedM1D(1, 40), UnsignedM1D(2, 50), UnsignedM1D(3, 60), UnsignedM1D(4, 70));
	ArrayOfBoolM OFM(4, false);
	ArrayOfBoolM1D OFD(4);	SetSVS(OFD, BoolM1D(1, false), BoolM1D(2, false), BoolM1D(3, false), BoolM1D(4, false));
	ArrayOfBoolM1D OFDZ(OFD);
	
	TMResultM TR(TM_FAIL);
	EV_CURTP -> SetMajorId(5000);
	SetBinResults(NULL, NULL);
	CHECK(GetBinResults(NULL, NULL) == true);
							// Test DLOG ON
	EV_CURTP -> SetDlogFilter(EV_FILTER_ON);	
	UTLDatalogMethod::EnableDatalogMethod(0, true, false);		// enable our datalog

									// ArrayOfUnsignedM
	SetBinResults(NULL, NULL);
	OFM = false;
	TR = DLOG.Value(PGA1, FM1, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFM, MID1);
	CHECK(TR == TM_PASS);
	CHECK(OFM == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 4);	call_cnt += 4;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_UINT);
	CHECK(DD_PT::Rec.GetPins() == PGD);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Pass1");
	CHECK(DD_PT::Rec.GetTestID() == 5040);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test) == FM1[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit) == LLM[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit) == LHM[3]);

#ifdef BROKEN_TEST
	SetBinResults(NULL, NULL);
	OFM = false;
	TR = DLOG.Value(PGA2, FM2, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Fail1"), FBinArr1, OFM, MID2);
	CHECK(TR == TM_FAIL);
	CHECK(OFM[0] == false);
	CHECK(OFM[1] == true);
	CHECK(OFM[2] == false);
	CHECK(OFM[3] == false);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 4);	call_cnt += 4;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_UINT);
	CHECK(DD_PT::Rec.GetPins() == PGB);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Fail1");
	CHECK(DD_PT::Rec.GetTestID() == 5080);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test) == FM2[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit) == LLM[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit) == LHM[3]);

	SetBinResults(NULL, NULL);
	OFM = false;
	TR = DLOG.Value(PGA3, FM3, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Fail2"), FBinArr3, OFM, MID3);
	CHECK(TR == TM_FAIL);
	CHECK(OFM[0] == true);
	CHECK(OFM[1] == true);
	CHECK(OFM[2] == false);
	CHECK(OFM[3] == true);
	CHECK(GetBinResults(FBin3Obj, FBin3Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 4);	call_cnt += 4;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_UINT);
	CHECK(DD_PT::Rec.GetPins() == PGB);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Fail2");
	CHECK(DD_PT::Rec.GetTestID() == 5093);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test) == FM3[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit) == LLM[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit) == LHM[3]);
#endif
									// ArrayOfUnsignedM1D
	SetBinResults(NULL, NULL);
	OFD = OFDZ;
	TR = DLOG.Value(PGA1, FD1, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFD, MID1);
	CHECK(TR == TM_PASS);
	CHECK(OFD == OFDZ);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 4);	call_cnt += 4;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_UINT);
	CHECK(DD_PTA::Rec.GetPins() == PGD);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Pass1");
	CHECK(DD_PTA::Rec.GetTestID() == 5040);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test) == FD1[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit) == LLD[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit) == LHD[3]);

#ifdef BROKEN_TEST
	SetBinResults(NULL, NULL);
	OFD = OFDZ;
	TR = DLOG.Value(PGA2, FD2, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Fail1"), FBinArr1, OFD, MID2);
	CHECK(TR == TM_FAIL);
	CHECK(OFD[0] == BoolM(false));
	CHECK(OFD[1] == BoolM(true));
	CHECK(OFD[2] == BoolM(false));
	CHECK(OFD[3] == BoolM(false));
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 4);	call_cnt += 4;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_UINT);
	CHECK(DD_PTA::Rec.GetPins() == PGB);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Fail1");
	CHECK(DD_PTA::Rec.GetTestID() == 5080);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test) == FD2[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit) == LLD[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit) == LHD[3]);

	SetBinResults(NULL, NULL);
	OFD = OFDZ;
	TR = DLOG.Value(PGA3, FD3, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Fail2"), FBinArr3, OFD, MID3);
	CHECK(TR == TM_FAIL);
	CHECK(OFD[0] == BoolM(true));
	CHECK(OFD[1] == BoolM(true));
	CHECK(OFD[2] == BoolM(false));
	CHECK(OFD[3] == BoolM(true));
	CHECK(GetBinResults(FBin3Obj, FBin3Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 4);	call_cnt += 4;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_UINT);
	CHECK(DD_PTA::Rec.GetPins() == PGB);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Fail2");
	CHECK(DD_PTA::Rec.GetTestID() == 5093);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test) == FD3[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit) == LLD[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit) == LHD[3]);
									// Generic ArrayOf
	SetBinResults(NULL, NULL);
	OFM = false;
	OFD = OFDZ;
	ArrayOfBasicVar FVB(4);		SetSVS(FVB, FM3[2], FD3[2], FM3[1], FD3[1]);
	ArrayOfBasicVar LLB(4);		SetSVS(LLB, LLM[2], LLD[2], LLM[1], LLD[1]);
	ArrayOfBasicVar LHB(4);		SetSVS(LHB, LHM[2], LHD[2], LHM[1], LHD[1]);
	ArrayOfBasicVar OFB(4);		SetSVS(OFB, OFM[2], OFD[2], OFM[1], OFD[1]);
	TR = DLOG.Value(PGA1, FVB, LLB, LHB, StringS1D(4, "V"), StringS1D(4, "FailB"), FBinArr1, OFB, MID3);
	CHECK(TR == TM_FAIL);
	CHECK(OFB[0].GetBoolM() == BoolM(false));
	CHECK(OFB[1].GetBoolM1D() == BoolM(false));
	CHECK(OFB[2].GetBoolM() == BoolM(true));
	CHECK(OFB[3].GetBoolM1D() == BoolM(true));
	CHECK(GetBinResults(FBin3Obj, FBin3Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 4);	call_cnt += 4;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_UINT);
	CHECK(DD_PT::Rec.GetPins() == PGC);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "FailB");
	CHECK(DD_PT::Rec.GetTestID() == 5092);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test) == FM3[1]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit) == LLM[1]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit) == LHM[1]);
	CHECK(DD_PTA::Rec.GetType() == SV_UINT);
	CHECK(DD_PTA::Rec.GetPins() == PGD);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "FailB");
	CHECK(DD_PTA::Rec.GetTestID() == 5093);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test) == FD3[1]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit) == LLD[1]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit) == LHD[1]);
#endif

							// Test DLOG FAIL
	EV_CURTP -> SetDlogFilter(EV_FILTER_FAIL_ONLY);
	UTLDatalogMethod::EnableDatalogMethod(0, true, true);		// enable our datalog
									// ArrayOfUnsignedM
	SetBinResults(NULL, NULL);
	OFM = false;
	TR = DLOG.Value(PGA1, FM1, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFM, MID1);
	CHECK(TR == TM_PASS);
	CHECK(OFM == false);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt);

#ifdef BROKEN_TEST
	SetBinResults(NULL, NULL);
	OFM = false;
	TR = DLOG.Value(PGA2, FM2, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Fail1"), FBinArr1, OFM, MID2);
	CHECK(TR == TM_FAIL);
	CHECK(OFM[0] == false);
	CHECK(OFM[1] == true);
	CHECK(OFM[2] == false);
	CHECK(OFM[3] == false);
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 1);	call_cnt += 1;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_UINT);
	CHECK(DD_PT::Rec.GetPins() == PGB);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Fail1");
	CHECK(DD_PT::Rec.GetTestID() == 5060);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test) == FM2[1]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit) == LLM[1]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit) == LHM[1]);

	SetBinResults(NULL, NULL);
	OFM = false;
	TR = DLOG.Value(PGA3, FM3, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Fail2"), FBinArr3, OFM, MID3);
	CHECK(TR == TM_FAIL);
	CHECK(OFM[0] == true);
	CHECK(OFM[1] == true);
	CHECK(OFM[2] == false);
	CHECK(OFM[3] == true);
	CHECK(GetBinResults(FBin3Obj, FBin3Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 3);	call_cnt += 3;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_UINT);
	CHECK(DD_PT::Rec.GetPins() == PGB);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "Fail2");
	CHECK(DD_PT::Rec.GetTestID() == 5093);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test) == FM3[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit) == LLM[3]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit) == LHM[3]);
#endif
									// ArrayOfUnsignedM1D
	SetBinResults(NULL, NULL);
	OFD = OFDZ;
	TR = DLOG.Value(PGA1, FD1, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFD, MID1);
	CHECK(TR == TM_PASS);
	CHECK(OFD == OFDZ);
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(DlogEUT::CallCnt == call_cnt);

#ifdef BROKEN_TEST
	SetBinResults(NULL, NULL);
	OFD = OFDZ;
	TR = DLOG.Value(PGA2, FD2, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Fail1"), FBinArr1, OFD, MID2);
	CHECK(TR == TM_FAIL);
	CHECK(OFD[0] == BoolM(false));
	CHECK(OFD[1] == BoolM(true));
	CHECK(OFD[2] == BoolM(false));
	CHECK(OFD[3] == BoolM(false));
	CHECK(GetBinResults(FBin2Obj, FBin2Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 1);	call_cnt += 1;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_UINT);
	CHECK(DD_PTA::Rec.GetPins() == PGB);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Fail1");
	CHECK(DD_PTA::Rec.GetTestID() == 5060);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test) == FD2[1]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit) == LLD[1]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit) == LHD[1]);

	SetBinResults(NULL, NULL);
	OFD = OFDZ;
	TR = DLOG.Value(PGA3, FD3, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Fail2"), FBinArr3, OFD, MID3);
	CHECK(TR == TM_FAIL);
	CHECK(OFD[0] == BoolM(true));
	CHECK(OFD[1] == BoolM(true));
	CHECK(OFD[2] == BoolM(false));
	CHECK(OFD[3] == BoolM(true));
	CHECK(GetBinResults(FBin3Obj, FBin3Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 3);	call_cnt += 3;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PTA::Rec.GetType() == SV_UINT);
	CHECK(DD_PTA::Rec.GetPins() == PGB);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "Fail2");
	CHECK(DD_PTA::Rec.GetTestID() == 5093);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test) == FD3[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit) == LLD[3]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit) == LHD[3]);
									// Generic ArrayOf
	SetBinResults(NULL, NULL);
	OFM = false;
	OFD = OFDZ;
	SetSVS(FVB, FM3[2], FD3[2], FM3[1], FD3[1]);
	SetSVS(LLB, LLM[2], LLD[2], LLM[1], LLD[1]);
	SetSVS(LHB, LHM[2], LHD[2], LHM[1], LHD[1]);
	SetSVS(OFB, OFM[2], OFD[2], OFM[1], OFD[1]);
	TR = DLOG.Value(PGA1, FVB, LLB, LHB, StringS1D(4, "V"), StringS1D(4, "FailB"), FBinArr1, OFB, MID3);
	CHECK(TR == TM_FAIL);
	CHECK(OFB[0].GetBoolM() == BoolM(false));
	CHECK(OFB[1].GetBoolM1D() == BoolM(false));
	CHECK(OFB[2].GetBoolM() == BoolM(true));
	CHECK(OFB[3].GetBoolM1D() == BoolM(true));
	CHECK(GetBinResults(FBin3Obj, FBin3Obj) == true);
	CHECK(DlogEUT::CallCnt == call_cnt + 2);	call_cnt += 2;
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_PT::Rec.GetType() == SV_UINT);
	CHECK(DD_PT::Rec.GetPins() == PGC);
	CHECK(DD_PT::Rec.GetUnits() == "V");
	CHECK(DD_PT::Rec.GetComment() == "FailB");
	CHECK(DD_PT::Rec.GetTestID() == 5092);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::Test) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test) == FM3[1]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::LowLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit) == LLM[1]);
	CHECK(DD_PT::Rec.Valid(DatalogParametric::HighLimit) == true);
	CHECK(DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit) == LHM[1]);
	CHECK(DD_PTA::Rec.GetType() == SV_UINT);
	CHECK(DD_PTA::Rec.GetPins() == PGD);
	CHECK(DD_PTA::Rec.GetUnits() == "V");
	CHECK(DD_PTA::Rec.GetComment() == "FailB");
	CHECK(DD_PTA::Rec.GetTestID() == 5093);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::Test) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test) == FD3[1]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit) == LLD[1]);
	CHECK(DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit) == true);
	CHECK(DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit) == LHD[1]);
#endif
    }
}

// ***************************************************************************** 

TEST(DlogFunc)
{
    ClearBlockTestNumbers();
    int ii = 0;
    {
	ActiveFlow = (EVO_Flow *)EV_CURTP -> GetActiveNewFlow();
    	PatternSetup s1 = RunTime.GetActivePatternSetup();
	if (Dlog1 == NULL) {				// Install our test datalogger
	    Dlog1 = new DlogEUT();
	    UTLDatalogMethod::InstallDatalogMethod(0, "Filter1", *Dlog1, true, true);
	    CHECK(UTLDatalogMethod::DatalogMethodInstalled(0) == true);
	}
	DlogEUT::CallCnt = 0;
	int call_cnt = 0;				// Working variables

	PinML PGA("ChanA");
	CHECK(PGA.Valid());
	PinML PGB("ChanB");
	CHECK(PGB.Valid());
	PinML PGC("ChanC");
	CHECK(PGC.Valid());
	PinML PGD("ChanD");
	CHECK(PGD.Valid());

	EVO_Bin *PBin1Obj = (EVO_Bin *)TR_FindSymbol(PBin1, EV_BIN);
	CHECK(PBin1Obj != NULL);
	EVO_Bin *PBin2Obj = (EVO_Bin *)TR_FindSymbol(PBin2, EV_BIN);
	CHECK(PBin2Obj != NULL);
	EVO_Bin *FBin1Obj = (EVO_Bin *)TR_FindSymbol(FBin1, EV_BIN);
	CHECK(FBin1Obj != NULL);

	BoolM ORF(false);
	TMResultM TR(TM_PASS);
	EV_CURTP -> SetMajorId(4000);
	SetBinResults(NULL, NULL);
	CHECK(GetBinResults(NULL, NULL) == true);
							// Test DLOG ON
	EV_CURTP -> SetDlogFilter(EV_FILTER_ON);	
	UTLDatalogMethod::EnableDatalogMethod(0, true, false);		// enable our datalog

									// test passing
	TR = TM_PASS;
 	ORF = false;
	SetBinResults(NULL, NULL);
	CHECK_EQUAL(TR, DLOG.Functional(PGA, TR, "Comment1", PBin1, ORF, 10));
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(ORF == false);
	CHECK(DlogEUT::CallCnt == ++call_cnt);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_FT::Rec.GetPins() == PGA);
	CHECK(DD_FT::Rec.GetComment() == "Comment1");
	CHECK(DD_FT::Rec.GetTestID() == 4010);
									// test failing
	TR = TM_FAIL;
 	ORF = false;
	SetBinResults(NULL, NULL);
	CHECK_EQUAL(TR, DLOG.Functional(PGB, TR, "Comment2", FBin1, ORF, 20));
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(ORF == true);
	CHECK(DlogEUT::CallCnt == ++call_cnt);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_FT::Rec.GetPins() == PGB);
	CHECK(DD_FT::Rec.GetComment() == "Comment2");
	CHECK(DD_FT::Rec.GetTestID() == 4020);
									// test passing and failing
	TR = TM_PASS;
 	TR[SITE_2] = TM_FAIL;
 	ORF = false;
	SetBinResults(NULL, NULL);
	CHECK_EQUAL(TR, DLOG.Functional(PGC, TR, "Comment3", FBin1, ORF, 30));
	CHECK(GetBinResults(NULL, FBin1Obj) == true);
	CHECK(ORF[SITE_1] == false);
	CHECK(ORF[SITE_2] == true);
	CHECK(DlogEUT::CallCnt == ++call_cnt);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_FT::Rec.GetPins() == PGC);
	CHECK(DD_FT::Rec.GetComment() == "Comment3");
	CHECK(DD_FT::Rec.GetTestID() == 4030);

							// Test DLOG FAIL
	EV_CURTP -> SetDlogFilter(EV_FILTER_FAIL_ONLY);
	UTLDatalogMethod::EnableDatalogMethod(0, true, true);		// enable our datalog
									// test passing
	TR = TM_PASS;
 	ORF = false;
	SetBinResults(NULL, NULL);
	CHECK_EQUAL(TR, DLOG.Functional(PGA, TR, "Comment1", PBin1, ORF, 10));
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(ORF == false);
	CHECK(DlogEUT::CallCnt == call_cnt);
									// test failing
	TR = TM_FAIL;
 	ORF = false;
	SetBinResults(NULL, NULL);
	CHECK_EQUAL(TR, DLOG.Functional(PGB, TR, "Comment2", FBin1, ORF, 20));
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(ORF == true);
	CHECK(DlogEUT::CallCnt == ++call_cnt);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_FT::Rec.GetPins() == PGB);
	CHECK(DD_FT::Rec.GetComment() == "Comment2");
	CHECK(DD_FT::Rec.GetTestID() == 4020);
									// test passing and failing
	TR = TM_PASS;
 	TR[SITE_2] = TM_FAIL;
 	ORF = false;
	SetBinResults(NULL, NULL);
	CHECK_EQUAL(TR, DLOG.Functional(PGC, TR, "Comment3", FBin1, ORF, 30));
	CHECK(GetBinResults(NULL, FBin1Obj) == true);
	CHECK(ORF[SITE_1] == false);
	CHECK(ORF[SITE_2] == true);
	CHECK(DlogEUT::CallCnt == ++call_cnt);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_FT::Rec.GetPins() == PGC);
	CHECK(DD_FT::Rec.GetComment() == "Comment3");
	CHECK(DD_FT::Rec.GetTestID() == 4030);

							// Test DLOG OFF
	EV_CURTP -> SetDlogFilter(EV_FILTER_OFF);
	UTLDatalogMethod::EnableDatalogMethod(0, false, true);		// disable our datalog
									// test passing
	TR = TM_PASS;
 	ORF = false;
	SetBinResults(NULL, NULL);
	CHECK_EQUAL(TR, DLOG.Functional(PGA, TR, "Comment1", PBin1, ORF, 10));
	CHECK(GetBinResults(NULL, NULL) == true);
	CHECK(ORF == false);
	CHECK(DlogEUT::CallCnt == call_cnt);
									// test failing
	TR = TM_FAIL;
 	ORF = false;
	SetBinResults(NULL, NULL);
	CHECK_EQUAL(TR, DLOG.Functional(PGB, TR, "Comment2", FBin1, ORF, 20));
	CHECK(GetBinResults(FBin1Obj, FBin1Obj) == true);
	CHECK(ORF == true);
	CHECK(DlogEUT::CallCnt == call_cnt);
									// test passing and failing
	TR = TM_PASS;
 	TR[SITE_2] = TM_FAIL;
 	ORF = false;
	SetBinResults(NULL, NULL);
	CHECK_EQUAL(TR, DLOG.Functional(PGC, TR, "Comment3", FBin1, ORF, 30));
	CHECK(GetBinResults(NULL, FBin1Obj) == true);
	CHECK(ORF[SITE_1] == false);
	CHECK(ORF[SITE_2] == true);
	CHECK(DlogEUT::CallCnt == call_cnt);

        // test for the pass result when FailOverRide is on
        EV_FILTER_TYPE save = EV_CURTP->GetFailOverRideFilter(); // save filter
        EV_CURTP->SetFailOverRideFilter(EV_FILTER_ON);           // turn on
	TR         = TM_FAIL;
	CHECK_EQUAL(TM_PASS, DLOG.Functional(PGB, TR));
	TR         = TM_PASS;
 	TR[SITE_2] = TM_FAIL;
	CHECK_EQUAL(TM_PASS, DLOG.Functional(PGB, TR));
        EV_CURTP->SetFailOverRideFilter(save);                   // restore filter
    }

    // Check Registering of Test Numbers
    UUT_Block *block = ev_RunTime.GetActiveTestBlock();
    CHECK(block);
    if (block != NULL) {
	UTL_UTest* utest = block->GetParent();
	CHECK(utest);
	if (utest != NULL) {
	    CHECK_EQUAL(4, utest->GetTestNumbers().size());
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(4000));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(4010));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(4020));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(4030));
	}
    }
}

// ***************************************************************************** 

TEST(DlogText)
{
    int ii = 0;
    {
	ActiveFlow = (EVO_Flow *)EV_CURTP -> GetActiveNewFlow();
    	PatternSetup s1 = RunTime.GetActivePatternSetup();
	if (Dlog1 == NULL) {				// Install our test datalogger
	    Dlog1 = new DlogEUT();
	    UTLDatalogMethod::InstallDatalogMethod(0, "Filter1", *Dlog1, true, true);
	    CHECK(UTLDatalogMethod::DatalogMethodInstalled(0) == true);
	}
	DlogEUT::CallCnt = 0;
	int call_cnt = 0;				// Working variables

							// Test DLOG ON
	EV_CURTP -> SetDlogFilter(EV_FILTER_ON);	
	UTLDatalogMethod::EnableDatalogMethod(0, true, false);		// enable our datalog

	DLOG.Text("Text1");
	CHECK(DlogEUT::CallCnt == ++call_cnt);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_TXT::Rec.GetText() == "Text1");

	DLOG.Text("Text2");
	CHECK(DlogEUT::CallCnt == ++call_cnt);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_TXT::Rec.GetText() == "Text2");

	DLOG.DebugText("DebugText1");
	CHECK(DlogEUT::CallCnt == ++call_cnt);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_TXT::Rec.GetText() == "DebugText1");

	DLOG.DebugText("DebugText2");
	CHECK(DlogEUT::CallCnt == ++call_cnt);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_TXT::Rec.GetText() == "DebugText2");

							// Test DLOG FAIL
	EV_CURTP -> SetDlogFilter(EV_FILTER_FAIL_ONLY);
	UTLDatalogMethod::EnableDatalogMethod(0, true, true);		// enable our datalog

	DLOG.Text("Text1");
	CHECK(DlogEUT::CallCnt == call_cnt);

	DLOG.Text("Text2");
	CHECK(DlogEUT::CallCnt == call_cnt);

	DLOG.DebugText("DebugText1");			// should work in FailOnly mode
	CHECK(DlogEUT::CallCnt == ++call_cnt);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_TXT::Rec.GetText() == "DebugText1");

	DLOG.DebugText("DebugText2");
	CHECK(DlogEUT::CallCnt == ++call_cnt);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_TXT::Rec.GetText() == "DebugText2");


							// Test DLOG OFF
	EV_CURTP -> SetDlogFilter(EV_FILTER_OFF);
	UTLDatalogMethod::EnableDatalogMethod(0, false, true);		// disable our datalog

	DLOG.Text("Text1");
	CHECK(DlogEUT::CallCnt == call_cnt);

	DLOG.Text("Text2");
	CHECK(DlogEUT::CallCnt == call_cnt);

	DLOG.DebugText("DebugText1");
	CHECK(DlogEUT::CallCnt == call_cnt);

	DLOG.DebugText("DebugText2");
	CHECK(DlogEUT::CallCnt == call_cnt);
    }
}

// ***************************************************************************** 

TEST(DlogGeneric)
{
    int ii = 0;
    {
	ActiveFlow = (EVO_Flow *)EV_CURTP -> GetActiveNewFlow();
    	PatternSetup s1 = RunTime.GetActivePatternSetup();
	if (Dlog1 == NULL) {				// Install our test datalogger
	    Dlog1 = new DlogEUT();
	    UTLDatalogMethod::InstallDatalogMethod(0, "Filter1", *Dlog1, true, true);
	    CHECK(UTLDatalogMethod::DatalogMethodInstalled(0) == true);
	}
	DlogEUT::CallCnt = 0;
	int call_cnt = 0;				// Working variables

	ArrayOfBasicVar V1(2);
	V1[0] = IntS(10);
	V1[1] = IntM(20);
	ArrayOfBasicVar V2(4);
	V2[0] = IntS(30);
	V2[1] = IntM(40);
	V2[2] = IntS1D(4, 50);
	V2[3] = IntM1D(8, 60);

							// Test DLOG ON
	EV_CURTP -> SetDlogFilter(EV_FILTER_ON);	
	UTLDatalogMethod::EnableDatalogMethod(0, true, false);		// enable our datalog

	DLOG.Generic(V1);
	CHECK(DlogEUT::CallCnt == ++call_cnt);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_GEN::Rec.GetData() == V1);

	DLOG.Generic(V2);
	CHECK(DlogEUT::CallCnt == ++call_cnt);
	CHECK(DlogEUT::LastPtr != NULL);
	CHECK(DlogEUT::LastValidPtr == DlogEUT::LastPtr);
	CHECK(DD_GEN::Rec.GetData() == V2);

							// Test DLOG FAIL
	EV_CURTP -> SetDlogFilter(EV_FILTER_FAIL_ONLY);
	UTLDatalogMethod::EnableDatalogMethod(0, true, true);		// enable our datalog

	DLOG.Generic(V1);
	CHECK(DlogEUT::CallCnt == call_cnt);

	DLOG.Generic(V2);
	CHECK(DlogEUT::CallCnt == call_cnt);

							// Test DLOG OFF
	EV_CURTP -> SetDlogFilter(EV_FILTER_OFF);
	UTLDatalogMethod::EnableDatalogMethod(0, false, true);		// disable our datalog

	DLOG.Generic(V1);
	CHECK(DlogEUT::CallCnt == call_cnt);

	DLOG.Generic(V2);
	CHECK(DlogEUT::CallCnt == call_cnt);

    }
}

// ***************************************************************************** 

int SetAllBins(int scount, int sfinal, int inc)
{
    int ret = 0;
    BaseSymbol *obj_list[16384];
    memset( obj_list, 0, sizeof( obj_list ));
    int NBins =  EV_GetObjectPtrList (obj_list, 16384, EV_BIN);
    int count = scount;
    int fcount = sfinal;
    for (int ii = 0; ii < NBins; ii++) {
	EVO_Bin *bin = (EVO_Bin *)obj_list[ii];
        // NULLBINs are not editable and we don't want to log them.
	if (bin != NULL && bin->GetEditable()) {
	    bin -> ResetFinalCounts();
	    bin -> SetCount(fcount);
	    (void) bin -> GetFinalCount(TRUE);
	    bin -> SetCount(count);
	    count += inc;
	    fcount += inc;
	    ret++;
	}
    }
    return ret;
}

void SetupWaferSites(EVO_WaferDescriptor &WD, int x, int y, EVO_Bin &bin1, ev_SiteNumber site)
{
    EV_CURTP -> SetWaferCoords(x, y, site);
    WD.SetPoint(bin1.GetSoftBinNumber(), (bin1.GetBinType() == EVB_PASS) ? true : false, bin1.GetHWBin(), EV_CURTP -> GetCurSerial(site), site, bin1.GetFullName());
}

void SetupWafer(EVO_Bin &bin1, EVO_Bin &bin2)
{
    EVO_WaferDescriptor *WD = (EVO_WaferDescriptor *)EV_CURTP -> GetActiveWaferMap();
    if (WD != NULL) {
	EV_CURTP -> SetCurSerial(1);
	SetupWaferSites(*WD, 0, 0, bin1, ev_SiteNumber(1));
	SetupWaferSites(*WD, 0, 1, bin2, ev_SiteNumber(2));
	EV_CURTP -> SetCurSerial(3);
	SetupWaferSites(*WD, 0, 2, bin1, ev_SiteNumber(1));
	SetupWaferSites(*WD, 0, 3, bin2, ev_SiteNumber(2));
	EV_CURTP -> SetCurSerial(5);
	SetupWaferSites(*WD, 1, 0, bin1, ev_SiteNumber(1));
	SetupWaferSites(*WD, 1, 1, bin2, ev_SiteNumber(2));
	EV_CURTP -> SetCurSerial(7);
	SetupWaferSites(*WD, 1, 2, bin1, ev_SiteNumber(1));
	SetupWaferSites(*WD, 1, 3, bin2, ev_SiteNumber(2));
	EV_CURTP -> SetCurSerial(9);
	SetupWaferSites(*WD, 2, 0, bin1, ev_SiteNumber(1));
	SetupWaferSites(*WD, 2, 1, bin2, ev_SiteNumber(2));
	EV_CURTP -> SetCurSerial(11);
	SetupWaferSites(*WD, 2, 2, bin1, ev_SiteNumber(1));
	SetupWaferSites(*WD, 2, 3, bin2, ev_SiteNumber(2));
	EV_CURTP -> SetCurSerial(13);
	SetupWaferSites(*WD, 3, 0, bin1, ev_SiteNumber(1));
	SetupWaferSites(*WD, 3, 1, bin2, ev_SiteNumber(2));
	EV_CURTP -> SetCurSerial(15);
	SetupWaferSites(*WD, 3, 2, bin1, ev_SiteNumber(1));
	SetupWaferSites(*WD, 3, 3, bin2, ev_SiteNumber(2));
    }
}

struct HWBinStruct
{
    HWBinStruct() : pass(true),name(""),finalCount(0),finalSiteCount() {}

    bool pass;
    StringS name;
    unsigned finalCount;
    UnsignedM finalSiteCount;
};

TEST(DlogSupportObjs)
{
    {
	EVO_Bin *PBin1Obj = (EVO_Bin *)TR_FindSymbol(PBin1, EV_BIN);
	CHECK(PBin1Obj != NULL);
	EVO_Bin *PBin2Obj = (EVO_Bin *)TR_FindSymbol(PBin2, EV_BIN);
	CHECK(PBin2Obj != NULL);
	EVO_Bin *FBin1Obj = (EVO_Bin *)TR_FindSymbol(FBin1, EV_BIN);
	CHECK(FBin1Obj != NULL);
	EVO_Bin *FBin2Obj = (EVO_Bin *)TR_FindSymbol(FBin2, EV_BIN);
	CHECK(FBin2Obj != NULL);
	EVO_Bin *FBin3Obj = (EVO_Bin *)TR_FindSymbol(FBin3, EV_BIN);
	CHECK(FBin3Obj != NULL);
							// Test DuringTestExecution
	ev_RunTime.SetTestInExecution(TRUE);
	CHECK(RunTime.DuringTestExecution() == true);
	ev_RunTime.SetTestInExecution(FALSE);
	CHECK(RunTime.DuringTestExecution() == false);
							// GetTestID is tested by code above
							// Test GetCurrentTime
	FloatS CTime1(RunTime.GetCurrentTime());
	usleep(100);
	FloatS CTime2(RunTime.GetCurrentTime());
	CHECK((CTime2 - CTime1) > 0.0);
	CHECK((CTime2 - CTime1) < 1.0);
							// Test GetEndOfTestData
	EndOfTestStruct EOT;
	EV_CURTP -> SetPartText("Part1", ev_SiteNumber(1));
	EV_CURTP -> SetPartText("Part2", ev_SiteNumber(2));
	EV_CURTP -> SetWaferCoords(1, 2, ev_SiteNumber(1));
	EV_CURTP -> SetWaferCoords(2, 3, ev_SiteNumber(2));

	SetBinResults(NULL, NULL);
	EV_CURTP -> SetCurSerial(1);
	CHECK(RunTime.GetEndOfTestData(EOT) == true);
	CHECK(EOT.SerialNumbers[SITE_1] == 1);
	CHECK(EOT.SerialNumbers[SITE_2] == 2);
	CHECK(EOT.HardwareBinNumbers == -1);
	CHECK(EOT.SoftwareBinNumbers == -1);
	CHECK(EOT.BinNames == "");
	CHECK(EOT.PartTexts[SITE_1] == "Part1");
	CHECK(EOT.PartTexts[SITE_2] == "Part2");
	CHECK(EOT.Results[SITE_1] == UTL_VOID);
	CHECK(EOT.Results[SITE_2] == UTL_VOID);
	CHECK(EOT.XCoord[SITE_1] == 1);
	CHECK(EOT.YCoord[SITE_1] == 2);
	CHECK(EOT.XCoord[SITE_2] == 2);
	CHECK(EOT.YCoord[SITE_2] == 3);

	ev_RunTime.SetTestInExecution(TRUE);
	CHECK(RunTime.DuringTestExecution() == true);
	SetBinResults(PBin1Obj, FBin1Obj);
	EV_CURTP -> SetCurSerial(3);
	UTLDatalogMethod::IncEOTTransactionCount(); // to increment EOT transaction count
	CHECK(RunTime.GetEndOfTestData(EOT) == false);
	CHECK(EOT.SerialNumbers[SITE_1] == 3);
	CHECK(EOT.SerialNumbers[SITE_2] == 4);
	CHECK(EOT.HardwareBinNumbers[SITE_1] == PBin1Obj -> GetHWBin());
	CHECK(EOT.HardwareBinNumbers[SITE_2] == FBin1Obj -> GetHWBin());
	CHECK(EOT.SoftwareBinNumbers[SITE_1] == PBin1Obj -> GetSoftBinNumber());
	CHECK(EOT.SoftwareBinNumbers[SITE_2] == FBin1Obj -> GetSoftBinNumber());
	CHECK(EOT.BinNames[SITE_1] == PBin1);
	CHECK(EOT.BinNames[SITE_2] == FBin1);
	CHECK(EOT.PartTexts[SITE_1] == "Part1");
	CHECK(EOT.PartTexts[SITE_2] == "Part2");
	CHECK(EOT.Results[SITE_1] == true);
	CHECK(EOT.Results[SITE_2] == false);
	CHECK(EOT.XCoord[SITE_1] == 1);
	CHECK(EOT.YCoord[SITE_1] == 2);
	CHECK(EOT.XCoord[SITE_2] == 2);
	CHECK(EOT.YCoord[SITE_2] == 3);
							// Test GetBinInfo
        typedef std::map<int,HWBinStruct> hw_map_type;
        hw_map_type hwBinMap;

	BinInfoArrayStruct BI;
	HWBinInfoArrayStruct HWBI;
	BinCountStruct PI;
	BinCountStruct FI;
	int nbins = SetAllBins(10, 20, 50);
	CHECK(RunTime.GetBinInfo(BI, PI, FI) == false);
	CHECK(RunTime.GetBinInfo(HWBI) == false);
	CHECK(BI.NumBins == nbins);
	UnsignedS PCountS(0);
	UnsignedM PCountM(0);
	UnsignedS FCountS(0);
	UnsignedM FCountM(0);
	UnsignedS PFCountS(0);
	UnsignedM PFCountM(0);
	UnsignedS FFCountS(0);
	UnsignedM FFCountM(0);
	int ii = 0;
	for (ii = 0; ii < nbins; ii++) {
	    EVO_Bin *bin = (EVO_Bin *)TR_FindSymbol(BI.BinName[ii], EV_BIN);
	    CHECK(bin != NULL);
	    CHECK((BI.Description[ii] == "PASS") || (BI.Description[ii] == "FAIL"));
	    if (bin != NULL) {
	    	CHECK(BI.SWBinNumber[ii] == bin -> GetSoftBinNumber());
	    	CHECK(BI.HWBinNumber[ii] == bin -> GetHWBin());
	    	CHECK(BI.MaxCount[ii] == bin -> GetMaxCount());
	    	CHECK(BI.OverFlowBin[ii] == bin -> GetOverFlow());
		CHECK(BI.Count[ii] == bin -> GetCount());
		CHECK(BI.SiteCount[ii][SITE_1] == bin -> GetPerSiteCount(ev_SiteNumber(1)));
		CHECK(BI.SiteCount[ii][SITE_2] == bin -> GetPerSiteCount(ev_SiteNumber(2)));
		CHECK(BI.FinalCount[ii] == bin -> GetFinalCount(FALSE));
		CHECK(BI.FinalSiteCount[ii][SITE_1] == bin -> GetFinalCount(FALSE, ev_SiteNumber(1)));
		CHECK(BI.FinalSiteCount[ii][SITE_2] == bin -> GetFinalCount(FALSE, ev_SiteNumber(2)));
		if (BI.Description[ii] == "PASS") {
		    PCountS += BI.Count[ii];
		    PCountM += BI.SiteCount[ii];
		    PFCountS += BI.FinalCount[ii];
		    PFCountM += BI.FinalSiteCount[ii];
		}
		else {
		    FCountS += BI.Count[ii];
		    FCountM += BI.SiteCount[ii];
		    FFCountS += BI.FinalCount[ii];
		    FFCountM += BI.FinalSiteCount[ii];
		}

                // Hardware bin info:
                int hwBin = bin -> GetHWBin();
                HWBinStruct & hwBinStruct = hwBinMap[hwBin];
                hwBinStruct.pass &= (BI.Description[ii][0] == 'P');
                hwBinStruct.finalCount += bin -> GetFinalCount(FALSE);
                hwBinStruct.finalSiteCount[SITE_1] += bin -> GetFinalCount(FALSE, ev_SiteNumber(1));
                hwBinStruct.finalSiteCount[SITE_2] += bin -> GetFinalCount(FALSE, ev_SiteNumber(2));
	    }
	}
	CHECK(PI.Count == PCountS);
	CHECK(PI.SiteCount == PCountM);
	CHECK(PI.FinalCount == PFCountS);
	CHECK(PI.FinalSiteCount == PFCountM);
	CHECK(FI.Count == FCountS);
	CHECK(FI.SiteCount == FCountM);
	CHECK(FI.FinalCount == FFCountS);
	CHECK(FI.FinalSiteCount == FFCountM);

        CHECK_EQUAL(HWBI.NumBins, hwBinMap.size());
        hw_map_type::iterator it = hwBinMap.begin(), end = hwBinMap.end();
        for(int indx = 0; it != end; ++it, ++indx)
        {
            CHECK_EQUAL(HWBI.BinName[indx], it->second.name);
            CHECK_EQUAL((HWBI.Description[indx][0] == 'P'), it->second.pass);
            CHECK_EQUAL(HWBI.BinNumber[indx], it->first);
            CHECK_EQUAL(HWBI.FinalCount[indx], it->second.finalCount);
            CHECK(HWBI.FinalSiteCount[SITE_1][indx] == it->second.finalSiteCount[SITE_1]);
            CHECK(HWBI.FinalSiteCount[SITE_2][indx] == it->second.finalSiteCount[SITE_2]);
        }

							// Test GetWaferInfo
	EV_CURTP -> SetLotId("Lot1");
	EV_CURTP -> SetWaferId("Wafer1");
	EV_CURTP -> SetDevice("Device1");
	SetupWafer(*PBin1Obj, *FBin1Obj);
	WaferInfoStruct WI;
	CHECK(RunTime.GetWaferInfo(WI) == true);
	CHECK(WI.NumDie == 16);
	CHECK(WI.NumXPoints == 4);
	CHECK(WI.NumYPoints == 4);
	CHECK(WI.NumPasses == 8);
	CHECK(WI.NumFails == 8);
	CHECK(WI.NumTested == 16);
	CHECK(WI.NumRetested == 0);
	CHECK(WI.DeviceName == "Device1");
	CHECK(WI.LotID == "Lot1");
	CHECK(WI.WaferID == "Wafer1");
	CHECK(WI.TestYield == 50);
	CHECK(WI.NormalizedYield == 50);
	CHECK(WI.Points.NumPoints == 16);
	for (ii = 0; ii < WI.Points.NumPoints; ii++) {
	    CHECK(WI.Points.XCoord[ii] == (ii / 4));
	    CHECK(WI.Points.YCoord[ii] == (ii & 3));
	    EVO_Bin *bin = (ii & 1) ? FBin1Obj : PBin1Obj;
	    CHECK(WI.Points.SWBinNumber[ii] == bin -> GetSoftBinNumber());
	    CHECK(WI.Points.HWBinNumber[ii] == bin -> GetHWBin());
	    CHECK(WI.Points.SerialNumber[ii] == (ii + 1));
	    CHECK(WI.Points.Stat[ii] == (bin -> GetBinType() == EVB_PASS) ? UTL::TM_PASS : UTL::TM_FAIL);
	    CHECK(WI.Points.SiteNumber[ii] == (ii & 2) ? 2 : 1);
	}
    }
}

// ***************************************************************************** 

TEST(DlogFormatSupport)
{
    {
	StringS str, units, ustr, si_units, scale_units;
	double scale = 0.0;
	int nchars = 0;

							// test CalculateUnitScale
	scale = DatalogBaseUserData::CalculateUnitScale("uV", ustr);
	CHECK(scale == 1e6);
	CHECK(ustr == "uV");
	scale = DatalogBaseUserData::CalculateUnitScale("=A", ustr);
	CHECK(scale == 1.0);
	CHECK(ustr == "A");
	scale = DatalogBaseUserData::CalculateUnitScale("S", ustr);
	CHECK(scale == 0.0);
	CHECK(ustr == "S");
							// test CalculateUnitScale alternative
        scale = DatalogBaseUserData::CalculateUnitScale("uV", UTL_VOID, UTL_VOID, UTL_VOID, si_units, scale_units);
        CHECK(scale == 1e6);
        CHECK(si_units = "V");
        CHECK(scale_units = "uV");
	scale = DatalogBaseUserData::CalculateUnitScale("=A", UTL_VOID, UTL_VOID, UTL_VOID, si_units, scale_units);
	CHECK(scale == 1.0);
        CHECK(si_units = "A");
	CHECK(scale_units == "A");
	scale = DatalogBaseUserData::CalculateUnitScale("S", FloatS(100e-9), UTL_VOID, UTL_VOID, si_units, scale_units);
	CHECK(scale == 1e9);
	CHECK(si_units == "S");
	CHECK(scale_units == "nS");
	scale = DatalogBaseUserData::CalculateUnitScale("S", UTL_VOID, FloatS(-150e-9), UTL_VOID, si_units, scale_units);
	CHECK(scale == 1e9);
	CHECK(si_units == "S");
	CHECK(scale_units == "nS");
	scale = DatalogBaseUserData::CalculateUnitScale("S", UTL_VOID, UTL_VOID, FloatS1D(5, 200e-9), si_units, scale_units);
	CHECK(scale == 1e9);
	CHECK(si_units == "S");
	CHECK(scale_units == "nS");
	scale = DatalogBaseUserData::CalculateUnitScale("S", UTL_VOID, FloatS1D(10, 800e-12), FloatS1D(10, 1.1e-9), si_units, scale_units);
	CHECK(scale == 1e9);
	CHECK(si_units == "S");
	CHECK(scale_units == "nS");
	scale = DatalogBaseUserData::CalculateUnitScale("S", UTL_VOID, UTL_VOID, UTL_VOID, si_units, scale_units);
	CHECK(scale == 0.0);
	CHECK(si_units == "S");
	CHECK(scale_units == "S");
	scale = DatalogBaseUserData::CalculateUnitScale("", UTL_VOID, UTL_VOID, UTL_VOID, si_units, scale_units);
	CHECK(scale == 0.0);
	CHECK(si_units == "");
	CHECK(scale_units == "");
	scale = DatalogBaseUserData::CalculateUnitScale("", UnsignedS(12345), UTL_VOID, UTL_VOID, si_units, scale_units);
	CHECK(scale == 0.0);
	CHECK(si_units == "");
	CHECK(scale_units == "");
	scale = DatalogBaseUserData::CalculateUnitScale("", UTL_VOID, IntM(12345), UTL_VOID, si_units, scale_units);
	CHECK(scale == 0.0);
	CHECK(si_units == "");
	CHECK(scale_units == "");
							// test CalculateAutoRangeUnitScale - user defined units version
							// test FormatSVData - scalar version
	FloatS VA, LL, HL;
	VA = 2.1111e-7; LL = 1.1111e-7; HL = 3.1111e-7;
	scale = DatalogBaseUserData::CalculateAutoRangeUnitScale("A", ustr, VA, LL, HL);
	CHECK(scale == 1e9);
	CHECK(ustr == "nA");
	CHECK(DatalogBaseUserData::FormatSVData(str, VA, 12, scale) == true);
	CHECK(str.Length() == 12);
	CHECK(str.Find("211.1") > 0);
	CHECK(DatalogBaseUserData::FormatSVData(str, LL, 12, scale) == true);
	CHECK(str.Length() == 12);
	CHECK(str.Find("111.1") >= 0);
	CHECK(DatalogBaseUserData::FormatSVData(str, HL, 12, scale) == true);
	CHECK(str.Length() == 12);
	CHECK(str.Find("311.1") > 0);
	scale = DatalogBaseUserData::CalculateAutoRangeUnitScale("S", ustr, VA);
	CHECK(scale == 1e9);
	CHECK(ustr == "nS");
	CHECK(DatalogBaseUserData::FormatSVData(str, VA, 12, scale) == true);
	CHECK(str.Length() == 12);
	CHECK(str.Find("211.1") >= 0);
	HL = 3.1111e-6;
	scale = DatalogBaseUserData::CalculateAutoRangeUnitScale("A", ustr, VA, HL);
	CHECK(scale == 1e6);
	CHECK(ustr == "uA");
	CHECK(DatalogBaseUserData::FormatSVData(str, VA, 12, scale) == true);
	CHECK(str.Length() == 12);
	CHECK(str.Find("0.2111") >= 0);
							// test CalculateAutoRangeUnitScale - Float variable version
							// test FormatSVData - array version
	FloatS1D FS1D(10, 10e-3);
	FS1D.SetUnits("V");
	FloatM1D FM1D(10, 10e-3);
	FM1D.SetUnits("S");
	FloatSL FSL(10, 20e-6);
	FSL.SetUnits("A");
	for (int ii = 0; ii < 10; ii++) {
	    FS1D[ii] = (ii * 3e-4);
	    FSL[ii] = (ii * 6e-7);
	    FM1D[SITE_1][ii] = ii * 4e-11;
	    FM1D[SITE_2][ii] = ii * 5e-12;
	}

	VA = "100pS";
	scale = DatalogBaseUserData::CalculateAutoRangeUnitScale(ustr, VA);
	CHECK(scale == 1e12);
	CHECK(ustr == "ps");
	CHECK(DatalogBaseUserData::FormatSVData(str, VA, 1, 12, scale) == false);
	CHECK(DatalogBaseUserData::FormatSVData(str, VA, 0, 12, scale) == true);
	CHECK(str.Length() == 12);
	CHECK(str.Find("100.") >= 0);

	scale = DatalogBaseUserData::CalculateAutoRangeUnitScale(ustr, FS1D);
	CHECK(scale == 1e3);
	CHECK(ustr == "mV");
	CHECK(DatalogBaseUserData::FormatSVData(str, FS1D, -1, 12, scale) == false);
	CHECK(DatalogBaseUserData::FormatSVData(str, FS1D, 10, 12, scale) == false);
	CHECK(DatalogBaseUserData::FormatSVData(str, FS1D, 0, 12, scale) == true);
	CHECK(str.Find("0.000") >= 0);
	CHECK(DatalogBaseUserData::FormatSVData(str, FS1D, 9, 12, scale) == true);
	CHECK(str.Find("2.700") >= 0);

	scale = DatalogBaseUserData::CalculateAutoRangeUnitScale(ustr, FSL);
	CHECK(scale == 1e6);
	CHECK(ustr == "uA");
	CHECK(DatalogBaseUserData::FormatSVData(str, FSL, 0, 12, scale) == true);
	CHECK(str.Find("0.000") >= 0);
	CHECK(DatalogBaseUserData::FormatSVData(str, FSL, 9, 12, scale) == true);
	CHECK(str.Find("5.400") >= 0);

	VA = "10nS";
	LL = "100pS";
	HL = "1uS";
	// Test scale with M1D
	scale = DatalogBaseUserData::CalculateAutoRangeUnitScale("S", ustr, FM1D);
	CHECK(scale == 1e12);
	CHECK(ustr == "pS");
	scale = DatalogBaseUserData::CalculateAutoRangeUnitScale("S", ustr, FM1D, LL);
	CHECK(scale == 1e12);
	CHECK(ustr == "pS");
	scale = DatalogBaseUserData::CalculateAutoRangeUnitScale("S", ustr, FM1D, VA);
	CHECK(scale == 1e9);
	CHECK(ustr == "nS");
	scale = DatalogBaseUserData::CalculateAutoRangeUnitScale("S", ustr, FM1D, HL);
	CHECK(scale == 1e6);
	CHECK(ustr == "uS");
	scale = DatalogBaseUserData::CalculateAutoRangeUnitScale("S", ustr, FM1D, HL, LL);
	CHECK(scale == 1e6);
	CHECK(ustr == "uS");
	scale = DatalogBaseUserData::CalculateAutoRangeUnitScale("S", ustr, FM1D, HL, VA);
	CHECK(scale == 1e6);
	CHECK(ustr == "uS");
	scale = DatalogBaseUserData::CalculateAutoRangeUnitScale("S", ustr, FM1D, VA, LL);
	CHECK(scale == 1e9);
	CHECK(ustr == "nS");

							// test FormatSVData - int_part_width
        VA = "200000";
	CHECK(DatalogBaseUserData::FormatSVData(str, VA, 13, 1.0) == true);
        CHECK_EQUAL(" 200000.0000000", str);
	CHECK(DatalogBaseUserData::FormatSVData(str, VA, 13, 1.0, 10) == true);
        CHECK_EQUAL("   200000.000", str);

							// test GetNumberOfElements
	CHECK(DatalogBaseUserData::GetNumberOfElements(VA) == 1);
	CHECK(DatalogBaseUserData::GetNumberOfElements(FS1D) == 10);
	CHECK(DatalogBaseUserData::GetNumberOfElements(FSL) == 10);

							// test FormatPins
	PinML PG1 = "ChanC", PG2 = "P00+P01+P02+P03";
	DatalogBaseUserData::FormatPins(str, PG1, 30);
	CHECK(str.Length() == 30);
	CHECK(str.Find("ChanC") >= 0);
	DatalogBaseUserData::FormatPins(str, PG2, 30);
	CHECK(str.Length() == 30);
	CHECK(str.Find("P00+P01+P02+P03") >= 0);

//	FloatM1D yyy("Site(Array(100pS, 200pS, 300pS), Array(150pS, 250pS, 350pS))");
//cout << "yyy = " << yyy << ", units = " << yyy.GetUnits() << endl;
//	FS1D = UTL_VOID;
//	BasicVar BS = yyy;
//	FloatM1D xxx = BS.GetFloatM1D();
//	FS1D = xxx[SITE_1];
//	scale = DatalogBaseUserData::CalculateAutoRangeUnitScale(ustr, FS1D);
//	CHECK(DatalogBaseUserData::FormatSVData(str, FS1D, 9, 12, scale) == true);
//cout << "ustr = " << ustr << ", str = " << str << endl;
    }
}

TEST(SPR192492_UserDefinedUnitScale)
{
	TestProg.DefineBaseUnitString("ZZ");
	StringS ustr;
	double scale = DatalogBaseUserData::CalculateUnitScale("ZZ", ustr);
	CHECK(scale == 1.0);
	CHECK(ustr == "ZZ");
	scale = DatalogBaseUserData::CalculateUnitScale("mZZ", ustr);
	CHECK(scale == 1e3);
	CHECK(ustr == "mZZ");
	scale = DatalogBaseUserData::CalculateUnitScale("uZZ", ustr);
	CHECK(scale == 1e6);
	CHECK(ustr == "uZZ");
	scale = DatalogBaseUserData::CalculateUnitScale("EZZ", ustr);
	CHECK(scale == 1e-18);
	CHECK(ustr == "EZZ");
	scale = DatalogBaseUserData::CalculateUnitScale("=ZZ", ustr);
	CHECK(scale == 1.0);
	CHECK(ustr == "ZZ");
}

// ***************************************************************************** 

inline int GetS1Val(int zz, int ii)
{
    return ((ii + 1) * 10) + ((zz & 7) - 3);
}

inline int GetS2Val(int zz, int ii)
{
    return ((ii + 2) * 12) + (3 - (zz & 7));
}

void StuffRes(TMResultM &Val, int ii)
{
    Val[SITE_1] = ((ii & 3) == 1) ? TM_FAIL : TM_PASS;
    Val[SITE_2] = ((ii & 3) == 3) ? TM_FAIL : TM_PASS;
}

template<class SV> void StuffVal(SV &Val, int zz, int ii)
{
    int v1 = GetS1Val(zz, ii);
    int v2 = GetS2Val(zz, ii);
    Val[SITE_1] = v1;
    Val[SITE_2] = v2;
}

void StuffRes(TMResultM1D &Val, int npins, int ii)
{
    Val.Resize(npins);
    for (int n1 = 0; n1 < npins; n1++) {
    	Val[SITE_1][n1] = ((ii & 3) == 1) ? ((n1 & 7) == 3) ? TM_FAIL : TM_PASS : TM_PASS;
    	Val[SITE_2][n1] = ((ii & 3) == 3) ? ((n1 & 7) == 3) ? TM_FAIL : TM_PASS : TM_PASS;
    }
}

template<class SV> void StuffVal(SV &Val, int npins, int zz, int ii)
{
    Val.Resize(npins);
    for (int n1 = 0; n1 < npins; n1++) {
    	int v1 = GetS1Val(zz, ii);
    	int v2 = GetS2Val(zz, ii);
    	Val[SITE_1][n1] = v1;
    	Val[SITE_2][n1] = v2;
    }
}


TEST(TSRDatabase)
{
    PinML dpins = "DataPins";
    CHECK(dpins.Valid());
    int npins = dpins.GetNumPins();
    CHECK(npins == 32);
    UTLTsrDatabase &TSR = UTLTsrDatabase::GetTSR();
    CHECK(TSR.GetTSREnable() == false);
    CHECK(UTLDatalogMethod::GetTSREnable() == TSR.GetTSREnable());
    TSR.SetUserEnable(true, false);
    CHECK(TSR.GetTSREnable() == true);
    CHECK(UTLDatalogMethod::GetTSREnable() == TSR.GetTSREnable());
    TSR.SetUserEnable(false, true);
    CHECK(TSR.GetTSREnable() == false);
    CHECK(UTLDatalogMethod::GetTSREnable() == TSR.GetTSREnable());
    TSR.SetSystemEnable(true);
    CHECK(TSR.GetTSREnable() == true);
    CHECK(UTLDatalogMethod::GetTSREnable() == TSR.GetTSREnable());
    TSR.SetUserEnable(false, false);
    CHECK(TSR.GetTSREnable() == false);
    CHECK(UTLDatalogMethod::GetTSREnable() == TSR.GetTSREnable());
    TSR.SetUserEnable(true, false);
    CHECK(UTLDatalogMethod::GetTSREnable() == TSR.GetTSREnable());

    UTL::TSRInfoStruct Info;
    CHECK(TSR.StuffData(Info) == 0);

    int nloops = 1000;
    int nindexes = 14;

    int ii = 0, zz = 0;
    for (zz = 0; zz < nloops; zz++) {
    	for (ii = 0; ii < nindexes; ii++) {
	    char buff[64];
	    sprintf(buff, "test_%d", ii * 10);
	    int type = ii % 7;
	    if (type == 0) {				// FloatM PTR
	    	FloatM f1;
		TMResultM r1;
		StuffRes(r1, ii);
	    	StuffVal(f1, zz, ii);
	    	TSR.AddResult(ii * 10, buff, r1, f1);
	    }
	    else if (type == 2) {			// UnsignedM PTR
	    	IntM f1;
		TMResultM r1;
		StuffRes(r1, ii);
	    	StuffVal(f1, zz, ii);
	    	TSR.AddResult(ii * 10, buff, r1, f1);
	    }
	    else if (type == 4) {			// IntM PTR
	    	UnsignedM f1;
		TMResultM r1;
		StuffRes(r1, ii);
	    	StuffVal(f1, zz, ii);
	    	TSR.AddResult(ii * 10, buff, r1, f1);
	    }
	    else if (type == 1) {			// FloatM MPR
	    	FloatM1D f1;
	    	TMResultM1D r1;
	    	StuffRes(r1, npins, ii);
	    	StuffVal(f1, npins, zz, ii);
	    	TSR.AddResult(ii * 10, buff, dpins, r1, f1);
	    }
	    else if (type == 3) {			// IntM MPR
	    	IntM1D f1;
	    	TMResultM1D r1;
	    	StuffRes(r1, npins, ii);
	    	StuffVal(f1, npins, zz, ii);
	    	TSR.AddResult(ii * 10, buff, dpins, r1, f1);
	    }
	    else if (type == 5) {			// UnsignedM MPR
	    	UnsignedM1D f1;
	    	TMResultM1D r1;
	    	StuffRes(r1, npins, ii);
	    	StuffVal(f1, npins, zz, ii);
	    	TSR.AddResult(ii * 10, buff, dpins, r1, f1);
	    }
	    else {					// FTR
	    	TMResultM r1;
	    	StuffRes(r1, ii);
	    	TSR.AddResult(ii * 10, buff, r1);
	    }
	}
    }
    CHECK(TSR.StuffData(Info) == nindexes);
    CHECK(Info.TestNum.GetSize() == nindexes);
    CHECK(Info.TestText.GetSize() == nindexes);
    CHECK(Info.TestType.GetSize() == nindexes);
    CHECK(Info.NumTested.GetSize() == nindexes);
    CHECK(Info.NumFails.GetSize() == nindexes);
    CHECK(Info.PassPercent.GetSize() == nindexes);
    CHECK(Info.MinValue.GetSize() == nindexes);
    CHECK(Info.MaxValue.GetSize() == nindexes);
    CHECK(Info.Sums.GetSize() == nindexes);
    CHECK(Info.SumOfSquares.GetSize() == nindexes);
    CHECK(Info.LastStatus.GetSize() == nindexes);
    CHECK(Info.LastValue.GetSize() == nindexes);
    for (ii = 0; ii < nindexes; ii++) {
// fprintf(stdout, "%3d: %12s, %c, %4d of %4d fails (%d) %3.2f%%", Info.TestNum[ii], (const char *)Info.TestText[ii], Info.TestType[ii][0], (unsigned)Info.NumFails[SITE_1][ii], (unsigned)Info.NumTested[SITE_1][ii], (int)Info.LastStatus[SITE_1][ii], (double)Info.PassPercent[SITE_1][ii] * 100.0);
	CHECK(Info.TestNum[ii] == (ii * 10));
	char buff[64];
	sprintf(buff, "test_%d", ii * 10);
	CHECK(Info.TestText[ii] == buff);
	int type = ii % 7;
	switch(type) {
	    case 0:
	    case 2:
	    case 4:
		CHECK(Info.TestType[ii] == "P");
// fprintf(stdout, ", Min %f, Max %f, Sum %f, SumOfSquares %f, LastVal %f\n", (double)Info.MinValue[SITE_1][ii], (double)Info.MaxValue[SITE_1][ii], (double)Info.Sums[SITE_1][ii], (double)Info.SumOfSquares[SITE_1][ii], (double)Info.LastValue[SITE_1][ii]);
		break;
	    case 1:
	    case 3:
	    case 5:
		CHECK(Info.TestType[ii] == "M");
// fprintf(stdout, ", Min %f, Max %f, Sum %f, SumOfSquares %f, LastVal %f\n", (double)Info.MinValue[SITE_1][ii], (double)Info.MaxValue[SITE_1][ii], (double)Info.Sums[SITE_1][ii], (double)Info.SumOfSquares[SITE_1][ii], (double)Info.LastValue[SITE_1][ii]);
		break;
	    case 6:
		CHECK(Info.TestType[ii] == "F");
fprintf(stdout, "\n");
		break;
	}
    }

    TSR.ResetLastResults();
    CHECK(TSR.StuffData(Info) == nindexes);
    CHECK(Info.TestNum.GetSize() == nindexes);
    CHECK(Info.TestText.GetSize() == nindexes);
    CHECK(Info.TestType.GetSize() == nindexes);
    CHECK(Info.NumTested.GetSize() == nindexes);
    CHECK(Info.NumFails.GetSize() == nindexes);
    CHECK(Info.PassPercent.GetSize() == nindexes);
    CHECK(Info.MinValue.GetSize() == nindexes);
    CHECK(Info.MaxValue.GetSize() == nindexes);
    CHECK(Info.Sums.GetSize() == nindexes);
    CHECK(Info.SumOfSquares.GetSize() == nindexes);
    CHECK(Info.LastStatus.GetSize() == nindexes);
    CHECK(Info.LastValue.GetSize() == nindexes);
    CHECK(Info.LastStatus == UTL::TM_NOTEST);

    TSR.Reset();
    CHECK(TSR.StuffData(Info) == 0);
    CHECK(Info.TestNum.GetSize() == 0);
    CHECK(Info.TestText.GetSize() == 0);
    CHECK(Info.TestType.GetSize() == 0);
    CHECK(Info.NumTested.GetSize() == 0);
    CHECK(Info.NumFails.GetSize() == 0);
    CHECK(Info.PassPercent.GetSize() == 0);
    CHECK(Info.MinValue.GetSize() == 0);
    CHECK(Info.MaxValue.GetSize() == 0);
    CHECK(Info.Sums.GetSize() == 0);
    CHECK(Info.SumOfSquares.GetSize() == 0);
    CHECK(Info.LastStatus.GetSize() == 0);
    CHECK(Info.LastValue.GetSize() == 0);
    CHECK(Info.LastStatus == UTL::TM_NOTEST);
}

// *****************************************************************************
// Test with LimitStruct

namespace {
  PinML ALLP, PGA, PGB, PGC, PGD, FOURP;
  ArrayOfPinML PGA1(4);
  EVO_Bin *PBin1Obj = 0;
  EVO_Bin *PBin2Obj = 0;
  EVO_Bin *FBin1Obj = 0;
  EVO_Bin *FBin2Obj = 0;
  EVO_Bin *FBin3Obj = 0;
  bool ValidToTest  = true;

  inline void clearBinResults() { SetBinResults(0, 0); }

  inline void enableDlog()
  {
    EV_CURTP->SetDlogFilter(EV_FILTER_ON);	
    UTLDatalogMethod::EnableDatalogMethod(0, true, false); // enable our datalog
  }

  inline void disableDlog()
  {
    EV_CURTP->SetDlogFilter(EV_FILTER_OFF);
    UTLDatalogMethod::EnableDatalogMethod(0, false, true); // disable our datalog
  }

  inline void enableFailOnlyDlog()
  {
    EV_CURTP->SetDlogFilter(EV_FILTER_FAIL_ONLY);
    UTLDatalogMethod::EnableDatalogMethod(0, true, true); // enable our datalog
  }
}

//-----------------------------------------------------------------------------
TEST(InitForLimitTests)
{
    ActiveFlow = (EVO_Flow *)EV_CURTP->GetActiveNewFlow();
    if (!Dlog1) { // Install our test datalogger
      Dlog1 = new DlogEUT();
      UTLDatalogMethod::InstallDatalogMethod(0, "Filter1", *Dlog1, true, true);
      CHECK(UTLDatalogMethod::DatalogMethodInstalled(0));
      if (!UTLDatalogMethod::DatalogMethodInstalled(0)) {
          ValidToTest = false;
          return;
      }
    }
    
    // init test results
    void initializeTestLimitResults();
    initializeTestLimitResults();

    ALLP = "AllPins"; CHECK(ALLP.Valid());
    PGA  = "ChanA";   CHECK(PGA.Valid());
    PGB  = "ChanB";   CHECK(PGB.Valid());
    PGC  = "ChanC";   CHECK(PGC.Valid());

    PBin1Obj = (EVO_Bin *)TR_FindSymbol(PBin1, EV_BIN); CHECK(PBin1Obj);
    PBin2Obj = (EVO_Bin *)TR_FindSymbol(PBin2, EV_BIN); CHECK(PBin2Obj);
    FBin1Obj = (EVO_Bin *)TR_FindSymbol(FBin1, EV_BIN); CHECK(FBin1Obj);
    FBin2Obj = (EVO_Bin *)TR_FindSymbol(FBin2, EV_BIN); CHECK(FBin2Obj);
    FBin3Obj = (EVO_Bin *)TR_FindSymbol(FBin3, EV_BIN); CHECK(FBin3Obj);

    if (!ALLP.Valid() || !PGA.Valid() || !PGB.Valid() || !PGC.Valid() ||
        !PBin1Obj || !FBin1Obj || !FBin2Obj || !FBin3Obj)
        ValidToTest = false;
}

//-----------------------------------------------------------------------------
TEST(LimitDlogSingleFloat)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    //// Test DLOG ON
    enableDlog();
    CHECK_EQUAL(callCnt, DlogEUT::CallCnt); ++callCnt;

    // start test and verify that StartOfTest callback was called on DlogEUT
    UTLDatalogMethod::DoStartOfTest();
    CHECK_EQUAL(callCnt, DlogEUT::CallCnt); ++callCnt;

    // end test and verify that EndOfTest callback was called on DlogEUT
    UTLDatalogMethod::DoEndOfTest();
    CHECK_EQUAL(callCnt, DlogEUT::CallCnt); ++callCnt;

    // ParametricTest
    TMResultM TR(TM_FAIL);
    FloatM    FVal(5);

    // FloatM no pins - Pass
    clearBinResults();
    int testNum = 1010;
    LimitStruct limit1010(testNum);
    CHECK(limit1010.Valid());
    TR = DLOG.ValueLS(FVal, limit1010);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(0, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal,             DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(FloatM(2),        DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(8),        DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               limit1010.GetResult());

    // FloatM no pins - Fail Low
    clearBinResults();
    testNum = 1020;
    TR      = DLOG.ValueLS(FVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("A",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(false,            DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal,             DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(FloatM(6),        DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(UTL_VOID,         DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());

    // FloatM no pins - Fail High
    clearBinResults();
    TR = DLOG.ValueLS(FVal, "Name_1030");
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin2Obj, FBin2Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("A",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail2",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(1030,             DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(false,            DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal,             DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(UTL_VOID,         DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(4),        DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct("Name_1030").GetResult());

    // FloatM no pins - Pass and Fail
    clearBinResults();
    testNum = 1040;
    LimitStruct limit1040(testNum);
    CHECK(limit1040.Valid());
    FVal         = 5;
    FVal[SITE_1] = 9;
    TR           = DLOG.ValueLS(FVal, limit1040);
    CHECK_EQUAL(TM_FAIL,          TR[SITE_1]);
    CHECK_EQUAL(TM_PASS,          TR[SITE_2]);
    CHECK_EQUAL(true,             GetBinResults(FBin3Obj, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail3",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal,             DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(FloatM(2),        DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(8),        DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               limit1040.GetResult());

    // FloatM with pins - Pass
    clearBinResults();
    FVal = 5;
    TR   = DLOG.ValueLS(PGA, FVal, limit1010);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(0, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(1010,             DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal,             DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(FloatM(2),        DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(8),        DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               limit1010.GetResult());

    // FloatM with pins - Fail Low
    clearBinResults();
    testNum = 1020;
    FVal    = 5;
    TR      = DLOG.ValueLS(PGC, FVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(PGC,              DD_PT::Rec.GetPins());
    CHECK_EQUAL("A",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(false,            DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal,             DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(FloatM(6),        DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(UTL_VOID,         DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());

    // FloatM with pins - Fail High
    clearBinResults();
    FVal = 5;
    TR   = DLOG.ValueLS(ALLP, FVal, "Name_1030");
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin2Obj, FBin2Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(ALLP,             DD_PT::Rec.GetPins());
    CHECK_EQUAL("A",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail2",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(1030,             DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(false,            DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal,             DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(UTL_VOID,         DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(4),        DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct("Name_1030").GetResult());

    // FloatM with pins - Pass and Fail (using SimulateValue)
    clearBinResults();
    testNum      = 1050;
    FVal         = 5;
    FVal[SITE_1] = 9;
    TR           = DLOG.ValueLS(PGB, UTL_VOID, testNum);
    CHECK_EQUAL(TM_FAIL,          TR[SITE_1]);
    CHECK_EQUAL(TM_PASS,          TR[SITE_2]);
    CHECK_EQUAL(true,             GetBinResults(FBin3Obj, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(PGB,              DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail3",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal,             DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(FloatM(2),        DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(8),        DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());

    // FloatM with pins - Pass (using SimulateValue)
    clearBinResults();
    testNum = 1060;
    TR = DLOG.ValueLS(PGB, FVal, testNum); // this converts sim value from M1D to M
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(0, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(PGB,              DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass2",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(3,                DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(2,                DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(4,                DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());

    //// Test DLOG FAIL
    enableFailOnlyDlog();

    // FloatM no pins - Pass
    clearBinResults();
    FVal = 5;
    TR   = DLOG.ValueLS(FVal, limit1010);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(0, 0));
    CHECK_EQUAL(callCnt - 1,      DlogEUT::CallCnt);
    CHECK_EQUAL(TR,               limit1010.GetResult());

    // FloatM no pins - Pass and Fail
    // also test LimitStruct's test result is accumulated correctly by
    // first make site 2 fail then make all site pass
    clearBinResults();
    FVal         = 10;
    FVal[SITE_1] = 5;
    TR           = DLOG.ValueLS(FVal, limit1040);
    CHECK_EQUAL(TM_PASS,          TR[SITE_1]);
    CHECK_EQUAL(TM_FAIL,          TR[SITE_2]);
    CHECK_EQUAL(true,             GetBinResults(0, FBin3Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail3",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(1040,             DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal,             DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(FloatM(2),        DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(8),        DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TM_FAIL,          limit1040.GetResult()); // accumulated result
    FVal = 5;
    TR   = DLOG.ValueLS(FVal, limit1040);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(TM_FAIL,          limit1040.GetResult()); // accumulated result

    //// Test DLOG OFF
    disableDlog();

    // FloatM with pins - Fail High
    clearBinResults();
    testNum = 1030;
    FVal    = 5;
    TR      = DLOG.ValueLS(PGC, FVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin2Obj, FBin2Obj));
    CHECK_EQUAL(callCnt - 1,      DlogEUT::CallCnt);
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(LimitDlogSingleInt)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    // Test DLOG ON
    enableDlog();
    CHECK_EQUAL(callCnt, DlogEUT::CallCnt); ++callCnt;

    // ParametricTest
    TMResultM TR(TM_FAIL);
    IntM      IVal(5);

    // IntM no pins - Pass
    clearBinResults();
    int testNum = 2010;
    TR = DLOG.ValueLS(IVal, testNum);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(0, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(IVal,             DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(IntM(2),          DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(IntM(8),          DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());

    // IntM with pins - Pass and Fail (using SimulateValue)
    clearBinResults();
    testNum      = 2040;
    IVal         = 5;
    IVal[SITE_1] = 9;
    TR           = DLOG.ValueLS(PGB, UTL_VOID, testNum);
    CHECK_EQUAL(TM_FAIL,          TR[SITE_1]);
    CHECK_EQUAL(TM_PASS,          TR[SITE_2]);
    CHECK_EQUAL(true,             GetBinResults(FBin3Obj, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(PGB,              DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail3",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(IVal,             DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(IntM(2),          DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(IntM(8),          DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(LimitDlogSingleUnsigned)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    // Test DLOG ON
    enableDlog();
    CHECK_EQUAL(callCnt, DlogEUT::CallCnt); ++callCnt;

    // ParametricTest
    TMResultM TR(TM_FAIL);
    UnsignedM      UVal(5);

    // UnsignedM no pins - Pass
    clearBinResults();
    int testNum = 3010;
    TR = DLOG.ValueLS(UVal, testNum);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(0, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,          DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(UVal,             DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test));
    CHECK_EQUAL(UnsignedM(2),     DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(UnsignedM(8),     DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());

    // UnsignedM with pins - Pass and Fail (using SimulateValue)
    clearBinResults();
    testNum      = 3040;
    UVal         = 5;
    UVal[SITE_1] = 9;
    TR           = DLOG.ValueLS(PGB, UTL_VOID, testNum);
    CHECK_EQUAL(TM_FAIL,          TR[SITE_1]);
    CHECK_EQUAL(TM_PASS,          TR[SITE_2]);
    CHECK_EQUAL(true,             GetBinResults(FBin3Obj, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,          DD_PT::Rec.GetType());
    CHECK_EQUAL(PGB,              DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail3",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(UVal,             DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test));
    CHECK_EQUAL(UnsignedM(2),     DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(UnsignedM(8),     DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(LimitDlogSingleMixedTypes)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    // Test DLOG ON
    enableDlog();
    CHECK_EQUAL(callCnt, DlogEUT::CallCnt); ++callCnt;

    // ParametricTest
    TMResultM TR(TM_FAIL);
    IntM      IVal(5);
    UnsignedM UVal(5);

    // IntM value, FloatM limits, no pins - Pass
    clearBinResults();
    int testNum = 1010;
    LimitStruct limit1010(testNum);
    CHECK(limit1010.Valid());
    TR = DLOG.ValueLS(IVal, limit1010);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(0, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(IVal,             DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(IntM(2),          DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(IntM(8),          DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               limit1010.GetResult());

    // IntM value, FloatM limits, no pins - Fail Low
    clearBinResults();
    testNum = 1020;
    TR      = DLOG.ValueLS(IVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("A",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(false,            DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(IVal,             DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(IntM(6),          DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(UTL_VOID,         DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());

    // UnsignedM value, FloatM limits, no pins - Fail High
    clearBinResults();
    TR = DLOG.ValueLS(UVal, "Name_1030");
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin2Obj, FBin2Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,          DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("A",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail2",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(1030,             DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(false,            DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(UVal,             DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test));
    CHECK_EQUAL(UTL_VOID,         DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(UnsignedM(4),     DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct("Name_1030").GetResult());

    // UnsignedM value, FloatM limits, no pins - Pass and Fail
    clearBinResults();
    testNum = 1041;
    LimitStruct limit1040(testNum);
    CHECK(limit1040.Valid());
    UVal         = 5;
    UVal[SITE_1] = 9;
    TR           = DLOG.ValueLS(UVal, limit1040);
    CHECK_EQUAL(TM_FAIL,          TR[SITE_1]);
    CHECK_EQUAL(TM_PASS,          TR[SITE_2]);
    CHECK_EQUAL(true,             GetBinResults(FBin3Obj, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,          DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail3",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(UVal,             DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test));
    CHECK_EQUAL(UnsignedM(2),     DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(UnsignedM(8),     DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               limit1040.GetResult());

    // UnsignedM value, FloatM limits, with pins - Pass
    clearBinResults();
    UVal = 5;
    TR   = DLOG.ValueLS(PGA, UVal, limit1010);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(0, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,          DD_PT::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(1010,             DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(UVal,             DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test));
    CHECK_EQUAL(UnsignedM(2),     DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(UnsignedM(8),     DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               limit1010.GetResult());

    // IntM value, FloatM limits, with pins - Fail Low
    clearBinResults();
    testNum = 1020;
    IVal    = 5;
    TR      = DLOG.ValueLS(PGC, IVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(PGC,              DD_PT::Rec.GetPins());
    CHECK_EQUAL("A",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(false,            DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(IVal,             DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(FloatM(6),        DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(UTL_VOID,         DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());

    // UnsignedM value, FloatM limits, with pins - Fail High
    clearBinResults();
    UVal = 5;
    TR   = DLOG.ValueLS(ALLP, UVal, "Name_1030");
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin2Obj, FBin2Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,          DD_PT::Rec.GetType());
    CHECK_EQUAL(ALLP,             DD_PT::Rec.GetPins());
    CHECK_EQUAL("A",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail2",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(1030,             DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(false,            DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(UVal,             DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test));
    CHECK_EQUAL(UTL_VOID,         DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(UnsignedM(4),     DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct("Name_1030").GetResult());

    // IntM value, FloatM limits, with pins - Pass and Fail (using SimulateValue)
    clearBinResults();
    testNum      = 1050;
    IVal         = 5;
    IVal[SITE_1] = 9;
    TR           = DLOG.ValueLS(PGB, IVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR[SITE_1]);
    CHECK_EQUAL(TM_PASS,          TR[SITE_2]);
    CHECK_EQUAL(true,             GetBinResults(FBin3Obj, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(PGB,              DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail3",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(IVal,             DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(IntM(2),          DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(IntM(8),          DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());

    // UnsignedM value, FloatM limits, with pins - Pass (using SimulateValue)
    clearBinResults();
    testNum = 1060;
    TR = DLOG.ValueLS(PGB, UVal, testNum); // this converts sim value from M1D to M
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(0, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,          DD_PT::Rec.GetType());
    CHECK_EQUAL(PGB,              DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass2",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(UnsignedM(3),     DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test));
    CHECK_EQUAL(UnsignedM(2),     DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(UnsignedM(4),     DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(InitForLimitArrayTests)
{
    if (!ValidToTest)
        return;

    PGA = "ChanA4Pin"; CHECK(PGA.Valid());
    PGB = "ChanB4Pin"; CHECK(PGB.Valid());
    PGC = "ChanC4Pin"; CHECK(PGC.Valid());
    PGD = "ChanD4Pin"; CHECK(PGD.Valid());

    if (!PGA.Valid() || !PGB.Valid() || !PGC.Valid() || !PGD.Valid())
        ValidToTest = false;
}

//-----------------------------------------------------------------------------
TEST(LimitDlogArrayFloat)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    //// Test DLOG ON
    enableDlog();
    CHECK_EQUAL(callCnt, DlogEUT::CallCnt); ++callCnt;

    // ParametricTest
    TMResultM TR(TM_FAIL);
    FloatM1D  FVal(4, 5);
    FloatM1D  LL(4, 2);
    FloatM1D  LH(4, 8);
    SetSV(LL, 2, 3, 4, 5);
    SetSV(LH, 4, 5, 6, 7);

    // FloatM1D with pins - Pass
    clearBinResults();
    SetSV(FVal, 3, 4, 5, 6);
    int testNum = 10010;
    TR          = DLOG.ValueLS(PGA, FVal, testNum);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(0, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(FVal,             DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LL,               DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LH,               DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
    CHECK_EQUAL(FVal.GetSize(),   DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));
    CHECK_EQUAL(LL.GetSize(),     DD_PTA::Rec.GetNumValues(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LH.GetSize(),     DD_PTA::Rec.GetNumValues(DatalogParametricArray::HighLimit));

    // FloatM1D with pins - Pass and Fail (using SimulateValue)
    clearBinResults();
    SetSV(        FVal, 3, 4, 5, 6);
    SetSV(SITE_1, FVal, 3, 4, 1, 6);
    testNum = 10040;
    TR      = DLOG.ValueLS(PGB, UTL_VOID, testNum);
    CHECK_EQUAL(TM_FAIL,          TR[SITE_1]);
    CHECK_EQUAL(TM_PASS,          TR[SITE_2]);
    CHECK_EQUAL(true,             GetBinResults(FBin3Obj, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGB,              DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Fail3",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(FVal,             DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LL,               DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LH,               DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
    CHECK_EQUAL(FVal.GetSize(),   DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));

    //// Test DLOG FAIL
    enableFailOnlyDlog();

    // FloatM1D with invalid pins - Fail High
    clearBinResults();
    SetSV(FVal, 3, 4, 5, 6);
    testNum = 10030;
    TR      = DLOG.ValueLS(PinML(UTL_VOID), FVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin2Obj, FBin2Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PTA::Rec.GetType());
    CHECK_EQUAL(false,            DD_PTA::Rec.GetPins().Valid());
    CHECK_EQUAL("A",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Fail2",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(false,            DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(FVal,             DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test));
    CHECK_EQUAL(UTL_VOID,         DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LL,               DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
    CHECK_EQUAL(FVal.GetSize(),   DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));
    CHECK_EQUAL(0,                DD_PTA::Rec.GetNumValues(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LL.GetSize(),     DD_PTA::Rec.GetNumValues(DatalogParametricArray::HighLimit));

    // IncrementBy TestNumber test: FloatM1D with pins - Pass and Fail
    clearBinResults();
    SetSV(        FVal, 3, 4, 5, 6);
    SetSV(SITE_1, FVal, 3, 4, 1, 6);
    testNum = 10050;
    TR      = DLOG.ValueLS(PGB, FVal, testNum);
    StringS comment = DD_PT::Rec.GetComment();
    DatalogData::AppendPinNameToTestText(DD_PT::Rec.GetPins(), comment);
    CHECK_EQUAL(TM_FAIL,           TR[SITE_1]);
    CHECK_EQUAL(TM_PASS,           TR[SITE_2]);
    CHECK_EQUAL(true,              GetBinResults(FBin3Obj, 0));
    CHECK_EQUAL(callCnt,           DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,          DD_PT::Rec.GetType());
    CHECK_EQUAL(PGB[2],            DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail3/" + PGB[2], comment);
    CHECK_EQUAL(testNum + 2,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal[SITE_1][2],   DD_PT::Rec.GetFloatValue(DatalogParametric::Test)[SITE_1]);
    CHECK_EQUAL(FVal[SITE_2][2],   DD_PT::Rec.GetFloatValue(DatalogParametric::Test)[SITE_2]);
    CHECK_EQUAL(LL[SITE_1][2],     DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LH[SITE_1][2],     DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(testNum).GetResult());
    CHECK_EQUAL(FVal.GetSize(),    DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));

    // IncrementBy TestNumber test: FloatM1D no pins - Pass and Fail
    clearBinResults();
    TR = DLOG.ValueLS(FVal, testNum);
    CHECK_EQUAL(TM_FAIL,           TR[SITE_1]);
    CHECK_EQUAL(TM_PASS,           TR[SITE_2]);
    CHECK_EQUAL(true,              GetBinResults(FBin3Obj, 0));
    CHECK_EQUAL(callCnt,           DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,          DD_PT::Rec.GetType());
    CHECK_EQUAL(false,             DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail3",           DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum + 2,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal[SITE_1][2],   DD_PT::Rec.GetFloatValue(DatalogParametric::Test)[SITE_1]);
    CHECK_EQUAL(FVal[SITE_2][2],   DD_PT::Rec.GetFloatValue(DatalogParametric::Test)[SITE_2]);
    CHECK_EQUAL(LL[SITE_1][2],     DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LH[SITE_1][2],     DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(testNum).GetResult());
    CHECK_EQUAL(FVal.GetSize(),    DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));

    // IncrementBy TestNumber test: FloatM1D with pins - Fail (using SimulateValue)
    clearBinResults();
    testNum = 10060;
    TR      = DLOG.ValueLS(PGB, FVal, testNum); // this converts sim value from M to M1D
    comment = DD_PT::Rec.GetComment();
    DatalogData::AppendPinNameToTestText(DD_PT::Rec.GetPins(), comment);
    CHECK_EQUAL(TM_FAIL,           TR);
    CHECK_EQUAL(true,              GetBinResults(FBin3Obj, FBin3Obj));
    CHECK_EQUAL(callCnt,           DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,          DD_PT::Rec.GetType());
    CHECK_EQUAL(PGB[3],            DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail3/" + PGB[3], comment);
    CHECK_EQUAL(testNum + 3,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(4,                 DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(5,                 DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(7,                 DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(testNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(LimitDlogArrayInt)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    // Test DLOG ON
    enableDlog();
    CHECK_EQUAL(callCnt, DlogEUT::CallCnt); ++callCnt;

    // ParametricTest
    TMResultM TR(TM_FAIL);
    IntM1D    IVal(4, 5);
    IntM1D    LL(4, 2);
    IntM1D    LH(4, 8);
    SetSV(LL, 2, 3, 4, 5);
    SetSV(LH, 4, 5, 6, 7);

    // IntM1D with pins - Pass (using SimulateValue)
    clearBinResults();
    SetSV(IVal, 3, 4, 5, 6);
    int testNum = 20010;
    TR          = DLOG.ValueLS(PGA, UTL_VOID, testNum);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(0, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,           DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(IVal,             DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LL,               DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LH,               DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());

    // IntM1D with pins - Pass and Fail
    clearBinResults();
    SetSV(        IVal, 3, 4, 5, 6);
    SetSV(SITE_1, IVal, 3, 4, 1, 6);
    testNum = 20040;
    TR      = DLOG.ValueLS(PGB, IVal, testNum);
    CHECK_EQUAL(TM_FAIL, TR[SITE_1]);
    CHECK_EQUAL(TM_PASS, TR[SITE_2]);
    CHECK_EQUAL(true,             GetBinResults(FBin3Obj, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,           DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGB,              DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Fail3",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(IVal,             DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LL,               DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LH,               DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(LimitDlogArrayUnsigned)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    // Test DLOG ON
    enableDlog();
    CHECK_EQUAL(callCnt, DlogEUT::CallCnt); ++callCnt;

    // ParametricTest
    TMResultM TR(TM_FAIL);
    UnsignedM1D    UVal(4, 5);
    UnsignedM1D    LL(4, 2);
    UnsignedM1D    LH(4, 8);
    SetSV(LL, 2, 3, 4, 5);
    SetSV(LH, 4, 5, 6, 7);

    // UnsignedM1D with pins - Pass (using SimulateValue)
    clearBinResults();
    SetSV(UVal, 3, 4, 5, 6);
    int testNum = 30010;
    TR          = DLOG.ValueLS(PGA, UTL_VOID, testNum);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(0, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,          DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(UVal,             DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LL,               DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LH,               DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());

    // UnsignedM1D with pins - Pass and Fail
    clearBinResults();
    SetSV(        UVal, 3, 4, 5, 6);
    SetSV(SITE_1, UVal, 3, 4, 1, 6);
    testNum = 30040;
    TR      = DLOG.ValueLS(PGB, UVal, testNum);
    CHECK_EQUAL(TM_FAIL, TR[SITE_1]);
    CHECK_EQUAL(TM_PASS, TR[SITE_2]);
    CHECK_EQUAL(true,             GetBinResults(FBin3Obj, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,          DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGB,              DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Fail3",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(UVal,             DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LL,               DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LH,               DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(LimitDlogArrayMixedTypes)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    //// Test DLOG ON
    enableDlog();
    CHECK_EQUAL(callCnt, DlogEUT::CallCnt); ++callCnt;

    // ParametricTest
    TMResultM TR(TM_FAIL);
    IntM1D      IVal(4, 5);
    IntM1D      ILL(4, 2); SetSV(ILL, 2, 3, 4, 5);
    IntM1D      ILH(4, 8); SetSV(ILH, 4, 5, 6, 7);
    UnsignedM1D UVal(4, 5);
    UnsignedM1D ULL(4, 2); SetSV(ULL, 2, 3, 4, 5);
    UnsignedM1D ULH(4, 8); SetSV(ULH, 4, 5, 6, 7);

    // IntM1D value, FloatM1D limits, with pins - Pass
    clearBinResults();
    SetSV(IVal, 3, 4, 5, 6);
    int testNum = 10010;
    TR          = DLOG.ValueLS(PGA, IVal, testNum);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(0, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,           DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(IVal,             DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test));
    CHECK_EQUAL(ILL,              DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(ILH,              DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
    CHECK_EQUAL(IVal.GetSize(),   DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));
    CHECK_EQUAL(ILL.GetSize(),    DD_PTA::Rec.GetNumValues(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(ILH.GetSize(),    DD_PTA::Rec.GetNumValues(DatalogParametricArray::HighLimit));

    // UnsignedM1D value, FloatM1D limits, with pins - Pass and Fail (using SimulateValue)
    clearBinResults();
    SetSV(        UVal, 3, 4, 5, 6);
    SetSV(SITE_1, UVal, 3, 4, 1, 6);
    testNum = 10040;
    TR      = DLOG.ValueLS(PGB, UVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR[SITE_1]);
    CHECK_EQUAL(TM_PASS,          TR[SITE_2]);
    CHECK_EQUAL(true,             GetBinResults(FBin3Obj, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,          DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGB,              DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Fail3",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(UVal,             DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test));
    CHECK_EQUAL(ULL,              DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(ULH,              DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
    CHECK_EQUAL(IVal.GetSize(),   DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));

    //// Test DLOG FAIL
    enableFailOnlyDlog();

    // UnsignedM value, FloatM1D limits, with invalid pins - Fail High
    clearBinResults();
    SetSV(UVal, 3, 4, 5, 6);
    testNum = 10030;
    TR      = DLOG.ValueLS(PinML(UTL_VOID), UVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin2Obj, FBin2Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,          DD_PTA::Rec.GetType());
    CHECK_EQUAL(false,            DD_PTA::Rec.GetPins().Valid());
    CHECK_EQUAL("A",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Fail2",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(false,            DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(UVal,             DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test));
    CHECK_EQUAL(UTL_VOID,         DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(ULL,              DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
    CHECK_EQUAL(UVal.GetSize(),   DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));
    CHECK_EQUAL(0,                DD_PTA::Rec.GetNumValues(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(ULL.GetSize(),    DD_PTA::Rec.GetNumValues(DatalogParametricArray::HighLimit));

    // IncrementBy TestNumber test: IntM1D value, FloatM1D limits, with pins - Pass and Fail
    clearBinResults();
    SetSV(        IVal, 3, 4, 5, 6);
    SetSV(SITE_1, IVal, 3, 4, 1, 6);
    testNum = 10050;
    TR      = DLOG.ValueLS(PGB, IVal, testNum);
    StringS comment = DD_PT::Rec.GetComment();
    DatalogData::AppendPinNameToTestText(DD_PT::Rec.GetPins(), comment);
    CHECK_EQUAL(TM_FAIL,           TR[SITE_1]);
    CHECK_EQUAL(TM_PASS,           TR[SITE_2]);
    CHECK_EQUAL(true,              GetBinResults(FBin3Obj, 0));
    CHECK_EQUAL(callCnt,           DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,            DD_PT::Rec.GetType());
    CHECK_EQUAL(PGB[2],            DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail3/" + PGB[2], comment);
    CHECK_EQUAL(testNum + 2,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(IVal[SITE_1][2],   DD_PT::Rec.GetIntValue(DatalogParametric::Test)[SITE_1]);
    CHECK_EQUAL(IVal[SITE_2][2],   DD_PT::Rec.GetIntValue(DatalogParametric::Test)[SITE_2]);
    CHECK_EQUAL(ILL[SITE_1][2],    DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(ILH[SITE_1][2],    DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(testNum).GetResult());
    CHECK_EQUAL(IVal.GetSize(),    DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));

    // IncrementBy TestNumber test: UnsignedM1D value, FloatM1D limits, no pins - Pass and Fail
    clearBinResults();
    SetSV(        UVal, 3, 4, 5, 6);
    SetSV(SITE_1, UVal, 3, 4, 1, 6);
    TR = DLOG.ValueLS(UVal, testNum);
    CHECK_EQUAL(TM_FAIL,           TR[SITE_1]);
    CHECK_EQUAL(TM_PASS,           TR[SITE_2]);
    CHECK_EQUAL(true,              GetBinResults(FBin3Obj, 0));
    CHECK_EQUAL(callCnt,           DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(false,             DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail3",           DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum + 2,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(UVal[SITE_1][2],   DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test)[SITE_1]);
    CHECK_EQUAL(UVal[SITE_2][2],   DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test)[SITE_2]);
    CHECK_EQUAL(ULL[SITE_1][2],    DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(ULH[SITE_1][2],    DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(testNum).GetResult());
    CHECK_EQUAL(UVal.GetSize(),    DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));

    // IncrementBy TestNumber test: IntM1D value, FloatM1D limits, with pins - Fail (using SimulateValue)
    clearBinResults();
    testNum = 10060;
    TR      = DLOG.ValueLS(PGB, IVal, testNum); // this converts sim value from M to M1D
    comment = DD_PT::Rec.GetComment();
    DatalogData::AppendPinNameToTestText(DD_PT::Rec.GetPins(), comment);
    CHECK_EQUAL(TM_FAIL,           TR);
    CHECK_EQUAL(true,              GetBinResults(FBin3Obj, FBin3Obj));
    CHECK_EQUAL(callCnt,           DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,            DD_PT::Rec.GetType());
    CHECK_EQUAL(PGB[3],            DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail3/" + PGB[3], comment);
    CHECK_EQUAL(testNum + 3,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(4,                 DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(5,                 DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(7,                 DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(testNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(InitForLimitArrayLSTests)
{
    if (!ValidToTest)
        return;

    FOURP = "FourPins"; CHECK(FOURP.Valid());
    PGA   = "P00";      CHECK(PGA.Valid());
    PGB   = "P01";      CHECK(PGB.Valid());
    PGC   = "P02";      CHECK(PGC.Valid());
    PGD   = "P03";      CHECK(PGD.Valid());

    if (!FOURP.Valid() || !PGA.Valid() || !PGB.Valid() || !PGC.Valid() || !PGD.Valid())
        ValidToTest = false;
}

//-----------------------------------------------------------------------------
TEST(LimitArrayLSFloat)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    //// Test DLOG ON
    enableDlog();

    TMResultM TR(TM_FAIL);
    FloatM1D  FVal(4, 30); SetSV(FVal, 30, 40, 50, 60);
    FloatM1D  LL(4, 20);   SetSV(LL,   20, 30, 40, 50);
    FloatM1D  LH(4, 40);   SetSV(LH,   40, 50, 60, 70);

    // use this as TestValue to verify value comes from sim value
    FloatM1D  ForSim(4, 3); SetSV(ForSim, 3, 4, 5, 6);

    // FloatM1D with pins - Pass
    clearBinResults();
    int testNum     = 5010; // starting testNum
    int lastTestNum = 5040; // last logged testNum
    TR              = DLOG.ArrayLS(FOURP, FVal, testNum);
    StringS comment = DD_PT::Rec.GetComment();
    DatalogData::AppendPinNameToTestText(DD_PT::Rec.GetPins(), comment);
    CHECK_EQUAL(TM_PASS,           TR);
    CHECK_EQUAL(true,              GetBinResults(0, 0));
    CHECK_EQUAL(callCnt + 4,       DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,          DD_PT::Rec.GetType());
    CHECK_EQUAL(PGD,               DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1/P03",       comment);
    CHECK_EQUAL(lastTestNum,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal[3],           DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(LL[3],             DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LH[3],             DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(lastTestNum).GetResult());

    // FloatM1D no pins - Pass
    clearBinResults();
    TR = DLOG.ArrayLS(FVal, "Name_5010");
    CHECK_EQUAL(TM_PASS,           TR);
    CHECK_EQUAL(true,              GetBinResults(0, 0));
    CHECK_EQUAL(callCnt + 4,       DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,          DD_PT::Rec.GetType());
    CHECK_EQUAL(false,             DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",           DD_PT::Rec.GetComment());
    CHECK_EQUAL(lastTestNum,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal[3],           DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(LL[3],             DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LH[3],             DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(lastTestNum).GetResult());

    //// Test DLOG FAIL
    enableFailOnlyDlog();

    // FloatM1D with pins - Fail (using SimulateValue)
    clearBinResults();
    testNum         = 5110; // starting testNum
    int failTestNum = 5130; // failed testNum
    LimitStruct limit(testNum);
    TR = DLOG.ArrayLS(FOURP, ForSim, limit);
    comment = DD_PT::Rec.GetComment();
    DatalogData::AppendPinNameToTestText(DD_PT::Rec.GetPins(), comment);
    CHECK_EQUAL(TM_FAIL,           TR);
    CHECK_EQUAL(true,              GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt + 1,       DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,          DD_PT::Rec.GetType());
    CHECK_EQUAL(PGC,               DD_PT::Rec.GetPins());
    CHECK_EQUAL("A",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail1/P02",       comment);
    CHECK_EQUAL(failTestNum,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(false,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal[2],           DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(UTL_VOID,          DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LL[2],             DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(failTestNum).GetResult());
    CHECK_EQUAL(TM_PASS,           LimitStruct(testNum).GetResult());

    // FloatM1D with no pins - Fail (using SimulateValue)
    clearBinResults();
    TR = DLOG.ArrayLS(ForSim, testNum);
    CHECK_EQUAL(TM_FAIL,           TR);
    CHECK_EQUAL(true,              GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt + 1,       DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,          DD_PT::Rec.GetType());
    CHECK_EQUAL(false,             DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("A",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail1",           DD_PT::Rec.GetComment());
    CHECK_EQUAL(failTestNum,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(false,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal[2],           DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(UTL_VOID,          DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LL[2],             DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(failTestNum).GetResult());
    CHECK_EQUAL(TM_PASS,           LimitStruct(testNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(LimitArrayLSInt)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    //// Test DLOG ON
    enableDlog();

    TMResultM TR(TM_FAIL);
    IntM1D    IVal(4, 30); SetSV(IVal, 30, 40, 50, 60);
    IntM1D    LL(4, 20);   SetSV(LL,   20, 30, 40, 50);
    IntM1D    LH(4, 40);   SetSV(LH,   40, 50, 60, 70);

    // use this as TestValue to verify value comes from sim value
    IntM1D    ForSim(4, 3); SetSV(ForSim, 3, 4, 5, 6);

    // IntM1D with pins - Pass
    clearBinResults();
    int testNum     = 6010; // starting testNum
    int lastTestNum = 6040; // last logged testNum
    TR              = DLOG.ArrayLS(FOURP, IVal, testNum);
    StringS comment = DD_PT::Rec.GetComment();
    DatalogData::AppendPinNameToTestText(DD_PT::Rec.GetPins(), comment);
    CHECK_EQUAL(TM_PASS,           TR);
    CHECK_EQUAL(true,              GetBinResults(0, 0));
    CHECK_EQUAL(callCnt + 4,       DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,            DD_PT::Rec.GetType());
    CHECK_EQUAL(PGD,               DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1/P03",       comment);
    CHECK_EQUAL(lastTestNum,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(IVal[3],           DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(LL[3],             DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LH[3],             DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(lastTestNum).GetResult());

    // IntM1D no pins - Pass (using SimulateValue)
    clearBinResults();
    testNum     = 6110; // starting testNum
    lastTestNum = 6140; // last logged testNum
    TR          = DLOG.ArrayLS(ForSim, testNum);
    CHECK_EQUAL(TM_PASS,           TR);
    CHECK_EQUAL(true,              GetBinResults(0, 0));
    CHECK_EQUAL(callCnt + 4,       DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,            DD_PT::Rec.GetType());
    CHECK_EQUAL(false,             DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",           DD_PT::Rec.GetComment());
    CHECK_EQUAL(lastTestNum,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(IVal[3],           DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(LL[3],             DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LH[3],             DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(lastTestNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(LimitArrayLSUnsigned)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    //// Test DLOG ON
    enableDlog();

    TMResultM   TR(TM_FAIL);
    UnsignedM1D UVal(4, 30); SetSV(UVal, 30, 40, 50, 60);
    UnsignedM1D LL(4, 20);   SetSV(LL,   20, 30, 40, 50);
    UnsignedM1D LH(4, 40);   SetSV(LH,   40, 50, 60, 70);

    // use this as TestValue to verify value comes from sim value
    UnsignedM1D ForSim(4, 3); SetSV(ForSim, 3, 4, 5, 6);

    // UnsignedM1D with pins - Pass
    clearBinResults();
    int testNum     = 7010; // starting testNum
    int lastTestNum = 7040; // last logged testNum
    TR              = DLOG.ArrayLS(FOURP, UVal, testNum);
    StringS comment = DD_PT::Rec.GetComment();
    DatalogData::AppendPinNameToTestText(DD_PT::Rec.GetPins(), comment);
    CHECK_EQUAL(TM_PASS,           TR);
    CHECK_EQUAL(true,              GetBinResults(0, 0));
    CHECK_EQUAL(callCnt + 4,       DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(PGD,               DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1/P03",       comment);
    CHECK_EQUAL(lastTestNum,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(UVal[3],           DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test));
    CHECK_EQUAL(LL[3],             DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LH[3],             DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(lastTestNum).GetResult());

    // UnsignedM1D no pins - Pass (using SimulateValue)
    clearBinResults();
    testNum     = 7110; // starting testNum
    lastTestNum = 7140; // last logged testNum
    TR          = DLOG.ArrayLS(ForSim, testNum);
    CHECK_EQUAL(TM_PASS,           TR);
    CHECK_EQUAL(true,              GetBinResults(0, 0));
    CHECK_EQUAL(callCnt + 4,       DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(false,             DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",           DD_PT::Rec.GetComment());
    CHECK_EQUAL(lastTestNum,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(UVal[3],           DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test));
    CHECK_EQUAL(LL[3],             DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LH[3],             DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(lastTestNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(LimitArrayLSMixedTypes)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    //// Test DLOG ON
    enableDlog();

    TMResultM TR(TM_FAIL);
    IntM1D       IVal(4, 30); SetSV(IVal, 30, 40, 50, 60);
    IntM1D       ILL(4, 20);  SetSV(ILL,  20, 30, 40, 50);
    IntM1D       ILH(4, 40);  SetSV(ILH,  40, 50, 60, 70);
    UnsignedM1D  UVal(4, 30); SetSV(UVal, 30, 40, 50, 60);
    UnsignedM1D  ULL(4, 20);  SetSV(ULL,  20, 30, 40, 50);
    UnsignedM1D  ULH(4, 40);  SetSV(ULH,  40, 50, 60, 70);

    // use this as TestValue to verify value comes from sim value
    IntM1D      IForSim(4, 3); SetSV(IForSim, 3, 4, 5, 6);
    UnsignedM1D UForSim(4, 3); SetSV(UForSim, 3, 4, 5, 6);

    // IntM value, FloatM1D limits, with pins - Pass
    clearBinResults();
    int testNum     = 5010; // starting testNum
    int lastTestNum = 5040; // last logged testNum
    TR              = DLOG.ArrayLS(FOURP, IVal, testNum);
    StringS comment = DD_PT::Rec.GetComment();
    DatalogData::AppendPinNameToTestText(DD_PT::Rec.GetPins(), comment);
    CHECK_EQUAL(TM_PASS,           TR);
    CHECK_EQUAL(true,              GetBinResults(0, 0));
    CHECK_EQUAL(callCnt + 4,       DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,            DD_PT::Rec.GetType());
    CHECK_EQUAL(PGD,               DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1/P03",       comment);
    CHECK_EQUAL(lastTestNum,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(IVal[3],           DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(ILL[3],            DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(ILH[3],            DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(lastTestNum).GetResult());

    // UnsignedM1D value, FloatM1D limits, no pins - Pass
    clearBinResults();
    TR = DLOG.ArrayLS(UVal, "Name_5010");
    CHECK_EQUAL(TM_PASS,           TR);
    CHECK_EQUAL(true,              GetBinResults(0, 0));
    CHECK_EQUAL(callCnt + 4,       DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(false,             DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",           DD_PT::Rec.GetComment());
    CHECK_EQUAL(lastTestNum,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(UVal[3],           DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test));
    CHECK_EQUAL(ULL[3],            DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(ULH[3],            DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(lastTestNum).GetResult());

    //// Test DLOG FAIL
    enableFailOnlyDlog();

    // IntM1D value, FloatM1D limits, with pins - Fail (using SimulateValue)
    clearBinResults();
    testNum         = 5110; // starting testNum
    int failTestNum = 5130; // failed testNum
    LimitStruct limit(testNum);
    TR = DLOG.ArrayLS(FOURP, IForSim, limit);
    comment = DD_PT::Rec.GetComment();
    DatalogData::AppendPinNameToTestText(DD_PT::Rec.GetPins(), comment);
    CHECK_EQUAL(TM_FAIL,           TR);
    CHECK_EQUAL(true,              GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt + 1,       DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,            DD_PT::Rec.GetType());
    CHECK_EQUAL(PGC,               DD_PT::Rec.GetPins());
    CHECK_EQUAL("A",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail1/P02",       comment);
    CHECK_EQUAL(failTestNum,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(false,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(IVal[2],           DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(UTL_VOID,          DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(ILL[2],            DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(failTestNum).GetResult());
    CHECK_EQUAL(TM_PASS,           LimitStruct(testNum).GetResult());

    // UnsignedM1D value, FloatM1D limits, with no pins - Fail (using SimulateValue)
    clearBinResults();
    TR = DLOG.ArrayLS(UForSim, testNum);
    CHECK_EQUAL(TM_FAIL,           TR);
    CHECK_EQUAL(true,              GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt + 1,       DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(false,             DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("A",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail1",           DD_PT::Rec.GetComment());
    CHECK_EQUAL(failTestNum,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(false,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(UVal[2],           DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test));
    CHECK_EQUAL(UTL_VOID,          DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(ULL[2],            DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(failTestNum).GetResult());
    CHECK_EQUAL(TM_PASS,           LimitStruct(testNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(InitForLimitArrayOfTests)
{
    if (!ValidToTest)
        return;

    PGA = "ChanA1Pin"; CHECK(PGA.Valid());
    PGB = "ChanB2Pin"; CHECK(PGB.Valid());
    PGC = "ChanC3Pin"; CHECK(PGC.Valid());
    PGD = "ChanD4Pin"; CHECK(PGD.Valid());

    if (PGA.Valid() && PGB.Valid() && PGC.Valid() && PGD.Valid())
        SetSVS(PGA1, PGA, PGB, PGC, PGD);
    else
        ValidToTest = false;
}

//-----------------------------------------------------------------------------
TEST(LimitDlogArrayOfFloat)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    // Force Arrays
    ArrayOfBasicVar FM1(4);
    SetSVS(FM1, FloatM(30), FloatM(40), FloatM(50), FloatM(60));
    ArrayOfBasicVar FD1(4);
    SetSVS(FD1, FloatM1D(1, 30), FloatM1D(2, 40), FloatM1D(3, 50), FloatM1D(4, 60));

    // Limit Arrays
    ArrayOfFloatM LLM(4); SetSVS(LLM, 20, 30, 40, 50);
    ArrayOfFloatM LHM(4); SetSVS(LHM, 40, 50, 60, 70);
    ArrayOfFloatM1D LLD(4);
    SetSVS(LLD, FloatM1D(1, 20), FloatM1D(2, 30), FloatM1D(3, 40), FloatM1D(4, 50));
    ArrayOfFloatM1D LHD(4);
    SetSVS(LHD, FloatM1D(1, 40), FloatM1D(2, 50), FloatM1D(3, 60), FloatM1D(4, 70));
    
    TMResultM TR(TM_FAIL);

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    //// Test DLOG ON
    enableDlog();

    // Array of FloatM - Pass
    clearBinResults();
    int testNum     = 5010; // starting testNum
    int lastTestNum = 5040; // last logged testNum
    TR              = DLOG.ArrayLS(PGA1, FM1, testNum);
    CHECK_EQUAL(TM_PASS,            TR);
    CHECK_EQUAL(true,               GetBinResults(0, 0));
    CHECK_EQUAL(callCnt + 4,        DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr);  
    CHECK_EQUAL(DlogEUT::LastPtr,   DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(PGD,                DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",                DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",            DD_PT::Rec.GetComment());
    CHECK_EQUAL(lastTestNum,        DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,               DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,               DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,               DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FM1[3].GetFloatM(), DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(LLM[3],             DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LHM[3],             DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                 LimitStruct(lastTestNum).GetResult());

    // Array of FloatM1D - Pass
    clearBinResults();
    testNum     = 5150; // starting testNum
    lastTestNum = 5180; // last logged testNum
    TR          = DLOG.ArrayLS(PGA1, FD1, testNum);
    CHECK_EQUAL(TM_PASS,              TR);
    CHECK_EQUAL(true,                 GetBinResults(0, 0));
    CHECK_EQUAL(callCnt + 4,          DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr);    
    CHECK_EQUAL(DlogEUT::LastPtr,     DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,             DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGD,                  DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",                  DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",              DD_PTA::Rec.GetComment());
    CHECK_EQUAL(lastTestNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,                 DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,                 DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,                 DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(FD1[3].GetFloatM1D(), DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LLD[3],               DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LHD[3],               DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,                   LimitStruct(lastTestNum).GetResult());

    // IncrementBy TestNumber test: Array of FloatM1D - Pass
    clearBinResults();
    FloatM lastVal(FD1[3].GetFloatM1D()[SITE_1][3]);
    testNum     = 5210; // starting testNum
    lastTestNum = 5240; // last used testNum
    TR          = DLOG.ArrayLS(PGA1, FD1, testNum);
    StringS comment = DD_PT::Rec.GetComment();
    DatalogData::AppendPinNameToTestText(DD_PT::Rec.GetPins(), comment);
    CHECK_EQUAL(TM_PASS,           TR);
    CHECK_EQUAL(true,              GetBinResults(0, 0));
    CHECK_EQUAL(callCnt + 10,      DlogEUT::CallCnt); callCnt += 10;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,          DD_PT::Rec.GetType());
    CHECK_EQUAL(PGD[3],            DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1/" + PGD[3], comment);
    CHECK_EQUAL(lastTestNum + 3,   DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(lastVal,           DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(LLD[3][3],         DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LHD[3][3],         DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(testNum).GetResult());

    //// Test DLOG FAIL
    enableFailOnlyDlog();

    // Array of FloatM - Fail
    clearBinResults();
    testNum         = 5310; // starting testNum
    int failTestNum = 5330; // failed testNum
    TR              = DLOG.ArrayLS(PGA1, FM1, testNum);
    CHECK_EQUAL(TM_FAIL,            TR);
    CHECK_EQUAL(true,               GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt + 1,        DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);  
    CHECK_EQUAL(DlogEUT::LastPtr,   DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(PGC,                DD_PT::Rec.GetPins());
    CHECK_EQUAL("A",                DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail1",            DD_PT::Rec.GetComment());
    CHECK_EQUAL(failTestNum,        DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,               DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(false,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,               DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FM1[2].GetFloatM(), DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(UTL_VOID,           DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LLM[2],             DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                 LimitStruct(failTestNum).GetResult());
    CHECK_EQUAL(TM_PASS,            LimitStruct(testNum).GetResult());

    // Array of FloatM1D - Fail
    clearBinResults();
    FloatM failVal(FD1[2].GetFloatM1D()[SITE_1][0]);
    testNum     = 5410; // starting testNum
    failTestNum = 5430; // failed testNum
    TR          = DLOG.ArrayLS(PGA1, FD1, testNum);
    CHECK_EQUAL(TM_FAIL,              TR);
    CHECK_EQUAL(true,                 GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt + 1,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);    
    CHECK_EQUAL(DlogEUT::LastPtr,     DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,             DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGC,                  DD_PTA::Rec.GetPins());
    CHECK_EQUAL("A",                  DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Fail1",              DD_PTA::Rec.GetComment());
    CHECK_EQUAL(failTestNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,                 DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(false,                DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,                 DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(FD1[2].GetFloatM1D(), DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test));
    CHECK_EQUAL(UTL_VOID,             DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LLD[2],               DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,                   LimitStruct(failTestNum).GetResult());
    CHECK_EQUAL(TM_PASS,              LimitStruct(testNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(LimitDlogArrayOfInt)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    // Force Arrays
    ArrayOfBasicVar FM1(4); // Should pass
    SetSVS(FM1, IntM(30), IntM(40), IntM(50), IntM(60));
    ArrayOfBasicVar FD1(4); // Should pass
    SetSVS(FD1, IntM1D(1, 30), IntM1D(2, 40), IntM1D(3, 50), IntM1D(4, 60));

    // Limit Arrays
    ArrayOfIntM LLM(4); SetSVS(LLM, 20, 30, 40, 50);
    ArrayOfIntM LHM(4); SetSVS(LHM, 40, 50, 60, 70);
    ArrayOfIntM1D LLD(4);
    SetSVS(LLD, IntM1D(1, 20), IntM1D(2, 30), IntM1D(3, 40), IntM1D(4, 50));
    ArrayOfIntM1D LHD(4);
    SetSVS(LHD, IntM1D(1, 40), IntM1D(2, 50), IntM1D(3, 60), IntM1D(4, 70));
    
    TMResultM TR(TM_FAIL);

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    // Test DLOG ON
    enableDlog();

    // Array of IntM
    clearBinResults();
    int testNum     = 6010; // starting testNum
    int lastTestNum = 6040; // last logged testNum
    TR = DLOG.ArrayLS(PGA1, FM1, testNum);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(0, 0));
    CHECK_EQUAL(callCnt + 4,      DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(PGD,              DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(lastTestNum,      DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FM1[3].GetIntM(), DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(LLM[3],           DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LHM[3],           DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(lastTestNum).GetResult());

    // Array of IntM1D
    clearBinResults();
    testNum     = 6210; // starting testNum
    lastTestNum = 6240; // last logged testNum
    TR = DLOG.ArrayLS(PGA1, FD1, testNum);
    CHECK_EQUAL(TM_PASS,            TR);
    CHECK_EQUAL(true,               GetBinResults(0, 0));
    CHECK_EQUAL(callCnt + 4,        DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr);  
    CHECK_EQUAL(DlogEUT::LastPtr,   DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,             DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGD,                DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",                DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",            DD_PTA::Rec.GetComment());
    CHECK_EQUAL(lastTestNum,        DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,               DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,               DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,               DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(FD1[3].GetIntM1D(), DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LLD[3],             DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LHD[3],             DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,                 LimitStruct(lastTestNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(LimitDlogArrayOfUnsigned)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    // Force Arrays
    ArrayOfBasicVar FM1(4); // Should pass
    SetSVS(FM1, UnsignedM(30), UnsignedM(40), UnsignedM(50), UnsignedM(60));
    ArrayOfBasicVar FD1(4); // Should pass
    SetSVS(FD1, UnsignedM1D(1, 30), UnsignedM1D(2, 40), UnsignedM1D(3, 50), UnsignedM1D(4, 60));

    // Limit Arrays
    ArrayOfUnsignedM LLM(4); SetSVS(LLM, 20, 30, 40, 50);
    ArrayOfUnsignedM LHM(4); SetSVS(LHM, 40, 50, 60, 70);
    ArrayOfUnsignedM1D LLD(4);
    SetSVS(LLD, UnsignedM1D(1, 20), UnsignedM1D(2, 30), UnsignedM1D(3, 40), UnsignedM1D(4, 50));
    ArrayOfUnsignedM1D LHD(4);
    SetSVS(LHD, UnsignedM1D(1, 40), UnsignedM1D(2, 50), UnsignedM1D(3, 60), UnsignedM1D(4, 70));
    
    TMResultM TR(TM_FAIL);

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    // Test DLOG ON
    enableDlog();

    // Array of UnsignedM
    clearBinResults();
    int testNum     = 7010; // starting testNum
    int lastTestNum = 7040; // last logged testNum
    TR = DLOG.ArrayLS(PGA1, FM1, testNum);
    CHECK_EQUAL(TM_PASS,               TR);
    CHECK_EQUAL(true,                  GetBinResults(0, 0));
    CHECK_EQUAL(callCnt + 4,           DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr);     
    CHECK_EQUAL(DlogEUT::LastPtr,      DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,               DD_PT::Rec.GetType());
    CHECK_EQUAL(PGD,                   DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",                   DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",               DD_PT::Rec.GetComment());
    CHECK_EQUAL(lastTestNum,           DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,                  DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,                  DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,                  DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FM1[3].GetUnsignedM(), DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test));
    CHECK_EQUAL(LLM[3],                DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LHM[3],                DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                    LimitStruct(lastTestNum).GetResult());

    // Array of UnsignedM1D
    clearBinResults();
    testNum     = 7210; // starting testNum
    lastTestNum = 7240; // last logged testNum
    TR = DLOG.ArrayLS(PGA1, FD1, testNum);
    CHECK_EQUAL(TM_PASS,                 TR);
    CHECK_EQUAL(true,                    GetBinResults(0, 0));
    CHECK_EQUAL(callCnt + 4,             DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr);       
    CHECK_EQUAL(DlogEUT::LastPtr,        DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,                 DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGD,                     DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",                     DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",                 DD_PTA::Rec.GetComment());
    CHECK_EQUAL(lastTestNum,             DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,                    DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,                    DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,                    DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(FD1[3].GetUnsignedM1D(), DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LLD[3],                  DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LHD[3],                  DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,                      LimitStruct(lastTestNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(LimitDlogArrayOfMixedTypes)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    // Force Arrays of mixed types
    ArrayOfBasicVar FM1(4);
    SetSVS(FM1, FloatM(30), IntM(40), IntM(50), UnsignedM(60));
    ArrayOfBasicVar FD1(4);
    SetSVS(FD1, FloatM1D(1, 30), UnsignedM1D(2, 40), FloatM1D(3, 50), IntM1D(4, 60));

    // Limit Arrays
    ArrayOfFloatM LLM(4); SetSVS(LLM, 20, 30, 40, 50);
    ArrayOfFloatM LHM(4); SetSVS(LHM, 40, 50, 60, 70);
    ArrayOfFloatM1D LLD(4);
    SetSVS(LLD, FloatM1D(1, 20), FloatM1D(2, 30), FloatM1D(3, 40), FloatM1D(4, 50));
    ArrayOfFloatM1D LHD(4);
    SetSVS(LHD, FloatM1D(1, 40), FloatM1D(2, 50), FloatM1D(3, 60), FloatM1D(4, 70));
    
    TMResultM TR(TM_FAIL);

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    //// Test DLOG ON
    enableDlog();

    // Array of M - Pass
    clearBinResults();
    int testNum     = 5010; // starting testNum
    int lastTestNum = 5040; // last logged testNum
    TR              = DLOG.ArrayLS(PGA1, FM1, testNum);
    CHECK_EQUAL(TM_PASS,               TR);
    CHECK_EQUAL(true,                  GetBinResults(0, 0));
    CHECK_EQUAL(callCnt + 4,           DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr);     
    CHECK_EQUAL(DlogEUT::LastPtr,      DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,               DD_PT::Rec.GetType());
    CHECK_EQUAL(PGD,                   DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",                   DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",               DD_PT::Rec.GetComment());
    CHECK_EQUAL(lastTestNum,           DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,                  DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,                  DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,                  DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FM1[3].GetUnsignedM(), DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test));
    CHECK_EQUAL(LLM[3],                DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LHM[3],                DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                    LimitStruct(lastTestNum).GetResult());

    // Array of M1D - Pass
    clearBinResults();
    testNum     = 5150; // starting testNum
    lastTestNum = 5180; // last logged testNum
    TR          = DLOG.ArrayLS(PGA1, FD1, testNum);
    CHECK_EQUAL(TM_PASS,            TR);
    CHECK_EQUAL(true,               GetBinResults(0, 0));
    CHECK_EQUAL(callCnt + 4,        DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr);  
    CHECK_EQUAL(DlogEUT::LastPtr,   DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,             DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGD,                DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",                DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",            DD_PTA::Rec.GetComment());
    CHECK_EQUAL(lastTestNum,        DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,               DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,               DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,               DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(FD1[3].GetIntM1D(), DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LLD[3],             DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LHD[3],             DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,                 LimitStruct(lastTestNum).GetResult());

    // IncrementBy TestNumber test: Array of M1D - Pass
    clearBinResults();
    FloatM lastVal(FD1[3].GetIntM1D()[SITE_1][3]);
    testNum     = 5210; // starting testNum
    lastTestNum = 5240; // last used testNum
    TR          = DLOG.ArrayLS(PGA1, FD1, testNum);
    StringS comment = DD_PT::Rec.GetComment();
    DatalogData::AppendPinNameToTestText(DD_PT::Rec.GetPins(), comment);
    CHECK_EQUAL(TM_PASS,           TR);
    CHECK_EQUAL(true,              GetBinResults(0, 0));
    CHECK_EQUAL(callCnt + 10,      DlogEUT::CallCnt); callCnt += 10;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,            DD_PT::Rec.GetType());
    CHECK_EQUAL(PGD[3],            DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1/" + PGD[3], comment);
    CHECK_EQUAL(lastTestNum + 3,   DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(lastVal,           DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(LLD[3][3],         DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LHD[3][3],         DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(testNum).GetResult());

    //// Test DLOG FAIL
    enableFailOnlyDlog();

    // Array of M - Fail
    clearBinResults();
    testNum         = 5310; // starting testNum
    int failTestNum = 5330; // failed testNum
    TR              = DLOG.ArrayLS(PGA1, FM1, testNum);
    CHECK_EQUAL(TM_FAIL,            TR);
    CHECK_EQUAL(true,               GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt + 1,        DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);  
    CHECK_EQUAL(DlogEUT::LastPtr,   DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,             DD_PT::Rec.GetType());
    CHECK_EQUAL(PGC,                DD_PT::Rec.GetPins());
    CHECK_EQUAL("A",                DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail1",            DD_PT::Rec.GetComment());
    CHECK_EQUAL(failTestNum,        DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,               DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(false,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,               DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FM1[2].GetIntM(),   DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(UTL_VOID,           DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LLM[2],             DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                 LimitStruct(failTestNum).GetResult());
    CHECK_EQUAL(TM_PASS,            LimitStruct(testNum).GetResult());

    // Array of M1D - Fail
    clearBinResults();
    FloatM failVal(FD1[2].GetFloatM1D()[SITE_1][0]);
    testNum     = 5410; // starting testNum
    failTestNum = 5430; // failed testNum
    TR          = DLOG.ArrayLS(PGA1, FD1, testNum);
    CHECK_EQUAL(TM_FAIL,              TR);
    CHECK_EQUAL(true,                 GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt + 1,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);    
    CHECK_EQUAL(DlogEUT::LastPtr,     DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,             DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGC,                  DD_PTA::Rec.GetPins());
    CHECK_EQUAL("A",                  DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Fail1",              DD_PTA::Rec.GetComment());
    CHECK_EQUAL(failTestNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,                 DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(false,                DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,                 DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(FD1[2].GetFloatM1D(), DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test));
    CHECK_EQUAL(UTL_VOID,             DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LLD[2],               DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,                   LimitStruct(failTestNum).GetResult());
    CHECK_EQUAL(TM_PASS,              LimitStruct(testNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(LimitDlogArrayOfMixedConfig)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    // Force Arrays of mixed config
    ArrayOfBasicVar FD1(4), FD2(4);
    SetSVS(FD1, FloatM(30), FloatM1D(2,40), FloatM1D(4,50), IntM1D(2,60));
    SetSVS(FD2, FloatM(30), FloatM1D(2,40), FloatM1D(4,80), IntM1D(2,60));

    // Limit Arrays
    ArrayOfFloatM LLM(4); SetSVS(LLM, 20, 30, 40, 50);
    ArrayOfFloatM LHM(4); SetSVS(LHM, 40, 50, 60, 70);

    // Pin list
    ArrayOfPinML PGA2(4);
    SetSVS(PGA2, PGA, PGB, PGD, PGB);
    
    TMResultM TR(TM_FAIL);

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    //// Test DLOG ON
    enableDlog();

    // Pass
    clearBinResults();
    FloatM lastVal(FD1[3].GetIntM1D()[SITE_1][0]);
    int testNum     = 9000; // starting testNum
    int lastTestNum = 9050; // last logged testNum
    TR          = DLOG.ArrayLS(PGA2, FD1, testNum);
    StringS comment = DD_PT::Rec.GetComment();
    DatalogData::AppendPinNameToTestText(DD_PT::Rec.GetPins(), comment);
    CHECK_EQUAL(TM_PASS,            TR);
    CHECK_EQUAL(true,               GetBinResults(0, 0));
    CHECK_EQUAL(callCnt + 9,        DlogEUT::CallCnt); callCnt += 9;
    CHECK      (DlogEUT::LastPtr);  
    CHECK_EQUAL(DlogEUT::LastPtr,   DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,             DD_PT::Rec.GetType());
    CHECK_EQUAL(PGB[1],             DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",                DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1/P05",        comment);
    CHECK_EQUAL(lastTestNum,        DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,               DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,               DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,               DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(lastVal,            DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(LLM[3],             DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LHM[3],             DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                 LimitStruct(lastTestNum).GetResult());

    //// Test DLOG FAIL
    enableFailOnlyDlog();

    // Fail
    clearBinResults();
    FloatM failVal(FD2[2].GetFloatM1D()[SITE_1][0]);
    int failTestNum = 9033; // last failed testNum
    TR              = DLOG.ArrayLS(PGA2, FD2, testNum);
    comment = DD_PT::Rec.GetComment();
    DatalogData::AppendPinNameToTestText(DD_PT::Rec.GetPins(), comment);
    CHECK_EQUAL(TM_FAIL,            TR);
    CHECK_EQUAL(true,               GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt + 4,        DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr);  
    CHECK_EQUAL(DlogEUT::LastPtr,   DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(PGD[3],             DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",                DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail1/P15",        comment);
    CHECK_EQUAL(failTestNum,        DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,               DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,               DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,               DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(failVal,            DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(LLM[2],             DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LHM[2],             DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                 LimitStruct(9030).GetResult());
}

//-----------------------------------------------------------------------------
TEST(LimitDlogFunc)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    TMResultM TR(TM_PASS), TRes;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    ClearBlockTestNumbers();

    //// Test DLOG ON
    enableDlog();

    // test passing
    clearBinResults();
    TR          = TM_PASS;
    int testNum = 4010;
    TRes        = DLOG.FunctionalLS(TR, testNum);
    CHECK_EQUAL(TR,               TRes);
    CHECK_EQUAL(true,             GetBinResults(0, 0));
    CHECK_EQUAL(++callCnt,        DlogEUT::CallCnt);
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(false,            DD_FT::Rec.GetPins().Valid());
    CHECK_EQUAL("Comment1",       DD_FT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_FT::Rec.GetTestID());
    CHECK_EQUAL(TRes,             LimitStruct(testNum).GetResult());

    // test failing
    clearBinResults();
    TR      = TM_FAIL;
    testNum = 4020;
    TRes    = DLOG.FunctionalLS(TR, "Name_4020");
    CHECK_EQUAL(TR,               TRes);
    CHECK_EQUAL(true,             GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(++callCnt,        DlogEUT::CallCnt);
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(false,            DD_FT::Rec.GetPins().Valid());
    CHECK_EQUAL("Comment2",       DD_FT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_FT::Rec.GetTestID());
    CHECK_EQUAL(TRes,             LimitStruct(testNum).GetResult());

    // test passing and failing
    clearBinResults();
    TR         = TM_PASS;
    TR[SITE_2] = TM_FAIL;
    testNum    = 4030;
    LimitStruct limit4030(testNum);
    TRes       = DLOG.FunctionalLS(TR, limit4030);
    CHECK_EQUAL(TR,               TRes);
    CHECK_EQUAL(true,             GetBinResults(0, FBin1Obj));
    CHECK_EQUAL(++callCnt,        DlogEUT::CallCnt);
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(false,            DD_FT::Rec.GetPins().Valid());
    CHECK_EQUAL("Comment3",       DD_FT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_FT::Rec.GetTestID());
    CHECK_EQUAL(TRes,             limit4030.GetResult());

    //// Test DLOG FAIL
    enableFailOnlyDlog();

    // test passing (using SimulateValue)
    clearBinResults();
    TR      = TM_PASS;
    testNum = 4015;
    TRes    = DLOG.FunctionalLS(UTL_VOID, testNum);
    CHECK_EQUAL(TR,               TRes);
    CHECK_EQUAL(true,             GetBinResults(0, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt);
    CHECK_EQUAL(TRes,             LimitStruct(testNum).GetResult());

    // test failing
    clearBinResults();
    TR      = TM_FAIL;
    testNum = 4020;
    TRes    = DLOG.FunctionalLS(TR, testNum);
    CHECK_EQUAL(TR,               TRes);
    CHECK_EQUAL(true,             GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(++callCnt,        DlogEUT::CallCnt);
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(false,            DD_FT::Rec.GetPins().Valid());
    CHECK_EQUAL("Comment2",       DD_FT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_FT::Rec.GetTestID());
    CHECK_EQUAL(TRes,             LimitStruct(testNum).GetResult());

    // test passing and failing
    // also test LimitStruct's test result is accumulated correctly by failing site 1
    clearBinResults();
    TR         = TM_PASS;
    TR[SITE_1] = TM_FAIL;
    testNum    = 4030;
    TRes       = DLOG.FunctionalLS(TR, limit4030);
    CHECK_EQUAL(TR,               TRes);
    CHECK_EQUAL(true,             GetBinResults(FBin1Obj, 0));
    CHECK_EQUAL(++callCnt,        DlogEUT::CallCnt);
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(false,            DD_FT::Rec.GetPins().Valid());
    CHECK_EQUAL("Comment3",       DD_FT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_FT::Rec.GetTestID());
    CHECK_EQUAL(TM_FAIL,          limit4030.GetResult()); // accumulated result

    //// Test DLOG OFF
    disableDlog();

    // test passing (using SimulateValue)
    clearBinResults();
    TR      = TM_PASS;
    testNum = 4016;
    TRes    = DLOG.FunctionalLS(UTL_VOID, testNum);
    CHECK_EQUAL(TR,               TRes);
    CHECK_EQUAL(true,             GetBinResults(0, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt);
    CHECK_EQUAL(TRes,             LimitStruct(testNum).GetResult());

    // test failing
    clearBinResults();
    TR      = TM_FAIL;
    testNum = 4020;
    TRes    = DLOG.FunctionalLS(TR, testNum);
    CHECK_EQUAL(TR,               TRes);
    CHECK_EQUAL(true,             GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt);
    CHECK_EQUAL(TRes,             LimitStruct(testNum).GetResult());

    // test passing and failing
    clearBinResults();
    TR         = TM_PASS;
    TR[SITE_2] = TM_FAIL;
    TRes       = DLOG.FunctionalLS(TR, limit4030);
    CHECK_EQUAL(true,             GetBinResults(0, FBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt);
    CHECK_EQUAL(TM_FAIL,          limit4030.GetResult()); // accumulated result

    // test for the pass result when FailOverRide is on
    EV_FILTER_TYPE save = EV_CURTP->GetFailOverRideFilter(); // save filter
    EV_CURTP->SetFailOverRideFilter(EV_FILTER_ON);           // turn on
    TR         = TM_FAIL;
    CHECK_EQUAL(TM_PASS, UTL_DLOG::FunctionalLS(TR, 4020));
    TR         = TM_PASS;
    TR[SITE_2] = TM_FAIL;
    CHECK_EQUAL(TM_PASS, UTL_DLOG::FunctionalLS(TR, limit4030));
    EV_CURTP->SetFailOverRideFilter(save);                   // restore filter

    //// ExpectedResult test

    // test expected pass
    clearBinResults();
    TR      = TM_PASS;
    testNum = 4040;
    TRes    = UTL_DLOG::FunctionalLS(TR, testNum, ER_PASS);
    CHECK_EQUAL(TM_PASS,          TRes);
    CHECK_EQUAL(true,             GetBinResults(0, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt);
    CHECK_EQUAL(TRes,             LimitStruct(testNum).GetResult());

    // test expected fail
    clearBinResults();
    testNum = 4050;
    TRes    = UTL_DLOG::FunctionalLS(TR, testNum, ER_FAIL, true);
    CHECK_EQUAL(TM_FAIL,          TRes); // flipped result
    CHECK_EQUAL(true,             GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt);
    CHECK_EQUAL(TRes,             LimitStruct(testNum).GetResult());

    // test don't care
    clearBinResults();
    testNum = 4060;
    ExpectedResultS exp  = ER_DONT_CARE;
    BoolS           dlog = true;
    TRes    = UTL_DLOG::FunctionalLS(TR, testNum, exp, dlog);
    CHECK_EQUAL(TM_PASS,          TRes);
    CHECK_EQUAL(true,             GetBinResults(0, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt);
    CHECK_EQUAL(TRes,             LimitStruct(testNum).GetResult());

    // Check Registering of Test Numbers
    UUT_Block *block = ev_RunTime.GetActiveTestBlock();
    CHECK(block);
    if (block != NULL) {
	UTL_UTest* utest = block->GetParent();
	CHECK(utest);
	if (utest != NULL) {
	    CHECK_EQUAL(8, utest->GetTestNumbers().size());
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(4010));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(4020));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(4030));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(4040));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(4050));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(4060));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(4015));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(4016));
	}
    }
}

//-----------------------------------------------------------------------------
TEST(LimitUnits)
{
    // test CalculateUnitScale for user defined units
    StringS ustr;
    const char *unit  = "myUnit";
    double      scale = 100.0;
    TestProg.DefineUnitString(unit, scale); // define user unit
    CHECK_CLOSE(1.0 / scale, DatalogBaseUserData::CalculateUnitScale(unit, ustr), 0.001);
    CHECK_EQUAL(unit,        ustr);

    // test scaled low/high limit values when units have a scale

    TMResultM TR;
    enableDlog();

    // system defined unit
    clearBinResults();
    LimitStruct limit(8010);
    FloatM FVal(0.005);
    TR = DLOG.ValueLS(FVal, limit);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(0, 0));
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("mV",             DD_PT::Rec.GetUnits());
    CHECK_EQUAL(8010,             DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal,             DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(FloatM(0.002),    DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(0.008),    DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));

    // user defined unit
    clearBinResults();
    limit.SetUnits(unit);
    FVal = 500;
    TR = DLOG.ValueLS(FVal, limit);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(0, 0));
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL(unit,             DD_PT::Rec.GetUnits());
    CHECK_EQUAL(8010,             DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal,             DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(FloatM(200),      DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(800),      DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));

    // invalid unit: "=" is prepended to the unit to not scale
    clearBinResults();
    limit.SetUnits("tempUnit");
    TR = DLOG.ValueLS(FVal, limit);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("=tempUnit",      DD_PT::Rec.GetUnits());
    CHECK_EQUAL(8010,             DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal,             DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(FloatM(2),        DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(8),        DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
}

//-----------------------------------------------------------------------------
TEST(LimitFormatMixedTypes)
{
    StringS str;

    FloatS fdat(5.2);
/*
    DatalogBaseUserData::FormatSVData(str, SV_FLOAT, fdat, 6); CHECK_EQUAL("   5.2", str);
    DatalogBaseUserData::FormatSVData(str, SV_INT,   fdat, 6); CHECK_EQUAL("5", str);
    DatalogBaseUserData::FormatSVData(str, SV_UINT,  fdat, 6); CHECK_EQUAL("5", str);
*/
    DatalogBaseUserData::FormatSVData(str, SV_FLOAT, fdat, 7); CHECK_EQUAL("    5.2", str);
    DatalogBaseUserData::FormatSVData(str, SV_INT,   fdat, 7); CHECK_EQUAL(" 5", str);
    DatalogBaseUserData::FormatSVData(str, SV_UINT,  fdat, 7); CHECK_EQUAL("5", str);

    IntS idat(5);
/*
    DatalogBaseUserData::FormatSVData(str, SV_FLOAT, idat, 6); CHECK_EQUAL("   5.0", str);
    DatalogBaseUserData::FormatSVData(str, SV_INT,   idat, 6); CHECK_EQUAL("5", str);
    DatalogBaseUserData::FormatSVData(str, SV_UINT,  idat, 6); CHECK_EQUAL("5", str);
*/
    DatalogBaseUserData::FormatSVData(str, SV_FLOAT, idat, 7); CHECK_EQUAL("    5.0", str);
    DatalogBaseUserData::FormatSVData(str, SV_INT,   idat, 7); CHECK_EQUAL(" 5", str);
    DatalogBaseUserData::FormatSVData(str, SV_UINT,  idat, 7); CHECK_EQUAL("5", str);

    UnsignedS udat(5);
/*
    DatalogBaseUserData::FormatSVData(str, SV_FLOAT, udat, 6); CHECK_EQUAL("   5.0", str);
    DatalogBaseUserData::FormatSVData(str, SV_INT,   udat, 6); CHECK_EQUAL("5", str);
    DatalogBaseUserData::FormatSVData(str, SV_UINT,  udat, 6); CHECK_EQUAL("5", str);
*/
    DatalogBaseUserData::FormatSVData(str, SV_FLOAT, udat, 7); CHECK_EQUAL("    5.0", str);
    DatalogBaseUserData::FormatSVData(str, SV_INT,   udat, 7); CHECK_EQUAL(" 5", str);
    DatalogBaseUserData::FormatSVData(str, SV_UINT,  udat, 7); CHECK_EQUAL("5", str);

    StringS units("A"), ustr;
    FloatS  d1(1.1), d2(3.1);

    CHECK_EQUAL(1.0, DatalogBaseUserData::CalculateAutoRangeUnitScale(units, ustr, fdat, d1, d2));
    CHECK_EQUAL("A", ustr);

    CHECK_EQUAL(1.0, DatalogBaseUserData::CalculateAutoRangeUnitScale(units, ustr, idat, d1, d2));
    CHECK_EQUAL("A", ustr);

    CHECK_EQUAL(1.0, DatalogBaseUserData::CalculateAutoRangeUnitScale(units, ustr, udat, d1, d2));
    CHECK_EQUAL("A", ustr);
}

//-----------------------------------------------------------------------------
TEST(LimitNegative)
{
    TMResultM res;
    BasicVar  val;
    // invalid parameter
    LimitStruct limit;
    res = DLOG.ValueLS(val, limit);          CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.ValueLS(val, IntS());         CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.ValueLS(val, StringS());      CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.ValueLS(val, 100);            CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.ArrayLS(val, limit);          CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.ArrayLS(val, IntS());         CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.ArrayLS(val, StringS());      CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.ArrayLS(val, 100);            CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.FunctionalLS(res, limit);     CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.FunctionalLS(res, IntS());    CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.FunctionalLS(res, StringS()); CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.FunctionalLS(res, 100);       CHECK_EQUAL(TM_FAIL, res);

    // ValueLS

    // invalid test/sim value data type & config
    clearBinResults();
    limit = 1010;
    res = DLOG.ValueLS(BoolM(true), limit);  CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.ValueLS(FloatS(1),   limit);  CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.ValueLS(UTL_VOID,    200);    CHECK_EQUAL(TM_FAIL, res);

    // verify the fail bin is executed when value is not valid
    CHECK(GetBinResults(PBin1Obj, PBin1Obj));

    // incompatible parameter type & config - LowLimit
    res = DLOG.ValueLS(IntM(1),   30040);    CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.ValueLS(FloatM(1), 10010);    CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.ValueLS(UTL_VOID,  210);      CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.ValueLS(UTL_VOID,  220);      CHECK_EQUAL(TM_FAIL, res);

    // incompatible parameter type & config - HighLimit
    res = DLOG.ValueLS(IntM(1),   30050);    CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.ValueLS(FloatM(1), 10030);    CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.ValueLS(UTL_VOID,  230);      CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.ValueLS(UTL_VOID,  240);      CHECK_EQUAL(TM_FAIL, res);

    // invalid INC_BY_LIMITSTRUCT is set for ValueLS
    res = DLOG.ValueLS(FloatM1D(4), 400);    CHECK_EQUAL(TM_FAIL, res);

    // ArrayLS

    // invalid value data type
    clearBinResults();
    limit = 5010;
    res = DLOG.ArrayLS(BoolM(true), limit);  CHECK_EQUAL(TM_FAIL, res);

    // different sim value type & invalid sim value config
    res = DLOG.ArrayLS(IntM1D(1),   201);    CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.ArrayLS(FloatM1D(1), 260);    CHECK_EQUAL(TM_FAIL, res);

    // verify the fail bin is executed when value is not valid
    CHECK(GetBinResults(PBin1Obj, PBin1Obj));

    // incompatible parameter type & config - LowLimit
    res = DLOG.ArrayLS(IntM1D(1),   30040);  CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.ArrayLS(FloatM1D(1), 400);    CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.ArrayLS(IntM1D(1),   270);    CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.ArrayLS(FloatM1D(1), 221);    CHECK_EQUAL(TM_FAIL, res);

    // incompatible parameter type & config - HighLimit
    res = DLOG.ArrayLS(IntM1D(1),   30050);  CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.ArrayLS(FloatM1D(1), 410);    CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.ArrayLS(IntM1D(1),   280);    CHECK_EQUAL(TM_FAIL, res);
    res = DLOG.ArrayLS(FloatM1D(1), 241);    CHECK_EQUAL(TM_FAIL, res);

    // invalid array end
    res = DLOG.ArrayLS(FloatM1D(3, 4), 420); CHECK_EQUAL(TM_FAIL, res);

    // insufficient limits
    res = DLOG.ArrayLS(FloatM1D(3, 4), 500); CHECK_EQUAL(TM_FAIL, res);
    ArrayOfBasicVar FM1(4);
    SetSVS(FM1, FloatM(30), FloatM(40), FloatM(50), FloatM(60));
    res = DLOG.ArrayLS(FM1, 500);            CHECK_EQUAL(TM_FAIL, res);

    // FunctionalLS: invalid sim data type
    res = UTL_DLOG::FunctionalLS(UTL_VOID, 250);   CHECK_EQUAL(TM_FAIL, res);
    res = UTL_DLOG::FunctionalLS(UTL_VOID, 290);   CHECK_EQUAL(TM_FAIL, res);
}

//-----------------------------------------------------------------------------
TEST(NotANumber)
{
    TMResultM TR;

    enableDlog();

    { // FloatM test
      FloatM FVal(NAN);
      BoolM  ORFail(false);
      TR = DLOG.Value(FVal, FloatM(2), FloatM(8), "A", "Fail1", FBin1, ORFail, 20);
      CHECK_EQUAL(TM_FAIL, TR);
      CHECK_EQUAL(true,    ORFail);

      FVal[SITE_2] = 5;
      ORFail       = false;
      TR = DLOG.Value(FVal, FloatM(2), FloatM(8), "A", "Fail1", FBin1, ORFail, 20);
      CHECK_EQUAL(TM_FAIL, TR[SITE_1]);
      CHECK_EQUAL(TM_PASS, TR[SITE_2]);
      CHECK_EQUAL(true,    ORFail[SITE_1]);
      CHECK_EQUAL(false,   ORFail[SITE_2]);
      CHECK(std::isnan(static_cast<double>(DD_PT::Rec.GetFloatValue(DatalogParametric::Test)[SITE_1])));
      CHECK_EQUAL(5,       DD_PT::Rec.GetFloatValue(DatalogParametric::Test)[SITE_2]);
    }

    { // FloatM1D test
      BoolM1D  ORFail(4, false);
      BoolS1D  ORFail_S1(4, false);
      ORFail_S1[2] = true;
      FloatM1D FVal(4, 5);
      FloatM1D LL(4, 2);
      FloatM1D LH(4, 8);
      SetSV(LL, 2, 3, 4, 5);
      SetSV(LH, 4, 5, 6, 7);
      SetSV(        FVal, 3.0, 4.0, 5.0,         6.0);
      SetSV(SITE_1, FVal, 3.0, 4.0, double(NAN), 6.0);
      TR = DLOG.Value("ChanB4Pin", FVal, LL, LH, "A", "Fail1", FBin1, ORFail, 20);

      CHECK_EQUAL(TM_FAIL,   TR[SITE_1]);
      CHECK_EQUAL(TM_PASS,   TR[SITE_2]);
      CHECK_EQUAL(ORFail_S1, ORFail[SITE_1]); // (false, false, true, false)
      CHECK_EQUAL(false,     ORFail[SITE_2]);
      FloatM1D val(DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test));
      CHECK_EQUAL(true,      std::isnan(val[SITE_1][2]));
      CHECK_EQUAL(5,         val[SITE_2][2]);
    }
}

//-----------------------------------------------------------------------------
TEST(NoTestResult)
{
    FloatM1D val(2, UTL_VOID_VALUE);
    PinML pins;
    CHECK_EQUAL(TM_NOTEST, DLOG.Value(pins, val, val, val));
    CHECK_EQUAL(TM_NOTEST, DLOG.Value(pins, val, FloatM1D(2, 1.0), FloatM1D(2, 2.0)));
    CHECK_EQUAL(TM_NOTEST, DLOG.Value(pins, FloatM1D(2, 1.0), UTL_VOID, UTL_VOID));

    FloatM valM(UTL_VOID_VALUE);
    CHECK_EQUAL(TM_NOTEST, DLOG.Value(valM, valM, valM));
    CHECK_EQUAL(TM_NOTEST, DLOG.Value(valM, FloatM(1.0), UTL_VOID));
    CHECK_EQUAL(TM_NOTEST, DLOG.Value(valM, UTL_VOID, FloatM(1.0)));

    CHECK_EQUAL(TM_NOTEST, DLOG.ValueLS(val,      1010));
    CHECK_EQUAL(TM_NOTEST, DLOG.ValueLS(UTL_VOID, 1010));
    CHECK_EQUAL(TM_NOTEST, DLOG.ArrayLS(val,      5010));
}

//-----------------------------------------------------------------------------
TEST(FailVaue)
{
    double dval = UTL_FAIL_VALUE;
    float  fval = UTL_FAIL_VALUE;
    CHECK(dval == fval);

    FloatM1D val(2, UTL_FAIL_VALUE);
    PinML pins;
    CHECK_EQUAL(TM_FAIL, DLOG.Value(pins, val, val, val));
    CHECK_EQUAL(TM_FAIL, DLOG.Value(pins, val, FloatM1D(2, 1.0), FloatM1D(2, 2.0)));

    FloatM valM(UTL_FAIL_VALUE);
    CHECK_EQUAL(TM_FAIL, DLOG.Value(valM, FloatM(1.0), FloatM(2.0)));
    CHECK_EQUAL(TM_FAIL, DLOG.Value(valM, FloatM(1.0), UTL_VOID));
    CHECK_EQUAL(TM_FAIL, DLOG.Value(valM, UTL_VOID, FloatM(1.0)));

    CHECK_EQUAL(TM_FAIL, DLOG.ValueLS(val, 1010));
    CHECK_EQUAL(TM_FAIL, DLOG.ArrayLS(val, 5010));
}


// *****************************************************************************
// Test with CharShmooData
extern void ShmooDataTestSetup(UTL::ShmooData & data, boost::array<unsigned,4> const & dims, unsigned axisCount, std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > const & results);

TEST(CharValueFloat)
{
    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    const char* result_name = "FloatTest";
    FloatM FVal(2.3);
    // This will be our dummy pins:
    PinML test_pins("P00 + P01 + P02");
    PinML single_pin("P00");

     //Need an active block for characterization enables.
    UTL_UTest *utest = TR_FindTestGroupUTest("CharTestGroup");
    CHECK(utest != NULL); 
    UUT_Block *block = NULL;
    if (utest != NULL)
	block = utest->GetBlock(0);
    CHECK(block != NULL);
    if (block != NULL)
	ev_RunTime.RegisterTestBlock(block); 
  
    // Enable Results
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name, true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name);
    CHECK_EQUAL(true, cresult);

    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetFloatM(), FVal);

	PinML pins2 = my_data.GetPins(1);
	CHECK_EQUAL(pins2, test_pins);
	const char* name = my_data.GetResultName(1);
	CHECK_EQUAL(name, result_name);
    }

    FVal = 1.1;
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetFloatM(), FVal);

	PinML pins2 = my_data.GetPins(1);
	CHECK_EQUAL(pins2, test_pins);
	const char* name = my_data.GetResultName(1);
	CHECK_EQUAL(name, result_name);
    }

    FVal = 3.1;
    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetFloatM(), FVal);

	PinML pins2 = my_data.GetPins(1);
	CHECK_EQUAL(pins2, test_pins);
	const char* name = my_data.GetResultName(1);
	CHECK_EQUAL(name, result_name);
    }

    FVal = 4.3;
    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetFloatM(), FVal);

	PinML pins2 = my_data.GetPins(1);
	CHECK_EQUAL(pins2, test_pins);
	const char* name = my_data.GetResultName(1);
	CHECK_EQUAL(name, result_name);
    }

    FVal = 5.2;
    DLOG.CharacterizationValue(single_pin, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetFloatM(), FVal);

	PinML pins2 = my_data.GetPins(1);
	CHECK_EQUAL(pins2, test_pins);
	const char* name = my_data.GetResultName(1);
	CHECK_EQUAL(name, result_name);
    }
  
    int count = my_data.GetResultCount();
    CHECK_EQUAL(2, count);

#if 0
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned z = 0; z <= my_data.GetMaxAxisCoordinate(2); ++z)
	{
	    for (unsigned y = 0; y <= my_data.GetMaxAxisCoordinate(1); ++y)
	    {
		for (unsigned x = 0; x <= my_data.GetMaxAxisCoordinate(0); ++x)
		{
		    for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
		    {
			BasicVar val2 = my_data.GetValue(result, x, y, z, pin_index);
			fprintf(stdout, "GetValue: xyz:%d %d %d result:%d index:%d\n", x,y,z,result,pin_index);
			std::cout << "val2: " << val2 << std::endl;
		    }
		}
	    }
	}
    }
#endif
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharValueFloatM1D)
{
    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    const char* result_name = "FloatM1DTest";
    FloatM1D FVal(3, 2.3);
    // This will be our dummy pins:
    PinML test_pins("P00 + P01 + P02");

     //Need an active block for characterization enables.
    UTL_UTest *utest = TR_FindTestGroupUTest("CharTestGroup");
    CHECK(utest != NULL); 
    UUT_Block *block = NULL;
    if (utest != NULL)
	block = utest->GetBlock(0);
    CHECK(block != NULL);
    if (block != NULL)
	ev_RunTime.RegisterTestBlock(block); 

    // Enable Results
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name, true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name);
    CHECK_EQUAL(true, cresult);

    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetFloatM1D(), FVal);

	PinML pins2 = my_data.GetPins(1);
	CHECK_EQUAL(pins2, test_pins);
	const char* name = my_data.GetResultName(1);
	CHECK_EQUAL(name, result_name);
    }

    FVal = 1.1;

    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetFloatM1D(), FVal);

	PinML pins2 = my_data.GetPins(1);
	CHECK_EQUAL(pins2, test_pins);
	const char* name = my_data.GetResultName(1);
	CHECK_EQUAL(name, result_name);
    }

    FVal = 3.1;
    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetFloatM1D(), FVal);

	PinML pins2 = my_data.GetPins(1);
	CHECK_EQUAL(pins2, test_pins);
	const char* name = my_data.GetResultName(1);
	CHECK_EQUAL(name, result_name);
    }

    FVal = 4.3;
    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetFloatM1D(), FVal);
 
	PinML pins2 = my_data.GetPins(1);
	CHECK_EQUAL(pins2, test_pins);
	const char* name = my_data.GetResultName(1);
	CHECK_EQUAL(name, result_name);
    }

    FVal = 5.2;
    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetFloatM1D(), FVal);

	PinML pins2 = my_data.GetPins(1);
	CHECK_EQUAL(pins2, test_pins);
	const char* name = my_data.GetResultName(1);
	CHECK_EQUAL(name, result_name);
    }
  
    int count = my_data.GetResultCount();
    CHECK_EQUAL(2, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharValueArrayFloatM)
{
    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    const char* result_name = "ArrayFloatTest";
    const int arraySize = 4;
    ArrayOfFloatM FVal(arraySize); SetSVS(FVal, 20.1, 30.2, 40.3, 50.4);
    // This will be our dummy pins:
    PinML TP1("P00 + P01 + P02 + P03");
    PinML TP2("P04 + P05 + P06 + P07");
    PinML TP3("P08 + P09 + P10 + P11");
    PinML TP4("ChanD4Pin");
    ArrayOfPinML TPA(arraySize); SetSVS(TPA, TP1, TP2, TP3, TP4);

     //Need an active block for characterization enables.
    UTL_UTest *utest = TR_FindTestGroupUTest("CharTestGroup");
    CHECK(utest != NULL); 
    UUT_Block *block = NULL;
    if (utest != NULL)
	block = utest->GetBlock(0);
    CHECK(block != NULL);
    if (block != NULL)
	ev_RunTime.RegisterTestBlock(block); 

    // Enable Results
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name, true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name);
    CHECK_EQUAL(true, cresult);

    DLOG.CharacterizationValue(TPA, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val2.GetFloatM(), FVal[result-1]);

	    PinML pins2 = my_data.GetPins(result);
	    CHECK_EQUAL(pins2, TPA[result-1]);
	    stringstream rname;
	    rname << result_name << "/";
	    rname << result-1;  // use result as the counter.
	    const char* name = my_data.GetResultName(result);	    
	    CHECK_EQUAL(name, rname.str().c_str());
	}
    }

    SetSVS(FVal, 11.1, 11.2, 11.3, 11.4);

    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    DLOG.CharacterizationValue(TPA, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val2.GetFloatM(), FVal[result-1]);

	    PinML pins2 = my_data.GetPins(result);
	    CHECK_EQUAL(pins2, TPA[result-1]);
	    stringstream rname;
	    rname << result_name << "/";
	    rname << result-1;   // use result as the counter.
	    const char* name = my_data.GetResultName(result);    
	    CHECK_EQUAL(name, rname.str().c_str());
	}
    }

    SetSVS(FVal, 21.1, 31.2, 41.3, 51.4);
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    DLOG.CharacterizationValue(TPA, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val2.GetFloatM(), FVal[result-1]);

	    PinML pins2 = my_data.GetPins(result);
	    CHECK_EQUAL(pins2, TPA[result-1]);
	    stringstream rname;
	    rname << result_name << "/";
	    rname << result-1;   // use result as the counter.
	    const char* name = my_data.GetResultName(result);	    
	    CHECK_EQUAL(name, rname.str().c_str());
	}
    }

    SetSVS(FVal, 22.1, 32.2, 42.3, 52.4);
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    DLOG.CharacterizationValue(TPA, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val2.GetFloatM(), FVal[result-1]);

	    PinML pins2 = my_data.GetPins(result);
	    CHECK_EQUAL(pins2, TPA[result-1]);
	    stringstream rname;
	    rname << result_name << "/";
	    rname << result-1;  // use result as the counter.
	    const char* name = my_data.GetResultName(result);	    
	    CHECK_EQUAL(name, rname.str().c_str());
	}
    }

    SetSVS(FVal, 23.1, 33.2, 43.3, 53.4);
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    DLOG.CharacterizationValue(TPA, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val2.GetFloatM(), FVal[result-1]);

	    PinML pins2 = my_data.GetPins(result);
	    CHECK_EQUAL(pins2, TPA[result-1]);
	    stringstream rname;
	    rname << result_name << "/";
	    rname << result-1;  // use result as the counter.
	    const char* name = my_data.GetResultName(result);	    
	    CHECK_EQUAL(name, rname.str().c_str());
	}
    }
  
    int count = my_data.GetResultCount();
    CHECK_EQUAL(5, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharValueArrayFloatM1D)
{
    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    const char* result_name = "ArrayFloatM1DTest";
    const int arraySize = 4;
    ArrayOfFloatM1D FVal(arraySize); SetSVS(FVal, FloatM1D(4,20.1), FloatM1D(4,30.2), FloatM1D(4,40.3), FloatM1D(4,50.4));
    // This will be our dummy pins:
    PinML TP1("P00 + P01 + P02 + P03");
    PinML TP2("P04 + P05 + P06 + P07");
    PinML TP3("P08 + P09 + P10 + P11");
    PinML TP4("ChanD4Pin");
    ArrayOfPinML TPA(arraySize); SetSVS(TPA, TP1, TP2, TP3, TP4);

     //Need an active block for characterization enables.
    UTL_UTest *utest = TR_FindTestGroupUTest("CharTestGroup");
    CHECK(utest != NULL); 
    UUT_Block *block = NULL;
    if (utest != NULL)
	block = utest->GetBlock(0);
    CHECK(block != NULL);
    if (block != NULL)
	ev_RunTime.RegisterTestBlock(block); 

    // Enable Results
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name, true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name);
    CHECK_EQUAL(true, cresult);

    DLOG.CharacterizationValue(TPA, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val2.GetFloatM1D(), FVal[result-1]);

	    PinML pins2 = my_data.GetPins(result);
	    CHECK_EQUAL(pins2, TPA[result-1]);
	    stringstream rname;
	    rname << result_name << "/";
	    rname << result-1;  // use result as the counter.
	    const char* name = my_data.GetResultName(result);	    
	    CHECK_EQUAL(name, rname.str().c_str());
	}
    }

    SetSVS(FVal, FloatM1D(4,11.1),  FloatM1D(4,11.2),  FloatM1D(4,11.3),  FloatM1D(4,11.4));

    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    DLOG.CharacterizationValue(TPA, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val2.GetFloatM1D(), FVal[result-1]);

	    PinML pins2 = my_data.GetPins(result);
	    CHECK_EQUAL(pins2, TPA[result-1]);
	    stringstream rname;
	    rname << result_name << "/";
	    rname << result-1;  // use result as the counter.
	    const char* name = my_data.GetResultName(result);	    
	    CHECK_EQUAL(name, rname.str().c_str());
	}
    }

    SetSVS(FVal,  FloatM1D(4,21.1),  FloatM1D(4,31.2),  FloatM1D(4,41.3),  FloatM1D(4,51.4));
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    DLOG.CharacterizationValue(TPA, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val2.GetFloatM1D(), FVal[result-1]);

	    PinML pins2 = my_data.GetPins(result);
	    CHECK_EQUAL(pins2, TPA[result-1]);
	    stringstream rname;
	    rname << result_name << "/";
	    rname << result-1;  // use result as the counter.
	    const char* name = my_data.GetResultName(result);	    
	    CHECK_EQUAL(name, rname.str().c_str());
	}
    }

    SetSVS(FVal,  FloatM1D(4,22.1),  FloatM1D(4,32.2),  FloatM1D(4,42.3),  FloatM1D(4,52.4));
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    DLOG.CharacterizationValue(TPA, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val2.GetFloatM1D(), FVal[result-1]);

	    PinML pins2 = my_data.GetPins(result);
	    CHECK_EQUAL(pins2, TPA[result-1]);
	    stringstream rname;
	    rname << result_name << "/";
	    rname << result-1;  // use result as the counter.
	    const char* name = my_data.GetResultName(result);	    
	    CHECK_EQUAL(name, rname.str().c_str());
	}
    }

    SetSVS(FVal,  FloatM1D(4,23.1),  FloatM1D(4,33.2),  FloatM1D(4,43.3),  FloatM1D(4,53.4));
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    DLOG.CharacterizationValue(TPA, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val2.GetFloatM1D(), FVal[result-1]);

	    PinML pins2 = my_data.GetPins(result);
	    CHECK_EQUAL(pins2, TPA[result-1]);
	    stringstream rname;
	    rname << result_name << "/";
	    rname << result-1;  // use result as the counter.
	    const char* name = my_data.GetResultName(result);	    
	    CHECK_EQUAL(name, rname.str().c_str());
	}
    }
  
    int count = my_data.GetResultCount();
    CHECK_EQUAL(5, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharValueUnsigned)
{
    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    const char* result_name = "UnsignedTest";
    UnsignedM FVal(2);
    // This will be our dummy pins:
    PinML test_pins("P00 + P01 + P02");
    PinML single_pin("P00");

     //Need an active block for characterization enables.
    UTL_UTest *utest = TR_FindTestGroupUTest("CharTestGroup");
    CHECK(utest != NULL); 
    UUT_Block *block = NULL;
    if (utest != NULL)
	block = utest->GetBlock(0);
    CHECK(block != NULL);
    if (block != NULL)
	ev_RunTime.RegisterTestBlock(block); 
  
    // Enable Results
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name, true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name);
    CHECK_EQUAL(true, cresult);

    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetUnsignedM(), FVal);
    }

    FVal = 1;

    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetUnsignedM(), FVal);
    }

    FVal = 3;
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetUnsignedM(), FVal);
    }
  
    int count = my_data.GetResultCount();
    CHECK_EQUAL(2, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharValueUnsignedM1D)
{
    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    const char* result_name = "UnsignedM1DTest";
    UnsignedM1D FVal(3, 2.3);
    // This will be our dummy pins:
    PinML test_pins("P00 + P01 + P02");

     //Need an active block for characterization enables.
    UTL_UTest *utest = TR_FindTestGroupUTest("CharTestGroup");
    CHECK(utest != NULL); 
    UUT_Block *block = NULL;
    if (utest != NULL)
	block = utest->GetBlock(0);
    CHECK(block != NULL);
    if (block != NULL)
	ev_RunTime.RegisterTestBlock(block); 

    // Enable Results
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name, true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name);
    CHECK_EQUAL(true, cresult);

    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetUnsignedM1D(), FVal);
    }

    FVal = 1;

    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetUnsignedM1D(), FVal);
    }

    FVal = 3;
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetUnsignedM1D(), FVal);
    }

    int count = my_data.GetResultCount();
    CHECK_EQUAL(2, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharValueArrayUnsignedM)
{
    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    const char* result_name = "ArrayUnsignedTest";
    const int arraySize = 4;
    ArrayOfUnsignedM FVal(arraySize); SetSVS(FVal, 20, 30, 40, 50);
    // This will be our dummy pins:
    PinML TP1("P00 + P01 + P02 + P03");
    PinML TP2("P04 + P05 + P06 + P07");
    PinML TP3("P08 + P09 + P10 + P11");
    PinML TP4("ChanD4Pin");
    ArrayOfPinML TPA(arraySize); SetSVS(TPA, TP1, TP2, TP3, TP4);

     //Need an active block for characterization enables.
    UTL_UTest *utest = TR_FindTestGroupUTest("CharTestGroup");
    CHECK(utest != NULL); 
    UUT_Block *block = NULL;
    if (utest != NULL)
	block = utest->GetBlock(0);
    CHECK(block != NULL);
    if (block != NULL)
	ev_RunTime.RegisterTestBlock(block); 

    // Enable Results
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name, true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name);
    CHECK_EQUAL(true, cresult);


    DLOG.CharacterizationValue(TPA, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val2.GetUnsignedM(), FVal[result-1]);
	}
    }

    SetSVS(FVal, 11, 11, 11, 11);

    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    DLOG.CharacterizationValue(TPA, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val2.GetUnsignedM(), FVal[result-1]);
	}
    }

    SetSVS(FVal, 21, 31, 41, 51);
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    DLOG.CharacterizationValue(TPA, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val2.GetUnsignedM(), FVal[result-1]);
	}
    }

    int count = my_data.GetResultCount();
    CHECK_EQUAL(5, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharValueArrayUnsignedM1D)
{
    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    const char* result_name = "ArrayUnsignedM1DTest";
    const int arraySize = 4;
    ArrayOfUnsignedM1D FVal(arraySize); SetSVS(FVal, UnsignedM1D(4,20), UnsignedM1D(4,30), UnsignedM1D(4,40), UnsignedM1D(4,50));
    // This will be our dummy pins:
    PinML TP1("P00 + P01 + P02 + P03");
    PinML TP2("P04 + P05 + P06 + P07");
    PinML TP3("P08 + P09 + P10 + P11");
    PinML TP4("ChanD4Pin");
    ArrayOfPinML TPA(arraySize); SetSVS(TPA, TP1, TP2, TP3, TP4);

     //Need an active block for characterization enables.
    UTL_UTest *utest = TR_FindTestGroupUTest("CharTestGroup");
    CHECK(utest != NULL); 
    UUT_Block *block = NULL;
    if (utest != NULL)
	block = utest->GetBlock(0);
    CHECK(block != NULL);
    if (block != NULL)
	ev_RunTime.RegisterTestBlock(block); 

    // Enable Results
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name, true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name);
    CHECK_EQUAL(true, cresult);

    DLOG.CharacterizationValue(TPA, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val2.GetUnsignedM1D(), FVal[result-1]);
	}
    }

    SetSVS(FVal, FloatM1D(4,11),  FloatM1D(4,11),  FloatM1D(4,11),  FloatM1D(4,11));

    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    DLOG.CharacterizationValue(TPA, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val2.GetUnsignedM1D(), FVal[result-1]);
	}
    }

    SetSVS(FVal,  UnsignedM1D(4,21.1),  UnsignedM1D(4,31.2),  UnsignedM1D(4,41.3),  UnsignedM1D(4,51.4));
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    DLOG.CharacterizationValue(TPA, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val2.GetUnsignedM1D(), FVal[result-1]);
	}
    }

    int count = my_data.GetResultCount();
    CHECK_EQUAL(5, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharValueInt)
{
    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    const char* result_name = "IntTest";
    IntM FVal(2);
    // This will be our dummy pins:
    PinML test_pins("P00 + P01 + P02");
    PinML single_pin("P00");

     //Need an active block for characterization enables.
    UTL_UTest *utest = TR_FindTestGroupUTest("CharTestGroup");
    CHECK(utest != NULL); 
    UUT_Block *block = NULL;
    if (utest != NULL)
	block = utest->GetBlock(0);
    CHECK(block != NULL);
    if (block != NULL)
	ev_RunTime.RegisterTestBlock(block); 
  
    // Enable Results
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name, true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name);
    CHECK_EQUAL(true, cresult);

    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetIntM(), FVal);
    }

    FVal = 1;

    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetIntM(), FVal);
    }

    FVal = 3;
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetIntM(), FVal);
    }
  
    int count = my_data.GetResultCount();
    CHECK_EQUAL(2, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharValueIntM1D)
{
    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    const char* result_name = "IntM1DTest";
    IntM1D FVal(3, 2.3);
    // This will be our dummy pins:
    PinML test_pins("P00 + P01 + P02");

     //Need an active block for characterization enables.
    UTL_UTest *utest = TR_FindTestGroupUTest("CharTestGroup");
    CHECK(utest != NULL); 
    UUT_Block *block = NULL;
    if (utest != NULL)
	block = utest->GetBlock(0);
    CHECK(block != NULL);
    if (block != NULL)
	ev_RunTime.RegisterTestBlock(block); 

    // Enable Results
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name, true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name);
    CHECK_EQUAL(true, cresult);

    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetIntM1D(), FVal);
    }

    FVal = 1;

    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetIntM1D(), FVal);
    }

    FVal = 3;
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetIntM1D(), FVal);
    }

    int count = my_data.GetResultCount();
    CHECK_EQUAL(2, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharValueArrayIntM)
{
    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    const char* result_name = "ArrayIntTest";
    const int arraySize = 4;
    ArrayOfIntM FVal(arraySize); SetSVS(FVal, 20, 30, 40, 50);
    // This will be our dummy pins:
    PinML TP1("P00 + P01 + P02 + P03");
    PinML TP2("P04 + P05 + P06 + P07");
    PinML TP3("P08 + P09 + P10 + P11");
    PinML TP4("ChanD4Pin");
    ArrayOfPinML TPA(arraySize); SetSVS(TPA, TP1, TP2, TP3, TP4);

     //Need an active block for characterization enables.
    UTL_UTest *utest = TR_FindTestGroupUTest("CharTestGroup");
    CHECK(utest != NULL); 
    UUT_Block *block = NULL;
    if (utest != NULL)
	block = utest->GetBlock(0);
    CHECK(block != NULL);
    if (block != NULL)
	ev_RunTime.RegisterTestBlock(block); 

    // Enable Results
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name, true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name);
    CHECK_EQUAL(true, cresult);


    DLOG.CharacterizationValue(TPA, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val2.GetIntM(), FVal[result-1]);
	}
    }

    SetSVS(FVal, 11, 11, 11, 11);

    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    DLOG.CharacterizationValue(TPA, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val2.GetIntM(), FVal[result-1]);
	}
    }

    SetSVS(FVal, 21, 31, 41, 51);
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    DLOG.CharacterizationValue(TPA, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val2.GetIntM(), FVal[result-1]);
	}
    }

    int count = my_data.GetResultCount();
    CHECK_EQUAL(5, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharValueArrayIntM1D)
{
    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    const char* result_name = "ArrayIntM1DTest";
    const int arraySize = 4;
    ArrayOfIntM1D FVal(arraySize); SetSVS(FVal, IntM1D(4,20), IntM1D(4,30), IntM1D(4,40), IntM1D(4,50));
    // This will be our dummy pins:
    PinML TP1("P00 + P01 + P02 + P03");
    PinML TP2("P04 + P05 + P06 + P07");
    PinML TP3("P08 + P09 + P10 + P11");
    PinML TP4("ChanD4Pin");
    ArrayOfPinML TPA(arraySize); SetSVS(TPA, TP1, TP2, TP3, TP4);

     //Need an active block for characterization enables.
    UTL_UTest *utest = TR_FindTestGroupUTest("CharTestGroup");
    CHECK(utest != NULL); 
    UUT_Block *block = NULL;
    if (utest != NULL)
	block = utest->GetBlock(0);
    CHECK(block != NULL);
    if (block != NULL)
	ev_RunTime.RegisterTestBlock(block); 

    // Enable Results
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name, true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name);
    CHECK_EQUAL(true, cresult);

    DLOG.CharacterizationValue(TPA, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val2.GetIntM1D(), FVal[result-1]);
	}
    }

    SetSVS(FVal, IntM1D(4,11),  IntM1D(4,11),  IntM1D(4,11),  IntM1D(4,11));

    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    DLOG.CharacterizationValue(TPA, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val2.GetIntM1D(), FVal[result-1]);
	}
    }

    SetSVS(FVal,  IntM1D(4,21.1),  IntM1D(4,31.2),  IntM1D(4,41.3),  IntM1D(4,51.4));
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    DLOG.CharacterizationValue(TPA, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val2.GetIntM1D(), FVal[result-1]);
	}
    }

    int count = my_data.GetResultCount();
    CHECK_EQUAL(5, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharValueTMResult)
{
    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    const char* result_name = "TMResultTest";
    TMResultM FVal(TM_PASS);
    // This will be our dummy pins:
    PinML test_pins("P00 + P01 + P02");
    PinML single_pin("P00");

     //Need an active block for characterization enables.
    UTL_UTest *utest = TR_FindTestGroupUTest("CharTestGroup");
    CHECK(utest != NULL); 
    UUT_Block *block = NULL;
    if (utest != NULL)
	block = utest->GetBlock(0);
    CHECK(block != NULL);
    if (block != NULL)
	ev_RunTime.RegisterTestBlock(block); 
  
    // Enable Results
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name, true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name);
    CHECK_EQUAL(true, cresult);

    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetEnumM(), FVal);
 	
	PinML pins2 = my_data.GetPins(1);
	CHECK_EQUAL(pins2, test_pins);
	const char* name = my_data.GetResultName(1);	    
	CHECK_EQUAL(name, result_name);
   }

    FVal = TM_FAIL;
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetEnumM(), FVal);
    }

    FVal = TM_PASS;
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    DLOG.CharacterizationValue(test_pins, FVal, result_name);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetEnumM(), FVal);
  	
	PinML pins2 = my_data.GetPins(1);
	CHECK_EQUAL(pins2, test_pins);
	const char* name = my_data.GetResultName(1);	    
	CHECK_EQUAL(name, result_name);
   }

    int count = my_data.GetResultCount();
    CHECK_EQUAL(2, count);

    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

static void CheckShmooM(const PinML& Pins, const BasicVar& Val, const TMResultM& Results, const std::string& baseName, const UTL::ShmooData& my_data, int resultSlot, int ck_index)
{
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL

    // fprintf(stdout, "CheckShmooM ck_index:%d\n", ck_index);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(resultSlot, 0, 0, 0, pin_index);
	SV_TYPE sv_type = Val.GetType();
	switch (sv_type) {
	case SV_INT:
	    CHECK_EQUAL(val2.GetIntM(), Val.GetIntM());
	    break;
	case SV_UINT:
	    CHECK_EQUAL(val2.GetUnsignedM(), Val.GetUnsignedM());
	    break;
	case SV_FLOAT:
	    CHECK_EQUAL(val2.GetFloatM(), Val.GetFloatM());
	    break;
	case SV_ENUM:
	    CHECK_EQUAL(val2.GetEnumM(), Val.GetEnumM());
	    break;
	default:
	    break;   
	}

	PinML pins2 = my_data.GetPins(resultSlot);
	if (Pins.Valid()) {
	    CHECK_EQUAL(pins2, Pins);
	}
	else {
	    CHECK_EQUAL(pins2, UTL_VOID);
	}
	const char* name = my_data.GetResultName(resultSlot);	    
	CHECK_EQUAL(name, baseName.c_str());

	// Look for TMReusltM
	BasicVar val3 = my_data.GetValue(resultSlot+1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val3.GetEnumM(), Results);

	PinML pins3 = my_data.GetPins(resultSlot+1);
	if (Pins.Valid()) {
	    CHECK_EQUAL(pins3, Pins);
	}
	else {
	    CHECK_EQUAL(pins3, UTL_VOID);
	}

	stringstream tmresult_name;
	tmresult_name << baseName << "/PF";
	const char* tmname = my_data.GetResultName(resultSlot+1);	    
	CHECK_EQUAL(tmname, tmresult_name.str().c_str());
    }
}

static void CheckShmooM1D(const PinML& Pins, const BasicVar& Val, const TMResultM1D& Results, const std::string& baseName, const UTL::ShmooData& my_data, int ck_index)
{
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL

    // fprintf(stdout, "CheckShmooM1D ck_index:%d\n", ck_index);
   
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	SV_TYPE sv_type = Val.GetType();
	switch (sv_type) {
	case SV_INT:
	    CHECK_EQUAL(val2.GetIntM1D(), Val.GetIntM1D());
	    break;
	case SV_UINT:
	    CHECK_EQUAL(val2.GetUnsignedM1D(), Val.GetUnsignedM1D());
	    break;
	case SV_FLOAT:
	    CHECK_EQUAL(val2.GetFloatM1D(), Val.GetFloatM1D());
	    break;
	case SV_ENUM:
	    CHECK_EQUAL(val2.GetEnumM1D(), Val.GetEnumM1D());
	    break;
	default:
	    break;   
	}

	PinML pins2 = my_data.GetPins(1);
	CHECK_EQUAL(pins2, Pins);
	const char* name = my_data.GetResultName(1);	    
	CHECK_EQUAL(name, baseName.c_str());

	// Check TMResult
	BasicVar val3 = my_data.GetValue(2, 0, 0, 0, pin_index);
	CHECK_EQUAL(val3.GetEnumM1D(), Results);

	PinML pins3 = my_data.GetPins(2);
	CHECK_EQUAL(pins3, Pins);

	stringstream tmresult_name;
	tmresult_name << baseName << "/PF";
	const char* tmname = my_data.GetResultName(2);	    
	CHECK_EQUAL(tmname, tmresult_name.str().c_str());
    }
}

static void CheckShmooArrayOfM(const ArrayOfPinML& Pins, const BasicVar& Val, const ArrayOfEnumM<TM_RESULT>& Results, const std::string& baseName, const UTL::ShmooData& my_data, int ck_index)
{
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL

    // fprintf(stdout, "CheckShmooArrayOfM ck_index:%d\n", ck_index);
   
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1, index = 0; result < my_data.GetResultCount(); ++result, ++index)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    SV_TYPE sv_type = Val.GetType();
	    switch (sv_type) {
	    case SV_INT:
		CHECK_EQUAL(val2.GetIntM(), Val.GetIntM());
		break;
	    case SV_UINT:
		CHECK_EQUAL(val2.GetUnsignedM(), Val.GetUnsignedM());
		break;
	    case SV_FLOAT:
		CHECK_EQUAL(val2.GetFloatM(), Val.GetFloatM());
		break;
	    case SV_ENUM:
		CHECK_EQUAL(val2.GetEnumM(), Val.GetEnumM());
		break;
	    default:
		break;   
	    }
	    // CHECK_EQUAL(val2.GetFloatM(), FVal[index]);

	    PinML pins2 = my_data.GetPins(result);
	    CHECK_EQUAL(pins2, Pins[index]);
	    stringstream rname;
	    rname << baseName << "/" << index;
	    const char* name = my_data.GetResultName(result);
	    CHECK_EQUAL(name, rname.str().c_str());

	    // Get the TMResultM
	    result++;
	    BasicVar val3 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val3.GetEnumM(), Results[index]);
	    
	    PinML pins3 = my_data.GetPins(result);
	    CHECK_EQUAL(pins3, Pins[index]);

	    stringstream rtmname;
	    rtmname << rname.str() << "/PF";
	    const char* tmname = my_data.GetResultName(result);
	    CHECK_EQUAL(tmname, rtmname.str().c_str());	    
	}
    }
}

static void CheckShmooArrayOfM1D(const ArrayOfPinML& Pins, const BasicVar& Val, const ArrayOfEnumM1D<TM_RESULT>& Results, const std::string& baseName, const UTL::ShmooData& my_data, int ck_index)
{
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL

    // fprintf(stdout, "CheckShmooArrayOfM1D ck_index:%d\n", ck_index);
   
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1, index = 0; result < my_data.GetResultCount(); ++result, ++index)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    SV_TYPE sv_type = Val.GetType();
	    switch (sv_type) {
	    case SV_INT:
		CHECK_EQUAL(val2.GetIntM1D(), Val.GetIntM1D());
		break;
	    case SV_UINT:
		CHECK_EQUAL(val2.GetUnsignedM1D(), Val.GetUnsignedM1D());
		break;
	    case SV_FLOAT:
		CHECK_EQUAL(val2.GetFloatM1D(), Val.GetFloatM1D());
		break;
	    case SV_ENUM:
		CHECK_EQUAL(val2.GetEnumM1D(), Val.GetEnumM1D());
		break;
	    default:
		break;   
	    }

	    //  CHECK_EQUAL(val2.GetFloatM1D(), FD1[result-1]);

	    PinML pins2 = my_data.GetPins(result);
	    CHECK_EQUAL(pins2, Pins[index]);
	    stringstream rname;
	    rname << baseName << "/" << index;
	    const char* name = my_data.GetResultName(result);
	    CHECK_EQUAL(name, rname.str().c_str());

	    // Get the TMResultM
	    result++;
	    BasicVar val3 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val3.GetEnumM1D(), Results[index]);
	    
	    PinML pins3 = my_data.GetPins(result);
	    CHECK_EQUAL(pins3, Pins[index]);

	    stringstream rtmname;
	    rtmname << rname.str() << "/PF";
	    const char* tmname = my_data.GetResultName(result);
	    CHECK_EQUAL(tmname, rtmname.str().c_str());	    
	}
    }
}

static void CheckShmooIncM1D(const PinML& Pins, const BasicVar& Val, const TMResultM1D& Results, const std::string& baseName, const UTL::ShmooData& my_data, int ck_index)
{
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL

    // fprintf(stdout, "CheckShmooIncM1D ck_index:%d\n", ck_index);
   
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	for (unsigned result = 1, index = 0; result < my_data.GetResultCount(); ++result, ++index)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    SV_TYPE sv_type = Val.GetType();
	    switch (sv_type) {
	    case SV_INT:
		    CHECK_EQUAL(val2.GetIntM(), Val.GetIntM1D()[index]);
		break;
	    case SV_UINT:
		CHECK_EQUAL(val2.GetUnsignedM(), Val.GetUnsignedM1D()[index]);
		break;
	    case SV_FLOAT:
		CHECK_EQUAL(val2.GetFloatM(), Val.GetFloatM1D()[index]);
		break;
	    case SV_ENUM:
		CHECK_EQUAL(val2.GetEnumM(), Val.GetEnumM1D()[index]);
		break;
	    default:
		break;   
	    }

	    // CHECK_EQUAL(val2.GetFloatM(), FVal[result-1]);
	    // fprintf(stdout, "index %d\n", index);

	    PinML pins2 = my_data.GetPins(result);
	    PinML tpin (PGB[index]);
	    CHECK_EQUAL(pins2, tpin);
	    stringstream rname;
	    rname << baseName << "/" << index;
	    const char* name = my_data.GetResultName(result);
	    CHECK_EQUAL(name, rname.str().c_str());

	    // Get the TMResultM
	    result++;
	    BasicVar val3 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    CHECK_EQUAL(val3.GetEnumM(), Results[index]);
	    
	    PinML pins3 = my_data.GetPins(result);
	    CHECK_EQUAL(pins3, tpin);

	    stringstream rtmname;
	    rtmname << rname.str() << "/PF";
	    const char* tmname = my_data.GetResultName(result);
	    CHECK_EQUAL(tmname, rtmname.str().c_str());	 
 
	}
    }
}

static void CheckShmooIncArrayOfM1D(const ArrayOfPinML& Pins, const ArrayOfBasicVar& Val, const ArrayOfEnumM1D<TM_RESULT>& Results, const std::string& baseName, const UTL::ShmooData& my_data, int ck_index)
{
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL

    // fprintf(stdout, "CheckShmooIncArrayOfM1D ck_index:%d\n", ck_index);
   
   for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	int idx = 0;
	int newIdx = 0;
	int newM1DSize = 0;
	
	for (unsigned result = 1, index = 0; result < my_data.GetResultCount(); ++result, index++)
	{
	    // my_data.GetValue(result, x, y, z, pin_index);
	    BasicVar val2 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    SV_TYPE sv_type = val2.GetType();
	    switch (sv_type) {
	    case SV_INT:
		{
		    const IntM1D &newM1D = Val[idx].GetIntM1D();
		    const IntM &newFM = newM1D[newIdx];	    
		    CHECK_EQUAL(val2.GetIntM(), newFM);
		    newM1DSize = newM1D.GetSize();		}
		break;
	    case SV_UINT:
		{
		    const UnsignedM1D &newM1D = Val[idx].GetUnsignedM1D();
		    const UnsignedM &newFM = newM1D[newIdx];	    
		    CHECK_EQUAL(val2.GetUnsignedM(), newFM);
		    newM1DSize = newM1D.GetSize();		}
		break;
	    case SV_FLOAT:
		{
		    const FloatM1D &newM1D = Val[idx].GetFloatM1D();
		    const FloatM &newFM = newM1D[newIdx];	    
		    CHECK_EQUAL(val2.GetFloatM(), newFM);
		    newM1DSize = newM1D.GetSize();			}
		break;
	    case SV_ENUM:
		{
		    const BasicEnumM1D &newM1D = Val[idx].GetEnumM1D();
		    const BasicEnumM &newFM = newM1D[newIdx];	    
		    CHECK_EQUAL(val2.GetEnumM(), newFM);
		    newM1DSize = newM1D.GetSize();		}
		break;
	    default:
		break;   
	    }
	    
	    // const FloatM1D &newM1D = FD1[idx].GetFloatM1D();
	    // const FloatM &newFM = newM1D[newIdx];	    
	    // CHECK_EQUAL(val2.GetFloatM(), newFM);

	    // fprintf(stdout, "index:%d idx:%d newId:%d newM1DSize:%d\n", index, idx, newIdx, newM1DSize);
	    PinML pins2 = my_data.GetPins(result);
	    PinML tpins1(Pins[idx]);
	    PinML tpins2(tpins1[newIdx]);
	    CHECK_EQUAL(pins2, tpins2);
	    stringstream rname;
	    rname << baseName << "/" << index; // use result as the counter.
	    const char* name = my_data.GetResultName(result);
	    CHECK_EQUAL(name, rname.str().c_str());

	    // Get the TMResultM
	    result++;
	    BasicVar val3 = my_data.GetValue(result, 0, 0, 0, pin_index);
	    const TMResultM1D &newTM1D = Results[idx].GetEnumM1D();
	    const TMResultM &newTM = newTM1D[newIdx];
	    CHECK_EQUAL(val3.GetEnumM(), newTM);
	    	    
	    PinML pins3 = my_data.GetPins(result);
	    CHECK_EQUAL(pins3, tpins2);

	    stringstream rtmname;
	    rtmname << rname.str() << "/PF";
	    const char* tmname = my_data.GetResultName(result);
	    CHECK_EQUAL(tmname, rtmname.str().c_str());	 
 	    
	    if (newIdx + 1 < newM1DSize) {
		newIdx++;
	    }
	    else {
		newIdx = 0;
		idx++;
	    }
	}
    }
}

TEST(CharDlogFloatM)
{
    PGA = "ChanA";  CHECK(PGA.Valid());
    // ParametricTest
    TMResultM TR(TM_FAIL);
    BoolM ORFail(false);

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    FloatM FVal(5);
    FloatM LL(2);
    FloatM LH(8);
	
    // FloatM no pins - Pass
    // Enable Results
    stringstream result_name, tmresult_name;
    result_name << "Pass1/0";
    tmresult_name << result_name.str() << "/PF";
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
    CHECK_EQUAL(true, cresult);
    RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
    bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
    CHECK_EQUAL(true, ctmresult);

    int check_index = 0; // count to see which call to checkDlogM has issues.
    TR = DLOG.Value(FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM(UTL_VOID, FVal, TR, result_name.str(), my_data, 1, check_index++);

    FVal = 2.1;
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.Value(FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM(UTL_VOID, FVal, TR, result_name.str(), my_data, 1, check_index++);

    FVal = 3.1;
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.Value(FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM(UTL_VOID, FVal, TR, result_name.str(), my_data, 1, check_index++);

    int count = my_data.GetResultCount();
    CHECK_EQUAL(3, count);

    // FloatM with pins - Pass
    // Enable Results
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
    cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
    CHECK_EQUAL(true, cresult);
    TR = DLOG.Value(PGA, FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM(PGA, FVal, TR, result_name.str(), my_data, 3, check_index++);

    FVal = 2.1;
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.Value(PGA, FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM(PGA, FVal, TR, result_name.str(), my_data, 3, check_index++);

    FVal = 3.1;
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.Value(PGA, FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM(PGA, FVal, TR, result_name.str(), my_data, 3, check_index++);

    // Different result_name than above so we are in the next slot.
    count = my_data.GetResultCount();
    CHECK_EQUAL(5, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}


TEST(CharDlogFloatM1D)
{
    PinML PGA = "ChanA4Pin";  CHECK(PGA.Valid());

    TMResultM TR(TM_FAIL);
    BoolM1D ORFail(4, false);

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    FloatM1D FVal(4, 5);
    FloatM1D LL(4, 2);
    FloatM1D LH(4, 8);
    TMResultM1D Results(4, TM_PASS);

    // FloatM1D with pins - Pass
    // Enable Results
    stringstream result_name, tmresult_name;
    result_name << "Pass1/0";
    tmresult_name << "Pass1/0/PF";
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
    CHECK_EQUAL(true, cresult);
    RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
    bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
    CHECK_EQUAL(true, ctmresult);   
    
    int check_index = 0;
    TR = DLOG.Value(PGA, FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM1D(PGA, FVal, Results, result_name.str(), my_data, check_index++);

    FVal = 2.1;
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.Value(PGA, FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM1D(PGA, FVal, Results, result_name.str(), my_data, check_index++);

    FVal = 3.1;
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.Value(PGA, FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM1D(PGA, FVal, Results, result_name.str(), my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(3, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogArrayFloatM)
{
    PGA ="ChanA1Pin";   CHECK(PGA.Valid());
    PGB = "ChanB2Pin";  CHECK(PGB.Valid());
    PGC = "ChanC3Pin";  CHECK(PGC.Valid());
    PGD = "P03+P07+P11+P15";  CHECK(PGC.Valid());
    SetSVS(PGA1, PGA, PGB, PGC, PGD);

    TMResultM TR(TM_FAIL);
    ArrayOfBoolM OFM(4, false);
    IntS1D MID1(4); 	SetSVS(MID1, 10, 20, 30, 40);
    StringS1D PBinArr1(4); 	SetSVS(PBinArr1, PBin1, PBin1, PBin2, PBin2);

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    ArrayOfFloatM FM1(4);	SetSVS(FM1, 30, 40, 50, 60);		// Should pass
    ArrayOfFloatM LLM(4);	SetSVS(LLM, 20, 30, 40, 50);
    ArrayOfFloatM LHM(4);	SetSVS(LHM, 40, 50, 60, 70);
    ArrayOfEnumM<TM_RESULT> Results(4); SetSVS(Results, TM_PASS, TM_PASS, TM_PASS, TM_PASS);

    // ArrayOfFloatM with pins - Pass
    // Enable Results
    stringstream result_name;
    stringstream tmresult_name;
    std::string base_name("Pass1");
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    for (int ii=0; ii<4; ii++) {
	result_name.str(std::string()); // clear the stringstream
	tmresult_name.str(std::string()); // clear the stringstream	
	result_name << base_name << "/" << ii;	
	tmresult_name << result_name.str() << "/PF";
	RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
	bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
	CHECK_EQUAL(true, cresult);
	RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
	bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
	CHECK_EQUAL(true, ctmresult);
    }

    int check_index = 0;
    TR = DLOG.Value(PGA1, FM1, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFM, MID1);
    CheckShmooArrayOfM(PGA1, FM1, Results, base_name, my_data, check_index++);

    SetSVS(FM1, 31.1, 41.2, 51.3, 61.4);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.Value(PGA1, FM1, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFM, MID1);
    CheckShmooArrayOfM(PGA1, FM1, Results, base_name, my_data, check_index++);

    SetSVS(FM1, 32.1, 42.2, 52.3, 62.4);
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.Value(PGA1, FM1, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFM, MID1);
    CheckShmooArrayOfM(PGA1, FM1, Results, base_name, my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(9, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogArrayFloatM1D)
{
    PGA = "ChanA1Pin";
    PGB = "ChanB2Pin";
    PGC = "ChanC3Pin";
    PGD = "P03+P07+P11+P15";  CHECK(PGC.Valid());
    SetSVS(PGA1, PGA, PGB, PGC, PGD);

    TMResultM TR(TM_FAIL);
    IntS1D MID1(4); 	SetSVS(MID1, 10, 20, 30, 40);
    StringS1D PBinArr1(4); 	SetSVS(PBinArr1, PBin1, PBin1, PBin2, PBin2);
    ArrayOfBoolM1D OFD(4);	SetSVS(OFD, BoolM1D(1, false), BoolM1D(2, false), BoolM1D(3, false), BoolM1D(4, false));

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    ArrayOfFloatM1D FD1(4);	SetSVS(FD1, FloatM1D(1, 30), FloatM1D(2, 40), FloatM1D(3, 50), FloatM1D(4, 60));		// Should pass
    ArrayOfFloatM1D LLD(4);	SetSVS(LLD, FloatM1D(1, 20), FloatM1D(2, 30), FloatM1D(3, 40), FloatM1D(4, 50));
    ArrayOfFloatM1D LHD(4);	SetSVS(LHD, FloatM1D(1, 40), FloatM1D(2, 50), FloatM1D(3, 60), FloatM1D(4, 70));
    ArrayOfEnumM1D<TM_RESULT> Results(4);  SetSVS(Results, TMResultM1D(1, TM_PASS), TMResultM1D(2, TM_PASS), TMResultM1D(3, TM_PASS), TMResultM1D(4, TM_PASS));

    // ParametricTest
    // ArrayOfFloatM1D with pins - Pass
    // Enable Results
    stringstream result_name;
    stringstream tmresult_name;
    std::string base_name("Pass1");
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    for (int ii=0; ii<4; ii++) {
	result_name.str(std::string()); // clear the stringstream
	tmresult_name.str(std::string()); // clear the stringstream
	result_name << base_name << "/" << ii;	
	tmresult_name << result_name.str() << "/PF";
	RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
	bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
	CHECK_EQUAL(true, cresult);
	RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
	bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
	CHECK_EQUAL(true, ctmresult);	
    }

    int check_index = 0;
    TR = DLOG.Value(PGA1, FD1, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFD, MID1);
    CheckShmooArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);

    SetSVS(FD1, FloatM1D(1, 31.4), FloatM1D(2, 41.4), FloatM1D(3, 51.4), FloatM1D(4, 61.4));
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.Value(PGA1, FD1, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFD, MID1);
    CheckShmooArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);

    SetSVS(FD1, FloatM1D(1, 32.4), FloatM1D(2, 42.4), FloatM1D(3, 52.4), FloatM1D(4, 62.4));
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.Value(PGA1, FD1, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFD, MID1);
    CheckShmooArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(9, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogFunc)
{
    PGA = "ChanA";  CHECK(PGA.Valid());

    BoolM ORF(false);
    TMResultM TR(TM_PASS);

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    // Enable Results
    int testNum = 10;
    stringstream result_name;
    result_name << "Comment1/0";
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
    CHECK_EQUAL(true, cresult);

    int check_index  = 0;
    DLOG.Functional(PGA, TR, "Comment1", PBin1, ORF, 10);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetEnumM(), TR);

	PinML pins2 = my_data.GetPins(1);
	CHECK_EQUAL(pins2, PGA);
	const char* name = my_data.GetResultName(1);	    
	CHECK_EQUAL(name, result_name.str().c_str());
    }

    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR= TM_FAIL;
    DLOG.Functional(PGA, TR, "Comment1", PBin1, ORF, 10);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetEnumM(), TR);

	PinML pins2 = my_data.GetPins(1);
	CHECK_EQUAL(pins2, PGA);
	const char* name = my_data.GetResultName(1);	    
	CHECK_EQUAL(name, result_name.str().c_str());
    }

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(2, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogLSFloatM)
{
    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    PGA  = "ChanA";   CHECK(PGA.Valid());

    // ParametricTest
    TMResultM TR(TM_FAIL);
    FloatM    FVal(5);

    // FloatM no pins - Pass
    int testNum = 1010;
    LimitStruct limit1010(testNum);
    CHECK(limit1010.Valid());

    // Enable Results
    stringstream result_name;
    stringstream tmresult_name;
    result_name << "Pass1/0";
    tmresult_name << result_name.str() << "/PF";
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
    CHECK_EQUAL(true, cresult);
    RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
    bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
    CHECK_EQUAL(true, ctmresult);

    int check_index = 0;
    TR = DLOG.ValueLS(FVal, limit1010);
    CheckShmooM(UTL_VOID, FVal, TR, result_name.str(), my_data, 1, check_index++);

    FVal = 2.1;
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.ValueLS(FVal, testNum);
    CheckShmooM(UTL_VOID, FVal, TR, result_name.str(), my_data, 1, check_index++);

    FVal = 3.1;
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.ValueLS(FVal, testNum);
    CheckShmooM(UTL_VOID, FVal, TR, result_name.str(), my_data, 1, check_index++);

    int count = my_data.GetResultCount();
    CHECK_EQUAL(3, count);

    // FloatM with pins - Pass
    // Enable Results
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
    CHECK_EQUAL(true, cresult);
    TR = DLOG.ValueLS(PGA, FVal, limit1010);
    CheckShmooM(PGA, FVal, TR, result_name.str(), my_data, 3, check_index++);

    FVal = 2.1;
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.ValueLS(PGA, FVal, testNum);
    CheckShmooM(PGA, FVal, TR, result_name.str(), my_data, 3, check_index++);

    FVal = 3.1;
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.ValueLS(PGA, FVal, testNum);
    CheckShmooM(PGA, FVal, TR, result_name.str(), my_data, 3, check_index++);

    // Different result_name than above so we are in the next slot.
    count = my_data.GetResultCount();
    CHECK_EQUAL(5, count); 
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogLSFloatM1D)
{
    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    PGA = "ChanA4Pin"; CHECK(PGA.Valid());

    // ParametricTest
    TMResultM TR(TM_FAIL);
    FloatM1D  FVal(4, 5);
    FloatM1D  LL(4, 2);
    FloatM1D  LH(4, 8);
    TMResultM1D Results(4, TM_PASS);

    // FloatM1D with pins - Pass
    int testNum = 10010;

    // Enable Results
    stringstream result_name;
    stringstream tmresult_name;        
    result_name << "Pass1/0";
    tmresult_name << result_name.str() << "/PF";
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
    CHECK_EQUAL(true, cresult);
    RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
    bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
    CHECK_EQUAL(true, ctmresult);

    int check_index = 0;
    SetSV(Results, TM_FAIL, TM_PASS, TM_PASS, TM_PASS);
    TR = DLOG.ValueLS(PGA, FVal, testNum);
    CheckShmooM1D(PGA, FVal, Results, result_name.str(), my_data, check_index++);

    FVal = 2.1;
    SetSV(Results, TM_PASS, TM_FAIL, TM_FAIL, TM_FAIL);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.ValueLS(PGA, FVal, testNum);
    CheckShmooM1D(PGA, FVal, Results, result_name.str(), my_data, check_index++);

    FVal = 3.1;
    SetSV(Results, TM_PASS, TM_PASS, TM_FAIL, TM_FAIL);
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.ValueLS(PGA, FVal, testNum);
    CheckShmooM1D(PGA, FVal, Results, result_name.str(), my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(3, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogLSIncFloatM1D)
{
    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    PGB = "ChanB4Pin"; CHECK(PGB.Valid());

    // ParametricTest
    TMResultM TR(TM_FAIL);
    FloatM1D  FVal(4, 5);
    FloatM1D  LL(4, 2);
    FloatM1D  LH(4, 8);
    SetSV(LL, 2, 3, 4, 5);
    SetSV(LH, 4, 5, 6, 7);
    TMResultM1D Results(4, TM_PASS);

    // FloatM1D with pins - Pass
    // IncrementBy TestNumber test: FloatM1D with pins - Pass and Fail
    int testNum = 10050;
    SetSV(        FVal, 3, 4, 5, 6);
    SetSV(SITE_1, FVal, 3, 4, 1, 6);

    // Enable Results
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    int num_pins = PGB.GetNumPins();
    stringstream result_name;
    stringstream tmresult_name;
    std::string base_name("Fail3");
    for (int ii=0; ii<num_pins; ii++) {
	result_name.str(std::string()); // clear the stringstream
	tmresult_name.str(std::string()); // clear the stringstream	
	result_name << base_name << "/" << ii;
	tmresult_name << result_name.str() << "/PF";	
	RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
	bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
	CHECK_EQUAL(true, cresult);
	RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
	bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
	CHECK_EQUAL(true, ctmresult);
    }

    int check_index = 0;
    SetSV(SITE_1, Results, TM_PASS, TM_PASS, TM_FAIL, TM_PASS);
    SetSV(SITE_2, Results, TM_PASS, TM_PASS, TM_PASS, TM_PASS);
    TR = DLOG.ValueLS(PGB, FVal, testNum);
    CheckShmooIncM1D(PGB, FVal, Results, base_name, my_data, check_index++);

    SetSV(        FVal, 3.1, 4.1, 5.1, 6.1);
    SetSV(SITE_1, FVal, 3.1, 4.1, 1.1, 6.1);
    SetSV(SITE_1, Results, TM_PASS, TM_PASS, TM_FAIL, TM_PASS);
    SetSV(SITE_2, Results, TM_PASS, TM_PASS, TM_PASS, TM_PASS);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.ValueLS(PGB, FVal, testNum);
    CheckShmooIncM1D(PGB, FVal, Results, base_name, my_data, check_index++);

    SetSV(        FVal, 3.2, 4.2, 5.2, 6.2);
    SetSV(SITE_1, FVal, 3.1, 4.1, 1.1, 6.1);
    SetSV(SITE_1, Results, TM_PASS, TM_PASS, TM_FAIL, TM_PASS);
    SetSV(SITE_2, Results, TM_PASS, TM_PASS, TM_PASS, TM_PASS);
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.ValueLS(PGB, FVal, testNum);
    CheckShmooIncM1D(PGB, FVal, Results, base_name, my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(9, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogLSArrayFloatM)
{
    PGA = "ChanA1Pin"; CHECK(PGA.Valid());
    PGB = "ChanB2Pin"; CHECK(PGB.Valid());
    PGC = "ChanC3Pin"; CHECK(PGC.Valid());
    PGD = "P03+P07+P11+P15"; CHECK(PGD.Valid());
    SetSVS(PGA1, PGA, PGB, PGC, PGD);

    TMResultM TR(TM_FAIL);

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    // Force Arrays
    ArrayOfBasicVar FM1(4); SetSVS(FM1, FloatM(30), FloatM(40), FloatM(50), FloatM(60));

    // Limit Arrays
    ArrayOfFloatM LLM(4); SetSVS(LLM, 20, 30, 40, 50);
    ArrayOfFloatM LHM(4); SetSVS(LHM, 40, 50, 60, 70);
    ArrayOfEnumM<TM_RESULT> Results(4); SetSVS(Results, TM_PASS, TM_PASS, TM_PASS, TM_PASS);
    int testNum     = 5010; // starting testNum

    // ArrayOfFloatM with pins - Pass
    // Enable Results
    stringstream result_name;
    stringstream tmresult_name;
    std::string base_name("Pass1");
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    for (int ii=0; ii<4; ii++) {
	result_name.str(std::string()); // clear the stringstream
	tmresult_name.str(std::string()); // clear the stringstream	
	result_name << base_name <<"/" << ii;	
	tmresult_name << result_name.str() << "/PF";
	RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
	bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
	CHECK_EQUAL(true, cresult);
	RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
	bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
	CHECK_EQUAL(true, ctmresult);
    }

    int check_index = 0;
    TR = DLOG.ArrayLS(PGA1, FM1, testNum);
    CheckShmooArrayOfM(PGA1, FM1, Results, base_name, my_data, check_index++);

    SetSVS(FM1,  FloatM(31.1),  FloatM(41.2),  FloatM(51.3),  FloatM(61.4));
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.ArrayLS(PGA1, FM1, testNum);
    CheckShmooArrayOfM(PGA1, FM1, Results, base_name, my_data, check_index++);

    SetSVS(FM1,  FloatM(32.1),  FloatM(42.2),  FloatM(52.3),  FloatM(62.4));
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.ArrayLS(PGA1, FM1, testNum);
    CheckShmooArrayOfM(PGA1, FM1, Results, base_name, my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(9, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogLSArrayFloatM1D)
{
    PGA = "ChanA1Pin"; CHECK(PGA.Valid());
    PGB = "ChanB2Pin"; CHECK(PGB.Valid());
    PGC = "ChanC3Pin"; CHECK(PGC.Valid());
    PGD = "P03+P07+P11+P15"; CHECK(PGD.Valid());
    SetSVS(PGA1, PGA, PGB, PGC, PGD);

    TMResultM TR(TM_FAIL);

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    ArrayOfBasicVar FD1(4); SetSVS(FD1, FloatM1D(1, 30), FloatM1D(2, 40), FloatM1D(3, 50), FloatM1D(4, 60));		// Should pass
    ArrayOfFloatM1D LLD(4);	SetSVS(LLD, FloatM1D(1, 20), FloatM1D(2, 30), FloatM1D(3, 40), FloatM1D(4, 50));
    ArrayOfFloatM1D LHD(4);	SetSVS(LHD, FloatM1D(1, 40), FloatM1D(2, 50), FloatM1D(3, 60), FloatM1D(4, 70));
    ArrayOfEnumM1D<TM_RESULT> Results(4);  SetSVS(Results, TMResultM1D(1, TM_PASS), TMResultM1D(2, TM_PASS), TMResultM1D(3, TM_PASS), TMResultM1D(4, TM_PASS));
    int testNum = 5150;

    // ParametricTest
    // ArrayOfFloatM1D with pins - Pass
    // Enable Results
    stringstream result_name;
    stringstream tmresult_name;
    std::string base_name("Pass1");
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    for (int ii=0; ii<4; ii++) {
	result_name.str(std::string()); // clear the stringstream
	tmresult_name.str(std::string()); // clear the stringstream
	result_name << base_name << "/" << ii;	
	tmresult_name << result_name.str() << "/PF";
	RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
	bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
	CHECK_EQUAL(true, cresult);
	RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
	bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
	CHECK_EQUAL(true, ctmresult);	
    }

    int check_index = 0;
    TR = DLOG.ArrayLS(PGA1, FD1, testNum);
    CheckShmooArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);

    SetSVS(FD1, FloatM1D(1, 31.4), FloatM1D(2, 41.4), FloatM1D(3, 51.4), FloatM1D(4, 61.4));
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.ArrayLS(PGA1, FD1, testNum);
    CheckShmooArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);

    SetSVS(FD1, FloatM1D(1, 32.4), FloatM1D(2, 42.4), FloatM1D(3, 52.4), FloatM1D(4, 62.4));
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.ArrayLS(PGA1, FD1, testNum);
    CheckShmooArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(9, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogLSIncArrayFloatM1D)
{
    PGA = "ChanA1Pin"; CHECK(PGA.Valid());
    PGB = "ChanB2Pin"; CHECK(PGB.Valid());
    PGC = "ChanC3Pin"; CHECK(PGC.Valid());
    PGD = "P03+P07+P11+P15"; CHECK(PGD.Valid());
    SetSVS(PGA1, PGA, PGB, PGC, PGD);

    TMResultM TR(TM_FAIL);

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    ArrayOfBasicVar FD1(4); SetSVS(FD1, FloatM1D(1, 30), FloatM1D(2, 40), FloatM1D(3, 50), FloatM1D(4, 60));		// Should pass
    ArrayOfFloatM1D LLD(4);	SetSVS(LLD, FloatM1D(1, 20), FloatM1D(2, 30), FloatM1D(3, 40), FloatM1D(4, 50));
    ArrayOfFloatM1D LHD(4);	SetSVS(LHD, FloatM1D(1, 40), FloatM1D(2, 50), FloatM1D(3, 60), FloatM1D(4, 70));
    ArrayOfEnumM1D<TM_RESULT> Results(4);  SetSVS(Results, TMResultM1D(1, TM_PASS), TMResultM1D(2, TM_PASS), TMResultM1D(3, TM_PASS), TMResultM1D(4, TM_PASS));

    // ParametricTest
    // ArrayOfFloatM1D with pins - Pass
    // Enable Results
    stringstream result_name;
    stringstream tmresult_name;
    std::string base_name("Pass1");
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    for (int ii=0; ii<10; ii++) {
	result_name.str(std::string()); // clear the stringstream
	tmresult_name.str(std::string()); // clear the stringstream
	result_name << base_name << "/" << ii;	
	tmresult_name << result_name.str() << "/PF";
	RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
	bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
	CHECK_EQUAL(true, cresult);
	RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
	bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
	CHECK_EQUAL(true, ctmresult);	
    }

    int check_index = 0;
    int testNum = 5210; // reset testNum to starting number
    TR = DLOG.ArrayLS(PGA1, FD1, testNum);
    CheckShmooIncArrayOfM1D(PGA1, FD1, Results, base_name,my_data, check_index++);

    SetSVS(FD1, FloatM1D(1, 31.4), FloatM1D(2, 41.4), FloatM1D(3, 51.4), FloatM1D(4, 61.4));
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.ArrayLS(PGA1, FD1, testNum);
    CheckShmooIncArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);

    SetSVS(FD1, FloatM1D(1, 32.4), FloatM1D(2, 42.4), FloatM1D(3, 52.4), FloatM1D(4, 62.4));
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.ArrayLS(PGA1, FD1, testNum);
    CheckShmooIncArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(21, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogFuncLS)
{
    TMResultM TR(TM_PASS), TRes;

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    // Enable Results
    int testNum = 4020;
    stringstream result_name;
    result_name << "Comment2/0";
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
    CHECK_EQUAL(true, cresult);

    TRes = DLOG.FunctionalLS(TR, testNum);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetEnumM(), TR);
    }
    {
	PinML pins2 = my_data.GetPins(1);
	CHECK_EQUAL(pins2, UTL_VOID);
	const char* name = my_data.GetResultName(1);	    
	CHECK_EQUAL(name, result_name.str().c_str());
    }

    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR= TM_FAIL;
    TRes = DLOG.FunctionalLS(TR, testNum);
    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
	// my_data.GetValue(result, x, y, z, pin_index);
	BasicVar val2 = my_data.GetValue(1, 0, 0, 0, pin_index);
	CHECK_EQUAL(val2.GetEnumM(), TR);
    }
    {
	PinML pins2 = my_data.GetPins(1);
	CHECK_EQUAL(pins2, UTL_VOID);
	const char* name = my_data.GetResultName(1);	    
	CHECK_EQUAL(name, result_name.str().c_str());
    }

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(2, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogUnsignedM)
{
    PGA = "ChanA";  CHECK(PGA.Valid());
    // ParametricTest
    TMResultM TR(TM_FAIL);
    BoolM ORFail(false);

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    UnsignedM FVal(5);
    UnsignedM LL(2);
    UnsignedM LH(8);
	
    // UnsignedM no pins - Pass
    // Enable Results
    stringstream result_name, tmresult_name;
    result_name << "Pass1/0";
    tmresult_name << result_name.str() << "/PF";
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
    CHECK_EQUAL(true, cresult);
    RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
    bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
    CHECK_EQUAL(true, ctmresult);

    int check_index = 0; // count to see which call to checkDlogM has issues.
    TR = DLOG.Value(FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM(UTL_VOID, FVal, TR, result_name.str(), my_data, 1, check_index++);

    FVal = 2;
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.Value(FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM(UTL_VOID, FVal, TR, result_name.str(), my_data, 1, check_index++);

    FVal = 3;
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.Value(FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM(UTL_VOID, FVal, TR, result_name.str(), my_data, 1, check_index++);

    int count = my_data.GetResultCount();
    CHECK_EQUAL(3, count);

    // UnsignedM with pins - Pass
    // Enable Results
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
    CHECK_EQUAL(true, cresult);
    TR = DLOG.Value(PGA, FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM(PGA, FVal, TR, result_name.str(), my_data, 3, check_index++);

    FVal = 2;
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.Value(PGA, FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM(PGA, FVal, TR, result_name.str(), my_data, 3, check_index++);

    FVal = 3;
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.Value(PGA, FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM(PGA, FVal, TR, result_name.str(), my_data, 3, check_index++);

    // Different result_name than above so we are in the next slot.
    count = my_data.GetResultCount();
    CHECK_EQUAL(5, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogUnsignedM1D)
{
    PinML PGA = "ChanA4Pin";  CHECK(PGA.Valid());

    TMResultM TR(TM_FAIL);
    BoolM1D ORFail(4, false);

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    UnsignedM1D FVal(4, 5);
    UnsignedM1D LL(4, 2);
    UnsignedM1D LH(4, 8);
    TMResultM1D Results(4, TM_PASS);

    // UnsignedM1D with pins - Pass
    // Enable Results
    stringstream result_name, tmresult_name;
    result_name << "Pass1/0";
    tmresult_name << "Pass1/0/PF";
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
    CHECK_EQUAL(true, cresult);
    RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
    bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
    CHECK_EQUAL(true, ctmresult);   

     int check_index = 0;
    TR = DLOG.Value(PGA, FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM1D(PGA, FVal, Results, result_name.str(), my_data, check_index++);

    FVal = 2;
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.Value(PGA, FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM1D(PGA, FVal, Results, result_name.str(), my_data, check_index++);

    FVal = 3;
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.Value(PGA, FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM1D(PGA, FVal, Results, result_name.str(), my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(3, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogArrayUnsignedM)
{
    PGA ="ChanA1Pin";   CHECK(PGA.Valid());
    PGB = "ChanB2Pin";  CHECK(PGB.Valid());
    PGC = "ChanC3Pin";  CHECK(PGC.Valid());
    PGD = "P03+P07+P11+P15";  CHECK(PGC.Valid());
    SetSVS(PGA1, PGA, PGB, PGC, PGD);

    TMResultM TR(TM_FAIL);
    ArrayOfBoolM OFM(4, false);
    IntS1D MID1(4); 	SetSVS(MID1, 10, 20, 30, 40);
    StringS1D PBinArr1(4); 	SetSVS(PBinArr1, PBin1, PBin1, PBin2, PBin2);

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    ArrayOfUnsignedM FM1(4);	SetSVS(FM1, 30, 40, 50, 60);		// Should pass
    ArrayOfUnsignedM LLM(4);	SetSVS(LLM, 20, 30, 40, 50);
    ArrayOfUnsignedM LHM(4);	SetSVS(LHM, 40, 50, 60, 70);
    ArrayOfEnumM<TM_RESULT> Results(4); SetSVS(Results, TM_PASS, TM_PASS, TM_PASS, TM_PASS);

    // ArrayOfUnsignedM with pins - Pass
    // Enable Results
    stringstream result_name;
    stringstream tmresult_name;
    std::string base_name("Pass1");
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    for (int ii=0; ii<4; ii++) {
	result_name.str(std::string()); // clear the stringstream
	tmresult_name.str(std::string()); // clear the stringstream	
	result_name << base_name << "/" << ii;	
	tmresult_name << result_name.str() << "/PF";
	RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
	bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
	CHECK_EQUAL(true, cresult);
	RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
	bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
	CHECK_EQUAL(true, ctmresult);
    }

    int check_index = 0;    
    TR = DLOG.Value(PGA1, FM1, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFM, MID1);
    CheckShmooArrayOfM(PGA1, FM1, Results, base_name, my_data, check_index++);

    SetSVS(FM1, 31, 41, 51, 61);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.Value(PGA1, FM1, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFM, MID1);
    CheckShmooArrayOfM(PGA1, FM1, Results, base_name, my_data, check_index++);

    SetSVS(FM1, 32, 42, 52, 62);
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.Value(PGA1, FM1, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFM, MID1);
    CheckShmooArrayOfM(PGA1, FM1, Results, base_name, my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(9, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogArrayUnsignedM1D)
{
    PGA = "ChanA1Pin";
    PGB = "ChanB2Pin";
    PGC = "ChanC3Pin";
    PGD = "P03+P07+P11+P15";  CHECK(PGC.Valid());
    SetSVS(PGA1, PGA, PGB, PGC, PGD);

    TMResultM TR(TM_FAIL);
    IntS1D MID1(4); 	SetSVS(MID1, 10, 20, 30, 40);
    StringS1D PBinArr1(4); 	SetSVS(PBinArr1, PBin1, PBin1, PBin2, PBin2);
    ArrayOfBoolM1D OFD(4);	SetSVS(OFD, BoolM1D(1, false), BoolM1D(2, false), BoolM1D(3, false), BoolM1D(4, false));

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    ArrayOfUnsignedM1D FD1(4);	SetSVS(FD1, UnsignedM1D(1, 30), UnsignedM1D(2, 40), UnsignedM1D(3, 50), UnsignedM1D(4, 60));		// Should pass
    ArrayOfUnsignedM1D LLD(4);	SetSVS(LLD, UnsignedM1D(1, 20), UnsignedM1D(2, 30), UnsignedM1D(3, 40), UnsignedM1D(4, 50));
    ArrayOfUnsignedM1D LHD(4);	SetSVS(LHD, UnsignedM1D(1, 40), UnsignedM1D(2, 50), UnsignedM1D(3, 60), UnsignedM1D(4, 70));
    ArrayOfEnumM1D<TM_RESULT> Results(4);  SetSVS(Results, TMResultM1D(1, TM_PASS), TMResultM1D(2, TM_PASS), TMResultM1D(3, TM_PASS), TMResultM1D(4, TM_PASS));
 
  // ParametricTest
    // ArrayOfUnsignedM1D with pins - Pass
    // Enable Results
    stringstream result_name;
    stringstream tmresult_name;
    std::string base_name("Pass1");
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    for (int ii=0; ii<4; ii++) {
	result_name.str(std::string()); // clear the stringstream
	tmresult_name.str(std::string()); // clear the stringstream
	result_name << base_name << "/" << ii;	
	tmresult_name << result_name.str() << "/PF";
	RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
	bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
	CHECK_EQUAL(true, cresult);
	RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
	bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
	CHECK_EQUAL(true, ctmresult);	
    }

    int check_index = 0;
    TR = DLOG.Value(PGA1, FD1, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFD, MID1);
    CheckShmooArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);

    SetSVS(FD1, UnsignedM1D(1, 31), UnsignedM1D(2, 41), UnsignedM1D(3, 51), UnsignedM1D(4, 61));
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.Value(PGA1, FD1, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFD, MID1);
    CheckShmooArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);

    SetSVS(FD1, UnsignedM1D(1, 32), UnsignedM1D(2, 42), UnsignedM1D(3, 52), UnsignedM1D(4, 62));
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.Value(PGA1, FD1, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFD, MID1);
    CheckShmooArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(9, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogLSUnsignedM)
{
    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    PGA  = "ChanA";   CHECK(PGA.Valid());

    // ParametricTest
    TMResultM TR(TM_FAIL);
    UnsignedM    FVal(5);

    // UnsignedM no pins - Pass
    int testNum = 1010;
    LimitStruct limit1010(testNum);
    CHECK(limit1010.Valid());

    // Enable Results
    stringstream result_name;
    stringstream tmresult_name;
    result_name << "Pass1/0";
    tmresult_name << result_name.str() << "/PF";
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
    CHECK_EQUAL(true, cresult);
    RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
    bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
    CHECK_EQUAL(true, ctmresult);

    int check_index = 0;
    TR = DLOG.ValueLS(FVal, limit1010);
    CheckShmooM(UTL_VOID, FVal, TR, result_name.str(), my_data, 1, check_index++);

    FVal = 2;
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.ValueLS(FVal, testNum);
    CheckShmooM(UTL_VOID, FVal, TR, result_name.str(), my_data, 1, check_index++);

    FVal = 3;
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.ValueLS(FVal, testNum);
    CheckShmooM(UTL_VOID, FVal, TR, result_name.str(), my_data, 1, check_index++);

    int count = my_data.GetResultCount();
    CHECK_EQUAL(3, count);

    // UnsignedM with pins - Pass
    // Enable Results
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
    CHECK_EQUAL(true, cresult);
    TR = DLOG.ValueLS(PGA, FVal, limit1010);
    CheckShmooM(PGA, FVal, TR, result_name.str(), my_data, 3, check_index++);

    FVal = 2;
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.ValueLS(PGA, FVal, testNum);
    CheckShmooM(PGA, FVal, TR, result_name.str(), my_data, 3, check_index++);

    FVal = 3;
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.ValueLS(PGA, FVal, testNum);
    CheckShmooM(PGA, FVal, TR, result_name.str(), my_data, 3, check_index++);

    // Different result_name than above so we are in the next slot.
    count = my_data.GetResultCount();
    CHECK_EQUAL(5, count); 
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogLSUnsignedM1D)
{
    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    PGA = "ChanA4Pin"; CHECK(PGA.Valid());

    // ParametricTest
    TMResultM TR(TM_FAIL);
    UnsignedM1D  FVal(4, 5);
    UnsignedM1D  LL(4, 2);
    UnsignedM1D  LH(4, 8);
    TMResultM1D Results(4, TM_PASS);

    // UnsignedM1D with pins - Pass
    int testNum = 10010;

    // Enable Results
    // Enable Results
    stringstream result_name;
    stringstream tmresult_name;        
    result_name << "Pass1/0";
    tmresult_name << result_name.str() << "/PF";
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
    CHECK_EQUAL(true, cresult);
    RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
    bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
    CHECK_EQUAL(true, ctmresult);


    int check_index = 0;
    SetSV(Results, TM_FAIL, TM_PASS, TM_PASS, TM_PASS);
    TR = DLOG.ValueLS(PGA, FVal, testNum);
    CheckShmooM1D(PGA, FVal, Results, result_name.str(), my_data, check_index++);

    FVal = 2;
    SetSV(Results, TM_PASS, TM_FAIL, TM_FAIL, TM_FAIL);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.ValueLS(PGA, FVal, testNum);
    CheckShmooM1D(PGA, FVal, Results, result_name.str(), my_data, check_index++);

    FVal = 3;
    SetSV(Results, TM_PASS, TM_PASS, TM_FAIL, TM_FAIL);
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.ValueLS(PGA, FVal, testNum);
    CheckShmooM1D(PGA, FVal, Results, result_name.str(), my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(3, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogLSIncUnsignedM1D)
{
    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    PGB = "ChanB4Pin"; CHECK(PGB.Valid());

    // ParametricTest
    TMResultM TR(TM_FAIL);
    UnsignedM1D  FVal(4, 5);
    UnsignedM1D  LL(4, 2);
    UnsignedM1D  LH(4, 8);
    SetSV(LL, 2, 3, 4, 5);
    SetSV(LH, 4, 5, 6, 7);
    TMResultM1D Results(4, TM_PASS);

    // UnsignedM1D with pins - Pass
    // IncrementBy TestNumber test: UnsignedM1D with pins - Pass and Fail
    int testNum = 10050;
    SetSV(        FVal, 3, 4, 5, 6);
    SetSV(SITE_1, FVal, 3, 4, 1, 6);

    // Enable Results
    int num_pins = PGB.GetNumPins();
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    stringstream result_name;
    stringstream tmresult_name;
    std::string base_name("Fail3");
    for (int ii=0; ii<num_pins; ii++) {
	result_name.str(std::string()); // clear the stringstream
	tmresult_name.str(std::string()); // clear the stringstream	
	result_name << base_name << "/" << ii;
	tmresult_name << result_name.str() << "/PF";	
	RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
	bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
	CHECK_EQUAL(true, cresult);
	RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
	bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
	CHECK_EQUAL(true, ctmresult);
    }

    int check_index = 0;
    SetSV(SITE_1, Results, TM_PASS, TM_PASS, TM_FAIL, TM_PASS);
    SetSV(SITE_2, Results, TM_PASS, TM_PASS, TM_PASS, TM_PASS);
    TR = DLOG.ValueLS(PGB, FVal, testNum);
    CheckShmooIncM1D(PGB, FVal, Results, base_name, my_data, check_index++);

    SetSV(        FVal, 4, 5, 6, 7);
    SetSV(SITE_1, FVal, 4, 5, 2, 7);
    SetSV(SITE_1, Results, TM_PASS, TM_PASS, TM_FAIL, TM_PASS);
    SetSV(SITE_2, Results, TM_PASS, TM_PASS, TM_PASS, TM_PASS);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.ValueLS(PGB, FVal, testNum);
    CheckShmooIncM1D(PGB, FVal, Results, base_name, my_data, check_index++);

    SetSV(        FVal, 5, 6, 7, 8);
    SetSV(SITE_1, FVal, 5, 6, 2, 8);
    SetSV(SITE_1, Results, TM_FAIL, TM_FAIL, TM_FAIL, TM_FAIL);
    SetSV(SITE_2, Results, TM_FAIL, TM_FAIL, TM_FAIL, TM_FAIL);
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.ValueLS(PGB, FVal, testNum);
    CheckShmooIncM1D(PGB, FVal, Results, base_name, my_data, check_index++);

   // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(9, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogLSArrayUnsignedM)
{
    PGA = "ChanA1Pin"; CHECK(PGA.Valid());
    PGB = "ChanB2Pin"; CHECK(PGB.Valid());
    PGC = "ChanC3Pin"; CHECK(PGC.Valid());
    PGD = "P03+P07+P11+P15"; CHECK(PGD.Valid());
    SetSVS(PGA1, PGA, PGB, PGC, PGD);

    TMResultM TR(TM_FAIL);

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    // Force Arrays
    ArrayOfBasicVar FM1(4); SetSVS(FM1, UnsignedM(30), UnsignedM(40), UnsignedM(50), UnsignedM(60));

    // Limit Arrays
    ArrayOfUnsignedM LLM(4); SetSVS(LLM, 20, 30, 40, 50);
    ArrayOfUnsignedM LHM(4); SetSVS(LHM, 40, 50, 60, 70);
    ArrayOfEnumM<TM_RESULT> Results(4); SetSVS(Results, TM_PASS, TM_PASS, TM_PASS, TM_PASS);
    int testNum     = 5010; // starting testNum

    // ArrayOfUnsignedM with pins - Pass
    // Enable Results
    stringstream result_name;
    stringstream tmresult_name;
    std::string base_name("Pass1");
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    for (int ii=0; ii<4; ii++) {
	result_name.str(std::string()); // clear the stringstream
	tmresult_name.str(std::string()); // clear the stringstream	
	result_name << base_name <<"/" << ii;	
	tmresult_name << result_name.str() << "/PF";
	RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
	bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
	CHECK_EQUAL(true, cresult);
	RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
	bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
	CHECK_EQUAL(true, ctmresult);
    }

    int check_index = 0;
    TR = DLOG.ArrayLS(PGA1, FM1, testNum);
    CheckShmooArrayOfM(PGA1, FM1, Results, base_name, my_data, check_index++);

    SetSVS(FM1,  UnsignedM(31),  UnsignedM(41),  UnsignedM(51),  UnsignedM(61));
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.ArrayLS(PGA1, FM1, testNum);
    CheckShmooArrayOfM(PGA1, FM1, Results, base_name, my_data, check_index++);

    SetSVS(FM1,  UnsignedM(32),  UnsignedM(42),  UnsignedM(52),  UnsignedM(62));
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.ArrayLS(PGA1, FM1, testNum);
    CheckShmooArrayOfM(PGA1, FM1, Results, base_name, my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(9, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogLSArrayUnsignedM1D)
{
    PGA = "ChanA1Pin"; CHECK(PGA.Valid());
    PGB = "ChanB2Pin"; CHECK(PGB.Valid());
    PGC = "ChanC3Pin"; CHECK(PGC.Valid());
    PGD = "P03+P07+P11+P15"; CHECK(PGD.Valid());
    SetSVS(PGA1, PGA, PGB, PGC, PGD);

    TMResultM TR(TM_FAIL);

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    ArrayOfBasicVar FD1(4); SetSVS(FD1, UnsignedM1D(1, 30), UnsignedM1D(2, 40), UnsignedM1D(3, 50), UnsignedM1D(4, 60));		// Should pass
    ArrayOfUnsignedM1D LLD(4);	SetSVS(LLD, UnsignedM1D(1, 20), UnsignedM1D(2, 30), UnsignedM1D(3, 40), UnsignedM1D(4, 50));
    ArrayOfUnsignedM1D LHD(4);	SetSVS(LHD, UnsignedM1D(1, 40), UnsignedM1D(2, 50), UnsignedM1D(3, 60), UnsignedM1D(4, 70));
    ArrayOfEnumM1D<TM_RESULT> Results(4);  SetSVS(Results, TMResultM1D(1, TM_PASS), TMResultM1D(2, TM_PASS), TMResultM1D(3, TM_PASS), TMResultM1D(4, TM_PASS));
    int testNum = 5150;
  
    // ParametricTest
    // ArrayOfUnsignedM1D with pins - Pass
    // Enable Results
    stringstream result_name;
    stringstream tmresult_name;
    std::string base_name("Pass1");
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    for (int ii=0; ii<4; ii++) {
	result_name.str(std::string()); // clear the stringstream
	tmresult_name.str(std::string()); // clear the stringstream
	result_name << base_name << "/" << ii;	
	tmresult_name << result_name.str() << "/PF";
	RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
	bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
	CHECK_EQUAL(true, cresult);
	RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
	bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
	CHECK_EQUAL(true, ctmresult);	
    }

    int check_index = 0;
    TR = DLOG.ArrayLS(PGA1, FD1, testNum);
    CheckShmooArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);

    SetSVS(FD1, UnsignedM1D(1, 31), UnsignedM1D(2, 41), UnsignedM1D(3, 51), UnsignedM1D(4, 61));
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.ArrayLS(PGA1, FD1, testNum);
    CheckShmooArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);

    SetSVS(FD1, UnsignedM1D(1, 32), UnsignedM1D(2, 42), UnsignedM1D(3, 52), UnsignedM1D(4, 62));
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.ArrayLS(PGA1, FD1, testNum);
    CheckShmooArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(9, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogLSIncArrayUnsignedM1D)
{
    PGA = "ChanA1Pin"; CHECK(PGA.Valid());
    PGB = "ChanB2Pin"; CHECK(PGB.Valid());
    PGC = "ChanC3Pin"; CHECK(PGC.Valid());
    PGD = "P03+P07+P11+P15"; CHECK(PGD.Valid());
    SetSVS(PGA1, PGA, PGB, PGC, PGD);

    TMResultM TR(TM_FAIL);

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    ArrayOfBasicVar FD1(4); SetSVS(FD1, UnsignedM1D(1, 30), UnsignedM1D(2, 40),UnsignedM1D(3, 50), UnsignedM1D(4, 60));		// Should pass
    ArrayOfUnsignedM1D LLD(4);	SetSVS(LLD, UnsignedM1D(1, 20), UnsignedM1D(2, 30), UnsignedM1D(3, 40), UnsignedM1D(4, 50));
    ArrayOfUnsignedM1D LHD(4);	SetSVS(LHD, UnsignedM1D(1, 40), UnsignedM1D(2, 50), UnsignedM1D(3, 60), UnsignedM1D(4, 70));
    ArrayOfEnumM1D<TM_RESULT> Results(4);  SetSVS(Results, TMResultM1D(1, TM_PASS), TMResultM1D(2, TM_PASS), TMResultM1D(3, TM_PASS), TMResultM1D(4, TM_PASS));

    // ParametricTest
    // ArrayOfUnsignedM1D with pins - Pass
    // Enable Results
    stringstream result_name;
    stringstream tmresult_name;
    std::string base_name("Pass1");
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    for (int ii=0; ii<10; ii++) {
	result_name.str(std::string()); // clear the stringstream
	tmresult_name.str(std::string()); // clear the stringstream
	result_name << base_name << "/" << ii;	
	tmresult_name << result_name.str() << "/PF";
	RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
	bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
	CHECK_EQUAL(true, cresult);
	RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
	bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
	CHECK_EQUAL(true, ctmresult);	
    }

    int check_index = 0;
    int testNum = 5210; // reset testNum to starting number
    TR = DLOG.ArrayLS(PGA1, FD1, testNum);
    CheckShmooIncArrayOfM1D(PGA1, FD1, Results, base_name,my_data, check_index++);

    SetSVS(FD1, UnsignedM1D(1, 31.4), UnsignedM1D(2, 41.4), UnsignedM1D(3, 51.4), UnsignedM1D(4, 61.4));
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.ArrayLS(PGA1, FD1, testNum);
    CheckShmooIncArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);

    SetSVS(FD1, UnsignedM1D(1, 32.4), UnsignedM1D(2, 42.4), UnsignedM1D(3, 52.4), UnsignedM1D(4, 62.4));
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.ArrayLS(PGA1, FD1, testNum);
    CheckShmooIncArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(21, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogIntM)
{
    PGA = "ChanA";  CHECK(PGA.Valid());
    // ParametricTest
    TMResultM TR(TM_FAIL);
    BoolM ORFail(false);

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    IntM FVal(5);
    IntM LL(2);
    IntM LH(8);
	
    // IntM no pins - Pass
    // Enable Results
    stringstream result_name, tmresult_name;
    result_name << "Pass1/0";
    tmresult_name << result_name.str() << "/PF";
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
    CHECK_EQUAL(true, cresult);
    RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
    bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
    CHECK_EQUAL(true, ctmresult);

    int check_index = 0; // count to see which call to checkDlogM has issues.
    TR = DLOG.Value(FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM(UTL_VOID, FVal, TR, result_name.str(), my_data, 1, check_index++);

    FVal = 2;
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.Value(FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM(UTL_VOID, FVal, TR, result_name.str(), my_data, 1, check_index++);

    FVal = 3;
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.Value(FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM(UTL_VOID, FVal, TR, result_name.str(), my_data, 1, check_index++);

    int count = my_data.GetResultCount();
    CHECK_EQUAL(3, count);

    // IntM with pins - Pass
    // Enable Results
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
    CHECK_EQUAL(true, cresult);
    TR = DLOG.Value(PGA, FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM(PGA, FVal, TR, result_name.str(), my_data, 3, check_index++);

    FVal = 2;
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.Value(PGA, FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM(PGA, FVal, TR, result_name.str(), my_data, 3, check_index++);

    FVal = 3;
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.Value(PGA, FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM(PGA, FVal, TR, result_name.str(), my_data, 3, check_index++);

    // Different result_name than above so we are in the next slot.
    count = my_data.GetResultCount();
    CHECK_EQUAL(5, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogIntM1D)
{
    PinML PGA = "ChanA4Pin";  CHECK(PGA.Valid());

    TMResultM TR(TM_FAIL);
    BoolM1D ORFail(4, false);

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    IntM1D FVal(4, 5);
    IntM1D LL(4, 2);
    IntM1D LH(4, 8);
    TMResultM1D Results(4, TM_PASS);

    // IntM1D with pins - Pass
    // Enable Results
    stringstream result_name, tmresult_name;
    result_name << "Pass1/0";
    tmresult_name << "Pass1/0/PF";
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
    CHECK_EQUAL(true, cresult);
    RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
    bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
    CHECK_EQUAL(true, ctmresult);   
    
    int check_index = 0;
    TR = DLOG.Value(PGA, FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM1D(PGA, FVal, Results, result_name.str(), my_data, check_index++);

    FVal = 2;
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.Value(PGA, FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM1D(PGA, FVal, Results, result_name.str(), my_data, check_index++);

    FVal = 3;
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.Value(PGA, FVal, LL, LH, "V", "Pass1", PBin1, ORFail, 10);
    CheckShmooM1D(PGA, FVal, Results, result_name.str(), my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(3, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogArrayIntM)
{
    PGA ="ChanA1Pin";   CHECK(PGA.Valid());
    PGB = "ChanB2Pin";  CHECK(PGB.Valid());
    PGC = "ChanC3Pin";  CHECK(PGC.Valid());
    PGD = "P03+P07+P11+P15";  CHECK(PGC.Valid());
    SetSVS(PGA1, PGA, PGB, PGC, PGD);

    TMResultM TR(TM_FAIL);
    ArrayOfBoolM OFM(4, false);
    IntS1D MID1(4); 	SetSVS(MID1, 10, 20, 30, 40);
    StringS1D PBinArr1(4); 	SetSVS(PBinArr1, PBin1, PBin1, PBin2, PBin2);

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    ArrayOfIntM FM1(4);	SetSVS(FM1, 30, 40, 50, 60);		// Should pass
    ArrayOfIntM LLM(4);	SetSVS(LLM, 20, 30, 40, 50);
    ArrayOfIntM LHM(4);	SetSVS(LHM, 40, 50, 60, 70);
    ArrayOfEnumM<TM_RESULT> Results(4); SetSVS(Results, TM_PASS, TM_PASS, TM_PASS, TM_PASS);

    // ArrayOfIntM with pins - Pass
    // Enable Results
    stringstream result_name;
    stringstream tmresult_name;
    std::string base_name("Pass1");
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    for (int ii=0; ii<4; ii++) {
	result_name.str(std::string()); // clear the stringstream
	tmresult_name.str(std::string()); // clear the stringstream	
	result_name << base_name << "/" << ii;	
	tmresult_name << result_name.str() << "/PF";
	RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
	bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
	CHECK_EQUAL(true, cresult);
	RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
	bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
	CHECK_EQUAL(true, ctmresult);
    }

    int check_index = 0;
    TR = DLOG.Value(PGA1, FM1, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFM, MID1);
    CheckShmooArrayOfM(PGA1, FM1, Results, base_name, my_data, check_index++);

    SetSVS(FM1, 31, 41, 51, 61);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.Value(PGA1, FM1, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFM, MID1);
    CheckShmooArrayOfM(PGA1, FM1, Results, base_name, my_data, check_index++);

    SetSVS(FM1, 32, 42, 52, 62);
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.Value(PGA1, FM1, LLM, LHM, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFM, MID1);
    CheckShmooArrayOfM(PGA1, FM1, Results, base_name, my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(9, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogArrayIntM1D)
{
    PGA = "ChanA1Pin";
    PGB = "ChanB2Pin";
    PGC = "ChanC3Pin";
    PGD = "P03+P07+P11+P15";  CHECK(PGC.Valid());
    SetSVS(PGA1, PGA, PGB, PGC, PGD);

    TMResultM TR(TM_FAIL);
    IntS1D MID1(4); 	SetSVS(MID1, 10, 20, 30, 40);
    StringS1D PBinArr1(4); 	SetSVS(PBinArr1, PBin1, PBin1, PBin2, PBin2);
    ArrayOfBoolM1D OFD(4);	SetSVS(OFD, BoolM1D(1, false), BoolM1D(2, false), BoolM1D(3, false), BoolM1D(4, false));

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    ArrayOfIntM1D FD1(4);	SetSVS(FD1, IntM1D(1, 30), IntM1D(2, 40), IntM1D(3, 50), IntM1D(4, 60));		// Should pass
    ArrayOfIntM1D LLD(4);	SetSVS(LLD, IntM1D(1, 20), IntM1D(2, 30), IntM1D(3, 40), IntM1D(4, 50));
    ArrayOfIntM1D LHD(4);	SetSVS(LHD, IntM1D(1, 40), IntM1D(2, 50), IntM1D(3, 60), IntM1D(4, 70));
    ArrayOfEnumM1D<TM_RESULT> Results(4);  SetSVS(Results, TMResultM1D(1, TM_PASS), TMResultM1D(2, TM_PASS), TMResultM1D(3, TM_PASS), TMResultM1D(4, TM_PASS));

    // ParametricTest
    // ArrayOfIntM1D with pins - Pass
    // Enable Results
    stringstream result_name;
    stringstream tmresult_name;
    std::string base_name("Pass1");
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    for (int ii=0; ii<4; ii++) {
	result_name.str(std::string()); // clear the stringstream
	tmresult_name.str(std::string()); // clear the stringstream
	result_name << base_name << "/" << ii;	
	tmresult_name << result_name.str() << "/PF";
	RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
	bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
	CHECK_EQUAL(true, cresult);
	RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
	bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
	CHECK_EQUAL(true, ctmresult);	
    }

    int check_index = 0;
    TR = DLOG.Value(PGA1, FD1, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFD, MID1);
    CheckShmooArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);

    SetSVS(FD1, IntM1D(1, 31), IntM1D(2, 41), IntM1D(3, 51), IntM1D(4, 61));
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.Value(PGA1, FD1, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFD, MID1);
    CheckShmooArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);

    SetSVS(FD1, IntM1D(1, 32), IntM1D(2, 42), IntM1D(3, 52), IntM1D(4, 62));
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.Value(PGA1, FD1, LLD, LHD, StringS1D(4, "V"), StringS1D(4, "Pass1"), PBinArr1, OFD, MID1);
    CheckShmooArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(9, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogLSIntM)
{
    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    PGA  = "ChanA";   CHECK(PGA.Valid());

    // ParametricTest
    TMResultM TR(TM_FAIL);
    IntM    FVal(5);

    // IntM no pins - Pass
    int testNum = 1010;
    LimitStruct limit1010(testNum);
    CHECK(limit1010.Valid());

    // Enable Results
    stringstream result_name;
    stringstream tmresult_name;
    result_name << "Pass1/0";
    tmresult_name << result_name.str() << "/PF";
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
    CHECK_EQUAL(true, cresult);
    RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
    bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
    CHECK_EQUAL(true, ctmresult);

    int check_index = 0;
    TR = DLOG.ValueLS(FVal, limit1010);
    CheckShmooM(UTL_VOID, FVal, TR, result_name.str(), my_data, 1, check_index++);

    FVal = 2;
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.ValueLS(FVal, testNum);
    CheckShmooM(UTL_VOID, FVal, TR, result_name.str(), my_data, 1, check_index++);

    FVal = 3;
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.ValueLS(FVal, testNum);
    CheckShmooM(UTL_VOID, FVal, TR, result_name.str(), my_data, 1, check_index++);

    int count = my_data.GetResultCount();
    CHECK_EQUAL(3, count);

    // IntM with pins - Pass
    // Enable Results
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
    CHECK_EQUAL(true, cresult);
    TR = DLOG.ValueLS(PGA, FVal, limit1010);
    CheckShmooM(PGA, FVal, TR, result_name.str(), my_data, 3, check_index++);

    FVal = 2;
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.ValueLS(PGA, FVal, testNum);
    CheckShmooM(PGA, FVal, TR, result_name.str(), my_data, 3, check_index++);

    FVal = 3;
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.ValueLS(PGA, FVal, testNum);
    CheckShmooM(PGA, FVal, TR, result_name.str(), my_data, 3, check_index++);

    // Different result_name than above so we are in the next slot.
    count = my_data.GetResultCount();
    CHECK_EQUAL(5, count); 
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogLSIntM1D)
{
    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    PGA = "ChanA4Pin"; CHECK(PGA.Valid());

    // ParametricTest
    TMResultM TR(TM_FAIL);
    IntM1D  FVal(4, 5);
    IntM1D  LL(4, 2);
    IntM1D  LH(4, 8);
    TMResultM1D Results(4, TM_PASS);

    // IntM1D with pins - Pass
    int testNum = 10010;

    // Enable Results
    stringstream result_name;
    stringstream tmresult_name;        
    result_name << "Pass1/0";
    tmresult_name << result_name.str() << "/PF";
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
    bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
    CHECK_EQUAL(true, cresult);
    RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
    bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
    CHECK_EQUAL(true, ctmresult);

    int check_index = 0;
    SetSV(Results, TM_FAIL, TM_PASS, TM_PASS, TM_PASS);
    TR = DLOG.ValueLS(PGA, FVal, testNum);
    CheckShmooM1D(PGA, FVal, Results, result_name.str(), my_data, check_index++);

    FVal = 2;
    SetSV(Results, TM_PASS, TM_FAIL, TM_FAIL, TM_FAIL);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.ValueLS(PGA, FVal, testNum);
    CheckShmooM1D(PGA, FVal, Results, result_name.str(), my_data, check_index++);

    FVal = 3;
    SetSV(Results, TM_PASS, TM_PASS, TM_FAIL, TM_FAIL);
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.ValueLS(PGA, FVal, testNum);
    CheckShmooM1D(PGA, FVal, Results, result_name.str(), my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(3, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogLSIncIntM1D)
{
    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    PGB = "ChanB4Pin"; CHECK(PGB.Valid());

    // ParametricTest
    TMResultM TR(TM_FAIL);
    IntM1D  FVal(4, 5);
    IntM1D  LL(4, 2);
    IntM1D  LH(4, 8);
    SetSV(LL, 2, 3, 4, 5);
    SetSV(LH, 4, 5, 6, 7);
    TMResultM1D Results(4, TM_PASS);

    // IntM1D with pins - Pass
    // IncrementBy TestNumber test: IntM1D with pins - Pass and Fail
    int testNum = 10050;
    SetSV(        FVal, 3, 4, 5, 6);
    SetSV(SITE_1, FVal, 3, 4, 1, 6);

    // Enable Results
    int num_pins = PGB.GetNumPins();
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    stringstream result_name;
    stringstream tmresult_name;
    std::string base_name("Fail3");
    for (int ii=0; ii<num_pins; ii++) {
	result_name.str(std::string()); // clear the stringstream
	tmresult_name.str(std::string()); // clear the stringstream	
	result_name << base_name << "/" << ii;
	tmresult_name << result_name.str() << "/PF";	
	RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
	bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
	CHECK_EQUAL(true, cresult);
	RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
	bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
	CHECK_EQUAL(true, ctmresult);
    }

    int check_index = 0;
    SetSV(SITE_1, Results, TM_PASS, TM_PASS, TM_FAIL, TM_PASS);
    SetSV(SITE_2, Results, TM_PASS, TM_PASS, TM_PASS, TM_PASS);
    TR = DLOG.ValueLS(PGB, FVal, testNum);
    CheckShmooIncM1D(PGB, FVal, Results, base_name, my_data, check_index++);

    SetSV(        FVal, 4, 5, 6, 7);
    SetSV(SITE_1, FVal, 4, 5, 2, 7);
    SetSV(SITE_1, Results, TM_PASS, TM_PASS, TM_FAIL, TM_PASS);
    SetSV(SITE_2, Results, TM_PASS, TM_PASS, TM_PASS, TM_PASS);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.ValueLS(PGB, FVal, testNum);
    CheckShmooIncM1D(PGB, FVal, Results, base_name, my_data, check_index++);

    SetSV(        FVal, 5, 6, 7, 8);
    SetSV(SITE_1, FVal, 5, 6, 2, 8);
    SetSV(SITE_1, Results, TM_FAIL, TM_FAIL, TM_FAIL, TM_FAIL);
    SetSV(SITE_2, Results, TM_FAIL, TM_FAIL, TM_FAIL, TM_FAIL);
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.ValueLS(PGB, FVal, testNum);
    CheckShmooIncM1D(PGB, FVal, Results, base_name, my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(9, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogLSArrayIntM)
{
    PGA = "ChanA1Pin"; CHECK(PGA.Valid());
    PGB = "ChanB2Pin"; CHECK(PGB.Valid());
    PGC = "ChanC3Pin"; CHECK(PGC.Valid());
    PGD = "P03+P07+P11+P15"; CHECK(PGD.Valid());
    SetSVS(PGA1, PGA, PGB, PGC, PGD);

    TMResultM TR(TM_FAIL);

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    // Force Arrays
    ArrayOfBasicVar FM1(4); SetSVS(FM1, IntM(30), IntM(40), IntM(50), IntM(60));

    // Limit Arrays
    ArrayOfIntM LLM(4); SetSVS(LLM, 20, 30, 40, 50);
    ArrayOfIntM LHM(4); SetSVS(LHM, 40, 50, 60, 70);
    ArrayOfEnumM<TM_RESULT> Results(4); SetSVS(Results, TM_PASS, TM_PASS, TM_PASS, TM_PASS);
    int testNum     = 5010; // starting testNum

    // ArrayOfIntM with pins - Pass
    // Enable Results
    stringstream result_name;
    stringstream tmresult_name;
    std::string base_name("Pass1");
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    for (int ii=0; ii<4; ii++) {
	result_name.str(std::string()); // clear the stringstream
	tmresult_name.str(std::string()); // clear the stringstream	
	result_name << base_name <<"/" << ii;	
	tmresult_name << result_name.str() << "/PF";
	RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
	bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
	CHECK_EQUAL(true, cresult);
	RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
	bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
	CHECK_EQUAL(true, ctmresult);
    }

    int check_index = 0;
    TR = DLOG.ArrayLS(PGA1, FM1, testNum);
    CheckShmooArrayOfM(PGA1, FM1, Results, base_name, my_data, check_index++);

    SetSVS(FM1,  IntM(31),  IntM(41),  IntM(51),  IntM(61));
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.ArrayLS(PGA1, FM1, testNum);
    CheckShmooArrayOfM(PGA1, FM1, Results, base_name, my_data, check_index++);

    SetSVS(FM1,  IntM(32),  IntM(42),  IntM(52),  IntM(62));
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    CheckShmooArrayOfM(PGA1, FM1, Results, base_name, my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(9, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogLSArrayIntM1D)
{
    PGA = "ChanA1Pin"; CHECK(PGA.Valid());
    PGB = "ChanB2Pin"; CHECK(PGB.Valid());
    PGC = "ChanC3Pin"; CHECK(PGC.Valid());
    PGD = "P03+P07+P11+P15"; CHECK(PGD.Valid());
    SetSVS(PGA1, PGA, PGB, PGC, PGD);

    TMResultM TR(TM_FAIL);

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    ArrayOfBasicVar FD1(4); SetSVS(FD1, IntM1D(1, 30), IntM1D(2, 40), IntM1D(3, 50), IntM1D(4, 60));		// Should pass
    ArrayOfIntM1D LLD(4);	SetSVS(LLD, IntM1D(1, 20), IntM1D(2, 30), IntM1D(3, 40), IntM1D(4, 50));
    ArrayOfIntM1D LHD(4);	SetSVS(LHD, IntM1D(1, 40), IntM1D(2, 50), IntM1D(3, 60), IntM1D(4, 70));
    ArrayOfEnumM1D<TM_RESULT> Results(4);  SetSVS(Results, TMResultM1D(1, TM_PASS), TMResultM1D(2, TM_PASS), TMResultM1D(3, TM_PASS), TMResultM1D(4, TM_PASS));
    int testNum = 5150;

    // ParametricTest
    // ArrayOfIntM1D with pins - Pass
    // Enable Results
    stringstream result_name;
    stringstream tmresult_name;
    std::string base_name("Pass1");
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    for (int ii=0; ii<4; ii++) {
	result_name.str(std::string()); // clear the stringstream
	tmresult_name.str(std::string()); // clear the stringstream
	result_name << base_name << "/" << ii;	
	tmresult_name << result_name.str() << "/PF";
	RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
	bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
	CHECK_EQUAL(true, cresult);
	RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
	bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
	CHECK_EQUAL(true, ctmresult);	
    }

    int check_index = 0;
    TR = DLOG.ArrayLS(PGA1, FD1, testNum);
    CheckShmooArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);

    SetSVS(FD1, IntM1D(1, 31), IntM1D(2, 41), IntM1D(3, 51), IntM1D(4, 61));
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.ArrayLS(PGA1, FD1, testNum);
    CheckShmooArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);

    SetSVS(FD1, IntM1D(1, 32), IntM1D(2, 42), IntM1D(3, 52), IntM1D(4, 62));
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.ArrayLS(PGA1, FD1, testNum);
    CheckShmooArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(9, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogLSIncArrayIntM1D)
{
    PGA = "ChanA1Pin"; CHECK(PGA.Valid());
    PGB = "ChanB2Pin"; CHECK(PGB.Valid());
    PGC = "ChanC3Pin"; CHECK(PGC.Valid());
    PGD = "P03+P07+P11+P15"; CHECK(PGD.Valid());
    SetSVS(PGA1, PGA, PGB, PGC, PGD);

    TMResultM TR(TM_FAIL);

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    ArrayOfBasicVar FD1(4); SetSVS(FD1, IntM1D(1, 30), IntM1D(2, 40),IntM1D(3, 50), IntM1D(4, 60));		// Should pass
    ArrayOfIntM1D LLD(4);	SetSVS(LLD, IntM1D(1, 20), IntM1D(2, 30), IntM1D(3, 40), IntM1D(4, 50));
    ArrayOfIntM1D LHD(4);	SetSVS(LHD, IntM1D(1, 40), IntM1D(2, 50), IntM1D(3, 60), IntM1D(4, 70));
    ArrayOfEnumM1D<TM_RESULT> Results(4);  SetSVS(Results, TMResultM1D(1, TM_PASS), TMResultM1D(2, TM_PASS), TMResultM1D(3, TM_PASS), TMResultM1D(4, TM_PASS));

    // ParametricTest
    // ArrayOfIntM1D with pins - Pass
    // Enable Results
    stringstream result_name;
    stringstream tmresult_name;
    std::string base_name("Pass1");
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    for (int ii=0; ii<10; ii++) {
	result_name.str(std::string()); // clear the stringstream
	tmresult_name.str(std::string()); // clear the stringstream
	result_name << base_name << "/" << ii;	
	tmresult_name << result_name.str() << "/PF";
	RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
	bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
	CHECK_EQUAL(true, cresult);
	RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
	bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
	CHECK_EQUAL(true, ctmresult);	
    }

    int check_index = 0;
    int testNum = 5210; // reset testNum to starting number
    TR = DLOG.ArrayLS(PGA1, FD1, testNum);
    CheckShmooIncArrayOfM1D(PGA1, FD1, Results, base_name,my_data, check_index++);

    SetSVS(FD1, IntM1D(1, 31.4), IntM1D(2, 41.4), IntM1D(3, 51.4), IntM1D(4, 61.4));
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.ArrayLS(PGA1, FD1, testNum);
    CheckShmooIncArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);

    SetSVS(FD1, IntM1D(1, 32.4), IntM1D(2, 42.4), IntM1D(3, 52.4), IntM1D(4, 62.4));
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.ArrayLS(PGA1, FD1, testNum);
    CheckShmooIncArrayOfM1D(PGA1, FD1, Results, base_name, my_data, check_index++);
    
    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(21, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogLSArrayMixedTypeM)
{
    PGA = "ChanA1Pin"; CHECK(PGA.Valid());
    PGB = "ChanB2Pin"; CHECK(PGB.Valid());
    PGC = "ChanC3Pin"; CHECK(PGC.Valid());
    PGD = "P03+P07+P11+P15"; CHECK(PGD.Valid());
    SetSVS(PGA1, PGA, PGB, PGC, PGD);

    TMResultM TR(TM_FAIL);

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    // Force Arrays
    ArrayOfBasicVar FM1(4); SetSVS(FM1, FloatM(30), IntM(40), IntM(50), UnsignedM(60));

    // Limit Arrays
    ArrayOfIntM LLM(4); SetSVS(LLM, 20, 30, 40, 50);
    ArrayOfIntM LHM(4); SetSVS(LHM, 40, 50, 60, 70);
    ArrayOfEnumM<TM_RESULT> Results(4); SetSVS(Results, TM_PASS, TM_PASS, TM_PASS, TM_PASS);
    int testNum     = 5010; // starting testNum

    // ArrayOfIntM with pins - Pass
    // Enable Results
    stringstream result_name;
    stringstream tmresult_name;
    std::string base_name("Pass1");
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    for (int ii=0; ii<4; ii++) {
	result_name.str(std::string()); // clear the stringstream
	tmresult_name.str(std::string()); // clear the stringstream	
	result_name << base_name << "/" << ii;	
	tmresult_name << result_name.str() << "/PF";
	RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
	bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
	CHECK_EQUAL(true, cresult);
	RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
	bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
	CHECK_EQUAL(true, ctmresult);
    }

    int check_index = 0;
    TR = DLOG.ArrayLS(PGA1, FM1, testNum);
    CheckShmooArrayOfM(PGA1, FM1, Results, base_name, my_data, check_index++);

    SetSVS(FM1,  FloatM(31),  IntM(41),  IntM(51), UnsignedM(61));
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.ArrayLS(PGA1, FM1, testNum);
    CheckShmooArrayOfM(PGA1, FM1, Results, base_name, my_data, check_index++);

    SetSVS(FM1,  FloatM(32), IntM(42), IntM(52), UnsignedM(62));
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.ArrayLS(PGA1, FM1, testNum);
    CheckShmooArrayOfM(PGA1, FM1, Results, base_name, my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(9, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

TEST(CharDlogLSIncArrayMixedType1D)
{
    PGA = "ChanA1Pin"; CHECK(PGA.Valid());
    PGB = "ChanB2Pin"; CHECK(PGB.Valid());
    PGC = "ChanC3Pin"; CHECK(PGC.Valid());
    PGD = "P03+P07+P11+P15"; CHECK(PGD.Valid());
    SetSVS(PGA1, PGA, PGB, PGC, PGD);

    TMResultM TR(TM_FAIL);

    // setup shmoodata
    UTL::ShmooData my_data;
    boost::array<unsigned,4> dims = {{1,4,4,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    ArrayOfBasicVar FD1(4);  SetSVS(FD1, FloatM1D(1, 30), UnsignedM1D(2, 40), FloatM1D(3, 50), IntM1D(4, 60));		// Should pass
    ArrayOfFloatM1D LLD(4);	SetSVS(LLD, FloatM1D(1, 20), FloatM1D(2, 30), FloatM1D(3, 40), FloatM1D(4, 50));
    ArrayOfFloatM1D LHD(4);	SetSVS(LHD, FloatM1D(1, 40), FloatM1D(2, 50), FloatM1D(3, 60), FloatM1D(4, 70));
    ArrayOfEnumM1D<TM_RESULT> Results(4);  SetSVS(Results, TMResultM1D(1, TM_PASS), TMResultM1D(2, TM_PASS), TMResultM1D(3, TM_PASS), TMResultM1D(4, TM_PASS));

    // ParametricTest
    // ArrayOfFloatM1D with pins - Pass
    // Enable Results
    stringstream result_name;
    stringstream tmresult_name;
    std::string base_name("Pass1");
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, &my_data);
    for (int ii=0; ii<10; ii++) {
	result_name.str(std::string()); // clear the stringstream
	tmresult_name.str(std::string()); // clear the stringstream
	result_name << base_name << "/" << ii;	
	tmresult_name << result_name.str() << "/PF";
	RunTime.RegisterCharacterizationResult(result_name.str().c_str(), true);
	bool cresult = RunTime.GetCharacterizationResultEnable(result_name.str().c_str());
	CHECK_EQUAL(true, cresult);
	RunTime.RegisterCharacterizationResult(tmresult_name.str().c_str(), true);
	bool ctmresult = RunTime.GetCharacterizationResultEnable(tmresult_name.str().c_str());
	CHECK_EQUAL(true, ctmresult);	
    }

    int check_index = 0;
    int testNum = 5210; // reset testNum to starting number
    TR = DLOG.ArrayLS(PGA1, FD1, testNum);
    CheckShmooIncArrayOfM1D(PGA1, FD1, Results, base_name,my_data, check_index++);

    SetSVS(FD1, FloatM1D(1, 31), UnsignedM1D(2, 41), FloatM1D(3, 51), IntM1D(4, 61));		// Should pass
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, &my_data);
    TR = DLOG.ArrayLS(PGA1, FD1, testNum);
    CheckShmooIncArrayOfM1D(PGA1, FD1, Results, base_name,my_data, check_index++);

    SetSVS(FD1, FloatM1D(1, 32), UnsignedM1D(2, 42), FloatM1D(3, 52), IntM1D(4, 62));		// Should pass
    // shmoo execute resets the characterization counter for each point.
    UTLDatalogMethod::SetCharacterizationCounter(0); 
    TR = DLOG.ArrayLS(PGA1, FD1, testNum);
    CheckShmooIncArrayOfM1D(PGA1, FD1, Results, base_name,my_data, check_index++);

    // Different result_name than above so we are in the next slot.
    int count = my_data.GetResultCount();
    CHECK_EQUAL(21, count);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF);
}

//-----------------------------------------------------------------------------
TEST(ExpectFailFloatM)
{
    PinML  pins;
    FloatM val0(0.0);
    FloatM val2(2.0);
    FloatM val4(4.0);

    { // valid low & high
      FloatM low(1.0), high(3.0);

      // expect pass
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val2, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 4, ER_PASS));
      CHECK_EQUAL(TM_FAIL, UTL_DLOG::Value(pins, val0, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 5, ER_PASS));
      CHECK_EQUAL(TM_FAIL, UTL_DLOG::Value(pins, val4, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 6, ER_PASS));

      // expect fail
      CHECK_EQUAL(TM_FAIL, UTL_DLOG::Value(pins, val2, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 4, ER_FAIL));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val0, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 5, ER_FAIL));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val4, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 6, ER_FAIL));

      // don't care should always pass
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val2, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 4, ER_DONT_CARE));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val0, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 5, ER_DONT_CARE));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val4, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 6, ER_DONT_CARE));
    }

    { // valid low
      FloatM low(1.0), high(UTL_VOID);

      // expect pass
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val2, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 4, ER_PASS));
      CHECK_EQUAL(TM_FAIL, UTL_DLOG::Value(pins, val0, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 5, ER_PASS));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val4, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 6, ER_PASS));

      // expect fail
      CHECK_EQUAL(TM_FAIL, UTL_DLOG::Value(pins, val2, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 4, ER_FAIL));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val0, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 5, ER_FAIL));
      CHECK_EQUAL(TM_FAIL, UTL_DLOG::Value(pins, val4, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 6, ER_FAIL));

      // don't care should always pass
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val2, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 4, ER_DONT_CARE));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val0, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 5, ER_DONT_CARE));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val4, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 6, ER_DONT_CARE));
    }

    { // valid high
      FloatM low(UTL_VOID), high(3.0);

      // expect pass
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val2, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 4, ER_PASS));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val0, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 5, ER_PASS));
      CHECK_EQUAL(TM_FAIL, UTL_DLOG::Value(pins, val4, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 6, ER_PASS));

      // expect fail
      CHECK_EQUAL(TM_FAIL, UTL_DLOG::Value(pins, val2, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 4, ER_FAIL));
      CHECK_EQUAL(TM_FAIL, UTL_DLOG::Value(pins, val0, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 5, ER_FAIL));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val4, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 6, ER_FAIL));

      // don't care should always pass
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val2, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 4, ER_DONT_CARE));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val0, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 5, ER_DONT_CARE));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val4, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 6, ER_DONT_CARE));
    }
}

//-----------------------------------------------------------------------------
TEST(ExpectFailFloatM1D)
{
    PinML    pins("AllPins");
    int      num = pins.GetNumPins();
    FloatM1D val0(num, 0.0);
    FloatM1D val2(num, 2.0);
    FloatM1D val4(num, 4.0);

    { // valid low & high
      FloatM1D low(num, 1.0), high(num, 3.0);

      // expect pass
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val2, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 4, ER_PASS));
      CHECK_EQUAL(TM_FAIL, UTL_DLOG::Value(pins, val0, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 5, ER_PASS));
      CHECK_EQUAL(TM_FAIL, UTL_DLOG::Value(pins, val4, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 6, ER_PASS));

      // expect fail
      CHECK_EQUAL(TM_FAIL, UTL_DLOG::Value(pins, val2, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 4, ER_FAIL));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val0, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 5, ER_FAIL));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val4, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 6, ER_FAIL));

      // don't care should always pass
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val2, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 4, ER_DONT_CARE));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val0, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 5, ER_DONT_CARE));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val4, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 6, ER_DONT_CARE));
    }

    { // valid low
      FloatM1D low(num, 1.0), high(UTL_VOID);

      // expect pass
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val2, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 4, ER_PASS));
      CHECK_EQUAL(TM_FAIL, UTL_DLOG::Value(pins, val0, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 5, ER_PASS));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val4, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 6, ER_PASS));

      // expect fail
      CHECK_EQUAL(TM_FAIL, UTL_DLOG::Value(pins, val2, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 4, ER_FAIL));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val0, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 5, ER_FAIL));
      CHECK_EQUAL(TM_FAIL, UTL_DLOG::Value(pins, val4, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 6, ER_FAIL));

      // don't care should always pass
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val2, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 4, ER_DONT_CARE));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val0, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 5, ER_DONT_CARE));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val4, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 6, ER_DONT_CARE));
    }

    { // valid high
      FloatM1D low(UTL_VOID), high(num, 3.0);

      // expect pass
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val2, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 4, ER_PASS));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val0, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 5, ER_PASS));
      CHECK_EQUAL(TM_FAIL, UTL_DLOG::Value(pins, val4, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 6, ER_PASS));

      // expect fail
      CHECK_EQUAL(TM_FAIL, UTL_DLOG::Value(pins, val2, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 4, ER_FAIL));
      CHECK_EQUAL(TM_FAIL, UTL_DLOG::Value(pins, val0, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 5, ER_FAIL));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val4, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 6, ER_FAIL));

      // don't care should always pass
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val2, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 4, ER_DONT_CARE));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val0, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 5, ER_DONT_CARE));
      CHECK_EQUAL(TM_PASS, UTL_DLOG::Value(pins, val4, low, high,
                                           "", "", UTL_VOID, UTL_VOID, 6, ER_DONT_CARE));
    }
}

//-----------------------------------------------------------------------------
TEST(InitLimitTableDownGradeBinning)
{
    if (!ValidToTest)
        return;

    UTL_LimitTable *limitTable = static_cast<UTL_LimitTable *>(TR_FindSymbol("LimitTable_2", EV_LIMIT_TABLE));
    CHECK(limitTable);
    EV_CURTP->SetActiveLimitTable(limitTable);

   // init test results
    void initializeTestLimitResults();
    initializeTestLimitResults();
}

//-----------------------------------------------------------------------------
TEST(LimitDlogSingleFloatDG)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    ClearBlockTestNumbers();

    // Test DLOG ON
    enableDlog();
    CHECK_EQUAL(callCnt, DlogEUT::CallCnt); ++callCnt;

    // ParametricTest
    TMResultM TR(TM_FAIL);
    FloatM    FVal(5);

    // FloatM no pins - Pass
    clearBinResults();
    int testNum = 1110;
    LimitStruct limit1110(testNum);
    CHECK(limit1110.Valid());
    TR = UTL_DLOG::ValueLS(FVal, limit1110);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal,             DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(FloatM(0),        DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(10),        DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               limit1110.GetResult());

    // FloatM no pins - Pass and Fail
    clearBinResults();
    testNum = 1140;
    LimitStruct limit1140(testNum);
    CHECK(limit1140.Valid());
    FVal         = 5;
    FVal[SITE_1] = 11;
    TR           = UTL_DLOG::ValueLS(FVal, limit1140);
    CHECK_EQUAL(TM_FAIL,          TR[SITE_1]);
    CHECK_EQUAL(TM_PASS,          TR[SITE_2]);
    CHECK_EQUAL(true,             GetBinResults(FBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail3",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal,             DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(FloatM(2),        DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(8),       DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               limit1140.GetResult());

    // FloatM no pins - Pass no lo limit
    clearBinResults();
    testNum = 1142;
    LimitStruct limit1142(testNum);
    CHECK(limit1142.Valid());
    FVal         = 5;
    //    FloatM    LoVal(0);
    //    LoVal[SITE_1] = UTL_VOID;
    //    LoVal[SITE_2] = UTL_VOID;

    TR           = UTL_DLOG::ValueLS(FVal, limit1142);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(PBin2Obj, PBin2Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail3",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(false,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal,             DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(UTL_VOID,            DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(10),       DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               limit1142.GetResult());

    // FloatM no pins - FAIL ILQA
    IsILQARunning = true;
    clearBinResults();
    FVal         = 11;
    TR = UTL_DLOG::ValueLS(FVal, 1110);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin3Obj, FBin3Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(1110,             DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal,             DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(FloatM(-0.5),     DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(10.5),     DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(1110).GetResult());
    IsILQARunning = false;

    // FloatM with pins - Fail tighter limits
    clearBinResults();
    FVal = 11;
    TR   = UTL_DLOG::ValueLS(PGA, FVal, 1150);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(1150,             DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal,             DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(FloatM(2),        DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(8),       DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(1150).GetResult());

    // FloatM with pins - FAIL ILQA
    IsILQARunning = true;
    clearBinResults();
    FVal = -1;
    TR   = UTL_DLOG::ValueLS(PGA, FVal, 1120);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin3Obj, FBin3Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(1120,             DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal,             DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(FloatM(2),     DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(8),     DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(1120).GetResult());
    IsILQARunning = false;

    // FloatM with pins - FAIL NO ILQA with CloseGap Limits
    clearBinResults();
    FVal = 10.2;
    TR   = UTL_DLOG::ValueLS(PGA, FVal, 1120);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(1120,             DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal,             DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(FloatM(2),        DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(8),        DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));

    // FloatM with pins - Pass (using SimulateValue)
    clearBinResults();
    testNum = 1160;
    TR = UTL_DLOG::ValueLS(PGB, FVal, testNum); // this converts sim value from M1D to M
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(PGB,              DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass2",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(3,                DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(1,                DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(5,                DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());

    // FloatM no pins - Pass and Fail
    // also test LimitStruct's test result is accumulated correctly by
    // first make site 2 fail then make all site pass
    clearBinResults();
    FVal         = 11;
    FVal[SITE_1] = 5;
    TR           = UTL_DLOG::ValueLS(FVal, limit1140);
    CHECK_EQUAL(TM_PASS,          TR[SITE_1]);
    CHECK_EQUAL(TM_FAIL,          TR[SITE_2]);
    CHECK_EQUAL(true,             GetBinResults(PBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail3",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(1140,             DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal,             DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(FloatM(2),        DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(8),        DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TM_FAIL,          limit1140.GetResult()); // accumulated result
    FVal = 5;
    TR   = UTL_DLOG::ValueLS(FVal, limit1140);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(TM_FAIL,          limit1140.GetResult()); // accumulated result

    // Check Registering of Test Numbers
    UUT_Block *block = ev_RunTime.GetActiveTestBlock();
    CHECK(block);
    if (block != NULL) {
	UTL_UTest* utest = block->GetParent();
	CHECK(utest);
	if (utest != NULL) {
	    CHECK_EQUAL(6, utest->GetTestNumbers().size());
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(1110));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(1140));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(1142));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(1150));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(1120));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(1160));
	}
    }
}

//-----------------------------------------------------------------------------
TEST(LimitDlogSingleIntDG)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    // Test DLOG ON
    enableDlog();
    CHECK_EQUAL(callCnt, DlogEUT::CallCnt); ++callCnt;

    // ParametricTest
    TMResultM TR(TM_FAIL);
    IntM      IVal(5);

    // IntM no pins - Pass
    clearBinResults();
    int testNum = 2110;
    TR = UTL_DLOG::ValueLS(IVal, testNum);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(IVal,             DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(IntM(2),          DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(IntM(8),          DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());

    // IntM no pins - FAIL ILQA
    IsILQARunning = true;
    clearBinResults();
    testNum = 2110;
    IVal         = 10;
    TR = UTL_DLOG::ValueLS(IVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin3Obj, FBin3Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(IVal,             DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(IntM(2),          DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(IntM(8),          DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
    IsILQARunning = false;

    // IntM no pins - FAIL ILQA Single Limit
    IsILQARunning = true;
    clearBinResults();
    testNum = 2210;
    IVal         = 10;
    TR = UTL_DLOG::ValueLS(IVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin3Obj, FBin3Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(IVal,             DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(IntM(1),          DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(IntM(9),          DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
    IsILQARunning = false;
}

//-----------------------------------------------------------------------------
TEST(LimitDlogSingleUnsignedDG)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    // Test DLOG ON
    enableDlog();
    CHECK_EQUAL(callCnt, DlogEUT::CallCnt); ++callCnt;

    // ParametricTest
    TMResultM TR(TM_FAIL);
    UnsignedM      UVal(5);

    // UnsignedM no pins - Pass
    clearBinResults();
    int testNum = 3110;
    TR = UTL_DLOG::ValueLS(UVal, testNum);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,          DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(UVal,             DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test));
    CHECK_EQUAL(UnsignedM(2),     DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(UnsignedM(8),     DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());

    // UnsignedM with pins - Fail ILQA 
    IsILQARunning = true;
    clearBinResults();
    testNum = 3110;
    UVal         = 10;
    TR = UTL_DLOG::ValueLS(PGB, UVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,          DD_PT::Rec.GetType());
    CHECK_EQUAL(PGB,              DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(UVal,             DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test));
    CHECK_EQUAL(UnsignedM(2),     DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(UnsignedM(8),     DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
    IsILQARunning = false;
}

//-----------------------------------------------------------------------------
TEST(LimitDlogSingleMixedTypesDG)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    // Test DLOG ON
    enableDlog();
    CHECK_EQUAL(callCnt, DlogEUT::CallCnt); ++callCnt;

    // ParametricTest
    TMResultM TR(TM_FAIL);
    IntM      IVal(5);
    UnsignedM UVal(5);

    // IntM value, FloatM limits, no pins - Pass
    clearBinResults();
    int testNum = 11100;
    LimitStruct limit11100(testNum);
    CHECK(limit11100.Valid());
    TR = UTL_DLOG::ValueLS(IVal, limit11100);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(IVal,             DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(IntM(0),          DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(IntM(10),          DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               limit11100.GetResult());

    // UnsignedM value, FloatM limits, no pins - Pass and Fail
    clearBinResults();
    testNum = 1141;
    LimitStruct limit1141(testNum);
    CHECK(limit1141.Valid());
    UVal         = 5;
    UVal[SITE_1] = 11;
    TR           = UTL_DLOG::ValueLS(UVal, limit1141);
    CHECK_EQUAL(TM_FAIL,          TR[SITE_1]);
    CHECK_EQUAL(TM_PASS,          TR[SITE_2]);
    CHECK_EQUAL(true,             GetBinResults(FBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,          DD_PT::Rec.GetType());
    CHECK_EQUAL(false,            DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail3",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(UVal,             DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test));
    CHECK_EQUAL(UnsignedM(2),     DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(UnsignedM(8),    DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               limit1141.GetResult());

    // UnsignedM value, FloatM limits, with pins - Pass (using SimulateValue)
    clearBinResults();
    testNum = 10600;
    TR = UTL_DLOG::ValueLS(PGB, UVal, testNum); // this converts sim value from M1D to M
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,          DD_PT::Rec.GetType());
    CHECK_EQUAL(PGB,              DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass2",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(UnsignedM(3),     DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test));
    CHECK_EQUAL(UnsignedM(1),     DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(UnsignedM(5),     DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(InitForLimitArrayTestsDG)
{
    if (!ValidToTest)
        return;

    PGA = "ChanA4Pin"; CHECK(PGA.Valid());
    PGB = "ChanB4Pin"; CHECK(PGB.Valid());
    PGC = "ChanC4Pin"; CHECK(PGC.Valid());
    PGD = "ChanD4Pin"; CHECK(PGD.Valid());

    if (!PGA.Valid() || !PGB.Valid() || !PGC.Valid() || !PGD.Valid())
        ValidToTest = false;
}

//-----------------------------------------------------------------------------
TEST(LimitDlogArrayFloatDG)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    ClearBlockTestNumbers();

    //// Test DLOG ON
    enableDlog();
    CHECK_EQUAL(callCnt, DlogEUT::CallCnt); ++callCnt;

    // ParametricTest
    TMResultM TR(TM_FAIL);
    FloatM1D  FVal(4, 5);
    FloatM1D  LL(4, 2);
    FloatM1D  LH(4, 8);
    FloatM1D  LL2(4, 2);
    FloatM1D  LH2(4, 8);
    FloatM1D  LL21(4, 2);
    FloatM1D  LH21(4, 8);
    FloatM1D  LLQA1(4, 2);
    FloatM1D  LHQA1(4, 8);
    SetSV(LL, 2, 3, 4, 5);
    SetSV(LH, 4, 5, 6, 7);
    SetSV(LL2, 0, 1, 2, 3);
    SetSV(LH2, 6, 7, 8, 9);
    SetSV(LL21, 0, 1, 2, 3);
    SetSV(LH21, 10, 11, 12, 13);
    SetSV(LLQA1, -1, 0, 1, 2);
    SetSV(LHQA1, 7, 8, 9, 10);

    // FloatM1D with pins - Pass
    clearBinResults();
    SetSV(FVal, 3, 4, 5, 6);
    int testNum = 11110;
    TR          = UTL_DLOG::ValueLS(PGA, FVal, testNum);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(PBin2Obj, PBin2Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(FVal,             DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LL,               DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LH,               DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
    CHECK_EQUAL(FVal.GetSize(),   DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));
    CHECK_EQUAL(LL.GetSize(),     DD_PTA::Rec.GetNumValues(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LH.GetSize(),     DD_PTA::Rec.GetNumValues(DatalogParametricArray::HighLimit));

    // FloatM1D with pins - Pass and Fail (using SimulateValue)
    clearBinResults();
    SetSV(        FVal, 3, 4, 5, 6);
    SetSV(SITE_1, FVal, 3, 4, 1, 6);
    testNum = 11040;
    TR      = UTL_DLOG::ValueLS(PGB, UTL_VOID, testNum);
    CHECK_EQUAL(TM_FAIL,          TR[SITE_1]);
    CHECK_EQUAL(TM_PASS,          TR[SITE_2]);
    CHECK_EQUAL(true,             GetBinResults(FBin3Obj, PBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGB,              DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Fail3",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(FVal,             DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LL,               DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LH,               DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
    CHECK_EQUAL(FVal.GetSize(),   DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));

    // FloatM1D with pins - Multiple Fail Bins
    clearBinResults();
    SetSV(FVal, 9, 10, 11, 12);
    testNum = 11020;
    TR          = UTL_DLOG::ValueLS(PGA, FVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin3Obj, FBin3Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(FVal,             DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LL21,               DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LH21,               DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
    CHECK_EQUAL(FVal.GetSize(),   DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));
    CHECK_EQUAL(LL21.GetSize(),     DD_PTA::Rec.GetNumValues(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LH21.GetSize(),     DD_PTA::Rec.GetNumValues(DatalogParametricArray::HighLimit));

    // FloatM1D with pins - No Passing Lo Limit
    clearBinResults();
    SetSV(FVal, 9, 10, 11, 12);
    testNum = 11070;
    TR          = UTL_DLOG::ValueLS(PGA, FVal, testNum);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(PBin2Obj, PBin2Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(false,            DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(FVal,             DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test));
    CHECK_EQUAL(UTL_VOID,         DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LH21,             DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
    CHECK_EQUAL(FVal.GetSize(),   DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));
    CHECK_EQUAL(0,                DD_PTA::Rec.GetNumValues(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LH21.GetSize(),   DD_PTA::Rec.GetNumValues(DatalogParametricArray::HighLimit));

    // FloatM1D with pins - FAIL ILQA
    IsILQARunning = true;
    clearBinResults();
    SetSV(FVal, 8, 9, 10, 11);
    testNum = 11010;
    TR          = UTL_DLOG::ValueLS(PGA, FVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin3Obj, FBin3Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(FVal,             DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LLQA1,            DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LHQA1,            DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
    CHECK_EQUAL(FVal.GetSize(),   DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));
    CHECK_EQUAL(LLQA1.GetSize(),  DD_PTA::Rec.GetNumValues(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LHQA1.GetSize(),  DD_PTA::Rec.GetNumValues(DatalogParametricArray::HighLimit));
    IsILQARunning = false;

    // FloatM1D with pins - FAIL ILQA Single Limit
    IsILQARunning = true;
    clearBinResults();
    SetSV(FVal, 8, 9, 10, 11);
    testNum = 12010;
    TR          = UTL_DLOG::ValueLS(PGA, FVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin3Obj, FBin3Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(FVal,             DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LLQA1,            DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LHQA1,            DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
    CHECK_EQUAL(FVal.GetSize(),   DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));
    CHECK_EQUAL(LLQA1.GetSize(),  DD_PTA::Rec.GetNumValues(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LHQA1.GetSize(),  DD_PTA::Rec.GetNumValues(DatalogParametricArray::HighLimit));
    IsILQARunning = false;

    // FloatM1D with pins - FAIL ILQA Not using ILQA but with Gap Close Limits
    clearBinResults();
    SetSV(FVal, 6.5, 7.5, 8.5, 9.5);
    testNum = 11010;
    TR          = UTL_DLOG::ValueLS(PGA, FVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(FVal,             DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LL2,              DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LH2,              DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
    CHECK_EQUAL(FVal.GetSize(),   DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));
    CHECK_EQUAL(LL2.GetSize(),    DD_PTA::Rec.GetNumValues(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LH2.GetSize(),    DD_PTA::Rec.GetNumValues(DatalogParametricArray::HighLimit));

    // Check Registering of Test Numbers
    UUT_Block *block = ev_RunTime.GetActiveTestBlock();
    CHECK(block);
    if (block != NULL) {
	UTL_UTest* utest = block->GetParent();
	CHECK(utest);
	if (utest != NULL) {
	    CHECK_EQUAL(6, utest->GetTestNumbers().size());
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(11110));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(11040));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(11020));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(11070));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(11010));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(12010));
	}
    }
}

//-----------------------------------------------------------------------------
TEST(LimitDlogArrayIntDG)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    // Test DLOG ON
    enableDlog();
    CHECK_EQUAL(callCnt, DlogEUT::CallCnt); ++callCnt;

    // ParametricTest
    TMResultM TR(TM_FAIL);
    IntM1D    IVal(4, 5);
    IntM1D    LL(4, 2);
    IntM1D    LH(4, 8);
    IntM1D    LLQA(4, 2);
    IntM1D    LHQA(4, 8);
    SetSV(LL, 2, 3, 4, 5);
    SetSV(LH, 4, 5, 6, 7);
    SetSV(LLQA, 1, 2, 3, 4);
    SetSV(LHQA, 5, 6, 7, 8);

    // IntM1D with pins - Pass (using SimulateValue)
    clearBinResults();
    SetSV(IVal, 3, 4, 5, 6);
    int testNum = 20110;
    TR          = UTL_DLOG::ValueLS(PGA, UTL_VOID, testNum);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,           DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(IVal,             DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LL,               DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LH,               DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());

    // IntM1D with pins - FAIL ILQA
    IsILQARunning = true;
    clearBinResults();
    SetSV(IVal, 0, 1, 2, 3);
    testNum = 21110;
    TR          = UTL_DLOG::ValueLS(PGA, IVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,           DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(IVal,             DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LLQA,               DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LHQA,               DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
    IsILQARunning = false;
}

//-----------------------------------------------------------------------------
TEST(LimitDlogArrayUnsignedDG)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    // Test DLOG ON
    enableDlog();
    CHECK_EQUAL(callCnt, DlogEUT::CallCnt); ++callCnt;

    // ParametricTest
    TMResultM TR(TM_FAIL);
    UnsignedM1D    UVal(4, 5);
    UnsignedM1D    LL(4, 2);
    UnsignedM1D    LH(4, 8);
    UnsignedM1D    LLQA(4, 2);
    UnsignedM1D    LHQA(4, 8);
    SetSV(LL, 2, 3, 4, 5);
    SetSV(LH, 4, 5, 6, 7);
    SetSV(LLQA, 1, 2, 3, 4);
    SetSV(LHQA, 5, 6, 7, 8);

    // UnsignedM1D with pins - Pass (using SimulateValue)
    clearBinResults();
    SetSV(UVal, 3, 4, 5, 6);
    int testNum = 30110;
    TR          = UTL_DLOG::ValueLS(PGA, UTL_VOID, testNum);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,          DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(UVal,             DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LL,               DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LH,               DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());

    // UnsignedM1D with pins - FAIL ILQA
    IsILQARunning = true;
    clearBinResults();
    SetSV(UVal, 0, 1, 2, 3);
    testNum = 31110;
    TR          = UTL_DLOG::ValueLS(PGA, UVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,          DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(UVal,             DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LLQA,               DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LHQA,               DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
    IsILQARunning = false;
}

//-----------------------------------------------------------------------------
TEST(LimitDlogArrayMixedTypesDG)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    //// Test DLOG ON
    enableDlog();
    CHECK_EQUAL(callCnt, DlogEUT::CallCnt); ++callCnt;

    // ParametricTest
    TMResultM TR(TM_FAIL);
    IntM1D      IVal(4, 5);
    IntM1D      ILL(4, 2); SetSV(ILL, 2, 3, 4, 5);
    IntM1D      ILH(4, 8); SetSV(ILH, 4, 5, 6, 7);
    IntM1D      ILL1(4, 2); SetSV(ILL1, 0, 1, 2, 3);
    IntM1D      ILH1(4, 8); SetSV(ILH1, 6, 7, 8, 9);
    UnsignedM1D UVal(4, 5);
    UnsignedM1D ULL(4, 2); SetSV(ULL, 2, 3, 4, 5);
    UnsignedM1D ULH(4, 8); SetSV(ULH, 4, 5, 6, 7);
    UnsignedM1D ULL1(4, 2); SetSV(ULL1,0, 1, 2, 3);
    UnsignedM1D ULH1(4, 8); SetSV(ULH1,  6, 7, 8, 9);
    UnsignedM1D ULL2(4, 2); SetSV(ULL2, 1, 2, 3, 4);

    // IntM1D value, FloatM1D limits, with pins - Pass
    clearBinResults();
    SetSV(IVal, 3, 4, 5, 6);
    int testNum = 11110;
    TR          = UTL_DLOG::ValueLS(PGA, IVal, testNum);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(PBin2Obj, PBin2Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,           DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(IVal,             DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test));
    CHECK_EQUAL(ILL,              DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(ILH,              DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
    CHECK_EQUAL(IVal.GetSize(),   DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));
    CHECK_EQUAL(ILL.GetSize(),    DD_PTA::Rec.GetNumValues(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(ILH.GetSize(),    DD_PTA::Rec.GetNumValues(DatalogParametricArray::HighLimit));

    // UnsignedM1D value, FloatM1D limits, with pins - Pass and Fail (using SimulateValue)
    clearBinResults();
    SetSV(        UVal, 3, 4, 5, 6);
    SetSV(SITE_1, UVal, 3, 4, 1, 6);
    testNum = 11040;
    TR      = UTL_DLOG::ValueLS(PGB, UVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR[SITE_1]);
    CHECK_EQUAL(TM_PASS,          TR[SITE_2]);
    CHECK_EQUAL(true,             GetBinResults(FBin3Obj, PBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,          DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGB,              DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Fail3",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(UVal,             DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test));
    CHECK_EQUAL(ULL,              DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(ULH,              DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
    CHECK_EQUAL(IVal.GetSize(),   DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));

    //// Test DLOG FAIL
    enableFailOnlyDlog();


    // UnsignedM value, FloatM1D limits, with invalid pins - Fail High
    clearBinResults();
    SetSV(UVal, 3, 4, 5, 6);
    testNum = 11030;
    TR      = UTL_DLOG::ValueLS(PinML(UTL_VOID), UVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin2Obj, FBin2Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,          DD_PTA::Rec.GetType());
    CHECK_EQUAL(false,            DD_PTA::Rec.GetPins().Valid());
    CHECK_EQUAL("A",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Fail2",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(false,            DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(UVal,             DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test));
    CHECK_EQUAL(UTL_VOID,         DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(ULL2,              DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
    CHECK_EQUAL(UVal.GetSize(),   DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));
    CHECK_EQUAL(0,                DD_PTA::Rec.GetNumValues(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(ULL.GetSize(),    DD_PTA::Rec.GetNumValues(DatalogParametricArray::HighLimit));

    // IncrementBy TestNumber test: IntM1D value, FloatM1D limits, with pins - Pass and Fail
    clearBinResults();
    SetSV(        IVal, 3, 4, 5, 6);
    SetSV(SITE_1, IVal, 3, 4, 1, 6);
    testNum = 11050;
    TR      = UTL_DLOG::ValueLS(PGB, IVal, testNum);
    StringS comment = DD_PT::Rec.GetComment();
    DatalogData::AppendPinNameToTestText(DD_PT::Rec.GetPins(), comment);
    CHECK_EQUAL(TM_FAIL,           TR[SITE_1]);
    CHECK_EQUAL(TM_PASS,           TR[SITE_2]);
    CHECK_EQUAL(true,              GetBinResults(FBin3Obj, PBin1Obj));
    CHECK_EQUAL(callCnt,           DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,            DD_PT::Rec.GetType());
    CHECK_EQUAL(PGB[2],            DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail3/" + PGB[2], comment);
    CHECK_EQUAL(testNum + 2,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(IVal[SITE_1][2],   DD_PT::Rec.GetIntValue(DatalogParametric::Test)[SITE_1]);
    CHECK_EQUAL(IVal[SITE_2][2],   DD_PT::Rec.GetIntValue(DatalogParametric::Test)[SITE_2]);
    CHECK_EQUAL(ILL[SITE_1][2],    DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(ILH[SITE_1][2],    DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(testNum).GetResult());
    CHECK_EQUAL(IVal.GetSize(),    DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));

    // IncrementBy TestNumber test: UnsignedM1D value, FloatM1D limits, no pins - Pass and Fail
    clearBinResults();
    SetSV(        UVal, 3, 4, 5, 6);
    SetSV(SITE_1, UVal, 3, 4, 1, 6);
    TR = UTL_DLOG::ValueLS(UVal, testNum);
    CHECK_EQUAL(TM_FAIL,           TR[SITE_1]);
    CHECK_EQUAL(TM_PASS,           TR[SITE_2]);
    CHECK_EQUAL(true,              GetBinResults(FBin3Obj, PBin1Obj));
    CHECK_EQUAL(callCnt,           DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(false,             DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail3",           DD_PT::Rec.GetComment());
    CHECK_EQUAL(testNum + 2,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(UVal[SITE_1][2],   DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test)[SITE_1]);
    CHECK_EQUAL(UVal[SITE_2][2],   DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test)[SITE_2]);
    CHECK_EQUAL(ULL[SITE_1][2],    DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(ULH[SITE_1][2],    DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(testNum).GetResult());
    CHECK_EQUAL(UVal.GetSize(),    DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));

    // IncrementBy TestNumber test: IntM1D value, FloatM1D limits, with pins - Fail (using SimulateValue)
    clearBinResults();
    testNum = 11060;
    TR      = UTL_DLOG::ValueLS(PGB, IVal, testNum); // this converts sim value from M to M1D
    comment = DD_PT::Rec.GetComment();
    DatalogData::AppendPinNameToTestText(DD_PT::Rec.GetPins(), comment);
    CHECK_EQUAL(TM_FAIL,           TR);
    CHECK_EQUAL(true,              GetBinResults(FBin3Obj, FBin3Obj));
    CHECK_EQUAL(callCnt,           DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,            DD_PT::Rec.GetType());
    CHECK_EQUAL(PGB[3],            DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail3/" + PGB[3], comment);
    CHECK_EQUAL(testNum + 3,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(4,                 DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(5,                 DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(7,                 DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(testNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(InitForLimitArrayLSTestsDG)
{
    if (!ValidToTest)
        return;

    FOURP = "FourPins"; CHECK(FOURP.Valid());
    PGA   = "P00";      CHECK(PGA.Valid());
    PGB   = "P01";      CHECK(PGB.Valid());
    PGC   = "P02";      CHECK(PGC.Valid());
    PGD   = "P03";      CHECK(PGD.Valid());

    if (!FOURP.Valid() || !PGA.Valid() || !PGB.Valid() || !PGC.Valid() || !PGD.Valid())
        ValidToTest = false;
}

//-----------------------------------------------------------------------------
TEST(LimitArrayLSFloatDG)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    ClearBlockTestNumbers();

    //// Test DLOG ON
    enableDlog();

    TMResultM TR(TM_FAIL);
    FloatM1D  FVal(4, 30); SetSV(FVal, 30, 40, 50, 60);
    FloatM1D  LL(4, 20);   SetSV(LL,   20, 30, 40, 50);
    FloatM1D  LH(4, 40);   SetSV(LH,   40, 50, 60, 70);
    FloatM1D  LL1(4, 20);   SetSV(LL1,   20, 30, 40, 50);
    FloatM1D  LH1(4, 40);   SetSV(LH1,   40, 50, 60, 70);

    // use this as TestValue to verify value comes from sim value
    FloatM1D  ForSim(4, 3); SetSV(ForSim, 3, 4, 5, 6);

    // FloatM1D with pins - Pass
    clearBinResults();
    int testNum     = 51100; // starting testNum
    int lastTestNum = 51400; // last logged testNum
    TR              = UTL_DLOG::ArrayLS(FOURP, FVal, testNum);
    StringS comment = DD_PT::Rec.GetComment();
    DatalogData::AppendPinNameToTestText(DD_PT::Rec.GetPins(), comment);
    CHECK_EQUAL(TM_PASS,           TR);
    CHECK_EQUAL(true,              GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt + 4,       DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,          DD_PT::Rec.GetType());
    CHECK_EQUAL(PGD,               DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1/P03",       comment);
    CHECK_EQUAL(lastTestNum,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal[3],           DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(LL1[3],            DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LH1[3],            DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(lastTestNum).GetResult());

    // FloatM1D no pins - Pass
    clearBinResults();
    TR = UTL_DLOG::ArrayLS(FVal, "Name_51100");
    CHECK_EQUAL(TM_PASS,           TR);
    CHECK_EQUAL(true,              GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt + 4,       DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,          DD_PT::Rec.GetType());
    CHECK_EQUAL(false,             DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",           DD_PT::Rec.GetComment());
    CHECK_EQUAL(lastTestNum,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal[3],           DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(LL1[3],             DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LH1[3],             DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(lastTestNum).GetResult());

    // Check Registering of Test Numbers
    UUT_Block *block = ev_RunTime.GetActiveTestBlock();
    CHECK(block);
    if (block != NULL) {
	UTL_UTest* utest = block->GetParent();
	CHECK(utest);
	if (utest != NULL) {
	    CHECK_EQUAL(4, utest->GetTestNumbers().size());
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(51100));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(51200));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(51300));
	    CHECK_EQUAL(1, utest->GetTestNumbers().count(51400));
	}
    }
}

//-----------------------------------------------------------------------------
TEST(LimitArrayLSIntDG)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    //// Test DLOG ON
    enableDlog();

    TMResultM TR(TM_FAIL);
    IntM1D    IVal(4, 30); SetSV(IVal, 30, 40, 50, 60);
    IntM1D    LL(4, 20);   SetSV(LL,   20, 30, 40, 65);
    IntM1D    LH(4, 40);   SetSV(LH,   40, 50, 60, 70);

    // use this as TestValue to verify value comes from sim value
    IntM1D    ForSim(4, 3); SetSV(ForSim, 3, 4, 5, 6);

    // IntM1D no pins - Pass (using SimulateValue)
    clearBinResults();
    int testNum     = 61010; // starting testNum
    int lastTestNum = 61040; // last logged testNum
    TR          = UTL_DLOG::ArrayLS(ForSim, testNum);
    CHECK_EQUAL(TM_PASS,           TR);
    CHECK_EQUAL(true,              GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt + 4,       DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,            DD_PT::Rec.GetType());
    CHECK_EQUAL(false,             DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",           DD_PT::Rec.GetComment());
    CHECK_EQUAL(lastTestNum,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(IVal[3],           DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(LL[3],             DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LH[3],             DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(lastTestNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(LimitArrayLSUnsignedDG)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    //// Test DLOG ON
    enableDlog();

    TMResultM   TR(TM_FAIL);
    UnsignedM1D UVal(4, 30); SetSV(UVal, 30, 40, 50, 60);
    UnsignedM1D LL(4, 20);   SetSV(LL,   20, 30, 40, 50);
    UnsignedM1D LH(4, 40);   SetSV(LH,   40, 50, 60, 70);

    // use this as TestValue to verify value comes from sim value
    UnsignedM1D ForSim(4, 3); SetSV(ForSim, 3, 4, 5, 6);

    // UnsignedM1D with pins - Pass
    clearBinResults();
    int testNum     = 71010; // starting testNum
    int lastTestNum = 71040; // last logged testNum
    TR              = UTL_DLOG::ArrayLS(FOURP, UVal, testNum);
    StringS comment = DD_PT::Rec.GetComment();
    DatalogData::AppendPinNameToTestText(DD_PT::Rec.GetPins(), comment);
    CHECK_EQUAL(TM_PASS,           TR);
    CHECK_EQUAL(true,              GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt + 4,       DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(PGD,               DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1/P03",       comment);
    CHECK_EQUAL(lastTestNum,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(UVal[3],           DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test));
    CHECK_EQUAL(LL[3],             DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LH[3],             DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(lastTestNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(LimitArrayLSMixedTypesDG)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    //// Test DLOG ON
    enableDlog();

    TMResultM TR(TM_FAIL);
    IntM1D       IVal(4, 30); SetSV(IVal, 30, 40, 50, 60);
    IntM1D       ILL(4, 20);  SetSV(ILL,  20, 30, 40, 50);
    IntM1D       ILH(4, 40);  SetSV(ILH,  40, 50, 60, 70);
    UnsignedM1D  UVal(4, 30); SetSV(UVal, 30, 40, 50, 60);
    UnsignedM1D  ULL(4, 20);  SetSV(ULL,  20, 30, 40, 50);
    UnsignedM1D  ULH(4, 40);  SetSV(ULH,  40, 50, 60, 70);

    // use this as TestValue to verify value comes from sim value
    IntM1D      IForSim(4, 3); SetSV(IForSim, 3, 4, 5, 6);
    UnsignedM1D UForSim(4, 3); SetSV(UForSim, 3, 4, 5, 6);

    // IntM value, FloatM1D limits, with pins - Pass
    clearBinResults();
    int testNum     = 51100; // starting testNum
    int lastTestNum = 51400; // last logged testNum
    TR              = UTL_DLOG::ArrayLS(FOURP, IVal, testNum);
    StringS comment = DD_PT::Rec.GetComment();
    DatalogData::AppendPinNameToTestText(DD_PT::Rec.GetPins(), comment);
    CHECK_EQUAL(TM_PASS,           TR);
    CHECK_EQUAL(true,              GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt + 4,       DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,            DD_PT::Rec.GetType());
    CHECK_EQUAL(PGD,               DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1/P03",       comment);
    CHECK_EQUAL(lastTestNum,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(IVal[3],           DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(50,            DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(70,            DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(lastTestNum).GetResult());

    // UnsignedM1D value, FloatM1D limits, no pins - Pass
    clearBinResults();
    TR = UTL_DLOG::ArrayLS(UVal, "Name_51100");
    CHECK_EQUAL(TM_PASS,           TR);
    CHECK_EQUAL(true,              GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt + 4,       DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(false,             DD_PT::Rec.GetPins().Valid());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",           DD_PT::Rec.GetComment());
    CHECK_EQUAL(lastTestNum,       DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(UVal[3],           DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test));
    CHECK_EQUAL(50,            DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(70,            DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(lastTestNum).GetResult());

}

//-----------------------------------------------------------------------------
TEST(InitForLimitArrayOfTestsDG)
{
    if (!ValidToTest)
        return;

    PGA = "ChanA1Pin"; CHECK(PGA.Valid());
    PGB = "ChanB2Pin"; CHECK(PGB.Valid());
    PGC = "ChanC3Pin"; CHECK(PGC.Valid());
    PGD = "ChanD4Pin"; CHECK(PGD.Valid());

    if (PGA.Valid() && PGB.Valid() && PGC.Valid() && PGD.Valid())
        SetSVS(PGA1, PGA, PGB, PGC, PGD);
    else
        ValidToTest = false;
}

//-----------------------------------------------------------------------------
TEST(LimitDlogArrayOfFloatDG)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    // Force Arrays
    ArrayOfBasicVar FM1(4);
    SetSVS(FM1, FloatM(30), FloatM(40), FloatM(50), FloatM(60));
    ArrayOfBasicVar FD1(4);
    SetSVS(FD1, FloatM1D(1, 30), FloatM1D(2, 40), FloatM1D(3, 50), FloatM1D(4, 60));

    // Limit Arrays
    ArrayOfFloatM LLM(4); SetSVS(LLM, 20, 30, 40, 50);
    ArrayOfFloatM LHM(4); SetSVS(LHM, 40, 50, 60, 70);
    ArrayOfFloatM1D LLD(4);
    SetSVS(LLD, FloatM1D(1, 20), FloatM1D(2, 30), FloatM1D(3, 40), FloatM1D(4, 50));
    ArrayOfFloatM1D LHD(4);
    SetSVS(LHD, FloatM1D(1, 40), FloatM1D(2, 50), FloatM1D(3, 60), FloatM1D(4, 70));
    FloatM1D LL1(4, 50); SetSV(LL1, 50, 50, 70, 50);
    
    TMResultM TR(TM_FAIL);

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    //// Test DLOG ON
    enableDlog();

    // Array of FloatM - Pass  muti-limits
    clearBinResults();
    int testNum     = 51100; // starting testNum
    int lastTestNum = 51400; // last logged testNum
    TR              = UTL_DLOG::ArrayLS(PGA1, FM1, testNum);
    CHECK_EQUAL(TM_PASS,            TR);
    CHECK_EQUAL(true,               GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt + 4,        DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr);  
    CHECK_EQUAL(DlogEUT::LastPtr,   DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(PGD,                DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",                DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",            DD_PT::Rec.GetComment());
    CHECK_EQUAL(lastTestNum,        DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,               DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,               DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,               DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FM1[3].GetFloatM(), DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(50,             DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(70,             DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                 LimitStruct(lastTestNum).GetResult());

    // Array of FloatM1D - Pass  multi-limits.
    clearBinResults();
    testNum     = 51500; // starting testNum
    lastTestNum = 51800; // last logged testNum
    TR          = UTL_DLOG::ArrayLS(PGA1, FD1, testNum);
    CHECK_EQUAL(TM_PASS,              TR);
    CHECK_EQUAL(true,                 GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt + 4,          DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr);    
    CHECK_EQUAL(DlogEUT::LastPtr,     DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,             DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGD,                  DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",                  DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",              DD_PTA::Rec.GetComment());
    CHECK_EQUAL(lastTestNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,                 DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,                 DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,                 DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(FD1[3].GetFloatM1D(), DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LL1,               DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LHD[3],               DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,                   LimitStruct(lastTestNum).GetResult());

    // IncrementBy TestNumber test: Array of FloatM1D - Pass multi-limits
    clearBinResults();
    FloatM lastVal(FD1[3].GetFloatM1D()[SITE_1][3]);
    testNum     = 51210; // starting testNum
    lastTestNum = 51240; // last used testNum
    TR          = UTL_DLOG::ArrayLS(PGA1, FD1, testNum);
    StringS comment = DD_PT::Rec.GetComment();
    DatalogData::AppendPinNameToTestText(DD_PT::Rec.GetPins(), comment);
    CHECK_EQUAL(TM_PASS,           TR);
    CHECK_EQUAL(true,              GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt + 10,      DlogEUT::CallCnt); callCnt += 10;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,          DD_PT::Rec.GetType());
    CHECK_EQUAL(PGD[3],            DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1/" + PGD[3], comment);
    CHECK_EQUAL(lastTestNum + 3,   DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(lastVal,           DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(LLD[3][3],         DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LHD[3][3],         DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(testNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(LimitDlogArrayOfIntDG)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    // Force Arrays
    ArrayOfBasicVar FM1(4); // Should pass
    SetSVS(FM1, IntM(30), IntM(40), IntM(50), IntM(60));
    ArrayOfBasicVar FD1(4); // Should pass
    SetSVS(FD1, IntM1D(1, 30), IntM1D(2, 40), IntM1D(3, 50), IntM1D(4, 60));

    // Limit Arrays
    ArrayOfIntM LLM(4); SetSVS(LLM, 20, 30, 40, 65);
    ArrayOfIntM LHM(4); SetSVS(LHM, 40, 50, 60, 70);
    ArrayOfIntM1D LLD(4);
    SetSVS(LLD, IntM1D(1, 20), IntM1D(2, 30), IntM1D(3, 40), IntM1D(4, 50));
    ArrayOfIntM1D LHD(4);
    SetSVS(LHD, IntM1D(1, 40), IntM1D(2, 50), IntM1D(3, 60), IntM1D(4, 70));
    
    TMResultM TR(TM_FAIL);

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    // Test DLOG ON
    enableDlog();

    // Array of IntM mulit-limits
    clearBinResults();
    int testNum     = 62010; // starting testNum
    int lastTestNum = 62040; // last logged testNum
    TR = UTL_DLOG::ArrayLS(PGA1, FM1, testNum);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt + 4,      DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(PGD,              DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(lastTestNum,      DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FM1[3].GetIntM(), DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(LLM[3],           DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LHM[3],           DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(lastTestNum).GetResult());

    // Array of IntM1D multi-limits
    clearBinResults();
    testNum     = 62210; // starting testNum
    lastTestNum = 62240; // last logged testNum
    TR = UTL_DLOG::ArrayLS(PGA1, FD1, testNum);
    CHECK_EQUAL(TM_PASS,            TR);
    CHECK_EQUAL(true,               GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt + 4,        DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr);  
    CHECK_EQUAL(DlogEUT::LastPtr,   DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,             DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGD,                DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",                DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",            DD_PTA::Rec.GetComment());
    CHECK_EQUAL(lastTestNum,        DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,               DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,               DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,               DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(FD1[3].GetIntM1D(), DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LLD[3],             DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LHD[3],             DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,                 LimitStruct(lastTestNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(LimitDlogArrayOfUnsignedDG)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    // Force Arrays
    ArrayOfBasicVar FM1(4); // Should pass
    SetSVS(FM1, UnsignedM(30), UnsignedM(40), UnsignedM(50), UnsignedM(60));
    ArrayOfBasicVar FD1(4); // Should pass
    SetSVS(FD1, UnsignedM1D(1, 30), UnsignedM1D(2, 40), UnsignedM1D(3, 50), UnsignedM1D(4, 60));

    // Limit Arrays
    ArrayOfUnsignedM LLM(4); SetSVS(LLM, 20, 30, 40, 50);
    ArrayOfUnsignedM LHM(4); SetSVS(LHM, 40, 50, 60, 70);
    ArrayOfUnsignedM1D LLD(4);
    SetSVS(LLD, UnsignedM1D(1, 20), UnsignedM1D(2, 30), UnsignedM1D(3, 40), UnsignedM1D(4, 50));
    ArrayOfUnsignedM1D LHD(4);
    SetSVS(LHD, UnsignedM1D(1, 40), UnsignedM1D(2, 50), UnsignedM1D(3, 60), UnsignedM1D(4, 70));
    
    TMResultM TR(TM_FAIL);

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    // Test DLOG ON
    enableDlog();

    // Array of UnsignedM multi-limits
    clearBinResults();
    int testNum     = 71010; // starting testNum
    int lastTestNum = 71040; // last logged testNum
    TR = UTL_DLOG::ArrayLS(PGA1, FM1, testNum);
    CHECK_EQUAL(TM_PASS,               TR);
    CHECK_EQUAL(true,                  GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt + 4,           DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr);     
    CHECK_EQUAL(DlogEUT::LastPtr,      DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,               DD_PT::Rec.GetType());
    CHECK_EQUAL(PGD,                   DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",                   DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",               DD_PT::Rec.GetComment());
    CHECK_EQUAL(lastTestNum,           DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,                  DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,                  DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,                  DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FM1[3].GetUnsignedM(), DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test));
    CHECK_EQUAL(LLM[3],                DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LHM[3],                DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                    LimitStruct(lastTestNum).GetResult());

    // Array of UnsignedM1D  multi-limits
    clearBinResults();
    testNum     = 72210; // starting testNum
    lastTestNum = 72240; // last logged testNum
    TR = UTL_DLOG::ArrayLS(PGA1, FD1, testNum);
    CHECK_EQUAL(TM_PASS,                 TR);
    CHECK_EQUAL(true,                    GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt + 4,             DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr);       
    CHECK_EQUAL(DlogEUT::LastPtr,        DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,                 DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGD,                     DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",                     DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",                 DD_PTA::Rec.GetComment());
    CHECK_EQUAL(lastTestNum,             DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,                    DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,                    DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,                    DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(FD1[3].GetUnsignedM1D(), DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LLD[3],                  DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LHD[3],                  DD_PTA::Rec.GetUnsignedValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,                      LimitStruct(lastTestNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(LimitDlogArrayOfMixedTypesDG)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    // Force Arrays of mixed types
    ArrayOfBasicVar FM1(4);
    SetSVS(FM1, FloatM(30), IntM(40), IntM(50), UnsignedM(60));
    ArrayOfBasicVar FD1(4);
    SetSVS(FD1, FloatM1D(1, 30), UnsignedM1D(2, 40), FloatM1D(3, 50), IntM1D(4, 60));

    // Limit Arrays
    ArrayOfFloatM LLM(4); SetSVS(LLM, 20, 30, 40, 50);
    ArrayOfFloatM LHM(4); SetSVS(LHM, 40, 50, 60, 70);
    ArrayOfFloatM1D LLD(4);
    SetSVS(LLD, FloatM1D(1, 20), FloatM1D(2, 30), FloatM1D(3, 40), FloatM1D(4, 50));
    ArrayOfFloatM1D LHD(4);
    SetSVS(LHD, FloatM1D(1, 40), FloatM1D(2, 50), FloatM1D(3, 60), FloatM1D(4, 70));
    FloatM1D LL1(4, 50); SetSV(LL1, 50, 50, 70, 50);

    TMResultM TR(TM_FAIL);

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    //// Test DLOG ON
    enableDlog();

    // Array of M - Pass multi-limits
    clearBinResults();
    int testNum     = 51100; // starting testNum
    int lastTestNum = 51400; // last logged testNum
    TR              = UTL_DLOG::ArrayLS(PGA1, FM1, testNum);
    CHECK_EQUAL(TM_PASS,               TR);
    CHECK_EQUAL(true,                  GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt + 4,           DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr);     
    CHECK_EQUAL(DlogEUT::LastPtr,      DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_UINT,               DD_PT::Rec.GetType());
    CHECK_EQUAL(PGD,                   DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",                   DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",               DD_PT::Rec.GetComment());
    CHECK_EQUAL(lastTestNum,           DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,                  DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,                  DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,                  DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FM1[3].GetUnsignedM(), DD_PT::Rec.GetUnsignedValue(DatalogParametric::Test));
    CHECK_EQUAL(50,                    DD_PT::Rec.GetUnsignedValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(70,                    DD_PT::Rec.GetUnsignedValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                    LimitStruct(lastTestNum).GetResult());

    // Array of M1D - Pass  multi-limits
    clearBinResults();
    testNum     = 51500; // starting testNum
    lastTestNum = 51800; // last logged testNum
    TR          = UTL_DLOG::ArrayLS(PGA1, FD1, testNum);
    CHECK_EQUAL(TM_PASS,            TR);
    CHECK_EQUAL(true,               GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt + 4,        DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr);  
    CHECK_EQUAL(DlogEUT::LastPtr,   DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,             DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGD,                DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",                DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",            DD_PTA::Rec.GetComment());
    CHECK_EQUAL(lastTestNum,        DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,               DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,               DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,               DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(FD1[3].GetIntM1D(), DD_PTA::Rec.GetIntValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LL1,                DD_PTA::Rec.GetIntValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LHD[3],             DD_PTA::Rec.GetIntValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,                 LimitStruct(lastTestNum).GetResult());

    // IncrementBy TestNumber test: Array of M1D - Pass multi-limits
    clearBinResults();
    FloatM lastVal(FD1[3].GetIntM1D()[SITE_1][3]);
    testNum     = 51210; // starting testNum
    lastTestNum = 51240; // last used testNum
    TR          = UTL_DLOG::ArrayLS(PGA1, FD1, testNum);
    StringS comment = DD_PT::Rec.GetComment();
    DatalogData::AppendPinNameToTestText(DD_PT::Rec.GetPins(), comment);
    CHECK_EQUAL(TM_PASS,           TR);
    CHECK_EQUAL(true,              GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt + 10,      DlogEUT::CallCnt); callCnt += 10;
    CHECK      (DlogEUT::LastPtr); 
    CHECK_EQUAL(DlogEUT::LastPtr,  DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,            DD_PT::Rec.GetType());
    CHECK_EQUAL(PGD[3],            DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",               DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1/" + PGD[3], comment);
    CHECK_EQUAL(lastTestNum + 3,   DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,              DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(lastVal,           DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(LLD[3][3],         DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LHD[3][3],         DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                LimitStruct(testNum).GetResult());

    //// Test DLOG FAIL
    enableFailOnlyDlog();

    // Array of M1D - Fail  multi-limits
    clearBinResults();
    FloatM failVal(FD1[2].GetFloatM1D()[SITE_1][0]);
    testNum     = 54100; // starting testNum
    int failTestNum = 54300; // failed testNum
    TR          = UTL_DLOG::ArrayLS(PGA1, FD1, testNum);
    CHECK_EQUAL(TM_FAIL,              TR);
    CHECK_EQUAL(true,                 GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt + 1,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);    
    CHECK_EQUAL(DlogEUT::LastPtr,     DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,             DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGC,                  DD_PTA::Rec.GetPins());
    CHECK_EQUAL("A",                  DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Fail1",              DD_PTA::Rec.GetComment());
    CHECK_EQUAL(failTestNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,                 DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(false,                DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,                 DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(FD1[2].GetFloatM1D(), DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test));
    CHECK_EQUAL(UTL_VOID,             DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LLD[2],               DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,                   LimitStruct(failTestNum).GetResult());
    CHECK_EQUAL(TM_PASS,              LimitStruct(testNum).GetResult());
}

//-----------------------------------------------------------------------------
TEST(LimitDlogArrayOfMixedConfigDG)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    // Force Arrays of mixed config
    ArrayOfBasicVar FD1(4), FD2(4);
    SetSVS(FD1, FloatM(30), FloatM1D(2,40), FloatM1D(4,50), IntM1D(2,60));
    SetSVS(FD2, FloatM(30), FloatM1D(2,40), FloatM1D(4,80), IntM1D(2,60));

    // Limit Arrays
    ArrayOfFloatM LLM(4); SetSVS(LLM, 20, 30, 40, 50);
    ArrayOfFloatM LHM(4); SetSVS(LHM, 40, 50, 60, 70);

    // Pin list
    ArrayOfPinML PGA2(4);
    SetSVS(PGA2, PGA, PGB, PGD, PGB);
    
    TMResultM TR(TM_FAIL);

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    //// Test DLOG ON
    enableDlog();

    // Pass  multi-limits
    clearBinResults();
    FloatM lastVal(FD1[3].GetIntM1D()[SITE_1][0]);
    int testNum     = 91000; // starting testNum
    int lastTestNum = 91050; // last logged testNum
    TR          = UTL_DLOG::ArrayLS(PGA2, FD1, testNum);
    StringS comment = DD_PT::Rec.GetComment();
    DatalogData::AppendPinNameToTestText(DD_PT::Rec.GetPins(), comment);
    CHECK_EQUAL(TM_PASS,            TR);
    CHECK_EQUAL(true,               GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt + 9,        DlogEUT::CallCnt); callCnt += 9;
    CHECK      (DlogEUT::LastPtr);  
    CHECK_EQUAL(DlogEUT::LastPtr,   DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_INT,             DD_PT::Rec.GetType());
    CHECK_EQUAL(PGB[1],             DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",                DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1/P05",        comment);
    CHECK_EQUAL(lastTestNum,        DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,               DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,               DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,               DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(lastVal,            DD_PT::Rec.GetIntValue(DatalogParametric::Test));
    CHECK_EQUAL(LLM[3],             DD_PT::Rec.GetIntValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LHM[3],             DD_PT::Rec.GetIntValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                 LimitStruct(lastTestNum).GetResult());

    //// Test DLOG FAIL
    enableFailOnlyDlog();

   // Fail  multi-limits
    clearBinResults();
    FloatM failVal(FD2[2].GetFloatM1D()[SITE_1][0]);
    testNum = 91000;
    int failTestNum = 91033; // last failed testNum
    TR              = UTL_DLOG::ArrayLS(PGA2, FD2, testNum);
    comment = DD_PT::Rec.GetComment();
    DatalogData::AppendPinNameToTestText(DD_PT::Rec.GetPins(), comment);
    CHECK_EQUAL(TM_FAIL,            TR);
    CHECK_EQUAL(true,               GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt + 4,        DlogEUT::CallCnt); callCnt += 4;
    CHECK      (DlogEUT::LastPtr);  
    CHECK_EQUAL(DlogEUT::LastPtr,   DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,           DD_PT::Rec.GetType());
    CHECK_EQUAL(PGD[3],             DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",                DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Fail1/P15",        comment);
    CHECK_EQUAL(failTestNum,        DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,               DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,               DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,               DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(failVal,            DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(LLM[2],             DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(LHM[2],             DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,                 LimitStruct(91030).GetResult());
}

//-----------------------------------------------------------------------------
TEST(LimitDlogFuncDG)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    TMResultM TR(TM_PASS), TRes;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    //// Test DLOG ON
    enableDlog();

    // test passing
    clearBinResults();
    TR          = TM_PASS;
    int testNum = 4010;
    TRes        = UTL_DLOG::FunctionalLS(TR, testNum);
    CHECK_EQUAL(TR,               TRes);
    CHECK_EQUAL(true,             GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(++callCnt,        DlogEUT::CallCnt);
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(false,            DD_FT::Rec.GetPins().Valid());
    CHECK_EQUAL("Comment1",       DD_FT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_FT::Rec.GetTestID());
    CHECK_EQUAL(TRes,             LimitStruct(testNum).GetResult());

    // test failing
    clearBinResults();
    TR      = TM_FAIL;
    testNum = 4020;
    TRes    = UTL_DLOG::FunctionalLS(TR, "Name_4020");
    CHECK_EQUAL(TR,               TRes);
    CHECK_EQUAL(true,             GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(++callCnt,        DlogEUT::CallCnt);
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(false,            DD_FT::Rec.GetPins().Valid());
    CHECK_EQUAL("Comment2",       DD_FT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_FT::Rec.GetTestID());
    CHECK_EQUAL(TRes,             LimitStruct(testNum).GetResult());

    // test passing and failing
    clearBinResults();
    TR         = TM_PASS;
    TR[SITE_2] = TM_FAIL;
    testNum    = 4030;
    LimitStruct limit4030(testNum);
    TRes       = UTL_DLOG::FunctionalLS(TR, limit4030);
    CHECK_EQUAL(TR,               TRes);
    CHECK_EQUAL(true,             GetBinResults(PBin1Obj, FBin1Obj));
    CHECK_EQUAL(++callCnt,        DlogEUT::CallCnt);
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(false,            DD_FT::Rec.GetPins().Valid());
    CHECK_EQUAL("Comment3",       DD_FT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_FT::Rec.GetTestID());
    CHECK_EQUAL(TRes,             limit4030.GetResult());

    //// Test DLOG FAIL
    enableFailOnlyDlog();

    // test passing (using SimulateValue)
    clearBinResults();
    TR      = TM_PASS;
    testNum = 4015;
    TRes    = UTL_DLOG::FunctionalLS(UTL_VOID, testNum);
    CHECK_EQUAL(TR,               TRes);
    CHECK_EQUAL(true,             GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt);
    CHECK_EQUAL(TRes,             LimitStruct(testNum).GetResult());

    // test failing
    clearBinResults();
    TR      = TM_FAIL;
    testNum = 4020;
    TRes    = UTL_DLOG::FunctionalLS(TR, testNum);
    CHECK_EQUAL(TR,               TRes);
    CHECK_EQUAL(true,             GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(++callCnt,        DlogEUT::CallCnt);
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(false,            DD_FT::Rec.GetPins().Valid());
    CHECK_EQUAL("Comment2",       DD_FT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_FT::Rec.GetTestID());
    CHECK_EQUAL(TRes,             LimitStruct(testNum).GetResult());

    // test passing and failing
    // also test LimitStruct's test result is accumulated correctly by failing site 1
    clearBinResults();
    TR         = TM_PASS;
    TR[SITE_1] = TM_FAIL;
    testNum    = 4030;
    TRes       = UTL_DLOG::FunctionalLS(TR, limit4030);
    CHECK_EQUAL(TR,               TRes);
    CHECK_EQUAL(true,             GetBinResults(FBin1Obj, PBin1Obj));
    CHECK_EQUAL(++callCnt,        DlogEUT::CallCnt);
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(false,            DD_FT::Rec.GetPins().Valid());
    CHECK_EQUAL("Comment3",       DD_FT::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_FT::Rec.GetTestID());
    CHECK_EQUAL(TM_FAIL,          limit4030.GetResult()); // accumulated result

    //// Test DLOG OFF
    disableDlog();

    // test passing (using SimulateValue)
    clearBinResults();
    TR      = TM_PASS;
    testNum = 4016;
    TRes    = UTL_DLOG::FunctionalLS(UTL_VOID, testNum);
    CHECK_EQUAL(TR,               TRes);
    CHECK_EQUAL(true,             GetBinResults(PBin1Obj, PBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt);
    CHECK_EQUAL(TRes,             LimitStruct(testNum).GetResult());

    // test failing
    clearBinResults();
    TR      = TM_FAIL;
    testNum = 4020;
    TRes    = UTL_DLOG::FunctionalLS(TR, testNum);
    CHECK_EQUAL(TR,               TRes);
    CHECK_EQUAL(true,             GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt);
    CHECK_EQUAL(TRes,             LimitStruct(testNum).GetResult());

    // test passing and failing
    clearBinResults();
    TR         = TM_PASS;
    TR[SITE_2] = TM_FAIL;
    TRes       = UTL_DLOG::FunctionalLS(TR, limit4030);
    CHECK_EQUAL(true,             GetBinResults(PBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt);
    CHECK_EQUAL(TM_FAIL,          limit4030.GetResult()); // accumulated result

    // test for the pass result when FailOverRide is on
    EV_FILTER_TYPE save = EV_CURTP->GetFailOverRideFilter(); // save filter
    EV_CURTP->SetFailOverRideFilter(EV_FILTER_ON);           // turn on
    TR         = TM_FAIL;
    CHECK_EQUAL(TM_PASS, UTL_DLOG::FunctionalLS(TR, 4020));
    TR         = TM_PASS;
    TR[SITE_2] = TM_FAIL;
    CHECK_EQUAL(TM_PASS, UTL_DLOG::FunctionalLS(TR, limit4030));
    EV_CURTP->SetFailOverRideFilter(save);                   // restore filter

    //// ExpectedResult test

    // test expected pass
    clearBinResults();
    TR      = TM_PASS;
    testNum = 4040;
    TRes    = UTL_DLOG::FunctionalLS(TR, testNum, ER_PASS);
    CHECK_EQUAL(TM_PASS,          TRes);
    CHECK_EQUAL(true,             GetBinResults(0, 0)); // no pass bin
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt);
    CHECK_EQUAL(TRes,             LimitStruct(testNum).GetResult());

    // test expected fail
    clearBinResults();
    testNum = 4050;
    TRes    = UTL_DLOG::FunctionalLS(TR, testNum, ER_FAIL, true);
    CHECK_EQUAL(TM_FAIL,          TRes); // flipped result
    CHECK_EQUAL(true,             GetBinResults(FBin1Obj, FBin1Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt);
    CHECK_EQUAL(TRes,             LimitStruct(testNum).GetResult());

    // test don't care
    clearBinResults();
    testNum = 4060;
    ExpectedResultS exp  = ER_DONT_CARE;
    BoolS           dlog = true;
    TRes    = UTL_DLOG::FunctionalLS(TR, testNum, exp, dlog);
    CHECK_EQUAL(TM_PASS,          TRes);
    CHECK_EQUAL(true,             GetBinResults(0, 0));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt);
    CHECK_EQUAL(TRes,             LimitStruct(testNum).GetResult());

    // test QA bin is selected in ILQA
    IsILQARunning = true;
    clearBinResults();
    TR      = TM_FAIL;
    testNum = 2210;
    TRes    = DLOG.FunctionalLS(TR, testNum);
    CHECK_EQUAL(TR,               TRes);
    CHECK_EQUAL(true,             GetBinResults(FBin3Obj, FBin3Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt);
    CHECK_EQUAL(TRes,             LimitStruct(testNum).GetResult());
    IsILQARunning = false;
}

//-----------------------------------------------------------------------------
TEST(LimitDlogSingleIntPriorityBinDG)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    // Test DLOG ON
    enableDlog();
    CHECK_EQUAL(callCnt, DlogEUT::CallCnt); ++callCnt;

    // ParametricTest
    TMResultM TR(TM_FAIL);
    IntM      IVal(9);

    // IntM no pins - Pass
    clearBinResults();
    int testNum = 4000;
    TR = UTL_DLOG::ValueLS(IVal, testNum);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(PBin2Obj, PBin2Obj));

    // Should keep above bin
    IVal = 5;
    TR = UTL_DLOG::ValueLS(IVal, testNum);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(PBin2Obj, PBin2Obj));

    // Should give fail bin
    IVal = 11;
    TR = UTL_DLOG::ValueLS(IVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin2Obj, FBin2Obj));

    // should give previous bin
    IVal = 13;
    TR = UTL_DLOG::ValueLS(IVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin2Obj, FBin2Obj));

    UTL_LimitTable *limitTable = (UTL_LimitTable *) EV_CURTP -> GetActiveLimitTable ();
    if (limitTable) limitTable->GetFileHeader()->SetBinPriority( LimitTableFileHeader::ExecutionOrder);

    // IntM no pins - Pass
    clearBinResults();
    IVal = 9;
    TR = UTL_DLOG::ValueLS(IVal, testNum);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(PBin2Obj, PBin2Obj));

    // should give this bin
    IVal = 5;
    TR = UTL_DLOG::ValueLS(IVal, testNum);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(PBin1Obj, PBin1Obj));

    // should give this bin
    IVal = 11;
    TR = UTL_DLOG::ValueLS(IVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin2Obj, FBin2Obj));

    // should give above bin since old way doesn't update fail bin.
    IVal = 13;
    TR = UTL_DLOG::ValueLS(IVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin2Obj, FBin2Obj));

    // put back default state
    if (limitTable) limitTable->GetFileHeader()->SetBinPriority( LimitTableFileHeader::SoftBin);
}


//-----------------------------------------------------------------------------
TEST(LimitDlogSingleFloatRequireQA)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    ClearBlockTestNumbers();

    // Test DLOG ON
    enableDlog();
    CHECK_EQUAL(callCnt, DlogEUT::CallCnt); ++callCnt;

    // ParametricTest
    TMResultM TR(TM_FAIL);
    FloatM    FVal(5);

    // FloatM with pins - NO FAIL ILQA But No Bin
    // Will use 1st set of Limits
    IsILQARunning = true;
    clearBinResults();
    FVal = -1;
    TR   = UTL_DLOG::ValueLS(PGA, FVal, 112100);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(NULL, NULL)); 
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(112100,           DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal,             DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(FloatM(2),     DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(8),     DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(112100).GetResult());
    IsILQARunning = false;

    // FloatM with pins - FAIL ILQA Bin and Require QA Limits
    IsILQARunning = true;
    UTL_LimitTable *limitTable = (UTL_LimitTable *) EV_CURTP -> GetActiveLimitTable ();
    if (limitTable) limitTable->GetFileHeader()->SetQALimitsRequired(true);
    clearBinResults();
    FVal = -3;
    TR   = UTL_DLOG::ValueLS(PGA, FVal, 112100);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin3Obj, FBin3Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(112100,           DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal,             DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(FloatM(-2),     DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(12),     DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(112100).GetResult());
    IsILQARunning = false;
    if (limitTable) limitTable->GetFileHeader()->SetQALimitsRequired(false);


   // init test results, clear the fails from above.
    void initializeTestLimitResults();
    initializeTestLimitResults();

    // FloatM with pins - PASS ILQA Bin and Require QA Limits
    IsILQARunning = true;
    if (limitTable) limitTable->GetFileHeader()->SetQALimitsRequired(true);
    clearBinResults();
    FVal = -1;
    TR   = UTL_DLOG::ValueLS(PGA, FVal, 112100);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(NULL, NULL));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PT::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PT::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PT::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PT::Rec.GetComment());
    CHECK_EQUAL(112100,           DD_PT::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::Test));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::LowLimit));
    CHECK_EQUAL(true,             DD_PT::Rec.Valid(DatalogParametric::HighLimit));
    CHECK_EQUAL(FVal,             DD_PT::Rec.GetFloatValue(DatalogParametric::Test));
    CHECK_EQUAL(FloatM(-2),     DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(12),     DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(112100).GetResult());
    IsILQARunning = false;
    if (limitTable) limitTable->GetFileHeader()->SetQALimitsRequired(false);

}

//-----------------------------------------------------------------------------
TEST(LimitDlogArrayFloatRequireQA)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    DlogEUT::CallCnt = 0;
    int callCnt = 0;

    ClearBlockTestNumbers();

    //// Test DLOG ON
    enableDlog();
    CHECK_EQUAL(callCnt, DlogEUT::CallCnt); ++callCnt;

    // ParametricTest
    TMResultM TR(TM_FAIL);
    FloatM1D  FVal(4, 5);
    FloatM1D  LL(4, 2);
    FloatM1D  LH(4, 8);
    FloatM1D  LL2(4, 2);
    FloatM1D  LH2(4, 8);
    FloatM1D  LL21(4, 2);
    FloatM1D  LH21(4, 8);
    FloatM1D  LLQA1(4, 2);
    FloatM1D  LHQA1(4, 8);
    SetSV(LL, 2, 3, 4, 5);
    SetSV(LH, 4, 5, 6, 7);
    SetSV(LL2, 0, 1, 2, 3);
    SetSV(LH2, 6, 7, 8, 9);
    SetSV(LL21, 0, 1, 2, 3);
    SetSV(LH21, 10, 11, 12, 13);
    SetSV(LLQA1, -1, 0, 1, 2);
    SetSV(LHQA1, 7, 8, 9, 10);

    // FloatM1D with pins - FAIL ILQA and Require QA Limts
    IsILQARunning = true;
    UTL_LimitTable *limitTable = (UTL_LimitTable *) EV_CURTP -> GetActiveLimitTable ();
    if (limitTable) limitTable->GetFileHeader()->SetQALimitsRequired(true);
    clearBinResults();
    SetSV(FVal, 8, 9, 10, 11);
    int testNum = 11010;
    TR          = UTL_DLOG::ValueLS(PGA, FVal, testNum);
    CHECK_EQUAL(TM_FAIL,          TR);
    CHECK_EQUAL(true,             GetBinResults(FBin3Obj, FBin3Obj));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(FVal,             DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LLQA1,            DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LHQA1,            DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
    CHECK_EQUAL(FVal.GetSize(),   DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));
    CHECK_EQUAL(LLQA1.GetSize(),  DD_PTA::Rec.GetNumValues(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LHQA1.GetSize(),  DD_PTA::Rec.GetNumValues(DatalogParametricArray::HighLimit));
    IsILQARunning = false;
    if (limitTable) limitTable->GetFileHeader()->SetQALimitsRequired(false);

   // init test results, clear the fails from above.
    void initializeTestLimitResults();
    initializeTestLimitResults();

    // FloatM1D with pins - PASS ILQA and Require QA Limts
    IsILQARunning = true;
    if (limitTable) limitTable->GetFileHeader()->SetQALimitsRequired(true);
    clearBinResults();
    SetSV(FVal, 6, 7, 8, 9);
    TR          = UTL_DLOG::ValueLS(PGA, FVal, testNum);
    CHECK_EQUAL(TM_PASS,          TR);
    CHECK_EQUAL(true,             GetBinResults(NULL, NULL));
    CHECK_EQUAL(callCnt,          DlogEUT::CallCnt); ++callCnt;
    CHECK      (DlogEUT::LastPtr);
    CHECK_EQUAL(DlogEUT::LastPtr, DlogEUT::LastValidPtr);
    CHECK_EQUAL(SV_FLOAT,         DD_PTA::Rec.GetType());
    CHECK_EQUAL(PGA,              DD_PTA::Rec.GetPins());
    CHECK_EQUAL("V",              DD_PTA::Rec.GetUnits());
    CHECK_EQUAL("Pass1",          DD_PTA::Rec.GetComment());
    CHECK_EQUAL(testNum,          DD_PTA::Rec.GetTestID());
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::Test));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(true,             DD_PTA::Rec.Valid(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(FVal,             DD_PTA::Rec.GetFloatValue(DatalogParametricArray::Test));
    CHECK_EQUAL(LLQA1,            DD_PTA::Rec.GetFloatValue(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LHQA1,            DD_PTA::Rec.GetFloatValue(DatalogParametricArray::HighLimit));
    CHECK_EQUAL(TR,               LimitStruct(testNum).GetResult());
    CHECK_EQUAL(FVal.GetSize(),   DD_PTA::Rec.GetNumValues(DatalogParametricArray::Test));
    CHECK_EQUAL(LLQA1.GetSize(),  DD_PTA::Rec.GetNumValues(DatalogParametricArray::LowLimit));
    CHECK_EQUAL(LHQA1.GetSize(),  DD_PTA::Rec.GetNumValues(DatalogParametricArray::HighLimit));
    IsILQARunning = false;
    if (limitTable) limitTable->GetFileHeader()->SetQALimitsRequired(false);
}

//-----------------------------------------------------------------------------
TEST(LimitStructWithHolesDG)
{
    CHECK(ValidToTest);
    if (!ValidToTest)
        return;

    size_t count = DD_PT::Count;

    // Test 4 limits
    int testNum = 4240;
    TMResultM TR;

    TR = UTL_DLOG::ValueLS(FloatM(1.5), testNum);
    CHECK_EQUAL(TM_FAIL, TR);
    CHECK_EQUAL(FloatM(5),  DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(10), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(++count, DD_PT::Count);

    TR = UTL_DLOG::ValueLS(FloatM(2.5), testNum);
    CHECK_EQUAL(TM_PASS, TR);
    CHECK_EQUAL(FloatM(5),  DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(10), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(++count, DD_PT::Count);

    TR = UTL_DLOG::ValueLS(FloatM(3.5), testNum);
    CHECK_EQUAL(TM_PASS, TR);
    CHECK_EQUAL(FloatM(5),  DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(10), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(++count, DD_PT::Count);

    TR = UTL_DLOG::ValueLS(FloatM(4.5), testNum);
    CHECK_EQUAL(TM_PASS, TR);
    CHECK_EQUAL(FloatM(5),  DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(10), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(++count, DD_PT::Count);

    TR = UTL_DLOG::ValueLS(FloatM(5.5), testNum);
    CHECK_EQUAL(TM_PASS, TR);
    CHECK_EQUAL(FloatM(5),  DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(10), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(++count, DD_PT::Count);

    // Test 4 limits, 3rd column empty
    testNum = 4250;

    TR = UTL_DLOG::ValueLS(FloatM(1.5), testNum);
    CHECK_EQUAL(TM_FAIL, TR);
    CHECK_EQUAL(FloatM(5),  DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(10), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(++count, DD_PT::Count);

    TR = UTL_DLOG::ValueLS(FloatM(2.5), testNum);
    CHECK_EQUAL(TM_PASS, TR);
    CHECK_EQUAL(FloatM(5),  DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(10), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(++count, DD_PT::Count);

    TR = UTL_DLOG::ValueLS(FloatM(3.5), testNum);
    CHECK_EQUAL(TM_PASS, TR);
    CHECK_EQUAL(FloatM(5),  DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(10), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(++count, DD_PT::Count);

    TR = UTL_DLOG::ValueLS(FloatM(4.5), testNum);
    CHECK_EQUAL(TM_PASS, TR);
    CHECK_EQUAL(FloatM(5),  DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(10), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(++count, DD_PT::Count);

    TR = UTL_DLOG::ValueLS(FloatM(5.5), testNum);
    CHECK_EQUAL(TM_PASS, TR);
    CHECK_EQUAL(FloatM(5),  DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(10), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(++count, DD_PT::Count);

    // Test 4 limits, first set, rest empty
    testNum = 4260;

    TR = UTL_DLOG::ValueLS(FloatM(1.5), testNum);
    CHECK_EQUAL(TM_FAIL, TR);
    CHECK_EQUAL(FloatM(5),  DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(10), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(++count, DD_PT::Count);

    TR = UTL_DLOG::ValueLS(FloatM(2.5), testNum);
    CHECK_EQUAL(TM_FAIL, TR);
    CHECK_EQUAL(FloatM(5),  DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(10), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(++count, DD_PT::Count);

    TR = UTL_DLOG::ValueLS(FloatM(3.5), testNum);
    CHECK_EQUAL(TM_FAIL, TR);
    CHECK_EQUAL(FloatM(5),  DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(10), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(++count, DD_PT::Count);

    TR = UTL_DLOG::ValueLS(FloatM(4.5), testNum);
    CHECK_EQUAL(TM_FAIL, TR);
    CHECK_EQUAL(FloatM(5),  DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(10), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(++count, DD_PT::Count);

    TR = UTL_DLOG::ValueLS(FloatM(5.5), testNum);
    CHECK_EQUAL(TM_PASS, TR);
    CHECK_EQUAL(FloatM(5),  DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(FloatM(10), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(++count, DD_PT::Count);

    // Test 4 limits, all empty
    testNum = 4270;

    TR = UTL_DLOG::ValueLS(FloatM(1.5), testNum);
    CHECK_EQUAL(TM_NOTEST, TR);
    CHECK_EQUAL(UTL_VOID, DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(UTL_VOID, DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(++count, DD_PT::Count);

    TR = UTL_DLOG::ValueLS(FloatM(2.5), testNum);
    CHECK_EQUAL(TM_NOTEST, TR);
    CHECK_EQUAL(UTL_VOID, DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(UTL_VOID, DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(++count, DD_PT::Count);

    TR = UTL_DLOG::ValueLS(FloatM(3.5), testNum);
    CHECK_EQUAL(TM_NOTEST, TR);
    CHECK_EQUAL(UTL_VOID, DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(UTL_VOID, DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(++count, DD_PT::Count);

    TR = UTL_DLOG::ValueLS(FloatM(4.5), testNum);
    CHECK_EQUAL(TM_NOTEST, TR);
    CHECK_EQUAL(UTL_VOID, DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(UTL_VOID, DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(++count, DD_PT::Count);

    TR = UTL_DLOG::ValueLS(FloatM(5.5), testNum);
    CHECK_EQUAL(TM_NOTEST, TR);
    CHECK_EQUAL(UTL_VOID, DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit));
    CHECK_EQUAL(UTL_VOID, DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
    CHECK_EQUAL(++count, DD_PT::Count);
}

// ***************************************************************************** 

static std::string make_unit(const std::string &unit, const std::string &left = "", const std::string &right = "")
{
    static std::set<std::string> primitive_units = { "SCALAR", "ANY_REAL", "INTEGER" };
    std::string str;
    if ((left.size() > 0) && (primitive_units.find(left) == primitive_units.end())) {
        if (unit.size() == 1)
            str += unit;
        str += left;
        if (right.size() > 0) {
            if (primitive_units.find(right) == primitive_units.end()) {
                str += "/";
                str += right;
            }
            else
                str = "";
        }
    }
    return str;
}

static std::map<std::string, double> eng_units = { { "a", 1e-18 }, { "f", 1e-15 }, { "p", 1e-12 }, { "n", 1e-9 }, { "u", 1e-6 }, { "m", 1e-3 }, 
                                           { "K", 1e3 }, { "k", 1e3 }, { "M", 1e6 }, { "G", 1e9 }, { "T", 1e12 }, { "P", 1e15 }, { "E", 1e18 } };
static std::map<std::string, double> ratio_units = { { "%", 1e-2 }, { "ppm", 1e-6 } };

static double calc_base_expect(const std::string &unit)
{
    auto it1 = ratio_units.find(unit);
    return (it1 != ratio_units.end()) ? it1 -> second : 1.0;
}

static double calc_base_expect_nf(const std::string &unit)
{
    return 1.0;
}

static void SetFixMode(bool is_enabled)
{
    EV_CURTP -> set_limit_scale_level(is_enabled ? 1 : 0);
}

TEST(TestPrimitivesNoFix)
{
    static bool ShowValues = false;
    SetFixMode(false);
    double scale = 0.0, base_expect = 0.0;
    bool stat = true;
    int num_units = EV_DIM(ExprType::UnitNames);
    int ui = 0;
    static std::vector<std::string> UnitNames;
    for (int ui = 0; ui < num_units; ui++)
        if ((ExprType::UnitNames[ui] != NULL) && (strlen(ExprType::UnitNames[ui]) > 0))
            UnitNames.push_back(ExprType::UnitNames[ui]);
    static std::vector<std::string> hidden_units = { "V2", "A2", "R", "S2", "S" };           // HELP. These are hidden in the ExprType::exprUnits array
    for (int ui = 0; ui < hidden_units.size(); ui++)
        UnitNames.push_back(hidden_units[ui]);
    num_units = UnitNames.size();
    for (ui = 0; ui < num_units; ui++) {
        std::string unit = make_unit("", UnitNames[ui]);
        if (unit.size() > 0) {
            stat = isSystemDefinedUnit(unit.c_str());
            CHECK(stat == true);
            stat = isSystemDefinedUnit(unit.c_str(), &scale);
            base_expect = calc_base_expect_nf(unit);
            CHECK(stat == true);
            CHECK_CLOSE(scale, base_expect, base_expect * 1e-12);
            if (ShowValues) std::cout << "units " << unit << ", scale " << scale << std::endl;
            for (auto it1 = eng_units.begin(); it1 != eng_units.end(); ++it1) {
                unit = make_unit(it1 -> first, UnitNames[ui]);
                if (unit.size() > 1) {
                    stat = isSystemDefinedUnit(unit.c_str());
                    CHECK(stat == true);
                    stat = isSystemDefinedUnit(unit.c_str(), &scale);
                    double expect = base_expect * it1 -> second;
                    CHECK(stat == true);
                    CHECK_CLOSE(scale, expect, expect * 1e-12);
                    if (ShowValues) std::cout << "units " << unit << ", scale " << scale << std::endl;
                }
            }
            for (int zz = 0; zz < num_units; zz++) {
                if (UnitNames[zz].size() > 0) {
                    unit = make_unit("", UnitNames[ui], UnitNames[zz]);
                    if (unit.size() > 2) {
                        double base_div_expect = base_expect / calc_base_expect_nf(UnitNames[zz]);
                        stat = isSystemDefinedUnit(unit.c_str());
                        CHECK(stat == true);
                        stat = isSystemDefinedUnit(unit.c_str(), &scale);
                        CHECK(stat == true);
                        CHECK_CLOSE(scale, base_div_expect, base_div_expect * 1e-12);
                        if (ShowValues) std::cout << "units " << unit << ", scale " << scale << std::endl;
                        for (auto it2 = eng_units.begin(); it2 != eng_units.end(); ++it2) {
                            unit = make_unit(it2 -> first, UnitNames[ui], UnitNames[zz]);
                            if (unit.size() > 1) {
                                stat = isSystemDefinedUnit(unit.c_str());
                                CHECK(stat == true);
                                stat = isSystemDefinedUnit(unit.c_str(), &scale);
                                double expect = base_div_expect * it2 -> second;
                                CHECK(stat == true);
                                CHECK_CLOSE(scale, expect, expect * 1e-12);
                                if (ShowValues) std::cout << "units " << unit << ", scale " << scale << std::endl;
                           }
                        }
                    }
                }
            }
        }
    }
    stat = isSystemDefinedUnit("bogus");
    CHECK(stat == false);
    scale = 0.0;
    stat = isSystemDefinedUnit("bogus", &scale);
    CHECK(stat == false);
    CHECK(scale == 0.0);
    stat = isSystemDefinedUnit("V/bogus");
    CHECK(stat == false);
    scale = 0.0;
    stat = isSystemDefinedUnit("V/bogus", &scale);
    CHECK(stat == false);
    CHECK(scale == 0.0);
    stat = isSystemDefinedUnit("bogus/V");
    CHECK(stat == false);
    scale = 0.0;
    stat = isSystemDefinedUnit("bogus/V", &scale);
    CHECK(stat == false);
    CHECK(scale == 0.0);
}

TEST(TestPrimitivesFix)
{
    static bool ShowValues = false;
    SetFixMode(true);
    double scale = 0.0, base_expect = 0.0;
    bool stat = true;
    int num_units = EV_DIM(ExprType::UnitNames);
    int ui = 0;
    static std::vector<std::string> UnitNames;
    for (int ui = 0; ui < num_units; ui++)
        if ((ExprType::UnitNames[ui] != NULL) && (strlen(ExprType::UnitNames[ui]) > 0))
            UnitNames.push_back(ExprType::UnitNames[ui]);
    static std::vector<std::string> hidden_units = { "V2", "A2", "R", "S2", "S" };           // HELP. These are hidden in the ExprType::exprUnits array
    for (int ui = 0; ui < hidden_units.size(); ui++)
        UnitNames.push_back(hidden_units[ui]);
    num_units = UnitNames.size();
    for (ui = 0; ui < num_units; ui++) {
        std::string unit = make_unit("", UnitNames[ui]);
        if (unit.size() > 0) {
            stat = isSystemDefinedUnit(unit.c_str());
            CHECK(stat == true);
            stat = isSystemDefinedUnit(unit.c_str(), &scale);
            base_expect = calc_base_expect(unit);
            CHECK(stat == true);
            CHECK_CLOSE(scale, base_expect, base_expect * 1e-12);
            if (ShowValues) std::cout << "units " << unit << ", scale " << scale << std::endl;
            for (auto it1 = eng_units.begin(); it1 != eng_units.end(); ++it1) {
                unit = make_unit(it1 -> first, UnitNames[ui]);
                if (unit.size() > 1) {
                    stat = isSystemDefinedUnit(unit.c_str());
                    CHECK(stat == true);
                    stat = isSystemDefinedUnit(unit.c_str(), &scale);
                    double expect = base_expect * it1 -> second;
                    CHECK(stat == true);
                    CHECK_CLOSE(scale, expect, expect * 1e-12);
                    if (ShowValues) std::cout << "units " << unit << ", scale " << scale << std::endl;
                }
            }
            for (int zz = 0; zz < num_units; zz++) {
                if (UnitNames[zz].size() > 0) {
                    unit = make_unit("", UnitNames[ui], UnitNames[zz]);
                    if (unit.size() > 2) {
                        double base_div_expect = base_expect / calc_base_expect(UnitNames[zz]);
                        stat = isSystemDefinedUnit(unit.c_str());
                        CHECK(stat == true);
                        stat = isSystemDefinedUnit(unit.c_str(), &scale);
                        CHECK(stat == true);
                        CHECK_CLOSE(scale, base_div_expect, base_div_expect * 1e-12);
                        if (ShowValues) std::cout << "units " << unit << ", scale " << scale << std::endl;
                        for (auto it2 = eng_units.begin(); it2 != eng_units.end(); ++it2) {
                            unit = make_unit(it2 -> first, UnitNames[ui], UnitNames[zz]);
                            if (unit.size() > 1) {
                                stat = isSystemDefinedUnit(unit.c_str());
                                CHECK(stat == true);
                                stat = isSystemDefinedUnit(unit.c_str(), &scale);
                                double expect = base_div_expect * it2 -> second;
                                CHECK(stat == true);
                                CHECK_CLOSE(scale, expect, expect * 1e-12);
                                if (ShowValues) std::cout << "units " << unit << ", scale " << scale << std::endl;
                           }
                        }
                    }
                }
            }
        }
    }
    stat = isSystemDefinedUnit("bogus");
    CHECK(stat == false);
    scale = 0.0;
    stat = isSystemDefinedUnit("bogus", &scale);
    CHECK(stat == false);
    CHECK(scale == 0.0);
    stat = isSystemDefinedUnit("V/bogus");
    CHECK(stat == false);
    scale = 0.0;
    stat = isSystemDefinedUnit("V/bogus", &scale);
    CHECK(stat == false);
    CHECK(scale == 0.0);
    stat = isSystemDefinedUnit("bogus/V");
    CHECK(stat == false);
    scale = 0.0;
    stat = isSystemDefinedUnit("bogus/V", &scale);
    CHECK(stat == false);
    CHECK(scale == 0.0);

    SetFixMode(false);     // Leave it off by default
}

// ***************************************************************************** 
//                 tnum, dlog str,    llimit, hlimit, units,       Bin,         name,        start
typedef std::tuple<int,  std::string, double, double, std::string, std::string, std::string, bool> LSInfo;

static std::string StripSpaces(const char *cstr)
{
    std::string str;
    if ((cstr != NULL) && (cstr[0] != '\0')) {
        str = cstr;
        for (int ii = str.size() - 1; ii >= 0; --ii)
            if (str[ii] == ' ')
                str.erase(ii, 1);
    }
    return str;
}

static std::vector<LSInfo> StuffLimitInfo(const char *filename)
{
    std::vector<LSInfo> info;
    if (filename != NULL) {
        FILE *fp = fopen(filename, "r");
        if (fp != NULL) {
            char buff[8192];
            int ln = 1;
            bool start = false;
            while(fgets(buff, sizeof(buff), fp) != NULL) {
                if ((ln > 3) && (strlen(buff) > 10)) {
                    char *tok = strtok(buff, ",");
                    if (tok != NULL) {
                        LSInfo i1;
                        std::get<0>(i1) = std::stoi(tok);                 // test number
                        if ((tok = strtok(NULL, ",")) != NULL)
                            std::get<1>(i1) = tok;                        // dlog string
                        if ((tok = strtok(NULL, ",")) != NULL)
                            std::get<2>(i1) = std::stod(tok);             // low limit
                        if ((tok = strtok(NULL, ",")) != NULL)
                            std::get<3>(i1) = std::stod(tok);             // high limit
                        if ((tok = strtok(NULL, ",")) != NULL);           // sim value
                        if ((tok = strtok(NULL, ",")) != NULL)
                            std::get<4>(i1) = StripSpaces(tok);           // units
                        if ((tok = strtok(NULL, ",")) != NULL)
                            std::get<5>(i1) = StripSpaces(tok);           // software bin name
                        if ((tok = strtok(NULL, ",")) != NULL)
                            std::get<6>(i1) = StripSpaces(tok);           // LS name
                        if ((tok = strtok(NULL, ",")) != NULL);           // increment
                        if ((tok = strtok(NULL, ",")) != NULL) {          // IsEnd
                            std::string str = StripSpaces(tok);
                            if (str.size() > 0) {
                                bool is_start = start == false ? true : false;
                                std::get<7>(i1) = is_start;
				start = true;
                                bool end = str[0] == 'F' ? false : true;
                                if (end)
                                    start = false;
                            }
                            info.push_back(i1);
                        }
                    }
                }
                ln++;
            }
            fclose(fp);
        }
    }
    return info;
}

static double GetUnitScale(const char *units, bool use_fix = true)
{
    static std::map<char, double> engineering_units = { { 'a', 10e18 }, { 'f', 1e15 }, { 'p', 1e12 }, { 'n', 1e9 }, { 'u', 1e6 }, 
               { 'm', 1e3 }, { 'K', 1e-3 }, { 'k', 1e-3 }, { 'M', 1e-6 }, { 'G', 1e-9 }, { 'T', 1e-12 }, { 'P', 1e-15 }, { 'E', 1e-18 }, { '=', 1.0 } };
    static bool needs_initialized = true;
    static std::vector<std::set<std::string> > ValidTypes;
    if (needs_initialized) {
        int num_units = EV_DIM(ExprType::UnitNames);
        ValidTypes.resize(int('z') + 1);
        for (int ii = 0; ii < num_units; ii++) {
            if ((ExprType::UnitNames[ii] != NULL) && (strlen(ExprType::UnitNames[ii]) > 0)) {
                for (auto it1 = engineering_units.begin(); it1 != engineering_units.end(); ++it1) {
                    if (ExprType::UnitNames[ii][0] == it1 -> first) {
                        ValidTypes[int(it1 -> first)].insert(ExprType::UnitNames[ii]);
                        break;
                    }
                }
            }
        }
        needs_initialized = false;
    }
    static std::map<std::string, double> ratio_units = { { "%", 1e2 }, { "ppm", 1e6 } };
    if ((units != NULL) && (units[0] != '\0')) {
        auto it1 = engineering_units.find(units[0]);
        if (it1 != engineering_units.end()) {
            int index = int(units[0]);
            if ((index < ValidTypes.size()) && (ValidTypes[index].size() > 0)) {
                if (ValidTypes[index].find(units) != ValidTypes[index].end()) {
                    if (use_fix) {
                        auto it2 = ratio_units.find(units);
                        if (it2 != ratio_units.end())
                            return it2 -> second;
                    }
                    return 1.0;
                }
            }
            double scale = it1 -> second;
            std::string real_units = &units[1];
            if (use_fix) {
                auto it3 = ratio_units.find(real_units);
                if (it3 != ratio_units.end())
                    scale *= it3 -> second;
            }
            return scale;
        }
    }
    if (use_fix) {
        auto it4 = ratio_units.find(units);
        if (it4 != ratio_units.end())
            return it4 -> second;
    }
    return 1.0;
}

TEST(AllScaleLimitsNoFix)
{
    static bool ShowValues = false;
    SetFixMode(false);
    UTL_LimitTable *LT = static_cast<UTL_LimitTable *>(TR_FindSymbol("AllScaleLimits", EV_LIMIT_TABLE));
    CHECK(LT != NULL);
    if (LT != NULL) {
        TMResultM TR;
        double val, uscale2;
        bool stat;
        StringS units, runits, lunits, sval, smin, smax;
        EV_CURTP->SetActiveLimitTable(LT);
        std::vector<LSInfo> info = StuffLimitInfo("AllScaleLimits.csv");
        int nlimits = info.size();
        for (int ii = 0; ii < nlimits; ii++) {
            int tnum = std::get<0>(info[ii]);
            double scale = GetUnitScale(std::get<4>(info[ii]).c_str(), false);
            double min = std::get<2>(info[ii]) / scale;
            double max = std::get<3>(info[ii]) / scale;

            units = std::get<4>(info[ii]).c_str();
            double uscale1 = DD_PT::Rec.CalculateUnitScale(units, runits);
            if (ShowValues) std::cout << "Units " << units << ", scale0 " << scale << ", scale1 " << uscale1 << ", runits " << runits << std::endl;
            val = min + ((max - min)/2);
            TR = UTL_DLOG::ValueLS(FloatM(val), tnum);
            CHECK_EQUAL(TM_PASS, TR);
            CHECK_CLOSE(FloatM(val),  DD_PT::Rec.GetFloatValue(DatalogParametric::Test), val*1e-9);
            CHECK_CLOSE(FloatM(min),  DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit), min*1e-9);
            CHECK_CLOSE(FloatM(max), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit), max*1e-9);
            uscale2 = uscale1 != 0.0 ? uscale1 : DD_PT::Rec.CalculateAutoRangeUnitScale(units, runits, DD_PT::Rec.GetBaseSData(DatalogParametric::Test, SITE_1), DD_PT::Rec.GetBaseSData(DatalogParametric::LowLimit, SITE_1), DD_PT::Rec.GetBaseSData(DatalogParametric::HighLimit, SITE_1));
            CHECK_EQUAL(scale, uscale2);
            stat = DD_PT::Rec.FormatSVData(smin, DD_PT::Rec.GetBaseSData(DatalogParametric::LowLimit, SITE_1), 12, uscale2);
            CHECK_EQUAL(stat, true);
            CHECK_EQUAL(smin, "    0.700000");
            stat = DD_PT::Rec.FormatSVData(sval, DD_PT::Rec.GetBaseSData(DatalogParametric::Test, SITE_1), 12, uscale2);
            CHECK_EQUAL(stat, true);
            CHECK_EQUAL(sval, "    1.000000");
            stat = DD_PT::Rec.FormatSVData(smax, DD_PT::Rec.GetBaseSData(DatalogParametric::HighLimit, SITE_1), 12, uscale2);
            CHECK_EQUAL(stat, true);
            CHECK_EQUAL(smax, "    1.300000");
            if (ShowValues) std::cout << "        uscale2 " << uscale2 << ", runits " << runits << ", min " << smin << ", value " << sval << ", max " << smax << std::endl;

            val = min - ((max - min) * 1e-9);
            TR = UTL_DLOG::ValueLS(FloatM(val), tnum);
            CHECK_EQUAL(TM_FAIL, TR);
            CHECK_CLOSE(FloatM(val),  DD_PT::Rec.GetFloatValue(DatalogParametric::Test), val*1e-9);
            CHECK_CLOSE(FloatM(min),  DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit), min*1e-9);
            CHECK_CLOSE(FloatM(max), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit), max*1e-9);
            uscale2 = uscale1 != 0.0 ? uscale1 : DD_PT::Rec.CalculateAutoRangeUnitScale(units, runits, DD_PT::Rec.GetFloatValue(DatalogParametric::Test), DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
            CHECK_EQUAL(scale, uscale2);
            stat = DD_PT::Rec.FormatSVData(sval, DD_PT::Rec.GetBaseSData(DatalogParametric::Test, SITE_1), 12, uscale2);
            if (ShowValues) std::cout << "        uscale2 " << uscale2 << ", min " << smin << ", value " << sval << ", max " << smax << std::endl;
            CHECK_EQUAL(stat, true);
            CHECK_EQUAL(sval, "    0.700000");

            val = max + ((max - min) * 1e-9);
            TR = UTL_DLOG::ValueLS(FloatM(val), tnum);
            CHECK_EQUAL(TM_FAIL, TR);
            CHECK_CLOSE(FloatM(val),  DD_PT::Rec.GetFloatValue(DatalogParametric::Test), val*1e-9);
            CHECK_CLOSE(FloatM(min),  DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit), min*1e-9);
            CHECK_CLOSE(FloatM(max), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit), max*1e-9);
            uscale2 = uscale1 != 0.0 ? uscale1 : DD_PT::Rec.CalculateAutoRangeUnitScale(units, runits, DD_PT::Rec.GetFloatValue(DatalogParametric::Test), DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
            CHECK_EQUAL(scale, uscale2);
            stat = DD_PT::Rec.FormatSVData(sval, DD_PT::Rec.GetBaseSData(DatalogParametric::Test, SITE_1), 12, uscale2);
            if (ShowValues) std::cout << "        uscale2 " << uscale2 << ", min " << smin << ", value " << sval << ", max " << smax << std::endl;
            CHECK_EQUAL(stat, true);
            CHECK_EQUAL(sval, "    1.300000");
        }
    }
}

TEST(AllScaleLimitsFixed)
{
    static bool ShowValues = false;
    SetFixMode(true);
    UTL_LimitTable *LT = static_cast<UTL_LimitTable *>(TR_FindSymbol("AllScaleLimits", EV_LIMIT_TABLE));
    CHECK(LT != NULL);
    if (LT != NULL) {
        TMResultM TR;
        double val, uscale2;
        bool stat;
        StringS units, runits, lunits, sval, smin, smax;
        EV_CURTP->SetActiveLimitTable(LT);
        std::vector<LSInfo> info = StuffLimitInfo("AllScaleLimits.csv");
        int nlimits = info.size();
        for (int ii = 0; ii < nlimits; ii++) {
            int tnum = std::get<0>(info[ii]);
            double scale = GetUnitScale(std::get<4>(info[ii]).c_str());
            double min = std::get<2>(info[ii]) / scale;
            double max = std::get<3>(info[ii]) / scale;

            units = std::get<4>(info[ii]).c_str();
            double uscale1 = DD_PT::Rec.CalculateUnitScale(units, runits);
            if (ShowValues) std::cout << "Units " << units << ", scale0 " << scale << ", scale1 " << uscale1 << ", runits " << runits << std::endl;
            val = min + ((max - min)/2);
            TR = UTL_DLOG::ValueLS(FloatM(val), tnum);
            CHECK_EQUAL(TM_PASS, TR);
            CHECK_CLOSE(FloatM(val),  DD_PT::Rec.GetFloatValue(DatalogParametric::Test), val*1e-9);
            CHECK_CLOSE(FloatM(min),  DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit), min*1e-9);
            CHECK_CLOSE(FloatM(max), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit), max*1e-9);
            uscale2 = uscale1 != 0.0 ? uscale1 : DD_PT::Rec.CalculateAutoRangeUnitScale(units, runits, DD_PT::Rec.GetBaseSData(DatalogParametric::Test, SITE_1), DD_PT::Rec.GetBaseSData(DatalogParametric::LowLimit, SITE_1), DD_PT::Rec.GetBaseSData(DatalogParametric::HighLimit, SITE_1));
            CHECK_EQUAL(scale, uscale2);
            stat = DD_PT::Rec.FormatSVData(smin, DD_PT::Rec.GetBaseSData(DatalogParametric::LowLimit, SITE_1), 12, uscale2);
            CHECK_EQUAL(stat, true);
            CHECK_EQUAL(smin, "    0.700000");
            stat = DD_PT::Rec.FormatSVData(sval, DD_PT::Rec.GetBaseSData(DatalogParametric::Test, SITE_1), 12, uscale2);
            CHECK_EQUAL(stat, true);
            CHECK_EQUAL(sval, "    1.000000");
            stat = DD_PT::Rec.FormatSVData(smax, DD_PT::Rec.GetBaseSData(DatalogParametric::HighLimit, SITE_1), 12, uscale2);
            CHECK_EQUAL(stat, true);
            CHECK_EQUAL(smax, "    1.300000");
            if (ShowValues) std::cout << "        uscale2 " << uscale2 << ", runits " << runits << ", min " << smin << ", value " << sval << ", max " << smax << std::endl;

            val = min - ((max - min) * 1e-9);
            TR = UTL_DLOG::ValueLS(FloatM(val), tnum);
            CHECK_EQUAL(TM_FAIL, TR);
            CHECK_CLOSE(FloatM(val),  DD_PT::Rec.GetFloatValue(DatalogParametric::Test), val*1e-9);
            CHECK_CLOSE(FloatM(min),  DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit), min*1e-9);
            CHECK_CLOSE(FloatM(max), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit), max*1e-9);
            uscale2 = uscale1 != 0.0 ? uscale1 : DD_PT::Rec.CalculateAutoRangeUnitScale(units, runits, DD_PT::Rec.GetFloatValue(DatalogParametric::Test), DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
            CHECK_EQUAL(scale, uscale2);
            stat = DD_PT::Rec.FormatSVData(sval, DD_PT::Rec.GetBaseSData(DatalogParametric::Test, SITE_1), 12, uscale2);
            if (ShowValues) std::cout << "        uscale2 " << uscale2 << ", min " << smin << ", value " << sval << ", max " << smax << std::endl;
            CHECK_EQUAL(stat, true);
            CHECK_EQUAL(sval, "    0.700000");

            val = max + ((max - min) * 1e-9);
            TR = UTL_DLOG::ValueLS(FloatM(val), tnum);
            CHECK_EQUAL(TM_FAIL, TR);
            CHECK_CLOSE(FloatM(val),  DD_PT::Rec.GetFloatValue(DatalogParametric::Test), val*1e-9);
            CHECK_CLOSE(FloatM(min),  DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit), min*1e-9);
            CHECK_CLOSE(FloatM(max), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit), max*1e-9);
            uscale2 = uscale1 != 0.0 ? uscale1 : DD_PT::Rec.CalculateAutoRangeUnitScale(units, runits, DD_PT::Rec.GetFloatValue(DatalogParametric::Test), DD_PT::Rec.GetFloatValue(DatalogParametric::LowLimit), DD_PT::Rec.GetFloatValue(DatalogParametric::HighLimit));
            CHECK_EQUAL(scale, uscale2);
            stat = DD_PT::Rec.FormatSVData(sval, DD_PT::Rec.GetBaseSData(DatalogParametric::Test, SITE_1), 12, uscale2);
            if (ShowValues) std::cout << "        uscale2 " << uscale2 << ", min " << smin << ", value " << sval << ", max " << smax << std::endl;
            CHECK_EQUAL(stat, true);
            CHECK_EQUAL(sval, "    1.300000");
        }
    }

    SetFixMode(false);     // Leave it off by default
}

// ***************************************************************************** 

void UTL_UpdateCachedPinGroupInfo(const PinML &pins);

TEST(TestCachedPinInfo1)
{
    CHECK(DLPinCache.GetTransactionCount() > 0);
    CHECK(DLPinCache.GetAdapterboardName() == "Site2");
    int num_pins = DLPinCache.GetNumPins();
    CHECK(num_pins == 32);
    std::set<int> pin_ids;
    int ii = 0;
    for (ii = 0; ii < num_pins; ii++) {
        int pin_id = DLPinCache.GetPinIdentifier(ii);
        CHECK(pin_id >= 0);
        CHECK(pin_ids.find(pin_id) == pin_ids.end());
        pin_ids.insert(pin_id);
        CHECK(DLPinCache.GetPinName(pin_id).Length() > 0);
        CHECK(DLPinCache.GetPinPPId(pin_id).Length() == 0);
        std::string ptname("pt");
        ptname += to_string((ii / 4) + 1);
        CHECK(DLPinCache.GetPinPinType(pin_id) == ptname.c_str());
        CHECK(DLPinCache.GetPinTypeIdentifier(ptname.c_str()) >= 0);
        CHECK(DLPinCache.GetPinTypeType(ptname.c_str()).Length() > 0);
        std::set<std::string> chan_done;
        for (SiteIter s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
            StringS ch_info = DLPinCache.GetPinChannelName(pin_id, *s1);
            CHECK(ch_info.Length() > 0);
            if (ch_info.Length() > 0) {
                CHECK(chan_done.find((const char *)ch_info) == chan_done.end());
                chan_done.insert((const char *)ch_info);
            }
        }
    }
    int num_with_name = 0;   // The tests above add anonymous pin groups into the caching. Verifiy some are named.
    int ngroups = DLPinCache.GetNumPinGroups();
    CHECK(ngroups > 0);
    for (ii = 0; ii < ngroups; ii++) {
        int group_id = DLPinCache.GetPinGroupIdentifier(ii);
        if (DLPinCache.GetGroupName(group_id).Length() > 0)
            num_with_name++;
        int npins = DLPinCache.GetNumPinsInGroup(group_id);
        CHECK(npins > 0);
        for (int zz = 0; zz < npins; zz++) {
            int pin_id = DLPinCache.GetPinIdentifier(group_id, zz);
            CHECK(DLPinCache.GetPinName(pin_id).Length() > 0);
        }
    }
    CHECK(num_with_name > 0);
}

TEST(TestCachedPinInfo2)
{
    Loadboard* lb = (Loadboard *)TR_FindSymbol("Site3", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb == NULL)
        return;

    EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
    CHECK(DLPinCache.GetTransactionCount() > 1);
    CHECK(DLPinCache.GetAdapterboardName() == "Site3");
    int num_pins = DLPinCache.GetNumPins();
    CHECK(num_pins == 32);
    std::set<int> pin_ids;
    int ii = 0;
    for (ii = 0; ii < num_pins; ii++) {
        int pin_id = DLPinCache.GetPinIdentifier(ii);
        CHECK(pin_id >= 0);
        CHECK(pin_ids.find(pin_id) == pin_ids.end());
        pin_ids.insert(pin_id);
        CHECK(DLPinCache.GetPinName(pin_id).Length() > 0);
        CHECK(DLPinCache.GetPinPPId(pin_id).Length() > 0);
        std::string ptname("pt1");
        CHECK(DLPinCache.GetPinPinType(pin_id) == ptname.c_str());
        CHECK(DLPinCache.GetPinTypeIdentifier(ptname.c_str()) >= 0);
        CHECK(DLPinCache.GetPinTypeType(ptname.c_str()).Length() > 0);
        std::set<std::string> chan_done;
        for (SiteIter s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
            StringS ch_info = DLPinCache.GetPinChannelName(pin_id, *s1);
            CHECK(ch_info.Length() > 0);
            if (ch_info.Length() > 0) {
                CHECK(chan_done.find((const char *)ch_info) == chan_done.end());
                chan_done.insert((const char *)ch_info);
            }
        }
    }
    int ngroups = DLPinCache.GetNumPinGroups();
    CHECK(ngroups > 0);
    for (ii = 0; ii < ngroups; ii++) {
        int group_id = DLPinCache.GetPinGroupIdentifier(ii);
        CHECK(DLPinCache.GetGroupName(group_id).Length() > 0);
        int npins = DLPinCache.GetNumPinsInGroup(group_id);
        CHECK(npins > 0);
        for (int zz = 0; zz < npins; zz++) {
            int pin_id = DLPinCache.GetPinIdentifier(group_id, zz);
            CHECK(DLPinCache.GetPinName(pin_id).Length() > 0);
        }
    }
}

extern void UTL_ResyncCachedPinGroupInfo();

TEST(TestCachedPinInfo3)
{
    Loadboard* lb = (Loadboard *)TR_FindSymbol("Site3", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb == NULL)
        return;

    EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
    int num_groups = 0, idrange = 0;
    // This for loop creates a bunch of transient groups that have to be cleaned up. That is done by the
    // UTL_ResyncCachedPinGroupInfo call which is called at the start_of_test event in the runtime.
    for (int loop = 0; loop < 5; loop++) {    
        int highest_id = -1;
        UTL_ResyncCachedPinGroupInfo();
        for (int ii = 0; ii < 10; ii++) {
            int mask = (ii + 13) * 37;
            StringS pg_str;
            bool not_first = false;
            for (int zz = 0; zz < DLPinCache.GetNumPins(); zz++) {
                if (mask & (1 << zz)) {
                    if (not_first)
                        pg_str += "+";
                    pg_str += DLPinCache.GetPinName(DLPinCache.GetPinIdentifier(zz));
                    not_first = true;
                }
            }
            PinML pins(pg_str);
            CHECK(pins.Valid());
            int npins = pins.GetNumPins();
            CHECK(npins > 0);
            UTL_UpdateCachedPinGroupInfo(pins);
            int group_id = DLPinCache.GetPinGroupIdentifier(pins);
            if (group_id > highest_id)
                highest_id = group_id;
            CHECK(group_id >= 0);
            if (group_id >= 0) {
                CHECK(DLPinCache.GetGroupName(group_id).Length() == 0);
                int npins2 = DLPinCache.GetNumPinsInGroup(group_id);
                CHECK(npins2 == npins);
                if (npins2 == npins) {
                    for (int pi = 0; pi < npins2; pi++) {
                        int pin_id = DLPinCache.GetPinIdentifier(group_id, pi);
                        CHECK(pin_id >= 0);
                        CHECK(DLPinCache.GetPinName(pin_id) == pins[pi].GetName());
                    }
                }
            }
        }
        if (loop == 0) {
            num_groups = DLPinCache.GetNumPinGroups();
            idrange = highest_id + 10;
        }
        else {
            CHECK(highest_id < idrange);
            CHECK(num_groups >= DLPinCache.GetNumPinGroups());
        }
    }
}

