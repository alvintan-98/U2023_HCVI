////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Mark Deome
// Module:  PatBurstSupportTest.cpp
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//
////////////////////////////////////////////////////////////////////////////////

#include "TestProg_Stage3.hxx"
#include <RunTimeData.hxx>
#include <TIPattern.hxx>

#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
#include <BaseObjSupport.h>
#include <UTL_ModelInterface.h>
#include <boost/timer/timer.hpp>
#include <boost/chrono.hpp>
#include "valgrind/valgrind.h"
#include <EVP_SegLookup.hxx>

std::string adapterboardName;
const char *Seq1 = "SetupVLSI";
const char *Seq2 = "SetupVLSInn";
const char *LB1 = "Site2";
const char *Th1 = "Th1";
const char *Th2 = "Th2";
const char *Th3 = "Th3";
const char *Pat1 = "Pat1";
const char *Pat2 = "Pat2";
const char *MPSA = "MPSA";
const char* pm_name[] = { "A15", "B15" };
bool running_gcov = false;





struct wftref_data_rec 
{
  const char* name;
  double      period;
};

struct wftref_data_rec wftref_data[] =
{
  { "W0", 20*1e-9 },
  { "W1", 10*1e-9 },
  { "W2", 30*1e-9 },
  { "W3", 40*1e-9 },
  { "W4", 50*1e-9 },
  { "W0evx2", 20*1e-9 }
  
};

  struct expected_data_t {
    double      start_time;
    int         start_count;
    double      end_time;
    int         end_count;
    int         rpt_count;
    double      period;
  } ;


template <class T>
ostream &operator<< (ostream& out, const vector<T>& vec)
{
    out << "{";
    for (auto iter = vec.begin(); iter != vec.end(); iter++)
        out << ((iter != vec.begin()) ? ", " : "") << *iter;
    out << "}";
    return out;
}


// -----------------------------------------------------------------------------------------------------
// Returns the period infomration (wftnameid array and corresponding array of periods) for the specified
// pattern. Also sets the period for the segment lookup in the generic patternlv specified.
// -----------------------------------------------------------------------------------------------------
int GetPeriodInfo(PatternLV* genlv, VIntArray& wftnameids, VDoubleArray& wftnameid_periods)
{

    IMPORT_UT_CONTEXT();

    int status = 0;

    if (genlv == NULL) return -1;

    EV_SegmentLookup* seglookup = genlv->GetSegmentLookupI();
    CHECK (seglookup != NULL);
    if (seglookup == NULL) return -1;

    const EV_WFTidArray& wftid_array = genlv->GetWFTidArray();
    int num_wftids = wftid_array.LargestDefined() +1;
    EV_WFTid* wftids = wftid_array.GetArray();

    // Collect all the WFTNameIds and the periods that correspond to these
    wftnameids.PreSize (num_wftids);    
    wftnameid_periods.PreSize (num_wftids);
    for (int wi = 0; wi < num_wftids; wi++) {
        EV_WFTid wftid = wftids[wi];
	const EV_WFTNameId wftnameid = wftid.GetWFTNameId();
	int wftnameidv = (int)wftnameid;
	int index = wftnameids.FindValue(wftnameidv);
	if (index == -1) {
	    int wftname_index = wftnameids.LargestDefined()+1;
	    wftnameids[wftname_index] = wftnameidv;
	    const char* wftname = wftnameid.GetName();
	    CHECK(wftname != NULL);
	    if (wftname != NULL) {
	      // find the period value for this wftref
	      boolean found = FALSE;
	      for (int wfref_index = 0; wfref_index <  EV_DIM(wftref_data) && found == FALSE; wfref_index++) {
		  found = (strcmp(wftname, wftref_data[wfref_index].name) ==0);
		  if (found) {
		      wftnameid_periods[wftname_index] = wftref_data[wfref_index].period;
		  }
	      }
	      CHECK (found == TRUE);
	      
	    }
	  
	}
    }


    // update the periods in the segment lookup object.
    int num_vectorids = seglookup->GetNumVectorIds ();
    seglookup->ResetPeriods ();
    for (int vid_index = 0; vid_index < num_vectorids; vid_index++) {
        int vectoidv = seglookup->GetVectorId(vid_index); 
	EVP_VectorID vectorid(vectoidv);
	EV_WFTNameId wftnameid = vectorid.GetWFTNameId();
	int wftnameidv = (int)wftnameid;
	int index = wftnameids.FindValue(wftnameidv);
	CHECK(index >=0);
	if (index >=0)
	   seglookup->SetPeriod (vid_index, wftnameid_periods[index]);
    }

    return status;
}



int GetSLPatternExpectData (PatternLV* genlv, expected_data_t*& expected_data,
			    int modifiy_rpt_loc = -1, int modify_rpt_value = -1)
{

    IMPORT_UT_CONTEXT();

    int status = 0;
    VIntArray WFTNameIds (BASE_SHMINFO,-1);
    VDoubleArray WFTNameIdPeriods (BASE_SHMINFO,0.0);
    int num_vectors  = 0;

    CHECK(genlv != NULL);
    if (genlv != NULL) {
        status = GetPeriodInfo(genlv, WFTNameIds, WFTNameIdPeriods);
	CHECK(status == 0);
	    
	// create the expected data array
	num_vectors = genlv->GetPatternSize();
	expected_data = new expected_data_t[num_vectors];
	double time = 0.0;
	int count = 1;
	boolean rptp_flag = FALSE;
	
	for (int vec = 0; vec < num_vectors; vec++) {
	    EV_WFTNameId wftnameid = genlv->GetWFTNameID (vec);    
	    int rpt_value = genlv->GetRepeatCount(vec, rptp_flag);
	    if (modifiy_rpt_loc == vec)
	      rpt_value = modify_rpt_value;

	    expected_data[vec].rpt_count = rpt_value;
	    
	    int wftnameidv = (int)wftnameid;
	    expected_data[vec].start_time = time;
	    expected_data[vec].start_count = count;
	    
	    int wftindex = WFTNameIds.FindValue(wftnameidv);
	    CHECK (wftindex != -1);
	    if (wftindex != -1) {
	      double period = WFTNameIdPeriods[wftindex];
	      time += rpt_value*period;
	      count += rpt_value;		    
	      
	      expected_data[vec].period = period;
	      expected_data[vec].end_time = time;
	      expected_data[vec].end_count = count;
	    }
	}
	
    }
    return num_vectors;
}


class seg_vector_group {
public:
  seg_vector_group(int vector_group_size):
    VectorGroupSize(vector_group_size),
    VIndex(0),
    RptCount(0)      
   {  Period.resize(VectorGroupSize); }
  ~seg_vector_group() {}
  double GetPeriod(int index) { return Period[index]; }
  int32 GetRptCount() { return RptCount; }
  bool VectorGroupFull() { return (VIndex == VectorGroupSize); }

private:
  int VIndex;
  int VectorGroupSize;
  int32 RptCount;
  std::vector <double> Period;
  
};

#if 0  
// TO BE ENABLE for X series support
// -------------------------------------------------------------------------------------
// Returns expect data for straight line pattern mode patterns. Note the only values
// that are valid are mod VectorGroup, ie for evX2 patterns, vec[0, 2, 4, 6, 8, etc.]
// for evX8 patterns vec[0, 8, 16. 24, etc.]
// -------------------------------------------------------------------------------------
int GetSLPatternModePatternExpectData (PatternLV* genlv, expected_data_t*& expected_data)
{



  IMPORT_UT_CONTEXT();
  
  int status = 0;
  VIntArray WFTNameIds (BASE_SHMINFO,-1);
  VDoubleArray WFTNameIdPeriods (BASE_SHMINFO,0.0);
  int num_vectors  = 0;
  // Get the VectorGroup size
  CHECK(genlv != NULL);
  
  
  if (genlv != NULL) {
    EVO_TIPattern* tipat = genlv->GetParentObj();
    EVP_ExecutionMode execmode;
    if (tipat != NULL) {
      boolean patternmode = tipat->IsPatternMode(0, execmode);
      if (patternmode == FALSE) return num_vectors;
      
      int vectors_per_group = GetNumUserCycles(execmode);
      
      status = GetPeriodInfo(genlv, WFTNameIds, WFTNameIdPeriods);
      CHECK(status == 0);
      
      // create the expected data array
      num_vectors = genlv->GetPatternSize();
      expected_data = new expected_data_t[num_vectors];
      double time = 0.0;
      int count = 0;
      boolean rptp_flag = FALSE;
      
      seg_vector_group vecgroup(vectors_per_group);
      
      for (int vec = 0; vec < num_vectors; vec++) {
	EV_WFTNameId wftnameid = genlv->GetWFTNameID (vec);    
	int rpt_value = genlv->GetRepeatCount(vec, rptp_flag);
	
	int wftnameidv = (int)wftnameid;
	expected_data[vec].start_time = time;
	expected_data[vec].start_count = count;
	
	int wftindex = WFTNameIds.FindValue(wftnameidv);
	CHECK (wftindex != -1);
	if (wftindex != -1) {
	  double period = WFTNameIdPeriods[wftindex];
	  double time_duration = 0;
	  int32 count_duration =0;

	  vecgroup.AddVector(rpt_value, period);
	  if (vecgroup.VectorGroupFull()) {
	    double full_period = vecgroup.GetPeriod();
	    rpt_value = vecgroup.GetRptCount();
	    
	    time_duration = period + (rpt_value-1)*full_period;
	    count_duration = (rpt_value-1)*vectors_per_group +1;		    
	    vecgroup.Clear();
	  }
	  else	    {
	    time_duration = period;
	    count_duration = 1;
	  }
	  
	  expected_data[vec].rpt_count = rpt_value;
	  time += time_duration;
	  count += count_duration;
	  expected_data[vec].period = period;
	  expected_data[vec].end_time = time;
	  expected_data[vec].end_count = count;
	}
      }
    }
  }

  return num_vectors;
}
#endif

void TestStartStop(EV_SegmentLookup* seglookup, expected_data_t* expect_data, int start, int end)
{
  IMPORT_UT_CONTEXT();
  int start_vii, end_vii;
  unsigned32 num_cycles = 0;
  int64 cycle_ticks = 0;
  (void)seglookup->GetStartStop(start, end, start_vii, end_vii, num_cycles, cycle_ticks);
  double cycle_time = EV_CURTP->Stage3()->TicksToTime(cycle_ticks);
  double target_time = expect_data[end].end_time - expect_data[start].start_time;
  int target_cycles = expect_data[end].end_count - expect_data[start].start_count;
  CHECK_CLOSE(target_time, cycle_time, 1e-10);
  CHECK_EQUAL(target_cycles, num_cycles);
  
}


void TestFindVec(EV_SegmentLookup* seglookup, expected_data_t* expect_data, int start, int target_vec)
{
  IMPORT_UT_CONTEXT();
  EV_SegData lookup_data;
  (void)seglookup->FindVec(target_vec, start, -1, lookup_data);
  double target_time = expect_data[target_vec].start_time - expect_data[start].start_time;
  int target_count = expect_data[target_vec].start_count - expect_data[start].start_count+1;
  double cnv_start = EV_CURTP->Stage3()->TicksToTime(lookup_data.StartTime);
  double cnv_period = EV_CURTP->Stage3()->TicksToTime(lookup_data.Period);
  
  CHECK_EQUAL (lookup_data.Count, target_count);
  CHECK_EQUAL (lookup_data.Offset, target_vec);
  CHECK_EQUAL (lookup_data.RptNum , 1);
  CHECK_EQUAL (lookup_data.TotalRpt, expect_data[target_vec].rpt_count);
  CHECK_CLOSE(cnv_start, target_time, 1e-10);
  CHECK_CLOSE (cnv_period, expect_data[target_vec].period, 1e-10);
}


void TestFindCycle(EV_SegmentLookup* seglookup, 
		   expected_data_t* expect_data, 
		   int start, 
		   int num_vectors, 
		   int target_cycle)
{
  IMPORT_UT_CONTEXT();
  EV_SegData lookup_data;
  (void)seglookup->FindCycle(target_cycle, start, -1, lookup_data);
  double cnv_start = EV_CURTP->Stage3()->TicksToTime(lookup_data.StartTime);
  double cnv_period = EV_CURTP->Stage3()->TicksToTime(lookup_data.Period);

  // figure out what the time/vec etc should be
  int start_count = expect_data[start].start_count;
  int target_count = start_count + target_cycle;
  int target_vec = 0;
  int found = FALSE;
  for (target_vec = start; target_vec < num_vectors && found == FALSE; target_vec++)
    {
      if (target_count > expect_data[target_vec].start_count && target_count <= expect_data[target_vec].end_count)
	{
	  found = TRUE;
	  break;
	}
    }
  
  // now calculate the target times and cycles, etc.
  int extra_cycles = target_count - expect_data[target_vec].start_count;
  
  // (extra_cycles -1), time to the beging of this cycle.
  double target_time = (expect_data[target_vec].start_time + (extra_cycles-1)*expect_data[target_vec].period)- expect_data[start].start_time;
  
  // target_cycle -1, cycle count to the begining of this cycle.
  CHECK (lookup_data.Count == target_cycle);
  CHECK (lookup_data.Offset == target_vec);
  CHECK (lookup_data.RptNum == extra_cycles);
  CHECK (lookup_data.TotalRpt == expect_data[target_vec].rpt_count);
  CHECK_CLOSE (cnv_start, target_time, 1e-10);
  CHECK_CLOSE (cnv_period, expect_data[target_vec].period, 1e-10);
  
}



