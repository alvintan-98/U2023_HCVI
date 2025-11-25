////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#undef TC
#undef V3

#include <sstream>
#include "dlfcn.h"

#include <STDFv4Reader.h>
#include <time.h>
#include <boost/date_time/posix_time/posix_time.hpp>

#include "UTL_MidData.h"
#include "UtlDatalogMethod.h"
#include "dev/UTLDriverManager.h"
#include "UTL_ModelInterface.h"
#include "mtplib/evx_arch_name.hxx"
#include "RunTimeData.hxx"
#include "UTL_UTest.h"
#include "thread_exception.hxx"

#include "Unison.h"

#include "unit_test/LtxSutMacros.h"

extern boolean ghost_exec_object(BaseSymbol* symbol, ev_action mtype,
                                 evo_flow_entry_point epoint,
                                 UNO_Shmoo *shmoo, const ShmooPoints &points);

void ghost_exec_object(BaseSymbol* symbol, ev_action mtype, evo_flow_entry_point epoint)
{
    ghost_exec_object(symbol, mtype, epoint, NULL, ShmooPoints());
}

namespace stdf = LTXC::STDFv4;

extern boolean OutputToPH;

// Copied out of Ghost
void DoSummary()
{
    void ev_summary_event (ev_summary_param1,bool unload);

    EV_CURTP->EndOfLot();

    EV_CURTP->SetClearFinal(TRUE);  // ...clear lot counters
    EV_CURTP->SetUpdateFinal(TRUE);  // ...add Sublot totals to Lot counts
    EV_CURTP->SetClearPartial(TRUE); // ...and clear Sublot counts
    ev_summary_event (EV_OUTPUT_FINAL, false);
}

namespace ILQATestData
{
    size_t currentRun = 0;
    size_t maxRuns = 16;
    size_t ilqaCount = 0;
    size_t prodCount = 0;
    bool   sampleAllSites = false;
    bool   resetInIlqa = false;
    bool   productionMode = false;
    int    numSites = 0;
}

void emulateReportError()
{
    // emulate CriticalError in UTL_ErrorLog::ProcessErrorLog
    // because ReportError behaves different in the unit test
    if (ILQATestData::productionMode)
        tr_sp->reset_flag = EVs_RUNTIME_ERROR;
    else // engineering mode
        throw LTXC::Exception::ResetExecution();
}

TEST(ILQA)
{
    CHECK(EV_CURTP->GetActiveLoadboard());
    BaseSymbol *flow = TR_FindSymbol("ILQAFlow1", EV_NEW_FLOW);
    CHECK(flow);

    std::stringstream prodStrmSTDF, ilqaStrmSTDF;

    std::stringstream prodStrmASCII,ilqaStrmASCII;

    UTLDatalogMethod::SetOutputStream(0, prodStrmASCII);
    UTLDatalogMethod::SetOutputStream(1, ilqaStrmASCII);
    UTLDatalogMethod::SetOutputStream(2, prodStrmSTDF);
    UTLDatalogMethod::SetOutputStream(3, ilqaStrmSTDF);
    
    std::ofstream prodOut("Production.std");
    std::ofstream ilqaOut("ILQA.std");
    UTLDatalogMethod::SetOutputStream(4, prodOut);
    UTLDatalogMethod::SetOutputStream(5, ilqaOut);
    
    EV_CURTP -> SetDLogFilterExpr( 0, "Dlog:FilterOn" );
    EV_CURTP -> SetDLogFilterExpr( 1, "Dlog:FilterOn" );

    LimitTable table("ILQALimitTable1");
    FlowControlInfo info = table.GetFlowControlInfo();

    for(size_t it = 0; it < ILQATestData::maxRuns; ++it)
    {
        ILQATestData::currentRun = it;
        ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);
    }

    // Check that production ran maxRuns times
    CHECK_EQUAL(ILQATestData::prodCount, ILQATestData::maxRuns);
    // Check that ILQA ran StopAfter times
    CHECK_EQUAL(ILQATestData::ilqaCount, info.QAStopAfter);
    
    DoSummary();

    CHECK(!prodStrmSTDF.str().empty());
    CHECK(!ilqaStrmSTDF.str().empty());

    if (0 && !prodStrmSTDF.str().empty())
    {
        stdf::Reader prodReader(prodStrmSTDF);
        stdf::Reader::record_ptr_type cur;
        
        while (!prodReader.eof() && (cur = prodReader.NextRecord()))
        {
            std::cout << "PROD: " << cur->Type() << std::endl;
        }
    }
    if (0 && !ilqaStrmSTDF.str().empty())
    {
        stdf::Reader ilqaReader(ilqaStrmSTDF);
        stdf::Reader::record_ptr_type cur;
        
        while (!ilqaReader.eof() && (cur = ilqaReader.NextRecord()))
        {
            std::cout << "ILQA: " << cur->Type() << std::endl;
        }
    }

    UTLDatalogMethod::ClearOutputStream(0);
    UTLDatalogMethod::ClearOutputStream(1);
    UTLDatalogMethod::ClearOutputStream(2);
    UTLDatalogMethod::ClearOutputStream(3);
    UTLDatalogMethod::ClearOutputStream(4);
    UTLDatalogMethod::ClearOutputStream(5);
}

TEST(ILQA_SampleAllSites)
{
    CHECK(EV_CURTP->GetActiveLoadboard());
    BaseSymbol *flow = TR_FindSymbol("ILQAFlow1", EV_NEW_FLOW);
    CHECK(flow);

    std::stringstream prodStrmSTDF, ilqaStrmSTDF;
    std::stringstream prodStrmASCII;

    std::ofstream ilqaStrmASCII;
    ilqaStrmASCII.open("ilqaAscii.txt", ios::trunc);

    UTLDatalogMethod::SetOutputStream(0, prodStrmASCII);
    UTLDatalogMethod::SetOutputStream(1, ilqaStrmASCII);
    UTLDatalogMethod::SetOutputStream(2, prodStrmSTDF);
    UTLDatalogMethod::SetOutputStream(3, ilqaStrmSTDF);
    
    std::ofstream prodOut("Production.std");
    std::ofstream ilqaOut("ILQA.std");
    UTLDatalogMethod::SetOutputStream(4, prodOut);
    UTLDatalogMethod::SetOutputStream(5, ilqaOut);
    
    EV_CURTP -> SetDLogFilterExpr( 0, "Dlog:FilterOn" );
    EV_CURTP -> SetDLogFilterExpr( 1, "Dlog:FilterOn" );

    LimitTable table("ILQALimitTable1");

    table.SetQASampleAllSites(true);
    ILQATestData::sampleAllSites = true;
    ILQATestData::prodCount = 0;
    ILQATestData::ilqaCount = 0;

    FlowControlInfo info = table.GetFlowControlInfo();

    for(size_t it = 0; it < ILQATestData::maxRuns; ++it)
    {
        ILQATestData::currentRun = it;
        ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);
    }

    // Check that production ran maxRuns times
    CHECK_EQUAL(ILQATestData::prodCount, ILQATestData::maxRuns);
    // Check that ILQA ran StopAfter times
    CHECK_EQUAL(ILQATestData::ilqaCount, info.QAStopAfter + 1);
    
    DoSummary();

    CHECK(!prodStrmSTDF.str().empty());
    CHECK(!ilqaStrmSTDF.str().empty());

    ilqaStrmASCII.close();
    // compare ignoring lines with TIME or USER NAME
    CHECK(system("diff -I TIME -I \"USER NAME\" ilqaAscii.gold ilqaAscii.txt") == 0);

    UTLDatalogMethod::ClearOutputStream(0);
    UTLDatalogMethod::ClearOutputStream(1);
    UTLDatalogMethod::ClearOutputStream(2);
    UTLDatalogMethod::ClearOutputStream(3);
    UTLDatalogMethod::ClearOutputStream(4);
    UTLDatalogMethod::ClearOutputStream(5);

    ILQATestData::sampleAllSites = false;
}