void TestFindTime(EV_SegmentLookup* seglookup, 
		 expected_data_t* expect_data, 
		 int start, 
		 int num_vectors, 
		 double timeoffset,
		 double blocktime)
{
  IMPORT_UT_CONTEXT();
  EV_SegData lookup_data;
  (void)seglookup->FindTime(timeoffset, start, -1, lookup_data);
  double cnv_start = EV_CURTP->Stage3()->TicksToTime(lookup_data.StartTime);
  double cnv_period = EV_CURTP->Stage3()->TicksToTime(lookup_data.Period);
  
  int64 itimeoffset = EV_CURTP->Stage3()->TimeToTicks(timeoffset);
  itimeoffset++;
  double mtimeoffset =  EV_CURTP->Stage3()->TicksToTime(itimeoffset);

  // figure out what the time/vec etc should be
  double start_time = expect_data[start].start_time;
  double target_time = start_time + mtimeoffset;
  int target_vec = 0;
  int found = FALSE;
  for (target_vec = start; target_vec < num_vectors && found == FALSE; target_vec++)
    {
      if (target_time >= expect_data[target_vec].start_time && target_time < expect_data[target_vec].end_time)
	{
	  found = TRUE;
	  break;
	}
    }


  
  int rpt_num = (((double)(target_time - expect_data[target_vec].start_time)) / expect_data[target_vec].period) +1;
  
  
  // now calculate the target times and cycles, etc.
  int target_count = expect_data[target_vec].start_count - expect_data[start].start_count + rpt_num;
  
  target_time = ((expect_data[target_vec].start_time + (rpt_num-1)*expect_data[target_vec].period)- expect_data[start].start_time);
  
  // target_cycle -1, cycle count to the begining of this cycle.
  CHECK (lookup_data.Count == target_count);
  CHECK (lookup_data.Offset == target_vec);
  CHECK (lookup_data.RptNum == rpt_num);
  CHECK (lookup_data.TotalRpt == expect_data[target_vec].rpt_count);
  CHECK_CLOSE (cnv_start, target_time, 1e-10);
  CHECK_CLOSE (cnv_period, expect_data[target_vec].period, 1e-10);
}




int TestSLPattern(PatternLV* genlv, bool testValidLoc)
{

    int status = 0;

    IMPORT_UT_CONTEXT();
    printf ("Testing SL pattern %s \n", EV_NS(genlv->GetName()));
    
    expected_data_t* expect_data = NULL;
    int num_vectors = GetSLPatternExpectData (genlv, expect_data);
    CHECK(num_vectors > 0);
    CHECK(expect_data != NULL);
    
    // check the segment lookup for this pattern object
    
    EV_SegmentLookup* seglookup = genlv->GetSegmentLookupI();
    CHECK (seglookup != NULL);
    if (seglookup == NULL)
    {
        delete [] expect_data;
        return -1;
    }
    
    // now use the SegmentLookup object to get time/vec/cycle information
    // Test the GetStartStop method of SegmentLookup
    int start = 0;
    for ( start =0; start < num_vectors; start++)   {
      for (int end = start; end < num_vectors; end++)  {
	TestStartStop(seglookup, expect_data, start, end);
      }
    }
    
    
    // Test the FindVector method of SegmentLookup
    for (start =0; start < num_vectors; start++) {
      for (int target_vec = start; target_vec < num_vectors; target_vec++) {
	TestFindVec(seglookup, expect_data, start, target_vec);
      }
    }
    
    
    // Test the FindCycle method of SegmentLookup
    int count = expect_data[num_vectors-1].end_count;
    for (start =0; start < num_vectors; start++) {
      for (int target_cycle = 1; target_cycle <= (count - expect_data[start].start_count); target_cycle++) {
	TestFindCycle(seglookup, expect_data, start, num_vectors, target_cycle);
      }
    }
    
    
    // Test the FindTime method of SegmentLookup
    
    for (start =0; start < num_vectors; start++)  {
      double blocktime = seglookup->GetTotalTime(start, -1) -1E-12;
      for (double timeoffset = 9.0e-9; timeoffset < blocktime; timeoffset+= 9.0e-9) {
	TestFindTime(seglookup, expect_data, start, num_vectors, timeoffset, blocktime);
      }
    }
    

    delete[] expect_data;

    // get expect data include the new rpt value change in the expect data
    expect_data = NULL;
    num_vectors = GetSLPatternExpectData (genlv, expect_data, 6, 30);

    bool test_change_rpt = true;
    if (test_change_rpt) {
      // change the rpt count at vector 6 to 30
      seglookup->AddPendingChange(EVP_RptCountChange, 6, 10);
      seglookup->AddPendingChange(EVP_RptCountChange, 6, 40);
      seglookup->AddPendingChange(EVP_RptCountChange, 6, 30);
      TestStartStop(seglookup, expect_data, 0, num_vectors-1);
    }


    if (testValidLoc == true) {
	
	// test ValidChangeLocation method
	bool valid_loc = false;
        bool isLoopInstr = false;
	valid_loc = seglookup->ValidChangeLocation(EVP_RptCountChange, 0, isLoopInstr);
	CHECK(valid_loc == false);
        CHECK(isLoopInstr == false);
	
	valid_loc = seglookup->ValidChangeLocation(EVP_RptCountChange, 1, isLoopInstr);
	CHECK(valid_loc == true);
        CHECK(isLoopInstr == false);
	
	valid_loc = seglookup->ValidChangeLocation(EVP_RptCountChange, 2, isLoopInstr);
	CHECK(valid_loc == false);
        CHECK(isLoopInstr == false);
	
	valid_loc = seglookup->ValidChangeLocation(EVP_RptCountChange, 3, isLoopInstr);
	CHECK(valid_loc == true);
        CHECK(isLoopInstr == false);
	
	valid_loc = seglookup->ValidChangeLocation(EVP_RptCountChange, 1, isLoopInstr);
	CHECK(valid_loc == true);
        CHECK(isLoopInstr == false);
	
	valid_loc = seglookup->ValidChangeLocation(EVP_RptCountChange, 6, isLoopInstr);
	CHECK(valid_loc == true);
        CHECK(isLoopInstr == false);
	
	valid_loc = seglookup->ValidChangeLocation(EVP_RptCountChange, 2, isLoopInstr);
	CHECK(valid_loc == false);
        CHECK(isLoopInstr == false);
    }

    delete[] expect_data;
	
    return status;
}

#if 0
TO BE ENABLE for X series
int TestSLevx2Pattern(PatternLV* genlv)
{

    int status = 0;

    IMPORT_UT_CONTEXT();
    
    expected_data_t* expect_data = NULL;
    int num_vectors = GetSLPatternModePatternExpectData (genlv, expect_data);
    CHECK(num_vectors > 0);
    CHECK(expect_data != NULL);
    
    // check the segment lookup for this pattern object
    
    EV_SegmentLookup* seglookup = genlv->GetSegmentLookupI();
    CHECK (seglookup != NULL);
    if (seglookup == NULL)
    {
        delete [] expect_data;
        return -1;
    }
    
    // now use the SegmentLookup object to get time/vec/cycle information
    // Test the GetStartStop method of SegmentLookup
    int start = 0;
    for ( start =0; start < num_vectors; start++)   {
      if (start % 2 == 0)
	for (int end = start; end < num_vectors; end++)  {
	  if (end %2 == 1)
	    TestStartStop(seglookup, expect_data, start, end);
	}
    }
    

    // Test the FindVector method of SegmentLookup
    for (start =0; start < num_vectors; start++) {
      if (start % 2 == 0)
	for (int target_vec = start; target_vec < num_vectors; target_vec++) {
	    TestFindVec(seglookup, expect_data, start, target_vec);
	}
    }
    
    
    // Test the FindCycle method of SegmentLookup
    int count = expect_data[num_vectors-1].end_count;
    for (start =0; start < num_vectors; start++) {
      if (start % 2 == 0)
      for (int target_cycle = 1; target_cycle <= (count - expect_data[start].start_count); target_cycle++) {
	TestPatternModeFindCycle(seglookup, expect_data, start, num_vectors, target_cycle,2);
      }
    }
    
    
    // Test the FindTime method of SegmentLookup
    
    for (start =0; start < num_vectors; start++)  {
      double blocktime = seglookup->GetTotalTime(start, -1);
      if (start % 2 == 0)
      for (double timeoffset = 9.0; timeoffset < blocktime; timeoffset+= 9.0) {
	TestPatternModeFindTime(seglookup, expect_data, start, num_vectors, timeoffset, blocktime, 2);
      }
    }
    
	
    delete[] expect_data;
    return status;
}
#endif


void GetPatternCountTest (EVO_PatSetup* patsetup, const char* patname, int expected_count, bool setPeriods = false) 
{
    IMPORT_UT_CONTEXT();
    printf ("GetPatternCountTest patname = %s, expectedCount = %d\n", patname, expected_count);


    CHECK(patname != NULL);
    if (patname == NULL) return;
    EVO_TIPattern *tipat1 = (EVO_TIPattern *)TR_FindSymbol(patname, EV_TI_PATTERN);
    CHECK(tipat1 != NULL);
    if (tipat1 == NULL) return;

    tipat1->Translate();

    // explictly setting send and match pipelines for FX and D96, this test is run twice by ut_sequencer
    // and now the MatchPipeline and SendPipleline are setup the first translation, but only when the
    // hardware type exists. This unit test does not have a sim with both XS and D96 in the same tester
    // nor does that tester even exist, but the patterns for this unit test have PinUsage of FX and D96.
    tipat1->UpdateSendPipeline(64);
    tipat1->UpdateSendPipeline(96);
    tipat1->UpdateMatchPipeline(100);
    tipat1->UpdateMatchPipeline(145);

    if (running_gcov) {
	tipat1->DebugDump(stdout, 0, "all");
    }
    
    // get the period information for the pattern
    PatternLV* genlv = tipat1->GetGenericPatternLVI();
    CHECK(genlv != NULL);
    if (genlv == NULL) return;

    EVO_TIPattern *tipat2 = (EVO_TIPattern *)TR_FindSymbol("MPatSupportExternalJmpDestErr", EV_TI_PATTERN);
    CHECK(tipat2 != NULL);
    if (tipat2 == NULL) return;
    PatternLV* genlv2 = tipat2->GetGenericPatternLVI();
    CHECK(genlv2 != NULL);
    if (genlv2 == NULL) return;


    std::vector<PatternLV*> PatSet;
    PatSet.push_back(genlv);
    PatSet.push_back(genlv2);
    const char* thread_name = patsetup->GetName();
    genlv->ResolveUIRefs(PatSet, thread_name, true);

    if (setPeriods) {
        int64 per = 0x8000000000000000LL;
        double dper = EV_CURTP->Stage3()->TicksToTime(per);
        

        EV_SegmentLookup* seglookup = genlv->GetSegmentLookupI();
        CHECK (seglookup != NULL);
        int NumVectorIds = seglookup->GetNumVectorIds();
        for (int vid_index = 0; vid_index < NumVectorIds; vid_index++)
            seglookup->SetPeriod (vid_index, per);
    }

    int count = genlv->GetPatternCount();
    CHECK_EQUAL(expected_count, count);
}

TEST(GetPatternCount) 
{
    EVO_PatSetup *patsetup = (EVO_PatSetup*)TR_FindSymbol(MPSA, EV_PAT_SETUP);
    CHECK(patsetup != NULL);

    GetPatternCountTest( patsetup, "MPatBig", 1066616);
    GetPatternCountTest(patsetup,"PatSupportSLSimple", 102232);
    GetPatternCountTest(patsetup,"PatSupportSLSimple", 102232, true);
    GetPatternCountTest(patsetup,"PatSupportSLMultiplePeriods", 102087);
    GetPatternCountTest(patsetup,"MPatSupportInternalJmp", 37);
    GetPatternCountTest(patsetup,"MPatSupportInternalCJmp", 73);
    GetPatternCountTest(patsetup,"MPatSupportSimpleLoop", 303);
    GetPatternCountTest(patsetup,"MPatSupportSimpleSubrNoRet", 58);
    GetPatternCountTest(patsetup,"MPatSupportExternalJmpTestErr", 42);

    boost::timer::cpu_timer timer;

    GetPatternCountTest( patsetup, "MPatBigLoops", 5131337);
    
    auto nanoseconds = boost::chrono::nanoseconds(timer.elapsed().user + timer.elapsed().system);
    auto seconds = boost::chrono::duration_cast<boost::chrono::seconds>(nanoseconds).count();

    if (RUNNING_ON_VALGRIND == 0) {
        CHECK (seconds <10.0);
    }

    EVO_PatSetup *patsetup2 = (EVO_PatSetup*)TR_FindSymbol(Seq1, EV_PAT_SETUP);
    CHECK(patsetup2 != NULL);

    GetPatternCountTest(patsetup2,"PatSupportSimpleLoop", 303);
    GetPatternCountTest(patsetup2,"PatSupportNestedLoop", 4893);
    GetPatternCountTest(patsetup2,"PatSupportMatchVector", -1);
    GetPatternCountTest(patsetup2,"PatSupportMatchLoop", -1);
    GetPatternCountTest(patsetup2,"PatSupportRPTCpu", -1);
    GetPatternCountTest(patsetup2,"PatSupportLoopCpu", -1);

    EVO_PatSetup *patsetup3 = (EVO_PatSetup*)TR_FindSymbol(Seq2, EV_PAT_SETUP);
    CHECK(patsetup3 != NULL);
    GetPatternCountTest(patsetup3,"PatSupportLoopPatCount", 8760985);

}
    


void CheckCyclesBetweenVecsTest (const char* patname, int startVec, int endVec, int expected_count, bool includeLastVec, bool expectError = false) 
{
    IMPORT_UT_CONTEXT();
    printf ("CheckCyclesBetweenVecsTest patname = %s, startVec = %d, endVec = %d, expectedCount = %d\n", patname, startVec, endVec, expected_count);

    CHECK(patname != NULL);
    if (patname == NULL) return;
    EVO_TIPattern *tipat1 = (EVO_TIPattern *)TR_FindSymbol(patname, EV_TI_PATTERN);
    CHECK(tipat1 != NULL);
    if (tipat1 == NULL) return;

    tipat1->Translate();

    // explictly setting send and match pipelines for FX and D96, this test is run twice by ut_sequencer
    // and now the MatchPipeline and SendPipleline are setup the first translation, but only when the
    // hardware type exists. This unit test does not have a sim with both XS and D96 in the same tester
    // nor does that tester even exist, but the patterns for this unit test have PinUsage of FX and D96.
    tipat1->UpdateSendPipeline(64);
    tipat1->UpdateSendPipeline(96);
    tipat1->UpdateMatchPipeline(100);
    tipat1->UpdateMatchPipeline(145);


    if (running_gcov) {
	tipat1->DebugDump(stdout, 0, "all");
    }
    
    // get the period information for the pattern
    PatternLV* genlv = tipat1->GetGenericPatternLVI();
    CHECK(genlv != NULL);
    if (genlv == NULL) return;

    EVO_TIPattern *tipat2 = (EVO_TIPattern *)TR_FindSymbol("MPatSupportSubrExtDest", EV_TI_PATTERN);
    CHECK(tipat2 != NULL);
    if (tipat2 == NULL) return;

    // setup the value for SendPipeline and MatchPipeline
    tipat2->Translate();
    
    // get the period information for the pattern
    PatternLV* genlv2 = tipat2->GetGenericPatternLVI();
    CHECK(genlv2 != NULL);
    if (genlv2 == NULL) return;


    std::vector<PatternLV*> PatSet;
    PatSet.push_back(genlv);
    PatSet.push_back(genlv2);
    genlv->ResolveUIRefs(PatSet, "checkCycle", true);

    EV_SegmentLookup* seglookup = genlv->GetSegmentLookupI();
    CHECK (seglookup != NULL);
    if (seglookup == NULL)
    {
        return;
    }

    int status = seglookup->CheckCyclesBetweenVecs (startVec, endVec, expected_count, includeLastVec);
    if (expectError == false)
    CHECK(status == TRUE);
    else
        CHECK(status != TRUE);
}


TEST(CheckCyclesBetweenVectors) 
{
    CheckCyclesBetweenVecsTest("PatSupportSLSimple", 0, 25, 102232, true);   // check count of whole pattern
    CheckCyclesBetweenVecsTest("PatSupportSLSimple", 0, 6, 102035, true );  // check count, end of rpt,
    CheckCyclesBetweenVecsTest("PatSupportSLSimple", 0, 7, 102036, true );
    CheckCyclesBetweenVecsTest("PatSupportSLSimple", 11, 16, 6, true);			       
    CheckCyclesBetweenVecsTest("PatSupportSLSimple", 11, 18, 33, true);			       
    CheckCyclesBetweenVecsTest("PatSupportSLMultiplePeriods", 17, 20, 42, true);			       
    CheckCyclesBetweenVecsTest("PatSupportSLMultiplePeriods", 20, 20, 5, true);			       

    CheckCyclesBetweenVecsTest("PatSupportSLSimple", 0, 25, 102231, false);   // check count of whole pattern
    CheckCyclesBetweenVecsTest("PatSupportSLSimple", 0, 6, 100035, false );  // check count, end of rpt,
    CheckCyclesBetweenVecsTest("PatSupportSLSimple", 0, 7, 102035, false );
    CheckCyclesBetweenVecsTest("PatSupportSLSimple", 11, 16, 5, false);			       
    CheckCyclesBetweenVecsTest("PatSupportSLSimple", 11, 18, 7, false);			       
    CheckCyclesBetweenVecsTest("PatSupportSLMultiplePeriods", 17, 20, 37, false);			       
    CheckCyclesBetweenVecsTest("PatSupportSLMultiplePeriods", 20, 20, 5, false);			       

    CheckCyclesBetweenVecsTest("PatSupportSimpleLoop", 0, 13, 113, true);
    CheckCyclesBetweenVecsTest("PatSupportSimpleLoop", 0, 13, 13, false);
    CheckCyclesBetweenVecsTest("PatSupportSimpleLoop", 19, 24, 36, true);
    CheckCyclesBetweenVecsTest("PatSupportSimpleLoop", 19, 24, 5, false);

    CheckCyclesBetweenVecsTest("MPatSupportSimpleSubr", 0, 7, 46, true);
    CheckCyclesBetweenVecsTest("MPatSupportSimpleSubr", 0, 7, 35, false);
    CheckCyclesBetweenVecsTest("MPatSupportSimpleSubr", 0, 7, 36, false, true);

    CheckCyclesBetweenVecsTest("MPatSupportSimpleSubr", 0, 12, 71, true);
    CheckCyclesBetweenVecsTest("MPatSupportSimpleSubr", 0, 12, 59, false);

    CheckCyclesBetweenVecsTest("MPatSupportSimpleSubr", 0, 13, 80, true);
    CheckCyclesBetweenVecsTest("MPatSupportSimpleSubr", 0, 13, 71, false);

    CheckCyclesBetweenVecsTest("MPatSupportSimpleSubr", 0, 19, 120, true);
    CheckCyclesBetweenVecsTest("MPatSupportSimpleSubr", 0, 19, 119, false);

    CheckCyclesBetweenVecsTest("MPatSupportInternalCJmp", 13, 24, 8,  true);
    CheckCyclesBetweenVecsTest("MPatSupportInternalCJmp", 13, 24, 7,  false);

    CheckCyclesBetweenVecsTest("MPatSupportInternalCJmp", 14, 24, 11,  true);
    CheckCyclesBetweenVecsTest("MPatSupportInternalCJmp", 14, 24, 10,  false);
}
    

    
TEST(InvalidPeriodTest)
{
    int status = 0;
	
    EVO_TIPattern *tipat1 = (EVO_TIPattern *)TR_FindSymbol("PatSupportSLSimple", EV_TI_PATTERN);
    CHECK(tipat1 != NULL);
    if (tipat1 == NULL) return;

    if (running_gcov) {
	tipat1->DebugDump(stdout, 0, "all");
    }

    // setup the value for SendPipeline and MatchPipeline
    tipat1->Translate();
	
    // get the period information for the pattern
    PatternLV* genlv = tipat1->GetGenericPatternLVI();
    CHECK(genlv != NULL);
    if (genlv == NULL) return;

    EV_SegmentLookup* seglookup = genlv->GetSegmentLookupI();
    CHECK (seglookup != NULL);

    // set period values to an invalid number
    int64 per = 0x8000000000000000LL;
    double dper = EV_CURTP->Stage3()->TicksToTime(per);

    int NumVectorIds = seglookup->GetNumVectorIds();
    for (int vid_index = 0; vid_index < NumVectorIds; vid_index++)
        seglookup->SetPeriod (vid_index, per);
 
    // test GetStartStop with invalid periods
    int start_vii, end_vii;
    unsigned32 num_cycles = 0;
    int64 cycle_ticks = 0;
    status = seglookup->GetStartStop(0, 8, start_vii, end_vii, num_cycles, cycle_ticks);
    CHECK_EQUAL(cycle_ticks, 0); // verify duration is invalid
    CHECK_EQUAL(102037, num_cycles);  // verify cycles is correct
    CHECK_EQUAL(0, status);

    EV_SegData lookup_data;
    (void)seglookup->FindVec(8, 0, -1, lookup_data);
    CHECK_EQUAL(102037, lookup_data.Count);
    CHECK_EQUAL(0, status);
    
    status = seglookup->FindCycle(102037, 0, -1, lookup_data);
    CHECK_EQUAL(8, lookup_data.Offset);
    CHECK_EQUAL(0, lookup_data.StartTime);
    CHECK_EQUAL(0, lookup_data.Period);
    CHECK_EQUAL(0, status);

    status = seglookup->FindTime(30e-7, 0, -1, lookup_data);
    CHECK(status != 0);

}


TEST(SegmentLookupSL)
{
    int status = 0;
	
    EVO_TIPattern *tipat1 = (EVO_TIPattern *)TR_FindSymbol("PatSupportSLSimple", EV_TI_PATTERN);
    CHECK(tipat1 != NULL);
    if (tipat1 == NULL) return;

    if (running_gcov) {
	tipat1->DebugDump(stdout, 0, "all");
    }

    // setup the value for SendPipeline and MatchPipeline
    tipat1->Translate();
	
    // get the period information for the pattern
    PatternLV* genlv = tipat1->GetGenericPatternLVI();
    CHECK(genlv != NULL);
    if (genlv == NULL) return;
    
    
    status = TestSLPattern(genlv, true);
    CHECK(status == 0);
 
    EVO_TIPattern *tipatn = (EVO_TIPattern *)TR_FindSymbol("PatSupportSLFlat", EV_TI_PATTERN);
    CHECK(tipatn != NULL);
    if (tipatn == NULL) return;

    if (running_gcov) {
        tipatn->DebugDump(stdout, 0, "all");
    }

    // setup the value for SendPipeline and MatchPipeline
    tipatn->Translate();
	
    // get the period information for the pattern
    PatternLV* genlvn = tipatn->GetGenericPatternLVI();
    CHECK(genlvn != NULL);
    if (genlvn == NULL) return;
    
    status = TestSLPattern(genlvn, false);
    CHECK(status == 0);
   
	
    EVO_TIPattern *tipat2 = (EVO_TIPattern *)TR_FindSymbol("PatSupportSLMultiplePeriods", EV_TI_PATTERN);
    CHECK(tipat2 != NULL);
    if (tipat2 == NULL) return;
    
    if (running_gcov) {
	tipat2->DebugDump(stdout, 0, "all");
    }

    // setup the value for SendPipeline and MatchPipeline
    tipat2->Translate();

    // get the period information for the pattern
    genlv = tipat2->GetGenericPatternLVI();
    CHECK(genlv != NULL);
    if (genlv == NULL) return;
    
    status = TestSLPattern(genlv, true);
    CHECK(status == 0);

    EVO_TIPattern *tipat3 = (EVO_TIPattern *)TR_FindSymbol("MPatSupportSLSimple", EV_TI_PATTERN);
    CHECK(tipat3 != NULL);
    if (tipat3 == NULL) return;
    
    if (running_gcov) {
	tipat3->DebugDump(stdout, 0, "all");
    }

    tipat3->Translate();


    // get the period information for the pattern
    PatternLV* genlv3 = tipat3->GetGenericPatternLVI();
    CHECK(genlv3 != NULL);
    if (genlv3 == NULL) return;
    
    status = TestSLPattern(genlv3, true);
    CHECK(status == 0);
	
    EVO_TIPattern *tipat4 = (EVO_TIPattern *)TR_FindSymbol("MPatSupportSLMultiplePeriods", EV_TI_PATTERN);
    CHECK(tipat4 != NULL);
    if (tipat4 == NULL) return;

    if (running_gcov) {
	tipat4->DebugDump(stdout, 0, "all");
    }

    // setup the value for SendPipeline and MatchPipeline
    tipat4->Translate();
    
    // get the period information for the pattern
    genlv = tipat4->GetGenericPatternLVI();
    CHECK(genlv != NULL);
    if (genlv == NULL) return;
    
    status = TestSLPattern(genlv, true);
    CHECK(status == 0);
}