// The sample bin is an ILQA setting
// When it is set, only the set sample bin will count toward the pass count
// And only the sites that are binned to sample bin will be used for the ILQA subflow
// This is tested by having both bins for this subflow be pass bins, but one is the ILQA sample bin
// This means this test should act identically to the test above in terms of counts.
TEST(ILQASampleBin)
{
    BaseSymbol *flowPtr = TR_FindSymbol("ILQASampleBinFlow1", EV_NEW_FLOW);
    CHECK(flowPtr);
    BaseSymbol *tablePtr = TR_FindSymbol("ILQASampleBinLimitTable1", EV_LIMIT_TABLE);
    CHECK(tablePtr);

    EV_CURTP->SetActiveLimitTable(tablePtr);
    EV_CURTP->SetActiveNewFlow(flowPtr);

    std::stringstream ascii;

    // Keep an ASCII datalog on to hide summary/etc messages
    UTLDatalogMethod::SetOutputStream(0, ascii);
    EV_CURTP -> SetDLogFilterExpr( 1, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 2, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 3, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 4, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 5, "Dlog:FilterOff" );

    LimitTable table("ILQASampleBinLimitTable1");
    FlowControlInfo info = table.GetFlowControlInfo();

    ILQATestData::prodCount = ILQATestData::ilqaCount = 0;

    for(size_t it = 0; it < ILQATestData::maxRuns; ++it)
    {
        ILQATestData::currentRun = it;
        ghost_exec_object(flowPtr, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);
    }

    // Check that production ran maxRuns times
    CHECK_EQUAL(ILQATestData::prodCount, ILQATestData::maxRuns);
    // Check that ILQA ran StopAfter times
    CHECK_EQUAL(ILQATestData::ilqaCount, info.QAStopAfter);

    UTLDatalogMethod::ClearOutputStream(0);
}

namespace SamplingTestData
{
    bool ran = false;
}

TEST(Sampling)
{
    BaseSymbol *flow = TR_FindSymbol("SamplingFlow1", EV_NEW_FLOW);
    CHECK(flow);
    BaseSymbol *table = TR_FindSymbol("SamplingLimitTable1", EV_LIMIT_TABLE);
    CHECK(table);

    EV_CURTP->SetActiveLimitTable(table);
    EV_CURTP->SetActiveNewFlow(flow);

    std::stringstream ascii;

    // Keep an ASCII datalog on to hide summary/etc messages
    UTLDatalogMethod::SetOutputStream(0, ascii);
    EV_CURTP -> SetDLogFilterExpr( 1, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 2, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 3, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 4, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 5, "Dlog:FilterOff" );

    LimitStruct ls("SamplingStruct1");
    int startAfter = ls.GetSamplingStartAfter();
    int interval = ls.GetSamplingInterval();

    // First run to initialize limit struct cache    
    ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);

    size_t siteCount = UTL::SelectedSites.GetNumSites();
    size_t run = 0;

    // subtract siteCount because StartAfterCounter already decremented by siteCount due to the run above.
    for(size_t it = siteCount; it < startAfter-siteCount; it += siteCount)    {
        SamplingTestData::ran = false;
        ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);
        CHECK(SamplingTestData::ran);
    }

    // If the interval is 2, expect every other to sample
    // 3 would be 2 runs then a sample, etc.
    // The first run after startafter devices should begin as skipping
    size_t intervalCountdown = 0;

    for(size_t it = 0; it < 20; ++it)
    {
        SamplingTestData::ran = false;

        ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);

        if (SamplingTestData::ran)
        {
            CHECK_EQUAL(0, intervalCountdown);
            intervalCountdown = interval;
        }
        else
        {
            CHECK(intervalCountdown > 0);
        }

        intervalCountdown -= siteCount;
    }

    UTLDatalogMethod::ClearOutputStream(0);
}

namespace EndOfSiteRunInfo
{
    bool ran = false;
    int runNum = 0;
    int getNumActiveSites() 
    {
        SiteIter siteItr;
        int numActiveSites = 0;
        for (siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        	++numActiveSites;
        return numActiveSites;
    }
}

TEST(EndOfSite)
{
    BaseSymbol *endSiteFlow = TR_FindSymbol("OnEndSite1", EV_NEW_FLOW);
    CHECK(endSiteFlow);

    std::stringstream ascii;

    // Keep an ASCII datalog on to hide summary/etc messages
    UTLDatalogMethod::SetOutputStream(0, ascii);
    EV_CURTP -> SetDLogFilterExpr( 1, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 2, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 3, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 4, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 5, "Dlog:FilterOff" );

    EV_CURTP -> SetActiveNewFlow(endSiteFlow);

    for (int index = 0; index < 3; index++)
    {
        ghost_exec_object(endSiteFlow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);

        CHECK((index == 2) ? !EndOfSiteRunInfo::ran : EndOfSiteRunInfo::ran);
        if (index == 0)
            CHECK(EndOfSiteRunInfo::getNumActiveSites() == 1);
        else if (index == 1)
            CHECK(EndOfSiteRunInfo::getNumActiveSites() == 3);
        EndOfSiteRunInfo::ran = false;
    }
    CHECK(EndOfSiteRunInfo::getNumActiveSites() == 4);
    CHECK(EndOfSiteRunInfo::runNum == 2);
    UTLDatalogMethod::ClearOutputStream(0);
}

namespace EndOfSiteData
{
    std::ostringstream msgStrm;
    bool               dump = false;

    void checkActiveDigital(const std::string &msg)
    {
        if (!dump)
            return;

        BaseSymbol *obj = EV_CURTP->GetActiveDigital();
        msgStrm << msg << ": ";
        if (obj)
            msgStrm << string(obj->GetName());
        msgStrm << " ActiveSites=" << ActiveSites << std::endl;
    }
}

TEST(EndOfSiteValidate)
{
    BaseSymbol *flow = TR_FindSymbol("OnEndSiteValidate", EV_NEW_FLOW);
    CHECK(flow);

    // Keep an ASCII datalog on to hide summary/etc messages
    std::stringstream ascii;
    UTLDatalogMethod::SetOutputStream(0, ascii);
    EV_CURTP->SetDLogFilterExpr(1, "Dlog:FilterOff");
    EV_CURTP->SetDLogFilterExpr(2, "Dlog:FilterOff");
    EV_CURTP->SetDLogFilterExpr(3, "Dlog:FilterOff");
    EV_CURTP->SetDLogFilterExpr(4, "Dlog:FilterOff");
    EV_CURTP->SetDLogFilterExpr(5, "Dlog:FilterOff");

    EV_CURTP->SetActiveNewFlow(flow);

    // gets error for SpecPairs
    ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);