#if 0
TO BE ENABLE For X series support.
TEST(SegmentLookupSLevX2)
{
    boolean vlsi_supported = false;
    int status = 0;

    EVO_TIPattern *tipat1 = (EVO_TIPattern *)TR_FindSymbol("MPatSupportSLevx2Simple", EV_TI_PATTERN);
    CHECK(tipat1 != NULL);
    if (tipat1 == NULL) return;
    
    if (running_gcov) {
	tipat1->DebugDump(stdout, 0, "all");
    }

    // setup the value for SendPipeline and MatchPipeline
    tipat1->Translate();

    // get the period information for the pattern
    PatternLV* genlv = tipat1->GetGenericPatternLVI();
    CHECK(genlv != NULL);
    if (genlv == NULL) return;
    
    status = TestSLevx2Pattern(genlv);
    CHECK(status == 0);

}


#endif

int TestLoopPats(BaseSymbol* basesym, 
		 PatternLV* genlv,
		 int num_loop_recs,
		 int num_expect_loops,
		 int* num_end_loop,
		 int* eloop_index,
		 int* start_bloc,
		 int* start_eloc,
		 int* end_bloc,
		 int* end_eloc,
		 int* coffset)



{

    IMPORT_UT_CONTEXT();
    printf ("Testing Loop pattern %s \n", EV_NS(genlv->GetName()));

    std::vector<PatternLV*> PatSet;
    PatSet.push_back(genlv);
    const char* thread_name = basesym->GetName();
    genlv->ResolveUIRefs(PatSet, thread_name, true);

    VIntArray WFTNameIds (BASE_SHMINFO,-1);
    VDoubleArray WFTNameIdPeriods (BASE_SHMINFO,0.0);
    //int num_vectors  = 0;
    CHECK(genlv != NULL);
 
    expected_data_t* expect_data = NULL;
    /*num_vectors =*/ GetSLPatternExpectData (genlv, expect_data);

    // update the expect data to take into account the loops, note this code
    // assumes all vectors in the pattern have the same period, which is the
    // case for PatSupportSimpleLoop.
    
    int cycle_offset = 0;
    double time_offset = 0.0;
    for (int loop = 0; loop < num_expect_loops; loop++) {
        cycle_offset += coffset[loop];
	if (coffset[loop]) {
	  time_offset += expect_data[0].period*coffset[loop];
	  for (int vec = end_bloc[loop]; vec < end_eloc[loop]; vec++)  {
	      expect_data[vec].start_count += cycle_offset;
	      expect_data[vec].end_count += cycle_offset;
	      expect_data[vec].start_time += time_offset;
	      expect_data[vec].end_time += time_offset;
	  }
	}
    }


    // check the segment lookup for this pattern object

    EV_SegmentLookup* seglookup = genlv->GetSegmentLookupI();
    CHECK (seglookup != NULL);
    if (seglookup == NULL)
    {
        delete [] expect_data;
        return -1;
    }


    // check from before 0..3 to end locations
    for (int loop = 0; loop < num_loop_recs; loop++) {
	for (int end_loop = 0; end_loop < num_end_loop[loop]; end_loop++) {
	    for (int start = start_bloc[loop]; start < start_eloc[loop]; start++)   {
	        for (int end = end_bloc[eloop_index[loop]+end_loop]; end < end_eloc[eloop_index[loop]+end_loop]; end++)  {
		    if (end >= start)
		        TestStartStop(seglookup, expect_data, start, end);
		}
	    }
	}
    }


    // check from before 0..3 to end locations
    for (int loop = 0; loop < num_loop_recs; loop++) {
	for (int end_loop = 0; end_loop < num_end_loop[loop]; end_loop++) {
	    for (int start = start_bloc[loop]; start < start_eloc[loop]; start++)   {
	        for (int end = end_bloc[eloop_index[loop]+end_loop]; end < end_eloc[eloop_index[loop]+end_loop]; end++)  {
		    if (end >= start)
		        TestFindVec(seglookup, expect_data, start, end);
		}
	    }
	}
    }




    delete[] expect_data;
    return 0;
}


void TestLoopFindCycle (EV_SegmentLookup* seglookup, 
		    int cycle_offset,
		    double target_time,
		    double target_period,
		    int target_cycle,
		    int target_vec)

{
  IMPORT_UT_CONTEXT();
  EV_SegData lookup_data;
  (void)seglookup->FindCycle(cycle_offset, 0, -1, lookup_data);
  double cnv_start = EV_CURTP->Stage3()->TicksToTime(lookup_data.StartTime);
  double cnv_period = EV_CURTP->Stage3()->TicksToTime(lookup_data.Period);
  
  // target_cycle -1, cycle count to the begining of this cycle.
  CHECK_EQUAL (target_cycle, lookup_data.Count);
  CHECK_EQUAL (target_vec, lookup_data.Offset);
  CHECK_EQUAL (1, lookup_data.RptNum);
  CHECK_EQUAL (1, lookup_data.TotalRpt);
  CHECK_CLOSE (cnv_start, target_time, 1e-10);
  CHECK_CLOSE (cnv_period, target_period, 1e-10);


  (void)seglookup->FindTime(target_time, 0, -1, lookup_data);
  cnv_start = EV_CURTP->Stage3()->TicksToTime(lookup_data.StartTime);
  cnv_period = EV_CURTP->Stage3()->TicksToTime(lookup_data.Period);
  
  
  // cycle count to the begining of this cycle.
  CHECK_EQUAL (cycle_offset, lookup_data.Count);
  CHECK_EQUAL (target_vec, lookup_data.Offset);
  CHECK_EQUAL (1, lookup_data.RptNum);
  CHECK_EQUAL (1, lookup_data.TotalRpt);
  CHECK_CLOSE (cnv_start, target_time, 1e-10);
  CHECK_CLOSE (cnv_period, target_period, 1e-10);

}

void TestSimpleLoopPatFindCycle( BaseSymbol* basesym, 
			  PatternLV* genlv)

{
    printf ("Testing SimpleLoop pattern %s, FindCycle \n", EV_NS(genlv->GetName()));

    IMPORT_UT_CONTEXT();
    std::vector<PatternLV*> PatSet;
    PatSet.push_back(genlv);
    const char* thread_name = basesym->GetName();
    genlv->ResolveUIRefs(PatSet, thread_name, true);


    VIntArray WFTNameIds (BASE_SHMINFO,-1);
    VDoubleArray WFTNameIdPeriods (BASE_SHMINFO,0.0);
    //int num_vectors  = 0;

    CHECK(genlv != NULL);

    EV_SegmentLookup* seglookup = genlv->GetSegmentLookupI();
    CHECK (seglookup != NULL);
    if (seglookup == NULL) return;
 
    expected_data_t* expect_data = NULL;
    /*num_vectors =*/ GetSLPatternExpectData (genlv, expect_data);

    double target_time = 0.0;
    int32  cycle_offset = 1;
    int32  target_vec = 0;
    int32  target_cycle = 1;
    for (int vcount = 0; vcount < 3; vcount++) {
      TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
      target_time += expect_data[target_vec].period;
      target_cycle++;
      target_vec++;
      cycle_offset++;
    }
    
    int loop_start_vec = target_vec;
    for (int loop_cnt = 0; loop_cnt < 10; loop_cnt++) {
      target_vec = loop_start_vec;
      for (int vcount = 0; vcount < 11; vcount++) {
	TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
	target_time += expect_data[target_vec].period;
	target_cycle++;
	target_vec++;
	cycle_offset++;
      }
    }

    for (int vcount = 0; vcount < 5; vcount++) {
      TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
      target_time += expect_data[target_vec].period;
      target_cycle++;
      target_vec++;
      cycle_offset++;
    }

    loop_start_vec = target_vec;
    for (int loop_cnt = 0; loop_cnt < 6; loop_cnt++) {
      target_vec = loop_start_vec;
      for (int vcount = 0; vcount < 6; vcount++) {
	TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
	target_time += expect_data[target_vec].period;
	target_cycle++;
	target_vec++;
	cycle_offset++;
      }
    }

    for (int vcount = 0; vcount < 7; vcount++) {
      TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
      target_time += expect_data[target_vec].period;
      target_cycle++;
      target_vec++;
      cycle_offset++;
    }


    loop_start_vec = target_vec;
    for (int loop_cnt = 0; loop_cnt < 5; loop_cnt++) {
      target_vec = loop_start_vec;
      for (int vcount = 0; vcount < 4; vcount++) {
	TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
	target_time += expect_data[target_vec].period;
	target_cycle++;
	target_vec++;
	cycle_offset++;
      }
    }


    for (int vcount = 0; vcount < 9; vcount++) {
      TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
      target_time += expect_data[target_vec].period;
      target_cycle++;
      target_vec++;
      cycle_offset++;
    }

    loop_start_vec = target_vec;
    for (int loop_cnt = 0; loop_cnt < 8; loop_cnt++) {
      target_vec = loop_start_vec;
      for (int vcount = 0; vcount < 3; vcount++) {
	TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
	target_time += expect_data[target_vec].period;
	target_cycle++;
	target_vec++;
	cycle_offset++;
      }
    }

    for (int vcount = 0; vcount < 3; vcount++) {
      TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
      target_time += expect_data[target_vec].period;
      target_cycle++;
      target_vec++;
      cycle_offset++;
    }

    loop_start_vec = target_vec;
    for (int loop_cnt = 0; loop_cnt < 7; loop_cnt++) {
      target_vec = loop_start_vec;
      for (int vcount = 0; vcount < 10; vcount++) {
	TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
	target_time += expect_data[target_vec].period;
	target_cycle++;
	target_vec++;
	cycle_offset++;
      }
    }

    loop_start_vec = target_vec;
    for (int vcount = 0; vcount < 5; vcount++) {
      TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
      target_time += expect_data[target_vec].period;
      target_cycle++;
      target_vec++;
      cycle_offset++;
    }

    delete[] expect_data;
}


void TestNestedLoopPatFindCycle(BaseSymbol* basesym, 
			  PatternLV* genlv)

{

    IMPORT_UT_CONTEXT();
    printf ("Testing NestedLoop pattern %s, FindCycle \n", EV_NS(genlv->GetName()));

    EVO_PatSetup *patsetup = (EVO_PatSetup*)TR_FindSymbol(MPSA, EV_PAT_SETUP);
    CHECK(patsetup != NULL);


    std::vector<PatternLV*> PatSet;
    PatSet.push_back(genlv);
    const char* thread_name = basesym->GetName();
    genlv->ResolveUIRefs(PatSet, thread_name, true);

    VIntArray WFTNameIds (BASE_SHMINFO,-1);
    VDoubleArray WFTNameIdPeriods (BASE_SHMINFO,0.0);
    //int num_vectors  = 0;

    CHECK(genlv != NULL);

    EV_SegmentLookup* seglookup = genlv->GetSegmentLookupI();
    CHECK (seglookup != NULL);
    if (seglookup == NULL) return;
 
    expected_data_t* expect_data = NULL;
    /*num_vectors =*/ GetSLPatternExpectData (genlv, expect_data);

    double target_time = 0.0;
    int32  cycle_offset = 1;
    int32  target_vec = 0;
    int32  target_cycle = 1;
    for (int vcount = 0; vcount < 3; vcount++) {
      TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
      target_time += expect_data[target_vec].period;
      target_cycle++;
      target_vec++;
      cycle_offset++;
    }

    // nested loop loop 14/ loop 20
    int loop_start_vec = target_vec;
    for (int loop_cnt = 0; loop_cnt < 14; loop_cnt++) {
      target_vec = loop_start_vec;
      for (int vcount = 0; vcount < 4; vcount++) {
	TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
	target_time += expect_data[target_vec].period;
	target_cycle++;
	target_vec++;
	cycle_offset++;
      }
      
      int loop_start_vec2 = target_vec;
      for (int loop_cnt2 = 0; loop_cnt2 < 20; loop_cnt2++) {
	target_vec = loop_start_vec2;
	for (int vcount = 0; vcount < 7; vcount++) {
	  TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
	  target_time += expect_data[target_vec].period;
	  target_cycle++;
	  target_vec++;
	  cycle_offset++;
	}
      }


      for (int vcount = 0; vcount < 11; vcount++) {
	TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
	target_time += expect_data[target_vec].period;
	target_cycle++;
	target_vec++;
	cycle_offset++;
      }
    }


    for (int vcount = 0; vcount < 7; vcount++) {
      TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
      target_time += expect_data[target_vec].period;
      target_cycle++;
      target_vec++;
      cycle_offset++;
    }

    // nested loop loopC 15/ loopA 40, LoopD 4, LoopD 10
    loop_start_vec = target_vec;
    for (int loop_cnt = 0; loop_cnt < 15; loop_cnt++) {
      target_vec = loop_start_vec;
      for (int vcount = 0; vcount < 4; vcount++) {
	TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
	target_time += expect_data[target_vec].period;
	target_cycle++;
	target_vec++;
	cycle_offset++;
      }
      
      int loop_start_vec2 = target_vec;
      for (int loop_cnt2 = 0; loop_cnt2 < 4; loop_cnt2++) {
	target_vec = loop_start_vec2;
	for (int vcount = 0; vcount < 7; vcount++) {
	  TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
	  target_time += expect_data[target_vec].period;
	  target_cycle++;
	  target_vec++;
	  cycle_offset++;
	}
      }

      for (int vcount = 0; vcount < 2; vcount++) {
	TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
	target_time += expect_data[target_vec].period;
	target_cycle++;
	target_vec++;
	cycle_offset++;
      }

      loop_start_vec2 = target_vec;
      for (int loop_cnt2 = 0; loop_cnt2 < 10; loop_cnt2++) {
	target_vec = loop_start_vec2;
	for (int vcount = 0; vcount < 3; vcount++) {
	  TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
	  target_time += expect_data[target_vec].period;
	  target_cycle++;
	  target_vec++;
	  cycle_offset++;
	}
      }

      for (int vcount = 0; vcount < 3; vcount++) {
	TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
	target_time += expect_data[target_vec].period;
	target_cycle++;
	target_vec++;
	cycle_offset++;
      }

      loop_start_vec2 = target_vec;
      for (int loop_cnt2 = 0; loop_cnt2 < 11; loop_cnt2++) {
	target_vec = loop_start_vec2;
	for (int vcount = 0; vcount < 10; vcount++) {
	  TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
	  target_time += expect_data[target_vec].period;
	  target_cycle++;
	  target_vec++;
	  cycle_offset++;
	}
      }


      for (int vcount = 0; vcount < 3; vcount++) {
	TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
	target_time += expect_data[target_vec].period;
	target_cycle++;
	target_vec++;
	cycle_offset++;
      }
    }



    for (int vcount = 0; vcount < 2; vcount++) {
      TestLoopFindCycle(seglookup, cycle_offset, target_time, expect_data[target_vec].period, target_cycle, target_vec);
      target_time += expect_data[target_vec].period;
      target_cycle++;
      target_vec++;
      cycle_offset++;
    }

    delete[] expect_data;
}


class EVP_SegLookupTest {
public:
    EVP_SegLookupTest(EV_SegmentLookup* obj): testObj(obj) {}
    ~EVP_SegLookupTest() {}
    void TestCacheLookup(const std::vector<int>& expLoc, const std::vector<int>& expType) 
    {
        IMPORT_UT_CONTEXT();
        // check the sizes of the arrays
        int numExpEntries = expLoc.size();
        int numObjEntries = testObj->ValidLocations.LargestDefined() +1;
        CHECK_EQUAL(numExpEntries, numObjEntries);

        numExpEntries = expType.size();
        numObjEntries = testObj->LocationType.LargestDefined() +1;
        
        // check contents of the arrays
        for (int index = 0; index < numExpEntries; index++) {
            CHECK_EQUAL(expLoc[index], testObj->ValidLocations[index]);
        }
            
        for (int index = 0; index < numExpEntries; index++) {
            CHECK_EQUAL(expType[index], testObj->LocationType[index]);
        }
    }
private:
    EV_SegmentLookup* testObj;
};



TEST(SegmentLookupLoops)
{

    int status = 0;
    
    EVO_PatSetup *pat_setup = (EVO_PatSetup*)TR_FindSymbol(Seq1, EV_PAT_SETUP);
    CHECK(pat_setup != NULL);

    
    EVO_TIPattern *tipat1 = (EVO_TIPattern *)TR_FindSymbol("PatSupportSimpleLoop", EV_TI_PATTERN);
    CHECK(tipat1 != NULL);
    if (tipat1 == NULL) return;

    if (running_gcov) {
	tipat1->DebugDump(stdout, 0, "all");
    }

    // setup the value for SendPipeline and MatchPipeline
    tipat1->Translate();
    
    // get the period information for the pattern
    PatternLV* genlv = tipat1->GetGenericPatternLVI();
    CHECK(genlv != NULL);
    if (genlv == NULL) return;
    
    
    int end_bloc[6]        =   { 0,    14,   25,   36,  48,     61 };
    int end_eloc[6]        =   {13,    24,   35,   47,  60,     67 };
    int coffset[6]           = { 0, 9*11, 5*6, 4*4, 7*3, 6*10};
	
    int num_end_loop[6]      = { 1, 5,  5,  4,  3,  2};
    int eloop_index[6]       = { 0, 1,  1,  2,  3,  4 };
    int start_bloc[6]        = { 0, 0, 14, 25, 36, 48 };
    int start_eloc[6]        = {13, 3, 19, 31, 45, 51 };
	
    TestLoopPats(pat_setup, genlv, 6, 6, num_end_loop, eloop_index,  start_bloc, start_eloc, end_bloc, end_eloc, coffset);
	
	
	
    TestSimpleLoopPatFindCycle(pat_setup, genlv);

    EV_SegmentLookup* seglookup1 = genlv->GetSegmentLookupI();
    CHECK (seglookup1 != NULL);
    if (seglookup1 == NULL) return;
    EVP_SegLookupTest  lookupTest(seglookup1);

    std::vector<int> expLoc;
    std::vector<int> expType;

    // test ValidChangeLocation method
    bool valid_loc = false;
    bool isLoopInstr = false;
    valid_loc = seglookup1->ValidChangeLocation(EVP_LoopCountChange, 0, isLoopInstr);
    CHECK(valid_loc == false);
    CHECK(isLoopInstr == false);
    lookupTest.TestCacheLookup(expLoc, expType);

    expLoc.push_back(19);
    expType.push_back(EVP_LoopCountChange | EVP_SegLookupLoopInst);
    valid_loc = seglookup1->ValidChangeLocation(EVP_LoopCountChange, 19, isLoopInstr);
    CHECK(valid_loc == true);
    CHECK(isLoopInstr == true);
    lookupTest.TestCacheLookup(expLoc, expType);

    expLoc.push_back(32);
    expType.push_back(EVP_LoopCountChange | EVP_SegLookupLoopInst);
    valid_loc = seglookup1->ValidChangeLocation(EVP_LoopCountChange, 32, isLoopInstr);
    CHECK(valid_loc == true);
    CHECK(isLoopInstr == true);
    lookupTest.TestCacheLookup(expLoc, expType);

    // Verify the lookup cache is working correctly
    
    valid_loc = seglookup1->ValidChangeLocation(EVP_LoopCountChange, 19, isLoopInstr);
    CHECK(valid_loc == true);
    CHECK(isLoopInstr == true);
    lookupTest.TestCacheLookup(expLoc, expType);

    valid_loc = seglookup1->ValidChangeLocation(EVP_LoopCountChange, 0, isLoopInstr);
    CHECK(valid_loc == false);
    CHECK(isLoopInstr == false);
    lookupTest.TestCacheLookup(expLoc, expType);


    valid_loc = seglookup1->ValidChangeLocation(EVP_LoopCountChange, 32, isLoopInstr);
    CHECK(valid_loc == true);
    CHECK(isLoopInstr == true);
    lookupTest.TestCacheLookup(expLoc, expType);
	
	
    int nested_end_bloc[7]          = {  0,   14,           25,   43,  48,      61,                         64  };
    int nested_end_eloc[7]          = { 13,   24,           42,   47,  60,      63,                         68   };
    int nested_coffset[7]           = {  0, 19*7, 13*(15+7*20), 3*7, 9*3,  10*10,  14 *(4*7+10*3+11*10+12) };
    
    int nested_num_end_loop[4]      = { 1, 6,  5,  1};
    int nested_eloop_index[4]       = { 0, 1,  2,  6};
    int nested_start_bloc[4]        = { 0, 0, 25, 64 };
    int nested_start_eloc[4]        = {13, 3, 32, 68 };
    
    
    EVO_TIPattern *tipat2 = (EVO_TIPattern *)TR_FindSymbol("PatSupportNestedLoop", EV_TI_PATTERN);
    CHECK(tipat2 != NULL);
    if (tipat2 == NULL) return;
    
    if (running_gcov) {
	tipat2->DebugDump(stdout, 0, "all");
    }

    // setup the value for SendPipeline and MatchPipeline
    tipat2->Translate();


    // get the period information for the pattern
    PatternLV* genlv2 = tipat2->GetGenericPatternLVI();
    CHECK(genlv2 != NULL);
    if (genlv2 == NULL) return;
    
    TestLoopPats(pat_setup, genlv2, 4, 7, nested_num_end_loop, nested_eloop_index,  nested_start_bloc,
		 nested_start_eloc, nested_end_bloc, nested_end_eloc, nested_coffset);
    
    TestNestedLoopPatFindCycle(pat_setup, genlv2);



    {
	
	EVO_PatSetup *pat_setup = (EVO_PatSetup*)TR_FindSymbol(MPSA, EV_PAT_SETUP);
	CHECK(pat_setup != NULL);
	
	EVO_TIPattern *tipat1 = (EVO_TIPattern *)TR_FindSymbol("MPatSupportSimpleLoop", EV_TI_PATTERN);
	CHECK(tipat1 != NULL);

	if (tipat1 == NULL) return;
	
	if (running_gcov) {
	    tipat1->DebugDump(stdout, 0, "all");
	}

	// setup the value for SendPipeline and MatchPipeline
	tipat1->Translate();

	// get the period information for the pattern
	PatternLV* genlv = tipat1->GetGenericPatternLVI();
	CHECK(genlv != NULL);
	if (genlv == NULL) return;
	
	
	int end_bloc[6]        =   { 0,    14,   25,   36,  48,     61 };
	int end_eloc[6]        =   {14,    25,   36,   48,  61,     68 };
	int coffset[6]           = { 0, 9*11, 5*6, 4*4, 7*3, 6*10};
	
	int num_end_loop[6]      = { 1, 5,  5,  4,  3,  2};
	int eloop_index[6]       = { 0, 1,  1,  2,  3,  4 };
	int start_bloc[6]        = { 0, 0, 14, 25, 36, 48 };
	int start_eloc[6]        = {13, 3, 19, 32, 45, 51 };
	
	TestLoopPats(pat_setup, genlv, 6, 6, num_end_loop, eloop_index,  start_bloc, start_eloc, end_bloc, end_eloc, coffset);
	
	
	
	TestSimpleLoopPatFindCycle(pat_setup, genlv);
	

        EV_SegmentLookup* seglookup1 = genlv->GetSegmentLookupI();
        CHECK (seglookup1 != NULL);
        if (seglookup1 == NULL) return;
        EVP_SegLookupTest  lookupTest(seglookup1);


        std::vector<int> expLoc;
        std::vector<int> expType;

        // test ValidChangeLocation method
        bool valid_loc = false;
        bool isLoopInstr = false;

        valid_loc = seglookup1->ValidChangeLocation(EVP_LoopCountChange, 0, isLoopInstr);
        CHECK(valid_loc == false);
        CHECK(isLoopInstr == false);
        lookupTest.TestCacheLookup(expLoc, expType);
        
        expLoc.push_back(18);
        expType.push_back(EVP_LoopCountChange);
        valid_loc = seglookup1->ValidChangeLocation(EVP_LoopCountChange, 18, isLoopInstr);
        CHECK(valid_loc == true);
        CHECK(isLoopInstr == false);
        lookupTest.TestCacheLookup(expLoc, expType);
        
        expLoc.push_back(31);
        expType.push_back(EVP_LoopCountChange);
        valid_loc = seglookup1->ValidChangeLocation(EVP_LoopCountChange, 31, isLoopInstr);
        CHECK(valid_loc == true);
        CHECK(isLoopInstr == false);
        lookupTest.TestCacheLookup(expLoc, expType);


        // test the internal data cache

        valid_loc = seglookup1->ValidChangeLocation(EVP_LoopCountChange, 18, isLoopInstr);
        CHECK(valid_loc == true);
        CHECK(isLoopInstr == false);
        lookupTest.TestCacheLookup(expLoc, expType);

        valid_loc = seglookup1->ValidChangeLocation(EVP_LoopCountChange, 0, isLoopInstr);
        CHECK(valid_loc == false);
        CHECK(isLoopInstr == false);
        lookupTest.TestCacheLookup(expLoc, expType);
        
        valid_loc = seglookup1->ValidChangeLocation(EVP_LoopCountChange, 31, isLoopInstr);
        CHECK(valid_loc == true);
        CHECK(isLoopInstr == false);
        lookupTest.TestCacheLookup(expLoc, expType);
	

	
	
	int nested_end_bloc[7]          = {  0,   14,           25,   43,  48,      61,                         64  };
	int nested_end_eloc[7]          = { 14,   25,           43,   48,  61,      64,                         68   };
	int nested_coffset[7]           = {  0, 19*7, 13*(15+7*20), 3*7, 9*3,  10*10,  14 *(4*7+10*3+11*10+12) };
	
	int nested_num_end_loop[4]      = { 1, 6,  5,  1};
	int nested_eloop_index[4]       = { 0, 1,  2,  6};
	int nested_start_bloc[4]        = { 0, 0, 25, 64 };
	int nested_start_eloc[4]        = {13, 3, 32, 68 };
	
	
	EVO_TIPattern *tipat2 = (EVO_TIPattern *)TR_FindSymbol("MPatSupportNestedLoop", EV_TI_PATTERN);
	CHECK(tipat2 != NULL);
	if (tipat2 == NULL) return;

	if (running_gcov) {
	    tipat2->DebugDump(stdout, 0, "all");
	}

	// setup the value for SendPipeline and MatchPipeline
	tipat2->Translate();

	
	// get the period information for the pattern
	PatternLV* genlv2 = tipat2->GetGenericPatternLVI();
	CHECK(genlv2 != NULL);
	if (genlv2 == NULL) return;
	
	TestLoopPats(pat_setup, genlv2, 4, 7, nested_num_end_loop, nested_eloop_index,  nested_start_bloc,
		     nested_start_eloc, nested_end_bloc, nested_end_eloc, nested_coffset);
	
	TestNestedLoopPatFindCycle(pat_setup, genlv2);


	// test infinite loop error.

	EVO_TIPattern *tipat3 = (EVO_TIPattern *)TR_FindSymbol("MPatSupportLoopNoDec", EV_TI_PATTERN);
	CHECK(tipat3 != NULL);
	if (tipat3 == NULL) return;

	// setup the value for SendPipeline and MatchPipeline
	tipat3->Translate();

	PatternLV* genlv3 = tipat3->GetGenericPatternLVI();
	CHECK(genlv3 != NULL);
	if (genlv3 == NULL) return;


	std::vector<PatternLV*> PatSet;
	PatSet.push_back(genlv3);
	const char* thread_name = pat_setup->GetName();
	genlv3->ResolveUIRefs(PatSet, thread_name, true);

	// check the segment lookup for this pattern object

	EV_SegmentLookup* seglookup = genlv3->GetSegmentLookupI();
	CHECK (seglookup != NULL);
	if (seglookup == NULL) return;

	int start_vii, end_vii;
	unsigned32 num_cycles = 0;
	int64 cycle_ticks = 0;
	int lstatus = seglookup->GetStartStop(0, 19, start_vii, end_vii, num_cycles, cycle_ticks);
	CHECK(lstatus < 0);

    }
}