    // delete SpecPairs and gets error for PatSetup
    EVO_SharedFlowNode *node = static_cast<EVO_SharedFlowNode *>(TR_FindSymbol("TestGroup_2"));
    CHECK(node);
    node->DeleteSpecPair(static_cast<EVO_Spec *>(TR_FindSymbol("DCSpec")));
    ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);

    // change entry object to SyncTable and gets an error
    UTL_UTest *test = node->GetTestGroupExecObj(); CHECK(test);
    CHECK(test->PutSetupObject(EVT_ON_ENTRY, TR_FindSymbol("SyncTable_1"), 0));
    ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);

    // delete SyncTable entry object and gets error for Mask
    CHECK(test->DelSetupObject(EVT_ON_ENTRY, 0));
    ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);

    // delete Mask entry object
    CHECK(test->DelSetupObject(EVT_MASK, 0));

    // enable fast binning to check it's ignored
    CHECK_EQUAL(false, EVO_TestProgData::GetTestProgData()->GetFastBinning());
    const_cast<EVO_TestProgData *>(EVO_TestProgData::GetTestProgData())->SetFastBinning(true);
    CHECK_EQUAL(true, EVO_TestProgData::GetTestProgData()->GetFastBinning());

    // execute without errors
    EndOfSiteData::dump = true;
    ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);

    std::ostringstream expected;
    expected << "TestFunc_1: PatSetup_1 ActiveSites=SITE_1,SITE_2,SITE_3,SITE_4" << std::endl
             << "TestFunc_2: PatSetup_1 ActiveSites=SITE_1,SITE_2,SITE_3,SITE_4" << std::endl
             << "EndSiteFunc_1:  ActiveSites=SITE_4" << std::endl
             << "TestFunc_1: PatSetup_1 ActiveSites=SITE_1,SITE_2,SITE_3,SITE_4" << std::endl;
    CHECK_EQUAL(expected.str(), EndOfSiteData::msgStrm.str());

    // enable BypassOnEndSite
    EV_CURTP->SetBypassOnEndSite(true);

    // enable ContinueOnFail of the 2nd block of TestGroup_1
    node = static_cast<EVO_SharedFlowNode *>(TR_FindSymbol("TestGroup_1")); CHECK(node);
    UUT_Block *block = node->GetTestGroupExecObj()->GetBlock(1); CHECK(block);
    block->ChangeBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL, "TRUE");

    // execute again and verify OnEndSite is not executed
    EndOfSiteData::msgStrm.str(""); // clear stream
    ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);

    std::ostringstream expected2;
    expected2 << "TestFunc_1: PatSetup_1 ActiveSites=SITE_1,SITE_2,SITE_3,SITE_4" << std::endl
              << "TestFunc_2: PatSetup_1 ActiveSites=SITE_1,SITE_2,SITE_3,SITE_4" << std::endl
              << "TestFunc_1: PatSetup_1 ActiveSites=SITE_1,SITE_2,SITE_3,SITE_4" << std::endl;
    CHECK_EQUAL(expected2.str(), EndOfSiteData::msgStrm.str());

    UTLDatalogMethod::ClearOutputStream(0);
}

TEST(DatalogMIRTest)
{   
    StringS time_str = "Thu Jan 25 15:14:22 2000";
    TestProg.SetLotInfo("StartTime", time_str);
    CHECK(EV_CURTP->GetActiveLoadboard());
    BaseSymbol *flow = TR_FindSymbol("ILQAFlow1", EV_NEW_FLOW);
    CHECK(flow);

    std::stringstream stdfStrm;

    UTLDatalogMethod::SetOutputStream(2, stdfStrm);
    EV_CURTP -> SetDLogFilterExpr( 2, "Dlog:FilterOn" );
    
    EV_CURTP -> SetDLogFilterExpr( 0, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 1, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 3, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 4, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 5, "Dlog:FilterOff" );

    ILQATestData::currentRun = 0;
    ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);
    DoSummary();

    CHECK(!stdfStrm.str().empty());

    if (!stdfStrm.str().empty())
    {
        stdf::Reader prodReader(stdfStrm);
        stdf::Reader::record_ptr_type cur;
        
        while (!prodReader.eof() && (cur = prodReader.NextRecord()))
        {

            if (cur->Type() != stdf::Record::MIR)
                continue;
            stdf::MIR_struct const & mir = cur->Get<stdf::MIR_struct>();
            CHECK(mir.SETUP_T != mir.START_T);
            tm time_info = {0};
            ::strptime(time_str, "%a %b %d %H:%M:%S %Y", &time_info); 
            boost::posix_time::ptime pt = boost::posix_time::ptime_from_tm(time_info); 
            boost::posix_time::ptime epoch(boost::gregorian::date(1970,1,1));
            boost::posix_time::time_duration::sec_type sec = (pt - epoch).total_seconds();
            CHECK(mir.SETUP_T == sec);
            break;
        }
    }

    UTLDatalogMethod::ClearOutputStream(2);
}


//*************************************************************************************
// The DatalogGDRTest unit test validates the STDFV4_GDR API's in their ability to 
// insert single instances of a corresponding data type into the GDR_array.  Unlike their 
// predecessor, SetGenericData(const ArrayOfBasicVar &data), each new API in the series is 
// expected to append a value to the existing data rather than insert all new data. 


// VerifyGDR() - models the data insertion APIs by writing data types into a stringstream
//            and later reading the stream to confim the success of their insertion.
//     params - flow: BaseSymbol instance of the test flow, which is later used in the  
//                  execution of the ghost_exec_object function.
//              gdrObj: GDR_struct instance used to call the methods for tracking the 
//                  progressive size of the GDR array
//              basePtr: instance of STDFV4_GDR's base class, STDFV4_BaseRecord, which models
//                  the insertion of data into GDR_array by writing the values to a stringstream.
//              dataType: string value representing the data type being inserted into GDR_array
//     return - retVal: boolean value that returns true if all values are successfully appended
//              to the GDR_array
void VerifyGDR(BaseSymbol *flow, const stdf::GDR_struct &gdrObj, STDFV4_BaseRecord &basePtr) 
{  
    IMPORT_UT_CONTEXT();
    // initialize the structures needed to test the data insertion API      
    std::stringstream stdfStrm;
    UTLDatalogMethod::SetOutputStream(2, stdfStrm);
    ILQATestData::currentRun = 0;                             
     
    // write the data value to the stringstream model of the GDR_array
    ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);  
    STDFV4Interface::Write(basePtr);
    DoSummary();
    
    // read from the stringstream to verify the correct insertion of data into the array
    if (!stdfStrm.str().empty())
    {
        stdf::Reader prodReader(stdfStrm); 
        stdf::Reader::record_ptr_type cur;  
        while (!prodReader.eof() && (cur = prodReader.NextRecord()))   
        {
            if (cur->Type() != stdf::Record::GDR)       
                continue;
            auto & rec = cur->Get<stdf::GDR_struct>();
            CHECK(rec.FLD_CNT == gdrObj.FLD_CNT);
            CHECK(rec.GEN_DATA == gdrObj.GEN_DATA);
        }
    }
    UTLDatalogMethod::ClearOutputStream(2);    //UTLDatalogMethod 
}