// SPR162988 
// Modify a loop count and ensure that the simulation properly reflects the change
TEST(SegmentLookupModifyLoops)
{

    UnitTestSetupObjects utso("SetupVLSI");
    int status = 0;
    
    EVO_PatSetup *pat_setup = (EVO_PatSetup*)TR_FindSymbol(Seq1, EV_PAT_SETUP);
    CHECK(pat_setup != NULL);

    
    EVO_TIPattern *tipat1 = (EVO_TIPattern *)TR_FindSymbol("PatSupportSimpleLoop", EV_TI_PATTERN);
    CHECK(tipat1 != NULL);
    if (tipat1 == NULL) return;

    // get the period information for the pattern
    PatternLV* genlv = tipat1->GetGenericPatternLVI();
    CHECK(genlv != NULL);
    if (genlv == NULL) return;
   
    DIGITAL.ExecutePattern("PatSupportSimpleLoop");

    // perform simulation 0-2, (3-13)x10, 14-18
    vector<int> expectVectorOffsets, actualVectorOffsets;
    for (int i = 0; i <= 2; i++) expectVectorOffsets.push_back(i);
    for (int loopa = 0; loopa < 10; loopa++)
        for (int i = 3; i <= 13; i++)
            expectVectorOffsets.push_back(i);
    for (int i = 14; i <= 18; i++)
        expectVectorOffsets.push_back(i);
        
    EV_VSegVectorMap VectorMap; 
    CHECK_ABORT_FAIL(pat_setup->GetSegmentVectorMap ( UTLDigitalSlice(0,1), 0, EV_SegmentLookup::END_OF_PATTERN, VectorMap));
    for (int i = 0; i < expectVectorOffsets.size(); i++)
        actualVectorOffsets.push_back(VectorMap.VectorOffset[i]);
    CHECK_EQUAL (expectVectorOffsets, actualVectorOffsets);
     
    genlv->SetMicroInstruction (3, "LOOPA 5"); // modify loop counter from 10 to 5

    DIGITAL.ExecutePattern("PatSupportSimpleLoop");

    // perform simulation. 0-2, (3-13)x5, 14-18
    expectVectorOffsets.clear();
    actualVectorOffsets.clear();
    for (int i = 0; i <= 2; i++) expectVectorOffsets.push_back(i);
    for (int loopa = 0; loopa < 5; loopa++)
        for (int i = 3; i <= 13; i++)
            expectVectorOffsets.push_back(i);
    for (int i = 14; i <= 18; i++)
        expectVectorOffsets.push_back(i);

    EV_VSegVectorMap VectorMap2; 
    CHECK_ABORT_FAIL(pat_setup->GetSegmentVectorMap ( UTLDigitalSlice(0,1), 0, EV_SegmentLookup::END_OF_PATTERN, VectorMap2));
    for (int i = 0; i < expectVectorOffsets.size(); i++)
        actualVectorOffsets.push_back(VectorMap2.VectorOffset[i]);
    CHECK_EQUAL (expectVectorOffsets, actualVectorOffsets);

}

int TestJmpPats( BaseSymbol* basesym, 
		 PatternLV* genlv,
		 int num_loop_recs,
		 int num_expect_loops,
		 int* num_end_loop,
		 int* eloop_index,
		 int* start_bloc,
		 int* start_eloc,
		 int* end_bloc,
		 int* end_eloc,
		 int* coffset)



{

    IMPORT_UT_CONTEXT();

    printf ("Testing Jmp pattern %s \n", EV_NS(genlv->GetName()));

    std::vector<PatternLV*> PatSet;
    PatSet.push_back(genlv);
    const char* thread_name = basesym->GetName();
    genlv->ResolveUIRefs(PatSet, thread_name, true);

    VIntArray WFTNameIds (BASE_SHMINFO,-1);
    VDoubleArray WFTNameIdPeriods (BASE_SHMINFO,0.0);
    //int num_vectors  = 0;

    CHECK(genlv != NULL);
 
    expected_data_t* expect_data = NULL;
    /*num_vectors =*/ GetSLPatternExpectData (genlv, expect_data);

    // update the expect data to take into account the loops, note this code
    // assumes all vectors in the pattern have the same period, which is the
    // case for PatSupportSimpleLoop.
    
    int cycle_offset = 0;
    double time_offset = 0.0;
    for (int loop = 0; loop < num_expect_loops; loop++) {
        cycle_offset += coffset[loop];
	{
	  time_offset += expect_data[0].period*coffset[loop];
	  for (int vec = end_bloc[loop]; vec < end_eloc[loop]; vec++)  {
	      expect_data[vec].start_count += cycle_offset;
	      expect_data[vec].end_count += cycle_offset;
	      expect_data[vec].start_time += time_offset;
	      expect_data[vec].end_time += time_offset;
	  }
	}
    }


    // check the segment lookup for this pattern object

    EV_SegmentLookup* seglookup = genlv->GetSegmentLookupI();
    CHECK (seglookup != NULL);
    if (seglookup == NULL)
    {
        delete [] expect_data;
        return -1;
    }


    // check from before 0..3 to end locations
    for (int loop = 0; loop < num_loop_recs; loop++) {
	for (int end_loop = 0; end_loop < num_end_loop[loop]; end_loop++) {
	    for (int start = start_bloc[loop]; start < start_eloc[loop]; start++)   {
	        for (int end = end_bloc[eloop_index[loop]+end_loop]; end < end_eloc[eloop_index[loop]+end_loop]; end++)  {
		    if (end >= start)
		        TestStartStop(seglookup, expect_data, start, end);
		}
	    }
	}
    }


    // check from before 0..3 to end locations
    for (int loop = 0; loop < num_loop_recs; loop++) {
	for (int end_loop = 0; end_loop < num_end_loop[loop]; end_loop++) {
	    for (int start = start_bloc[loop]; start < start_eloc[loop]; start++)   {
	        for (int end = end_bloc[eloop_index[loop]+end_loop]; end < end_eloc[eloop_index[loop]+end_loop]; end++)  {
		    if (end >= start)
		        TestFindVec(seglookup, expect_data, start, end);
		}
	    }
	}
    }

    delete [] expect_data;

    return 0;
}



TEST(SegmentLookupJmp)
{

    int status = 0;
    
    EVO_PatSetup *patsetup = (EVO_PatSetup*)TR_FindSymbol(MPSA, EV_PAT_SETUP);
    CHECK(patsetup != NULL);
    
    EVO_TIPattern *tipat1 = (EVO_TIPattern *)TR_FindSymbol("MPatSupportInternalJmp", EV_TI_PATTERN);
    CHECK(tipat1 != NULL);
    if (tipat1 == NULL) return;

    if (running_gcov) {
	tipat1->DebugDump(stdout, 0, "all");
    }

    // setup the value for SendPipeline and MatchPipeline
    tipat1->Translate();

    // get the period information for the pattern
    PatternLV* genlv = tipat1->GetGenericPatternLVI();
    CHECK(genlv != NULL);
    if (genlv == NULL) return;
    
	
    int end_bloc[3]        =   { 13,    24,   60 };
    int end_eloc[3]        =   { 19,    32,   68 };
    int coffset[3]           = { -9,    -4,   -27};
    
    int num_end_loop[3]      = { 3,  2,  1 };
    int eloop_index[3]       = { 0,  1,  2 };
    int start_bloc[3]        = { 0, 13,  24 };
    int start_eloc[3]        = { 3, 19,  32 };
    
    TestJmpPats(patsetup, genlv, 3, 3, num_end_loop, eloop_index,  start_bloc,
		start_eloc, end_bloc, end_eloc, coffset);
    
	
	
    EVO_TIPattern *tipat2 = (EVO_TIPattern *)TR_FindSymbol("MPatSupportInternalCJmp", EV_TI_PATTERN);
    CHECK(tipat2 != NULL);
    if (tipat2 == NULL) return;


    if (running_gcov) {
	tipat2->DebugDump(stdout, 0, "all");
    }

    // setup the value for SendPipeline and MatchPipeline
    tipat2->Translate();
    
    // get the period information for the pattern
    PatternLV* genlv2 = tipat2->GetGenericPatternLVI();
    CHECK(genlv2 != NULL);
    if (genlv2 == NULL) return;
    
	// Test the ContainsCJMP method of the MicroInstrParser object.

	const MicroInstParser* parser = genlv2->ParseMicroInst (0);
	CHECK(parser != NULL);
	CHECK(parser->ContainsCJMP() == FALSE);

	parser = genlv2->ParseMicroInst (3);
	CHECK(parser != NULL);
	CHECK(parser->ContainsCJMP() == TRUE);
	
    
    // the following start/end conditions will cause the the first Cjmp to be skipped,
    // the second Cjmp to be taken, and the third Cjmp to te skipped.
    int cjmp_end_bloc1[3]        =   {  0,    24,   33 };
    int cjmp_end_eloc1[3]        =   { 19,    33,   68 };
    int cjmp_coffset1[3]           = {  0,    -4,   0};
    
    int cjmp_num_end_loop1[4]      = { 3,  2,   2 };
    int cjmp_eloop_index1[4]       = { 0,  1,   1  };
    int cjmp_start_bloc1[4]        = { 0,  4,  13 };
    int cjmp_start_eloc1[4]        = { 1, 12,  14 };
    
    TestJmpPats(patsetup, genlv2, 4, 3, cjmp_num_end_loop1, cjmp_eloop_index1,  cjmp_start_bloc1,
		cjmp_start_eloc1, cjmp_end_bloc1, cjmp_end_eloc1, cjmp_coffset1);
    
    
    // the following start/end conditions will cause the the second  Cjmp to be skipped, 
    // and the third Cjmp to te skipped.
    int cjmp_end_bloc2[3]        =   { 15,    60 };
    int cjmp_end_eloc2[3]        =   { 31,    68 };
    int cjmp_coffset2[3]           = { 0,      0};
    
    int cjmp_num_end_loop2[2]      = { 2 };
    int cjmp_eloop_index2[2]       = { 1  };
    int cjmp_start_bloc2[2]        = { 14 };
    int cjmp_start_eloc2[2]        = { 15 };
    
    TestJmpPats(patsetup, genlv2, 1, 2, cjmp_num_end_loop2, cjmp_eloop_index2,  cjmp_start_bloc2,
		cjmp_start_eloc2, cjmp_end_bloc2, cjmp_end_eloc2, cjmp_coffset2);
    
}

TEST(SegmentLookupExternalJmp)
{

    printf ("Testing ExternalJmp pattern \n");
    
    int status = 0;
    
    EVO_PatSetup *patsetup = (EVO_PatSetup*)TR_FindSymbol(MPSA, EV_PAT_SETUP);
    CHECK(patsetup != NULL);
    
    
    EVO_TIPattern *tipat1 = (EVO_TIPattern *)TR_FindSymbol("MPatSupportExternalJmpTest", EV_TI_PATTERN);
    CHECK(tipat1 != NULL);
    if (tipat1 == NULL) return;

    if (running_gcov) {
	tipat1->DebugDump(stdout, 0, "all");
    }

    // setup the value for SendPipeline and MatchPipeline
    tipat1->Translate();


    // get the period information for the pattern
    PatternLV* genlv_test = tipat1->GetGenericPatternLVI();
    CHECK(genlv_test != NULL);
    if (genlv_test == NULL) return;
    
    
    
    EVO_TIPattern *tipat2 = (EVO_TIPattern *)TR_FindSymbol("MPatSupportExternalJmpDest", EV_TI_PATTERN);
    CHECK(tipat2 != NULL);
    if (tipat2 == NULL) return;


    if (running_gcov) {
	tipat2->DebugDump(stdout, 0, "all");
    }
    

    // setup the value for SendPipeline and MatchPipeline
    tipat2->Translate();

    // get the period information for the pattern
    PatternLV* genlv_dest = tipat2->GetGenericPatternLVI();
    CHECK(genlv_dest != NULL);
    if (genlv_dest == NULL) return;
    
    
    
    int end_bloc[1]        =   { 10 };
    int end_eloc[1]        =   { 26 };
    int coffset[1]           = { 15 };
    
    int num_end_loop[2]      = { 1,  1 };
    int eloop_index[2]       = { 0,  0 };
    int start_bloc[2]        = { 0, 10 };
    int start_eloc[2]        = { 6, 26 };
    
    
    std::vector<PatternLV*> PatSet;
    PatSet.push_back(genlv_test);
    PatSet.push_back(genlv_dest);
    const char* thread_name = patsetup->GetName();
    genlv_test->ResolveUIRefs(PatSet, thread_name, true);
    genlv_dest->ResolveUIRefs(PatSet, thread_name, true);
    
    VIntArray WFTNameIds (BASE_SHMINFO,-1);
    VDoubleArray WFTNameIdPeriods (BASE_SHMINFO,0.0);
    //int num_vectors  = 0;
    
    expected_data_t* expect_data = NULL;
    /*num_vectors =*/ GetSLPatternExpectData (genlv_test, expect_data);
    
    // update the expect data to take into account the loops, note this code
    // assumes all vectors in the pattern have the same period, which is the
    // case for PatSupportSimpleLoop.
	
    int cycle_offset = 0;
    double time_offset = 0.0;
    for (int loop = 0; loop < 1; loop++) {
	cycle_offset += coffset[loop];
	{
	    time_offset += expect_data[0].period*coffset[loop];
	    for (int vec = end_bloc[loop]; vec < end_eloc[loop]; vec++)  {
		expect_data[vec].start_count += cycle_offset;
		expect_data[vec].end_count += cycle_offset;
		expect_data[vec].start_time += time_offset;
		expect_data[vec].end_time += time_offset;
	    }
	}
    }
    
    
    // check the segment lookup for this pattern object
    
    EV_SegmentLookup* seglookup = genlv_test->GetSegmentLookupI();
    CHECK (seglookup != NULL);
    if (seglookup == NULL)
    {
        delete [] expect_data;
        return;
    }
    
    
    // check from before 0..1 to end locations
    for (int loop = 0; loop < 2; loop++) {
	for (int end_loop = 0; end_loop < num_end_loop[loop]; end_loop++) {
	    for (int start = start_bloc[loop]; start < start_eloc[loop]; start++)   {
		for (int end = end_bloc[eloop_index[loop]+end_loop]; end < end_eloc[eloop_index[loop]+end_loop]; end++)  {
		    if (end >= start)
			TestStartStop(seglookup, expect_data, start, end);
		}
	    }
	}
    }

    delete [] expect_data;
}







int TestSubrPats(BaseSymbol* basesym, 
		 PatternLV* genlv,
                 PatternLV* genlv2,
		 int num_loop_recs,
		 int num_expect_loops,
		 int* num_end_loop,
		 int* eloop_index,
		 int* start_bloc,
		 int* start_eloc,
		 int* end_bloc,
		 int* end_eloc,
		 int* coffset)



{

    IMPORT_UT_CONTEXT();

    printf ("TestSubrPats %s \n", EV_NS(genlv->GetName()));

    std::vector<PatternLV*> PatSet;
    PatSet.push_back(genlv);
    PatSet.push_back(genlv2);
    const char* thread_name = basesym->GetName();
    genlv->ResolveUIRefs(PatSet, thread_name, true);

    VIntArray WFTNameIds (BASE_SHMINFO,-1);
    VDoubleArray WFTNameIdPeriods (BASE_SHMINFO,0.0);
    //int num_vectors  = 0;

    CHECK(genlv != NULL);
 
    expected_data_t* expect_data = NULL;
    /*num_vectors =*/ GetSLPatternExpectData (genlv, expect_data);

    // update the expect data to take into account the loops, note this code
    // assumes all vectors in the pattern have the same period, which is the
    // case for PatSupportSimpleLoop.
    
    int cycle_offset = 0;
    double time_offset = 0.0;
    for (int loop = 0; loop < num_expect_loops; loop++) {
        cycle_offset += coffset[loop];
	{
	  time_offset += expect_data[0].period*coffset[loop];
	  for (int vec = end_bloc[loop]; vec < end_eloc[loop]; vec++)  {
	      expect_data[vec].start_count += cycle_offset;
	      expect_data[vec].end_count += cycle_offset;
	      expect_data[vec].start_time += time_offset;
	      expect_data[vec].end_time += time_offset;
	  }
	}
    }


    // check the segment lookup for this pattern object

    EV_SegmentLookup* seglookup = genlv->GetSegmentLookupI();
    CHECK (seglookup != NULL);
    if (seglookup == NULL)
    {
        delete [] expect_data;
        return -1;
    }


    // check from before 0..3 to end locations
    for (int loop = 0; loop < num_loop_recs; loop++) {
	for (int end_loop = 0; end_loop < num_end_loop[loop]; end_loop++) {
	    for (int start = start_bloc[loop]; start < start_eloc[loop]; start++)   {
	        for (int end = end_bloc[eloop_index[loop]+end_loop]; end < end_eloc[eloop_index[loop]+end_loop]; end++)  {
		    if (end >= start)
		        TestStartStop(seglookup, expect_data, start, end);
		}
	    }
	}
    }


    // check from before 0..3 to end locations
    for (int loop = 0; loop < num_loop_recs; loop++) {
	for (int end_loop = 0; end_loop < num_end_loop[loop]; end_loop++) {
	    for (int start = start_bloc[loop]; start < start_eloc[loop]; start++)   {
	        for (int end = end_bloc[eloop_index[loop]+end_loop]; end < end_eloc[eloop_index[loop]+end_loop]; end++)  {
		    if (end >= start)
		        TestFindVec(seglookup, expect_data, start, end);
		}
	    }
	}
    }

    delete [] expect_data;

    return 0;
}



TEST(SegmentLookupSubr)
{
    int status = 0;
	
	
    EVO_PatSetup *patsetup = (EVO_PatSetup*)TR_FindSymbol(MPSA, EV_PAT_SETUP);
    CHECK(patsetup != NULL);
	
    EVO_TIPattern *tipat1 = (EVO_TIPattern *)TR_FindSymbol("MPatSupportSimpleSubr", EV_TI_PATTERN);
    CHECK(tipat1 != NULL);
    if (tipat1 == NULL) return;

    if (running_gcov) {
	tipat1->DebugDump(stdout, 0, "all");
    }

    // setup the value for SendPipeline and MatchPipeline
    tipat1->Translate();
    
    // get the period information for the pattern
    PatternLV* genlv = tipat1->GetGenericPatternLVI();
    CHECK(genlv != NULL);
    if (genlv == NULL) return;
    
	
    EVO_TIPattern *tipat2 = (EVO_TIPattern *)TR_FindSymbol("MPatSupportSubrExtDest", EV_TI_PATTERN);
    CHECK(tipat2 != NULL);
    if (tipat2 == NULL) return;

    // setup the value for SendPipeline and MatchPipeline
    tipat2->Translate();
    
    // get the period information for the pattern
    PatternLV* genlv2 = tipat2->GetGenericPatternLVI();
    CHECK(genlv2 != NULL);
    if (genlv2 == NULL) return;
    
	
    int end_bloc[4]        =   { 0,    8,   11,  14 };
    int end_eloc[4]        =   { 7,   10,   12,  20 };
    int coffset[4]           = { 0,   10,    9,  19 };
    
    int num_end_loop[4]      = { 4,  3,  2,    1 };
    int eloop_index[4]       = { 0,  1,  2,    3 };
    int start_bloc[4]        = { 0,  8,  11,  14 };
    int start_eloc[4]        = { 7, 10,  12,  20 };
    
    TestSubrPats(patsetup, genlv, genlv2, 4, 4, num_end_loop, eloop_index,  start_bloc,
		 start_eloc, end_bloc, end_eloc, coffset);
    
}

//
// Custom == operator with the fields we care about for the purpose
// of this SUT
bool 
operator== (const EV_VSegData& a, const EV_VSegData& b)
{
    return (
       a.m_digSlice == b.m_digSlice &&
       a.Offset == b.Offset &&
       a.Count == b.Count &&
       a.dataRatioIndex == b.dataRatioIndex &&
       a.RptNum == b.RptNum &&
       a.TotalRpt == b.TotalRpt &&
       a.StartTic == b.StartTic &&
       a.PeriodTic == b.PeriodTic &&
       a.DataStatus == b.DataStatus &&
       a.ScanRegister == b.ScanRegister
    );
}



//
// This test is to check that a subroutine in a reference pattern
// is handled properly.
TEST(SegmentLookupSubrRef)
{
    int status = 0;
	
    UnitTestSetupObjects utso(Seq1);
    CHECK_ABORT_FAIL(utso.Valid());

    DIGITAL.ExecutePattern("SubrRef_Th");

    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Seq1);
    CHECK_ABORT_FAIL(setup);

    const int64 T0Period = EV_CURTP->Stage3()->TimeToTicks(100e-9);
    const int NumCycles = 33;
    const int NumVectors = 19;

    EV_VSegData segDataStart, segDataLast, segDataEnd, segDataStartExpect, segDataLastExpect, segDataEndExpect;
    UTLDigitalSlice slice(0, 1);
    setup->GetSegmentInfo (slice, 1, segDataStart);            // first cycle
    setup->GetSegmentInfo (slice, NumCycles, segDataLast);     // last cycle
    setup->GetSegmentInfo (slice, NumCycles+1, segDataEnd);             // beyond last cycle

    segDataStartExpect.Set(1, 0, 0, 1, 1, 0, T0Period);
    segDataLastExpect.Set(NumCycles, 0, NumVectors, 1, 1, ((NumCycles-1)*T0Period), T0Period);
    segDataEndExpect.Set(NumCycles, 0, 0, 0, 0, (NumCycles*T0Period), (int64)0);
    segDataEndExpect.SetDataStatus(EVP_BeyondEndOfData);
    CHECK_EQUAL (segDataStartExpect, segDataStart);
    CHECK_EQUAL (segDataLastExpect, segDataLast);
    CHECK_EQUAL (segDataEndExpect, segDataEnd);
    //
    // Get the segment vector map and check a few of the fields to make sure they are mapped
    // properly. This is mainly to check that the patternLV is populated and the period is
    // correct for both patterns (since there was a bug which prevented the reference pattern
    // periods from being populated).
    EV_VSegVectorMap vectorMap;
    CHECK_EQUAL (TRUE, setup->GetSegmentVectorMap(slice, segDataStart.GetStartTic(), segDataLast.GetEndTic(), vectorMap));
    CHECK_EQUAL (NumCycles, vectorMap.NumCycles);
    PatternLV **vmap_patdata = vectorMap.GetPatDataArray();
    int* vmap_vectorOffset = vectorMap.GetVectorOffsetArray();
    int64* vmap_periodData = vectorMap.GetPeriodDataArray();
    for (int cycle = 0; cycle < NumCycles; cycle++)
    {
        int offset = cycle;
        if (cycle >= 3 && cycle < 5)
            offset = cycle-3;
        else if (cycle >= 5 && cycle < 15)
            offset = 2;
        else if (cycle == 15)
            offset = 3;
        else if (cycle > 15 )
            offset = cycle-13;
        CHECK_ABORT_FAIL (vmap_patdata[cycle]);
        CHECK_EQUAL(offset, vmap_vectorOffset[cycle]);
        CHECK_EQUAL(T0Period, vmap_periodData[cycle]);
    }
}