TEST( DatalogGDRTest )
{                                                               
    // call the unit test setup procedures
    EV_CURTP->GetActiveLoadboard();                            
    BaseSymbol *flow = TR_FindSymbol("ILQAFlow1", EV_NEW_FLOW); 
    CHECK(flow);
    
    EV_CURTP -> SetDLogFilterExpr( 2, "Dlog:FilterOn" );        
    EV_CURTP -> SetDLogFilterExpr( 0, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 1, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 3, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 4, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 5, "Dlog:FilterOff" );     
    
    // initialize class instances to access the core test methods
    stdf::GDR_struct gdr;               // monitoring the size of the GDR_array
    STDFV4_GDR GDR;                     // calling the data insertion API's
    STDFV4_BaseRecord &basePtr = GDR;   // writing values into the stringstream


    //initialize the data type instances for insertion into GDR_array
    unsigned char u1 = 20;
    unsigned short u2 = 216;
    unsigned int u4 = 227654321;
    char i1 = -23;
    signed short i2 = -248;
    signed int i4 = -2500000;
    float r4 = 26;
    double r8 = 27;
    
    //string
    const char* cn = "28";  // string - string data type constructed inside receiving function
    unsigned char cn_length = strlen(cn); 
    
    //vector of chars
    const char* bn = "abcde"; // vector data type constructed inside receiving function 
    unsigned char bn_length = strlen(bn);
    std::vector<char> bn_vec(bn, bn + bn_length);
    CHECK(int(bn_vec.size()) == int(bn_length));

    //dynamic bitset    
    //these represent the char array and bitlength parameters sent to the pushback function
    const char* dn = "teststring"; //  bitset data type constructed inside receiving function 
    unsigned short dn_length = 42;

    //create a bitset with the smallest whole number of  bytes larger than the bitlength
    int byteCount = ceil(float(dn_length)/8);
    boost::dynamic_bitset<unsigned char> dn_val { dn, dn + byteCount };
    dn_val.resize(dn_length, 0);  //resize it to the number of bits
    CHECK(dn_val.size() == dn_length);
    
    using namespace LTXC::STDFv4;
    _n1 n1 = 4;
    char n1_char = 4;
    
    //BasicVar
    IntS bv1(4);
    int arr[2] = {5,6};
    IntS1D bv3(arr);

    //Push data types to test insertion into GDR_array models  
    //unsigned char, do one point and extremes
    GDR.PushBackU1(u1);
    gdr.GEN_DATA.push_back(u1);
    gdr.FLD_CNT ++;
    std::cout << "u1 = " << unsigned(u1) << "\n";
    VerifyGDR(flow, gdr, basePtr);
    u1 = 0; // min
    GDR.PushBackU1(u1);
    gdr.GEN_DATA.push_back(u1);
    gdr.FLD_CNT ++;
    std::cout << "u1 = " << unsigned(u1) << "\n";
    VerifyGDR(flow, gdr, basePtr);
    u1 = 0xFF; // max
    GDR.PushBackU1(u1);
    gdr.GEN_DATA.push_back(u1);
    gdr.FLD_CNT ++;
    std::cout << "u1 = " << unsigned(u1) << "\n";
    VerifyGDR(flow, gdr, basePtr);
        
    //unsigned short int, do one point and extremes
    GDR.PushBackU2(u2);    
    gdr.GEN_DATA.push_back(u2);
    gdr.FLD_CNT ++;
    std::cout << "u2 = " << u2 << "\n";
    VerifyGDR(flow, gdr, basePtr);
    u2 = 0x0; // min
    GDR.PushBackU2(u2);    
    gdr.GEN_DATA.push_back(u2);
    gdr.FLD_CNT ++;
    std::cout << "u2 = " << u2 << "\n";
    VerifyGDR(flow, gdr, basePtr);
    u2 = 0xFFFF; // max
    GDR.PushBackU2(u2);    
    gdr.GEN_DATA.push_back(u2);
    gdr.FLD_CNT ++;
    std::cout << "u2 = " << u2 << "\n";
    VerifyGDR(flow, gdr, basePtr);
          
    //unsigned int, do one point and extremes
    GDR.PushBackU4(u4);     
    gdr.GEN_DATA.push_back(u4);
    gdr.FLD_CNT ++;
    std::cout << "u4 = " << u4 << "\n";
    VerifyGDR(flow, gdr, basePtr);     
    u4 = 0x0; //min
    GDR.PushBackU4(u4);     
    gdr.GEN_DATA.push_back(u4);
    gdr.FLD_CNT ++;
    std::cout << "u4 = " << u4 << "\n";
    VerifyGDR(flow, gdr, basePtr);     
    u4 = 0xFFFFFFFF; //max
    GDR.PushBackU4(u4);     
    gdr.GEN_DATA.push_back(u4);
    gdr.FLD_CNT ++;
    std::cout << "u4 = " << u4 << "\n";
    VerifyGDR(flow, gdr, basePtr);     

        
    //(signed) char, do one point and extremes
    GDR.PushBackI1(i1);    
    gdr.GEN_DATA.push_back(i1);
    gdr.FLD_CNT ++;
    std::cout << "i1 = " << int(i1) << "\n";
    VerifyGDR(flow, gdr, basePtr);
    i1 = -128; // min
    GDR.PushBackI1(i1);    
    gdr.GEN_DATA.push_back(i1);
    gdr.FLD_CNT ++;
    std::cout << "i1 = " << int(i1) << "\n";
    VerifyGDR(flow, gdr, basePtr);
    i1 = -1;
    GDR.PushBackI1(i1);    
    gdr.GEN_DATA.push_back(i1);
    gdr.FLD_CNT ++;
    std::cout << "i1 = " << int(i1) << "\n";
    VerifyGDR(flow, gdr, basePtr);
    i1 = 0;
    GDR.PushBackI1(i1);    
    gdr.GEN_DATA.push_back(i1);
    gdr.FLD_CNT ++;
    std::cout << "i1 = " << int(i1) << "\n";
    VerifyGDR(flow, gdr, basePtr);
    i1 = 127;
    GDR.PushBackI1(i1);    
    gdr.GEN_DATA.push_back(i1);
    gdr.FLD_CNT ++;
    std::cout << "i1 = " << int(i1) << "\n";
    VerifyGDR(flow, gdr, basePtr);
        
    //signed short int, do one point and extremes
    GDR.PushBackI2(i2);    
    gdr.GEN_DATA.push_back(i2);
    gdr.FLD_CNT ++;
    std::cout << "i2 = " << i2 << "\n";
    VerifyGDR(flow, gdr, basePtr);
    i2 = -32768;
    GDR.PushBackI2(i2);    
    gdr.GEN_DATA.push_back(i2);
    gdr.FLD_CNT ++;
    std::cout << "i2 = " << i2 << "\n";
    VerifyGDR(flow, gdr, basePtr);
    i2 = -1;
    GDR.PushBackI2(i2);    
    gdr.GEN_DATA.push_back(i2);
    gdr.FLD_CNT ++;
    std::cout << "i2 = " << i2 << "\n";
    VerifyGDR(flow, gdr, basePtr);
    i2 = 0;
    GDR.PushBackI2(i2);    
    gdr.GEN_DATA.push_back(i2);
    gdr.FLD_CNT ++;
    std::cout << "i2 = " << i2 << "\n";
    VerifyGDR(flow, gdr, basePtr);
    i2 = 32767;
    GDR.PushBackI2(i2);    
    gdr.GEN_DATA.push_back(i2);
    gdr.FLD_CNT ++;
    std::cout << "i2 = " << i2 << "\n";
    VerifyGDR(flow, gdr, basePtr);
        
    //signed int, do one point and extremes   
    GDR.PushBackI4(i4);     
    gdr.GEN_DATA.push_back(i4);
    gdr.FLD_CNT ++;
    std::cout << "i4 = " << i4 << "\n";
    VerifyGDR(flow, gdr, basePtr); 
    i4 = -2147483648;
    GDR.PushBackI4(i4);     
    gdr.GEN_DATA.push_back(i4);
    gdr.FLD_CNT ++;
    std::cout << "i4 = " << i4 << "\n";
    VerifyGDR(flow, gdr, basePtr); 
    i4 = -1;
    GDR.PushBackI4(i4);     
    gdr.GEN_DATA.push_back(i4);
    gdr.FLD_CNT ++;
    std::cout << "i4 = " << i4 << "\n";
    VerifyGDR(flow, gdr, basePtr); 
    i4 = 0;
    GDR.PushBackI4(i4);     
    gdr.GEN_DATA.push_back(i4);
    gdr.FLD_CNT ++;
    std::cout << "i4 = " << i4 << "\n";
    VerifyGDR(flow, gdr, basePtr); 
    i4 = 2147483647;
    GDR.PushBackI4(i4);     
    gdr.GEN_DATA.push_back(i4);
    gdr.FLD_CNT ++;
    std::cout << "i4 = " << i4 << "\n";
    VerifyGDR(flow, gdr, basePtr); 
    
    //float  
    GDR.PushBackR4(r4);              
    gdr.GEN_DATA.push_back(r4);
    gdr.FLD_CNT ++;
    std::cout << "r4\n";
    VerifyGDR(flow, gdr, basePtr);
         
    //double
    GDR.PushBackR8(r8);        
    gdr.GEN_DATA.push_back(r8);
    gdr.FLD_CNT ++;
    std::cout << "r8\n";
    VerifyGDR(flow, gdr, basePtr);
        
    //StringS
    GDR.PushBackCN( cn, cn_length);           
    gdr.GEN_DATA.push_back(cn);
    gdr.FLD_CNT ++;
    std::cout << "cn\n";
    VerifyGDR(flow, gdr, basePtr);

    //Vector of Chars
    GDR.PushBackBN(bn, bn_length);
    gdr.GEN_DATA.push_back(bn_vec);  
    gdr.FLD_CNT ++;
    VerifyGDR(flow, gdr, basePtr);  

    //dynamic bitset   
    GDR.PushBackDN(dn, dn_length);
    gdr.GEN_DATA.push_back(dn_val);
    gdr.FLD_CNT ++;
    VerifyGDR(flow, gdr, basePtr);    
    
    //char
    std::cout << "starting n1" << std::endl; 
    GDR.PushBackN1(n1_char);
    gdr.GEN_DATA.push_back(_n1(n1));         
    gdr.FLD_CNT ++;
    std::cout <<  "n1 " << int(n1_char)  <<  "\n";        
    VerifyGDR(flow, gdr, basePtr);
         
    //BasicVar
    gdr.GEN_DATA.push_back(_i4(bv1));
    gdr.FLD_CNT ++;
    std::cout << "BasicVar\n";
    GDR.PushBackGenericData(bv1);
    VerifyGDR(flow, gdr, basePtr);

    //BasicVar
    BoolM res = false;
    signed int x = 5;
    signed int y = 6;
    gdr.GEN_DATA.push_back(x);
    gdr.FLD_CNT ++;
    gdr.GEN_DATA.push_back(y);
    gdr.FLD_CNT ++;
    GDR.PushBackGenericData(bv3);
    VerifyGDR(flow, gdr, basePtr);
}
//*************************************************************************************