TEST(PatternReload)
{
    EVO_PatSetup *patsetup = (EVO_PatSetup*)TR_FindSymbol(MPSA, EV_PAT_SETUP);
    CHECK(patsetup != NULL);

    EVO_TIPattern *tipat0 = (EVO_TIPattern *)patsetup->GetPatternListRowObject(0);
    EVO_TIPattern *tipat1 = (EVO_TIPattern *)patsetup->GetPatternListRowObject(1);
    CHECK(tipat0 && tipat1);
    if (!tipat0 || !tipat1) return;

    tipat0->ResetLoaderStatus (EVP_PatternStale);
    tipat1->ResetLoaderStatus (EVP_PatternStale);

    UTLPatternSupport pat_support0(tipat0->GetTIPatternID());
    UTLPatternSupport pat_support1(tipat1->GetTIPatternID());

    CHECK_EQUAL (UTL_PAT_SYNC, pat_support0.GetPatternStatus());
    CHECK_EQUAL (UTL_PAT_SYNC, pat_support1.GetPatternStatus());
    patsetup->ForcePatternReload();
    CHECK_EQUAL (UTL_PAT_FORCE_RELOAD, pat_support0.GetPatternStatus());
    CHECK_EQUAL (UTL_PAT_FORCE_RELOAD, pat_support1.GetPatternStatus());
}


//
// This test checks the loop stack mechanism on counter A
// on X-series. The pattern uses loop counter A 10 times in a series
// of recursive subroutines. 10 times is deeper than the GX counter
// stack would support and only works because of the Xseries counter
// 1 stack.
TEST(NestedLoopFX)
{
    // run this test only on the FX config
    if (adapterboardName != "Site2_FX")
        return;

    cout << "Testing PatSupportNestedLoopFX" << endl;
    UnitTestSetupObjects utso("SetupVLSI_FX"); 
    CHECK_ABORT_FAIL (utso.Valid());

    DIGITAL.ExecutePattern("PatSupportNestedLoopFX");

    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol("SetupVLSI_FX");
    CHECK_ABORT_FAIL(setup);

    UTLDigitalSlice slice(0, 1);
    EV_VSegData segDataEnd;
    setup->GetSegmentInfo (slice, (int64)-1, segDataEnd);
    CHECK_EQUAL (72800, segDataEnd.Count);
}

//
// This test checks all 8 loop counters on the GX as well
// as the 4 extra loop counters on an MSPG pattern
TEST(NestedLoopsMspg)
{
    // run this test only on the diamondx config
    if (adapterboardName != "Site2_DMDX")
        return;

    cout << "Testing PatSupportNestedLoopMspg_Th" << endl;
    UnitTestSetupObjects utso("SetupVLSI_DMDx"); 
    CHECK_ABORT_FAIL (utso.Valid());

    DIGITAL.ExecutePattern("PatSupportNestedLoopMspg_Th");

    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol("SetupVLSI_DMDx");
    CHECK_ABORT_FAIL(setup);

    UTLDigitalSlice slice(0, 1);
    EV_VSegData segDataEnd;
    setup->GetSegmentInfo (slice, (int64)-1, segDataEnd);
    CHECK_EQUAL (27647, segDataEnd.Count);
}



TEST(TestScanRpt)
{
    // Verify that the RptNum is correct the start/end cycles are completely contained in the scan chain.
    // There was a bug that caused the RptNum to always start at 1 if the start/end cycle was completely
    // contained in the scan chain.
    // 
    printf ("TestScanRpt\n");

    EVO_TIPattern *tipat1 = (EVO_TIPattern *)TR_FindSymbol("PatSupportScan", EV_TI_PATTERN);
    CHECK(tipat1 != NULL);
    if (tipat1 == NULL) return;

    tipat1->Translate();

    if (running_gcov) {
	tipat1->DebugDump(stdout, 0, "all");
    }
    
    // setup the value for SendPipeline and MatchPipeline
    tipat1->Translate();

    // get the period information for the pattern
    PatternLV* genlv = tipat1->GetGenericPatternLVI();
    CHECK(genlv != NULL);
    if (genlv == NULL) return;

    std::vector<PatternLV*> PatSet;
    PatSet.push_back(genlv);
    genlv->ResolveUIRefs(PatSet, "checkCycle", true);

    VIntArray WFTNameIds (BASE_SHMINFO,-1);
    VDoubleArray WFTNameIdPeriods (BASE_SHMINFO,0.0);
    int status = GetPeriodInfo(genlv, WFTNameIds, WFTNameIdPeriods);
    CHECK_EQUAL(0, status);

    EV_SegmentLookup* seglookup = genlv->GetSegmentLookupI();
    CHECK (seglookup != NULL);
    if (seglookup == NULL)
    {
        return;
    }

    EV_SegVMap VectorMap;
    VectorMap.Init(11);
    int32 numCycles = seglookup->GetFlatVectorData (0, 35, 15, 25, VectorMap);
    CHECK_EQUAL(11, numCycles);

    int scanRptOffset = 7; // scan chain starts at cycle 9 and we are ask for cycle 15 (the 7th cycle in the scan chain)
    int RptNumCycles = VectorMap.RepeatNum.LargestDefined() +1;
    CHECK_EQUAL(11, RptNumCycles);
    for (int cycle_index = 0; cycle_index < RptNumCycles; cycle_index++) {
	CHECK_EQUAL(scanRptOffset+cycle_index, VectorMap.RepeatNum[cycle_index]);
    }
}


TEST(SegmentLookupVectorIds)
{
    printf ("Testing SegmentLookupVectorIds\n");

    EVO_TIPattern *tipat1 = (EVO_TIPattern *)TR_FindSymbol("PatSupportSLMultiplePeriods2", EV_TI_PATTERN);
    CHECK(tipat1 != NULL);
    if (tipat1 == NULL) 
        return;

    tipat1->Translate();

    if (running_gcov)
        tipat1->DebugDump(stdout, 0, "all");
    
    // get the vector ID information for the pattern
    PatternLV* genlv = tipat1->GetGenericPatternLVI();
    CHECK(genlv != NULL);
    if (genlv == NULL) 
        return;

    std::vector<PatternLV*> PatSet;
    PatSet.push_back(genlv);
    genlv->ResolveUIRefs(PatSet, "PatSupportSLMultiplePeriods2", true);

    EV_SegmentLookup* seglookup = genlv->GetSegmentLookupI();
    CHECK (seglookup != NULL);
    if (seglookup == NULL)
        return;

    EV_SegVMap VectorMap;
    VectorMap.Init(10);
    int32 numCycles = seglookup->GetFlatVectorData (0, 9, 1, 10, VectorMap);
    CHECK_EQUAL(10, numCycles);

    std::vector<std::string> WFTNames = { "W1", "W2", "W2", "W3", "W3", "W3", "W4", "W4", "W4", "W4" };
    for(int index(0); index < numCycles; ++index) {
        EVP_VectorID vectorId(VectorMap.VectorId[index]);
        EV_WFTNameId wftNameId(vectorId.GetWFTNameId());
        const char *name(wftNameId.GetName());
        CHECK(name != NULL);
        if(name == NULL) {
            std::cout << "VectorMap.VectorId[" << index << "].GetWFTNameId().GetName() returned NULL" << std::endl;
            continue;
        }
        CHECK_EQUAL(WFTNames[index], std::string(name));
    }
}

// Test the effect of stop count on GetSegmentVectorMap
TEST (SegmentLookupStopCount)
{
    UnitTestSetupObjects utso(Seq1);
    EVO_PatSetup *pat_setup = (EVO_PatSetup*)TR_FindSymbol(Seq1, EV_PAT_SETUP);
    CHECK(pat_setup != NULL);

    // A pattern doesn't have a stop count, so try the pattern first
    DIGITAL.ExecutePattern ("PatSupportSLSimple");
    EV_VSegVectorMap VectorMap; 
    CHECK_ABORT_FAIL(pat_setup->GetSegmentVectorMap ( UTLDigitalSlice(0,1), 0, EV_SegmentLookup::END_OF_PATTERN, VectorMap));
    const int full_pattern_cycle_count = 100262;
    CHECK_EQUAL (full_pattern_cycle_count, VectorMap.NumCycles);

    // Now execute a burst containing the same pattern. The execution should stop at
    // cycle 200, which is the stop count for this burst
    DIGITAL.ExecutePattern ("Th1");
    CHECK_ABORT_FAIL(pat_setup->GetSegmentVectorMap ( UTLDigitalSlice(0,1), 0, EV_SegmentLookup::END_OF_PATTERN, VectorMap));

    const int th1_stop_count = 200;
    CHECK_EQUAL (th1_stop_count, VectorMap.NumCycles);
}

// Test the effect of ignore count on GetSegmentVectorMap
TEST (SegmentLookupIgnoreCount)
{
    UnitTestSetupObjects utso(Seq1);
    EVO_PatSetup *pat_setup = (EVO_PatSetup*)TR_FindSymbol(Seq1, EV_PAT_SETUP);
    CHECK(pat_setup != NULL);

    // A pattern doesn't have an ignore count, so try the pattern first
    DIGITAL.ExecutePattern ("PatSupportSLMultiplePeriods");
    EV_VSegVectorMap VectorMap; 
    CHECK_ABORT_FAIL(pat_setup->GetSegmentVectorMap ( UTLDigitalSlice(0,1), 0, EV_SegmentLookup::END_OF_PATTERN, VectorMap));
    for (int cycleIdx = 0; cycleIdx < VectorMap.NumCycles; cycleIdx++)
    {
        // All cycle flags will be 0, the inhibit fail flag will not be set
        int expectData = 0;
        CHECK_EQUAL (0, VectorMap.m_perCycleFlags[cycleIdx]);
    }

    // Now execute a burst containing the same pattern. The inhibit fail flag should be set up
    // to cycle 100, which is the ignore count for this burst
    DIGITAL.ExecutePattern ("Th2");
    CHECK_ABORT_FAIL(pat_setup->GetSegmentVectorMap ( UTLDigitalSlice(0,1), 0, EV_SegmentLookup::END_OF_PATTERN, VectorMap));

    const int th1_ignore_count = 100;
    for (int cycleIdx = 0; cycleIdx < VectorMap.NumCycles; cycleIdx++)
    {
        int expectData = (cycleIdx < th1_ignore_count) ? EV_VSegVectorMap::FailsInhibitedCycleFlag : 0;
        CHECK_EQUAL (expectData, VectorMap.m_perCycleFlags[cycleIdx]);
        if (expectData != VectorMap.m_perCycleFlags[cycleIdx])
            cout << "cycle=" << VectorMap.CycleCount[cycleIdx] << " expect=" << expectData << " actual=" << VectorMap.m_perCycleFlags[cycleIdx] << endl;
    }
}

// Test Fail On / Fail Off microinstructions
TEST (FailOnOff)
{
    UnitTestSetupObjects utso(Seq1);
    EVO_PatSetup *pat_setup = (EVO_PatSetup*)TR_FindSymbol(Seq1, EV_PAT_SETUP);
    CHECK(pat_setup != NULL);

    // A pattern doesn't have an ignore count, so try the pattern first
    DIGITAL.ExecutePattern ("PatSupportIgnoreFails");
    EV_VSegVectorMap VectorMap; 
    CHECK_ABORT_FAIL(pat_setup->GetSegmentVectorMap ( UTLDigitalSlice(0,1), 0, EV_SegmentLookup::END_OF_PATTERN, VectorMap));

    // In this pattern cycles 35-39 have inhibited fails
    for (int cycleIdx = 0; cycleIdx < VectorMap.NumCycles; cycleIdx++)
    {
        int expectData = (VectorMap.CycleCount[cycleIdx] >= 35 && VectorMap.CycleCount[cycleIdx] <= 39) ? EV_VSegVectorMap::FailsInhibitedCycleFlag : 0;
        CHECK_EQUAL (expectData, VectorMap.m_perCycleFlags[cycleIdx]);
        if (expectData != VectorMap.m_perCycleFlags[cycleIdx])
            cout << "cycle=" << VectorMap.CycleCount[cycleIdx] << " expect=" << expectData << " actual=" << VectorMap.m_perCycleFlags[cycleIdx] << endl;
    }
}

// *****************************************************************************
bool SetupForTests()
{
    {
    	SharedMemory::lock shmLock;
	EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
	UTL_GateModelDriverCalls(true);
        SetUnitTestCheckAdvisory(true); // turn on advisory checking

        // This test runs on two configs, dmdx and fx.
        BoolS slot_valid;
        BoardInfoStruct bd = SYS.TesterBoardInfo(TESTHEAD_CRATE, 13, slot_valid);
        adapterboardName = (slot_valid && bd.PartName == "TH_PECFX2") ? "Site2_FX" : "Site2_DMDX";
        bool adapterboardPass = SetActiveAdapterboard(adapterboardName.c_str());
        cout << "Selecting adapterboard: " << adapterboardName << ((adapterboardPass) ? " Successful" : " Failed") << endl;

	EVO_PatSetup::CheckAndBindPatterns(TRUE);
    }
    return true;
}

bool PresetupPattern()
{

    const char *do_gcov(getenv("DO_GCOV"));
    if(do_gcov != NULL)
        running_gcov = true;

    CompilePatterns("PatternSupport.una");
//	PatternLV::SetArtSegmentTest();
    return TRUE;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("PatternSupport.una", PresetupPattern, SetupForTests);



