TEST(LotStartTimeTest)
{   
    StringS setTime_lotInfo = "Thu Mar 25 17:11:32 2016";
    CHECK(EV_CURTP->GetActiveLoadboard());
    BaseSymbol *flow = TR_FindSymbol("ILQAFlow1", EV_NEW_FLOW);
    CHECK(flow);

    // check Get/SetLotInfo
    TestProg.SetLotInfo("LotStartTime", setTime_lotInfo);
    StringS retrievedTime_lotInfo = TestProg.GetLotInfo("LotStartTime");
    CHECK(setTime_lotInfo == retrievedTime_lotInfo);

    // check Get/SetLotStartTime
    StringS setTime_lotStartTime = "Thu Feb 25 07:24:02 2017";
    EV_CURTP->SetLotStartTime(setTime_lotStartTime);
    StringS retrievedTime_lotStartTime = EV_CURTP->GetLotStartTime();
    CHECK(setTime_lotStartTime == retrievedTime_lotStartTime);
    CHECK(retrievedTime_lotStartTime != retrievedTime_lotInfo);

    std::stringstream stdfStrm;
    
    EV_CURTP -> SetDLogFilterExpr( 0, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 1, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 3, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 4, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 5, "Dlog:FilterOff" );

    EV_CURTP -> SetDLogFilterExpr( 2, "Dlog:FilterOn" );

    int MAX_LOTS = 2;
    StringS1D lotStartTimes(MAX_LOTS);
    StringS midLotCheckTime;
    // Check STDF LotStartTime and that different lots (after summary) have different times
    // LotStartTime set by datalogger, so start time changes
    for (int i = 0; i < MAX_LOTS; ++i) {
        stdfStrm.str(std::string());
        UTLDatalogMethod::SetOutputStream(2, stdfStrm);
        ILQATestData::currentRun = 0;
        ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);
        lotStartTimes[i] = TestProg.GetLotInfo("LotStartTime");
        if (i == 0) {
            // check that mid-lot, the time doesn't change
            sleep(1);   
            ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);
            midLotCheckTime = TestProg.GetLotInfo("LotStartTime");
        }
        DoSummary();
        sleep(1);  // have to sleep a second or time won't be different

        CHECK(!stdfStrm.str().empty());

        if (!stdfStrm.str().empty())
        {
            stdf::Reader prodReader(stdfStrm);
            stdf::Reader::record_ptr_type cur;
        
            while (!prodReader.eof() && (cur = prodReader.NextRecord()))
            {

                if (cur->Type() != stdf::Record::MIR)
                    continue;
                stdf::MIR_struct const & mir = cur->Get<stdf::MIR_struct>();
                tm time_info = {0};
                ::strptime(lotStartTimes[i], "%a %b %d %H:%M:%S %Y", &time_info); 
                boost::posix_time::ptime pt = boost::posix_time::ptime_from_tm(time_info); 
                boost::posix_time::ptime epoch(boost::gregorian::date(1970,1,1));
                boost::posix_time::time_duration::sec_type sec = (pt - epoch).total_seconds();
                CHECK(mir.START_T == sec);
                break;
            }
        }

        UTLDatalogMethod::ClearOutputStream(2);
    }
 
    EV_CURTP -> SetDLogFilterExpr( 2, "Dlog:FilterOff" );
    CHECK(midLotCheckTime == lotStartTimes[0]); // check that mid-lot the time didn't change
    if (lotStartTimes.Length() > 1) 
        CHECK(lotStartTimes[0] != lotStartTimes[1]); // check that lot times are different
}

TEST(DisableWaferIdIncrement)
{   
    extern void ev_start_of_wafer_event();
    extern void ev_end_of_wafer_event();

    BaseSymbol *flow = TR_FindSymbol("WaferIncFlow", EV_NEW_FLOW);
    CHECK(flow);

    EV_CURTP->SetDLogFilterExpr(0, "Dlog:FilterOn");
    EV_CURTP->SetDLogFilterExpr(1, "Dlog:FilterOff");
    EV_CURTP->SetDLogFilterExpr(2, "Dlog:FilterOff");
    EV_CURTP->SetDLogFilterExpr(3, "Dlog:FilterOff");
    EV_CURTP->SetDLogFilterExpr(4, "Dlog:FilterOff");
    EV_CURTP->SetDLogFilterExpr(5, "Dlog:FilterOff");

    std::stringstream strm1, strm2, strm3;

    // disable_wafer_increment       = false
    // force_disable_wafer_increment = false
    UTLDatalogMethod::SetOutputStream(0, strm1);
    TestProg.SetWaferId("wafer1");
    CHECK(!EV_CURTP->CheckModeControl(EVG_NoWaferIncrement));
    std::vector<std::string> expected = { "wafer1", "wafer2", "wafer3" };
    for (int idx = 0; idx < 3; ++idx) {
        ev_start_of_wafer_event();
        ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);
        ev_end_of_wafer_event();
        CHECK_EQUAL(expected[idx], EV_CURTP->GetWaferId());
    }

    int cnt = 0;
    std::string line;
    while (std::getline(strm1, line)) {
        if (line.find("WAFER ID") != std::string::npos) {
            size_t pos = line.find("wafer");
            CHECK(pos != std::string::npos);
            CHECK_EQUAL(expected[cnt++], line.substr(pos));
        }
    }
    CHECK_EQUAL(3, cnt);

    // disable_wafer_increment       = true
    // force_disable_wafer_increment = false
    UTLDatalogMethod::SetOutputStream(0, strm2);
    TestProg.SetWaferId("wafer1");
    EV_CURTP->SetModeControl(EVG_NoWaferIncrement, true);
    CHECK(EV_CURTP->CheckModeControl(EVG_NoWaferIncrement));
    for (int idx = 0; idx < 3; ++idx) {
        ev_start_of_wafer_event();
        ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);
        ev_end_of_wafer_event();
        CHECK_EQUAL(std::string("wafer1"), EV_CURTP->GetWaferId());
    }

    cnt = 0;
    while (std::getline(strm2, line)) {
        if (line.find("WAFER ID") != std::string::npos) {
            size_t pos = line.find("wafer");
            CHECK(pos != std::string::npos);
            CHECK_EQUAL("wafer1", line.substr(pos));
            ++cnt;
        }
    }
    CHECK_EQUAL(3, cnt);

    // disable_wafer_increment       = true
    // force_disable_wafer_increment = true
    unsigned32 defs, force, mask;
    EV_CURTP->GetModeControlFlags(defs, force, mask);
    unsigned32 bit = (1 << 31 - EVG_NoWaferIncrement);
    CHECK_EQUAL(bit, defs);
    CHECK_EQUAL(0,   force);
    EV_CURTP->ModifyModeControls(defs, bit, mask); // modify force
    EV_CURTP->GetModeControlFlags(defs, force, mask);
    CHECK_EQUAL(bit, defs);
    CHECK_EQUAL(bit, force);

    UTLDatalogMethod::SetOutputStream(0, strm3);
    TestProg.SetWaferId("wafer1");
    CHECK(EV_CURTP->CheckModeControl(EVG_NoWaferIncrement));
    for (int idx = 0; idx < 2; ++idx) {
        ev_start_of_wafer_event();
        ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);
        ev_end_of_wafer_event();
        CHECK_EQUAL(std::string("wafer1"), EV_CURTP->GetWaferId());
    }

    cnt = 0;
    while (std::getline(strm3, line)) {
        if (line.find("WAFER ID") != std::string::npos) {
            size_t pos = line.find("wafer");
            CHECK(pos != std::string::npos);
            CHECK_EQUAL("wafer1", line.substr(pos));
            ++cnt;
        }
    }
    CHECK_EQUAL(2, cnt);

    UTLDatalogMethod::ClearOutputStream(0);
}


static void verifyResetInILQA(stringstream &prodStrm, stringstream &ilqaStrm, int passBin, int errResetBin)
{
    IMPORT_UT_CONTEXT();

    if (!prodStrm.str().empty())
    {
        int passRuns = ILQATestData::numSites * ILQATestData::maxRuns;

        stdf::Reader prodReader(prodStrm);
        stdf::Reader::record_ptr_type cur;
        while (!prodReader.eof() && (cur = prodReader.NextRecord()))   
        {
            if (cur->Type() == stdf::Record::PRR)
            {
                auto & rec = cur->Get<stdf::PRR_struct>();
                CHECK_EQUAL(rec.HARD_BIN, passBin);
                CHECK_EQUAL(rec.SOFT_BIN, passBin);
            }
            else if (cur->Type() == stdf::Record::HBR)
            {
                auto & rec = cur->Get<stdf::HBR_struct>();
                if (rec.SITE_NUM == 0) // all sites
                {
                    if (rec.HBIN_NUM == passBin)
                        CHECK_EQUAL(rec.HBIN_CNT, passRuns);
                    else
                        CHECK_EQUAL(rec.HBIN_CNT, 0);
                }
            }
            else if (cur->Type() == stdf::Record::SBR)
            {
                auto & rec = cur->Get<stdf::SBR_struct>();
                if (rec.SITE_NUM == 0) // all sites
                {
                    if (rec.SBIN_NUM == passBin)
                        CHECK_EQUAL(rec.SBIN_CNT, passRuns);
                    else
                        CHECK_EQUAL(rec.SBIN_CNT, 0);
                }
            }
        }
    }

    if (!ilqaStrm.str().empty())
    {
        stdf::Reader prodReader(ilqaStrm);
        stdf::Reader::record_ptr_type cur;
        while (!prodReader.eof() && (cur = prodReader.NextRecord()))   
        {
            if (cur->Type() == stdf::Record::PRR)
            {
                auto & rec = cur->Get<stdf::PRR_struct>();
                CHECK_EQUAL(rec.HARD_BIN, errResetBin);
                CHECK_EQUAL(rec.SOFT_BIN, errResetBin);
            }
            else if (cur->Type() == stdf::Record::HBR)
            {
                auto & rec = cur->Get<stdf::HBR_struct>();
                if (rec.SITE_NUM == 0) // all sites
                {
                    if (rec.HBIN_NUM == errResetBin)
                        CHECK_EQUAL(rec.HBIN_CNT, ILQATestData::numSites);
                    else
                        CHECK_EQUAL(rec.HBIN_CNT, 0);
                }
            }
            else if (cur->Type() == stdf::Record::SBR)
            {
                auto & rec = cur->Get<stdf::SBR_struct>();
                if (rec.SITE_NUM == 0) // all sites
                {
                    if (rec.SBIN_NUM == errResetBin)
                        CHECK_EQUAL(rec.SBIN_CNT, ILQATestData::numSites);
                    else
                        CHECK_EQUAL(rec.SBIN_CNT, 0);
                }
            }
        }
    }
}

static void verifyResetInProd(stringstream &prodStrm, int passBin, int errResetBin)
{
    IMPORT_UT_CONTEXT();

    if (prodStrm.str().empty())
        return;

    int cnt = 0;
    stdf::Reader prodReader(prodStrm);
    stdf::Reader::record_ptr_type cur;
    while (!prodReader.eof() && (cur = prodReader.NextRecord()))   
    {
        if (cur->Type() == stdf::Record::PRR)
        {
            auto & rec = cur->Get<stdf::PRR_struct>();
            if (cnt++ < ILQATestData::numSites) // 1st flow execution
            {
                CHECK_EQUAL(rec.HARD_BIN, passBin);
                CHECK_EQUAL(rec.SOFT_BIN, passBin);
            }
            else // 2nd flow execution
            {
                CHECK_EQUAL(rec.HARD_BIN, errResetBin);
                CHECK_EQUAL(rec.SOFT_BIN, errResetBin);
            }
        }
        else if (cur->Type() == stdf::Record::HBR)
        {
            auto & rec = cur->Get<stdf::HBR_struct>();
            if (rec.SITE_NUM == 0) // all sites
            {
                if (rec.HBIN_NUM == passBin)
                    CHECK_EQUAL(rec.HBIN_CNT, ILQATestData::numSites);
                else if (rec.HBIN_NUM == errResetBin)
                    CHECK_EQUAL(rec.HBIN_CNT, ILQATestData::numSites);
                else
                    CHECK_EQUAL(rec.HBIN_CNT, 0);
            }
        }
        else if (cur->Type() == stdf::Record::SBR)
        {
            auto & rec = cur->Get<stdf::SBR_struct>();
            if (rec.SITE_NUM == 0) // all sites
            {
                if (rec.SBIN_NUM == passBin)
                    CHECK_EQUAL(rec.SBIN_CNT, ILQATestData::numSites);
                else if (rec.SBIN_NUM == errResetBin)
                    CHECK_EQUAL(rec.SBIN_CNT, ILQATestData::numSites);
                else
                    CHECK_EQUAL(rec.SBIN_CNT, 0);
            }
        }
    }
}

extern void (*onExceptionCallback)(std::exception *exception);
extern bool LtxNoLogEventInUnitTest;
extern bool utl_ghost_exec_unit_test_reset;

TEST(ILQA_ResetInFlow)
{
    LtxNoLogEventInUnitTest = true; // to remove error messages from log_event

    CHECK(EV_CURTP->GetActiveLoadboard());
    BaseSymbol *flow   = TR_FindSymbol("ILQAResetFlow", EV_NEW_FLOW); CHECK(flow);
    BaseSymbol *ltable = TR_FindSymbol("ILQAResetLimitTable", EV_LIMIT_TABLE); CHECK(ltable);
    EVO_Bin    *pbin   = (EVO_Bin *)TR_FindSymbol("Pass", EV_BIN); CHECK(pbin);
    EVO_Bin    *ebin   = (EVO_Bin *)TR_FindSymbol("evRunTimeErrorBin", EV_BIN); CHECK(ebin);
    EVO_Bin    *rbin   = (EVO_Bin *)TR_FindSymbol("evResetBin", EV_BIN); CHECK(rbin);
    EVO_BinMap *binmap = (EVO_BinMap *)TR_FindSymbol("BinMap", EV_BIN_MAP); CHECK(binmap);

    int passBin  = binmap->GetHWBin(*pbin);
    int errorBin = binmap->GetHWBin(*ebin);
    int resetBin = binmap->GetHWBin(*rbin);
    ILQATestData::numSites = ActiveSites.GetNumSites();

    // 2nd run triggers the ilqa subflow execution due to StartAfter in ILQAResetLimitTable
    // but if the 2nd production subflow gets a reset then the ilqa subflow is skipped
    ILQATestData::maxRuns = 2;

    EV_CURTP->SetActiveLimitTable(ltable);
    EV_CURTP->SetActiveNewFlow(flow);

    EV_CURTP -> SetDLogFilterExpr( 2, "Dlog:FilterOn" );
    EV_CURTP -> SetDLogFilterExpr( 3, "Dlog:FilterOn" );
    EV_CURTP -> SetDLogFilterExpr( 0, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 1, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 4, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 5, "Dlog:FilterOff" );

    //// Production mode tests - error sets tr_sp->reset_flag = EVs_RUNTIME_ERROR
    ILQATestData::productionMode = true;

    { // 1) Test reset in the ilqa subflow
        std::stringstream prodStrmSTDF, ilqaStrmSTDF;
        UTLDatalogMethod::SetOutputStream(2, prodStrmSTDF);
        UTLDatalogMethod::SetOutputStream(3, ilqaStrmSTDF);

        ILQATestData::productionMode = true;
        ILQATestData::resetInIlqa    = true;
        ILQATestData::prodCount      = 0;
        ILQATestData::ilqaCount      = 0;
        for(size_t it = 0; it < ILQATestData::maxRuns; ++it)
            ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);

        CHECK_EQUAL(ILQATestData::prodCount, ILQATestData::maxRuns);
        CHECK_EQUAL(ILQATestData::ilqaCount, 1);
        
        DoSummary();

        CHECK(!prodStrmSTDF.str().empty());
        CHECK(!ilqaStrmSTDF.str().empty());

        verifyResetInILQA(prodStrmSTDF, ilqaStrmSTDF, passBin, errorBin);

        UTLDatalogMethod::ClearOutputStream(2);
        UTLDatalogMethod::ClearOutputStream(3);
    }

    { // 2) Test reset in the production subflow
        std::stringstream prodStrmSTDF, ilqaStrmSTDF;
        UTLDatalogMethod::SetOutputStream(2, prodStrmSTDF);
        UTLDatalogMethod::SetOutputStream(3, ilqaStrmSTDF);

        ILQATestData::resetInIlqa = false;
        ILQATestData::prodCount   = 0;
        ILQATestData::ilqaCount   = 0;
        for(size_t it = 0; it < ILQATestData::maxRuns; ++it)
            ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);

        CHECK_EQUAL(ILQATestData::prodCount, ILQATestData::maxRuns);
        CHECK_EQUAL(ILQATestData::ilqaCount, 0); // ilqa not executed
        
        DoSummary();

        CHECK(!prodStrmSTDF.str().empty());
        CHECK(ilqaStrmSTDF.str().empty());

        verifyResetInProd(prodStrmSTDF, passBin, errorBin);

        UTLDatalogMethod::ClearOutputStream(2);
        UTLDatalogMethod::ClearOutputStream(3);
    }

    //// Engineering mode tests - error throws exception
    ILQATestData::productionMode = false;

    { // 3) Test reset in the ilqa subflow
        std::stringstream prodStrmSTDF, ilqaStrmSTDF;
        UTLDatalogMethod::SetOutputStream(2, prodStrmSTDF);
        UTLDatalogMethod::SetOutputStream(3, ilqaStrmSTDF);

        ILQATestData::resetInIlqa = true;
        ILQATestData::prodCount   = 0;
        ILQATestData::ilqaCount   = 0;
        bool exceptionHappened = false;
        for(size_t it = 0; it < ILQATestData::maxRuns; ++it)
        {
            try {
                ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);
            }
            catch (std::exception &ex)
            {
                exceptionHappened = true;
                onExceptionCallback(&ex); // executes HandleException in Ghost.cxx
            }
        }

        CHECK(exceptionHappened);
        CHECK_EQUAL(ILQATestData::prodCount, ILQATestData::maxRuns);
        CHECK_EQUAL(ILQATestData::ilqaCount, 1);
        
        DoSummary();

        CHECK(!prodStrmSTDF.str().empty());
        CHECK(!ilqaStrmSTDF.str().empty());

        verifyResetInILQA(prodStrmSTDF, ilqaStrmSTDF, passBin, resetBin);

        UTLDatalogMethod::ClearOutputStream(2);
        UTLDatalogMethod::ClearOutputStream(3);
    }

    { // 4) Test reset in the production subflow
        std::stringstream prodStrmSTDF, ilqaStrmSTDF;
        UTLDatalogMethod::SetOutputStream(2, prodStrmSTDF);
        UTLDatalogMethod::SetOutputStream(3, ilqaStrmSTDF);

        ILQATestData::resetInIlqa = false;
        ILQATestData::prodCount   = 0;
        ILQATestData::ilqaCount   = 0;
        bool exceptionHappened = false;
        for(size_t it = 0; it < ILQATestData::maxRuns; ++it)
        {
            try {
                ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);
            }
            catch (std::exception &ex)
            {
                exceptionHappened = true;
                onExceptionCallback(&ex); // executes HandleException in Ghost.cxx
            }
        }

        CHECK(exceptionHappened);
        CHECK_EQUAL(ILQATestData::prodCount, ILQATestData::maxRuns);
        CHECK_EQUAL(ILQATestData::ilqaCount, 0); // ilqa not executed
        
        DoSummary();

        CHECK(!prodStrmSTDF.str().empty());
        CHECK(ilqaStrmSTDF.str().empty());

        verifyResetInProd(prodStrmSTDF, passBin, resetBin);

        UTLDatalogMethod::ClearOutputStream(2);
        UTLDatalogMethod::ClearOutputStream(3);
    }
}

TEST(SPR182040)
{
    LtxNoLogEventInUnitTest = true; // to remove error messages from log_event
    utl_ghost_exec_unit_test_reset = true; // to have the recursive flag reset in ghost exec

    CHECK(EV_CURTP->GetActiveLoadboard());
    BaseSymbol *flow   = TR_FindSymbol("SPR182040Flow", EV_NEW_FLOW); CHECK(flow);
    BaseSymbol *ltable = TR_FindSymbol("SPR182040LimitTable", EV_LIMIT_TABLE); CHECK(ltable);
    EVO_Bin    *pbin   = (EVO_Bin *)TR_FindSymbol("Pass", EV_BIN); CHECK(pbin);
    EVO_Bin    *ebin   = (EVO_Bin *)TR_FindSymbol("evRunTimeErrorBin", EV_BIN); CHECK(ebin);
    EVO_Bin    *rbin   = (EVO_Bin *)TR_FindSymbol("evResetBin", EV_BIN); CHECK(rbin);
    EVO_BinMap *binmap = (EVO_BinMap *)TR_FindSymbol("BinMap", EV_BIN_MAP); CHECK(binmap);

    int passBin  = binmap->GetHWBin(*pbin);
    int errorBin = binmap->GetHWBin(*ebin);
    int resetBin = binmap->GetHWBin(*rbin);
    ILQATestData::numSites = ActiveSites.GetNumSites();

    // 2nd run triggers the ilqa subflow execution due to StartAfter in ILQAResetLimitTable
    // but if the 2nd production subflow gets a reset then the ilqa subflow is skipped
    ILQATestData::maxRuns = 2;

    EV_CURTP->SetActiveLimitTable(ltable);
    EV_CURTP->SetActiveNewFlow(flow);

    EV_CURTP -> SetDLogFilterExpr( 2, "Dlog:FilterOn" );
    EV_CURTP -> SetDLogFilterExpr( 3, "Dlog:FilterOn" );
    EV_CURTP -> SetDLogFilterExpr( 0, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 1, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 4, "Dlog:FilterOff" );
    EV_CURTP -> SetDLogFilterExpr( 5, "Dlog:FilterOff" );

    //// Production mode tests - error sets tr_sp->reset_flag = EVs_RUNTIME_ERROR
    ILQATestData::productionMode = true;

    { // 1) Test reset in the ilqa subflow
        std::stringstream prodStrmSTDF, ilqaStrmSTDF;
        UTLDatalogMethod::SetOutputStream(2, prodStrmSTDF);
        UTLDatalogMethod::SetOutputStream(3, ilqaStrmSTDF);

        ILQATestData::productionMode = true;
        ILQATestData::resetInIlqa    = true;
        ILQATestData::prodCount      = 0;
        ILQATestData::ilqaCount      = 0;
        for(size_t it = 0; it < ILQATestData::maxRuns; ++it)
            ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);

        CHECK_EQUAL(ILQATestData::prodCount, ILQATestData::maxRuns);
        CHECK_EQUAL(ILQATestData::ilqaCount, 1);
        
        DoSummary();

        CHECK(!prodStrmSTDF.str().empty());
        CHECK(!ilqaStrmSTDF.str().empty());

        verifyResetInILQA(prodStrmSTDF, ilqaStrmSTDF, passBin, errorBin);

        UTLDatalogMethod::ClearOutputStream(2);
        UTLDatalogMethod::ClearOutputStream(3);
    }

    { // 2) Test reset in the production subflow
        std::stringstream prodStrmSTDF, ilqaStrmSTDF;
        UTLDatalogMethod::SetOutputStream(2, prodStrmSTDF);
        UTLDatalogMethod::SetOutputStream(3, ilqaStrmSTDF);

        ILQATestData::resetInIlqa = false;
        ILQATestData::prodCount   = 0;
        ILQATestData::ilqaCount   = 0;
        for(size_t it = 0; it < ILQATestData::maxRuns; ++it)
            ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);

        CHECK_EQUAL(ILQATestData::prodCount, ILQATestData::maxRuns);
        CHECK_EQUAL(ILQATestData::ilqaCount, 0); // ilqa not executed
        
        DoSummary();

        CHECK(!prodStrmSTDF.str().empty());
        CHECK(ilqaStrmSTDF.str().empty());

        verifyResetInProd(prodStrmSTDF, passBin, errorBin);

        UTLDatalogMethod::ClearOutputStream(2);
        UTLDatalogMethod::ClearOutputStream(3);
    }

    //// Engineering mode tests - error throws exception
    ILQATestData::productionMode = false;

    { // 3) Test reset in the ilqa subflow
        std::stringstream prodStrmSTDF, ilqaStrmSTDF;
        UTLDatalogMethod::SetOutputStream(2, prodStrmSTDF);
        UTLDatalogMethod::SetOutputStream(3, ilqaStrmSTDF);

        ILQATestData::resetInIlqa = true;
        ILQATestData::prodCount   = 0;
        ILQATestData::ilqaCount   = 0;
        bool exceptionHappened = false;
        for(size_t it = 0; it < ILQATestData::maxRuns; ++it)
        {
            try {
                ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);
            }
            catch (std::exception &ex)
            {
                exceptionHappened = true;
                onExceptionCallback(&ex); // executes HandleException in Ghost.cxx
            }
        }

        CHECK(exceptionHappened);
        CHECK_EQUAL(ILQATestData::prodCount, ILQATestData::maxRuns);
        CHECK_EQUAL(ILQATestData::ilqaCount, 1);
        
        DoSummary();

        CHECK(!prodStrmSTDF.str().empty());
        CHECK(!ilqaStrmSTDF.str().empty());

        verifyResetInILQA(prodStrmSTDF, ilqaStrmSTDF, passBin, resetBin);

        UTLDatalogMethod::ClearOutputStream(2);
        UTLDatalogMethod::ClearOutputStream(3);
    }

    { // 4) Test reset in the production subflow
        std::stringstream prodStrmSTDF, ilqaStrmSTDF;
        UTLDatalogMethod::SetOutputStream(2, prodStrmSTDF);
        UTLDatalogMethod::SetOutputStream(3, ilqaStrmSTDF);

        ILQATestData::resetInIlqa = false;
        ILQATestData::prodCount   = 0;
        ILQATestData::ilqaCount   = 0;
        bool exceptionHappened = false;
        for(size_t it = 0; it < ILQATestData::maxRuns; ++it)
        {
            try {
                ghost_exec_object(flow, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT);
            }
            catch (std::exception &ex)
            {
                exceptionHappened = true;
                onExceptionCallback(&ex); // executes HandleException in Ghost.cxx
            }
        }

        CHECK(exceptionHappened);
        CHECK_EQUAL(ILQATestData::prodCount, ILQATestData::maxRuns);
        CHECK_EQUAL(ILQATestData::ilqaCount, 0); // ilqa not executed
        
        DoSummary();

        CHECK(!prodStrmSTDF.str().empty());
        CHECK(ilqaStrmSTDF.str().empty());

        verifyResetInProd(prodStrmSTDF, passBin, resetBin);

        UTLDatalogMethod::ClearOutputStream(2);
        UTLDatalogMethod::ClearOutputStream(3);
    }
}

TEST(Cleanup)
{
    BaseSymbol *flow1 = TR_FindSymbol("SamplingFlow1", EV_NEW_FLOW);
    BaseSymbol *flow2 = TR_FindSymbol("ILQASampleBinFlow1", EV_NEW_FLOW);

    //flow2->Destruct();
    //flow1->Destruct();

}

//-----------------------------------------------------------------------------
bool preSetup()
{
    UTL_DRIVER_MANAGER *pDM = UTL_DRIVER_MANAGER::GetDriverManager();

    // These are needed for datalog GetTestHeadType, and others.
    pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
    pDM->Initialize();

    // load system enums for TM_RESULT
    char filename[512];
    sprintf(filename, "%s/unison/ltx/methods/%s/libLTXCSystemEnums.un.so",
    getenv("CUSTOMER_DIR"), evx_arch_name());
    void *fptr = dlopen(filename, RTLD_NOW);
    if (!fptr)
    {
        std::cout << "FAILED: dlopen(" << filename << ", RTLD_NOW): " << dlerror() << std::endl;
        return false;
    }

    // Load dataloggers
    sprintf(filename, "%s/unison/ltx/methods/%s/libLTXCDatalogMethods.un.so",
            getenv("CUSTOMER_DIR"), evx_arch_name());
    fptr = dlopen(filename, RTLD_NOW);
    if (!fptr)
    {
        std::cout << "FAILED: dlopen(" << filename << ", RTLD_NOW): " << dlerror() << std::endl;
        return false;
    }

    // load my .un.so
    const char *unso = "./libExecGhostSUTLib.un.so";
    void *uptr = dlopen(unso, RTLD_NOW);
    if (!uptr)
    {
        std::cout << "FAILED: dlopen(" << unso << ", RTLD_NOW): " << dlerror() << std::endl;
        return false;
    }

    if (!UTL_MidData::InstallTableIntoSharedMemory())
    {
        std::cout << "FAILED: UTL_MidData::InstallTableIntoSharedMemory()" << std::endl;
        return false;
    }

    return true;
}

//-----------------------------------------------------------------------------
bool postSetup()
{
    // sync datalog records setup above
    extern void utl_install_dlmid();
    utl_install_dlmid();
    
    UTL_GateModelDriverCalls(true);
    
    OutputToPH = true;
    evR_nest_level = 1;
    evR_debugger_nest_level = 1;
    EV_CURTP -> SetRunMode(EV_TP_TEST);
    EV_CURTP -> SetDlogFilter(EV_FILTER_ON);

    return true;
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("ExecGhostSUT.uno", preSetup, postSetup)
