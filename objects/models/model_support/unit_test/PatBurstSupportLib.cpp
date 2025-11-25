////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Mark Deome
// Module:  PatBurstSupportLib.cpp
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//
////////////////////////////////////////////////////////////////////////////////

#include <vector>
#include "RunTimeData.hxx"
#include "TestProg_Stage3.hxx"

#include "Unison.h"
#include "BaseObjSupport.h"
#include "dev/UTL_ModelSupport.h"
#include "unit_test/LtxUtso.h"
#include "UTL_GenBurstExec.h"

const char *Setup1 = "DigSetup";
const char *Setup2 = "DigSetup2";
const char *Setup3 = "DigSetup3";
const char *LB1 = "Site2";
const char *Th1 = "Th1";
const char *Th2 = "Th2";
const char *Th3 = "Th3";
const char *Th4 = "Th4";
const char *Th5 = "Th5";
const char *ThStopIdle = "ThStopIdle";
const char *DSTh1 = "DigSetup.Th1";
const char *DSTh2 = "DigSetup.Th2";
const char *DSTh3 = "DigSetup.Th3";
const char *DSTh4 = "DigSetup.Th4";
const char *DSTh5 = "DigSetup.Th5";
const char *DS2Th1 = "DigSetup2.Th1";
const char *DS2Th2 = "DigSetup2.Th2";
const char *DS2Th3 = "DigSetup2.Th3";
const char *DS2Th4 = "DigSetup2.Th4";
const char *DS3Th1 = "DigSetup3.Th1";
const char *DS3Th2 = "DigSetup3.Th2";
const char *DS3Th3 = "DigSetup3.Th3";
const char *Pat1 = "VPat1";
const char *Pat2 = "VPat2";
const char *Pat3 = "VPat3";
const char *Pat4 = "VPat4";
const char *Pat5 = "VPat5";
const char *PatFile1 = "Pat1";
const char *PatFile2 = "Pat2";
const char *PatFile3 = "Pat3";
const char *PatFile4 = "Pat4";
const char *PatFile5 = "Pat5";
const int NCyclesPat1 = 85;
const int NCyclesPat2 = 26192;
const int NCyclesPat3 = 85;
const int NCyclesPat4 = 26192;
const char *ScanPat1 = "ScanPat1";

bool NearEQ(double v1, double v2, double GB = 1e-15)
{
    return ((v1 >= (v2 - GB)) && (v1 <= (v2 + GB))) ? true : false;
}

// ***************************************************************************** 

TEST(TestProgData)
{
    bool save1 = EV_CURTP -> GetFuncDlogPinsEnable();
    EV_CURTP -> SetFuncDlogPinsEnable(false);
    CHECK(UTLTestProgSupport::GetFuncDlogPinsEnable() == false);
    EV_CURTP -> SetFuncDlogPinsEnable(true);
    CHECK(UTLTestProgSupport::GetFuncDlogPinsEnable() == true);
    EV_CURTP -> SetFuncDlogPinsEnable(save1);

    bool save2 = EV_CURTP -> GetScanDlogEnable();
    EV_CURTP -> SetScanDlogEnable(false);
    CHECK(UTLTestProgSupport::GetScanDlogEnable() == false);
    EV_CURTP -> SetScanDlogEnable(true);
    CHECK(UTLTestProgSupport::GetScanDlogEnable() == true);
    EV_CURTP -> SetScanDlogEnable(save2);

    bool save3 = EV_CURTP -> GetEnableEnhancedChars();
    EV_CURTP -> SetEnableEnhancedChars(false);
    CHECK(UTLTestProgSupport::GetEnhancedCharEnable() == false);
    EV_CURTP -> SetEnableEnhancedChars(true);
    CHECK(UTLTestProgSupport::GetEnhancedCharEnable() == true);
    EV_CURTP -> SetEnableEnhancedChars(save3);
}

// ***************************************************************************** 

TEST(PatternBurst1)
{
    int ii = 0;
    UnitTestSetupObjects utso (Setup1);
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
    CHECK(utso.Valid());
    if (utso.Valid()) {
	    	PatternSetup s1 = RunTime.GetActivePatternSetup();
	    	CHECK(s1.Valid());
	    	CHECK(s1.GetNumberOfPatternBurst() == 7);
	
	    	UTLWFCompilerSupport wfc(s1.GetIdentifier());		// use the digital setup identifier for its wfcompiler support
		CHECK(wfc.Valid());
		UTLPatternNamespaceSupport pns = wfc.GetPatternNameSpace();

		UTL_PSBurstManager *psman = UTL_BurstManager::instance() -> GetActivePatSetup();
		CHECK(psman != NULL);
		if (psman != NULL) {
			UTLDigitalSlice slice(0, 1);
                        int domainId = slice.GetDomainId();
			unsigned int th1_id = psman -> Activate(Th1, "Unit Test", 10, false);
			UTLBurstExecSupport th1(th1_id);
			CHECK(th1.Valid());
			UTL_PatternBurstExec *ge_th1 = UTL_BurstManager::instance() -> GetBurstExec(th1_id);
			CHECK(psman -> GetActiveExec() == ge_th1);
			CHECK(ge_th1 != NULL);
			if (ge_th1 != NULL) {
				CHECK(psman -> GetActiveExec() == ge_th1);
				const char *str = ge_th1 -> GetExecStr();
				CHECK((str != NULL) && (strcmp(str, Th1) == 0));
				CHECK(ge_th1 -> GetGlobalID() == th1_id);
				CHECK(ge_th1 -> GetParent() == psman);
				CHECK(th1.GetBurstMode() == UTL_PB_BURST_OBJ);
				UTLBurstLoaderSupport ldr1 = th1.GetLoader();
				CHECK(ldr1.Valid());
				UTLPatternNamespaceSupport pns1 = th1.GetPatternNameSpace();
				CHECK(pns1.Valid());
				CHECK(pns1.GetName() == pns.GetName());

				CHECK(th1.GetNumDigitalSlices() == 1);
				CHECK(th1.GetNumDomains() == 1);
				CHECK(th1.GetDomainId(0) == 0);
				CHECK(th1.GetNumDataRatio(0) == 1);
				CHECK(th1.GetDataRatio(0, 0) == 1);
				CHECK(th1.GetPins() == wfc.GetPins());
				CHECK(th1.GetPins(UTLDigitalSlice(0, 1)) == th1.GetPins());
				
				slice = th1.GetPinContext(1);
				CHECK(slice.GetDomainId() == 0);
				CHECK(slice.GetDataRatio() == 1);
				int nrows = th1.GetNumRows();			// should be 1 row pointing at VPat1
				CHECK(nrows == 1);

				CHECK(th1.GetPattern(0).GetName() == "VPat1");
				UTL_PB_ROW_STATUS_FLAGS flags1 = th1.GetFlags(0);
				CHECK((flags1 & UTL_PB_ROW_HAS_PATTERN) != 0);
				CHECK((flags1 & UTL_PB_ROW_START_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_END_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_BYPASSED) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ERROR) == 0);
				CHECK((flags1 & UTL_PB_ROW_CONTIG_ROW) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ENTRY_LABEL) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_EXIT_LABEL) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_REF_PATTERN) == 0);
				CHECK(th1.GetEntryLabel(0).Valid() == false);
				CHECK(th1.GetExitLabel(0).Valid() == false);

				CHECK(th1.GetReferenceDomainId() == 0);
				CHECK(th1.GetNumPatternRow() == 1);
				CHECK(th1.GetPatternRow() == -1);
				CHECK(th1.GetIgnoreCount(slice) == 0);
				CHECK(th1.GetStopOnCount(slice) == 0);
				CHECK(th1.GetKeepAlivePattern().Valid() == false);

				UTLPatternSupport pat1;
				unsigned int vec;
				int scan_bit;
				int scan_register;
				double vec_time;
				unsigned int cycle_num = 10;
				CHECK(th1.GetUserInfo(slice, cycle_num, pat1, vec, vec_time, scan_bit, scan_register) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat1");
				CHECK_CLOSE(vec_time, (cycle_num - 1) * 100e-9, 1e-9);
				CHECK(th1.GetUserInfo(slice, vec_time, pat1, vec, cycle_num) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat1");
				CHECK(cycle_num == 10);

				EV_VSegData SegData;
				CHECK(setup -> GetSegmentInfo(slice, (int)cycle_num, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 1);
				CHECK(setup -> GetSegmentInfo(slice, vec_time, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 1);

				vec_time = setup -> FindStringInField(domainId, "Pat1", ev_FindFieldLabel, 40.0 * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, 0 * 100e-9, 1e-9);		// cycle 0
				vec_time = setup -> FindStringInField(domainId, "EndSA", ev_FindFieldLabel, 40.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 74 * 100e-9, 1e-9);		// cycle 74
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 40.0 * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, 1 * 100e-9, 1e-9);		// cycle 1
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 40.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 48 * 100e-9, 1e-9);		// cycle 48

				EV_VSegVectorMap VMap;
				int64 per_val = EV_CURTP -> Stage3() -> TimeToTicks(100e-9);
				int64 end_val = EV_CURTP -> Stage3() -> TimeToTicks((64 * 100e-9)+1e-9);
				CHECK(setup -> GetSegmentVectorMap(slice, per_val, end_val, VMap) == true);	// 2nd cycle to 64th cycle
				int expect_cycles = 63 + 1 /* for inclusive */;
				CHECK(VMap.NumCycles == expect_cycles);
				CHECK(VMap.PatData.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset[0] == 1);		// RPT 31 : starting on second cycle
				CHECK(VMap.VectorOffset[1] == 1);		// RPT 31
				CHECK(VMap.VectorOffset[30] == 1);		// RPT 31
				CHECK(VMap.VectorOffset[31] == 2);		// NOP
				CHECK(VMap.VectorOffset[32] == 3);		// NOP
				CHECK(VMap.PeriodData.GetSize() >= expect_cycles);
				CHECK(VMap.CycleCount.GetSize() >= expect_cycles);
				CHECK(VMap.CycleTime.GetSize() >= expect_cycles);
				int64 *PerVals = VMap.GetPeriodDataArray();
				int64 *CycVals = VMap.GetCycleTimeArray();
				for (ii = 0; ii < expect_cycles; ii++) {
					CHECK(PerVals[ii] == per_val);
					CHECK(CycVals[ii] == ((ii + 1) * per_val));
					CHECK(VMap.CycleCount[ii] == (ii + 2));
				}
				CHECK(VMap.RepeatNum.GetSize() >= expect_cycles);
				CHECK(VMap.RepeatNum[0] == 1);		// RPT 31 : starting on second cycle
				CHECK(VMap.RepeatNum[1] == 2);		// RPT 31
				CHECK(VMap.RepeatNum[30] == 31);	// RPT 31
				CHECK(VMap.RepeatNum[31] == 1);		// NOP
				CHECK(VMap.RepeatNum[32] == 1);		// NOP

				int64 MinPer, MaxPer;
				CHECK(setup -> GetSegmentPeriodInfo(slice, MinPer, MaxPer) == 0);
				CHECK(MinPer == per_val);
				CHECK(MaxPer == per_val);

				// Backup the count
				UnsignedM LastBurstCount(0);
				for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
					SITE site = s1.GetValue();
					LastBurstCount[site] = th1.GetLastBurstCycleCount(site);
				}
				// Check the Set/GetLastBurstCycleCount() API interface using unique value per site
				SITE last_site = NO_SITES;
				for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
					SITE site = s1.GetValue();
					th1.SetLastBurstCycleCount(site, (100 + 200*(site)));
					CHECK(th1.GetLastBurstCycleCount(site) == (100 + 200*(site)));
					CHECK(ge_th1->GetLastBurstCycleCount(site) == (100 + 200*(site)));
					if (last_site != NO_SITES) { // Make sure the data is managed per site
						CHECK(th1.GetLastBurstCycleCount(last_site) != (100 + 200*(site)));
						CHECK(ge_th1->GetLastBurstCycleCount(last_site) != (100 + 200*(site)));
					}
					last_site = site;
				}
				// Restore the count
				for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
					SITE site = s1.GetValue();
					th1.SetLastBurstCycleCount(site, LastBurstCount[site]);
					CHECK(th1.GetLastBurstCycleCount(site) == 0);
					CHECK(ge_th1->GetLastBurstCycleCount(site) == 0);
				}
			}

			UTL_PB_STATUS_FLAGS gflags = th1.GetBurstStatus();
			CHECK((gflags & UTL_PB_HAS_NO_ERRORS) != 0);
			CHECK((gflags & UTL_PB_HAS_RESOLVE_ERROR) == 0);
			CHECK((gflags & UTL_PB_HAS_ENTRY_LABEL) == 0);
			CHECK((gflags & UTL_PB_HAS_EXIT_LABEL) == 0);
			CHECK((gflags & UTL_PB_HAS_MULTI_TIME_DOMAIN) == 0);

			UTL_PB_RTVFlags rtvflags = th1.GetRTVFlags();
			CHECK((rtvflags & UTL_PB_BURST_CHANGE) != 0);
			CHECK((rtvflags & UTL_PB_TASK_CHANGE) != 0);
			CHECK((rtvflags & UTL_PB_DLOG_CHANGE) != 0);
			CHECK((rtvflags & UTL_PB_IGNCNT_CHANGE) != 0);
			CHECK((rtvflags & UTL_PB_STPCNT_CHANGE) != 0);
			CHECK((rtvflags & UTL_PB_PATROW_CHANGE) != 0);
			CHECK((rtvflags & UTL_PB_KAP_CHANGE) != 0);

			th1_id = psman -> Activate(Th1, "Unit Test", 10, false);
			rtvflags = th1.GetRTVFlags();
			CHECK((rtvflags & UTL_PB_BURST_CHANGE) == 0);
			CHECK(th1.GetActiveBurstId() == th1_id);
			CHECK((rtvflags & UTL_PB_TASK_CHANGE) == 0);
			CHECK(th1.GetActiveTask() == 10);
			CHECK((rtvflags & UTL_PB_DLOG_CHANGE) == 0);
			CHECK(th1.GetActiveDatalogSize() == 0);
			CHECK((rtvflags & UTL_PB_IGNCNT_CHANGE) == 0);
			CHECK((rtvflags & UTL_PB_STPCNT_CHANGE) == 0);
			CHECK((rtvflags & UTL_PB_PATROW_CHANGE) == 0);
			CHECK((rtvflags & UTL_PB_KAP_CHANGE) == 0);

			th1_id = psman -> Activate(Th1, "Unit Test", 11, false);
			CHECK((th1.GetRTVFlags() & UTL_PB_TASK_CHANGE) != 0);
			CHECK(th1.GetActiveTask() == 11);
			th1_id = psman -> Activate(Th1, "Unit Test", 11, false, 20, DIGITAL_COLLECT_PATTERN, 0);
			CHECK((th1.GetRTVFlags() & UTL_PB_IGNCNT_CHANGE) != 0);
			CHECK(th1.GetIgnoreCount(slice) == 20);

			th1_id = psman -> Activate(Th1, "Unit Test", 11, false, 20, DIGITAL_COLLECT_PATTERN, 0);
			Sites SavedSites = ActiveSites;

			th1_id = psman -> Activate(Th1, "Unit Test", 11, true, 20, DIGITAL_COLLECT_PATTERN, 0);
			CHECK((th1.GetRTVFlags() & UTL_PB_DLOG_CHANGE) == 0);		// global datalogger is disabled
			CHECK(th1.GetActiveDatalogSize() == 0);
			th1_id = psman -> Activate(Th1, "Unit Test", 11, true, 20, DIGITAL_COLLECT_PATTERN, 1);
			CHECK((th1.GetRTVFlags() & UTL_PB_DLOG_CHANGE) != 0);
			CHECK(th1.GetActiveDatalogMode() == DIGITAL_COLLECT_PATTERN);
			CHECK(th1.GetActiveDatalogSize() == 1);
			th1_id = psman -> Activate(Th1, "Unit Test", 11, true, 20, DIGITAL_COLLECT_ALL_PINS, 1);
			CHECK((th1.GetRTVFlags() & UTL_PB_DLOG_CHANGE) != 0);
			CHECK(th1.GetActiveDatalogMode() == DIGITAL_COLLECT_ALL_PINS);
			th1_id = psman -> Activate(Th1, "Unit Test", 11, true, 20, DIGITAL_COLLECT_ALL_PINS, 2);
			CHECK((th1.GetRTVFlags() & UTL_PB_DLOG_CHANGE) != 0);
			CHECK(th1.GetActiveDatalogSize() == 2);

			unsigned int th2_id = psman -> Activate(Th2, "Unit Test", 10, false);
			UTLBurstExecSupport th2(th2_id);
			CHECK(th2.Valid());
			UTL_PatternBurstExec *ge_th2 = UTL_BurstManager::instance() -> GetBurstExec(th2_id);
			CHECK(ge_th2 != NULL);
			if (ge_th2 != NULL) {
				CHECK(psman -> GetActiveExec() == ge_th2);
				const char *str = ge_th2 -> GetExecStr();
				CHECK((str != NULL) && (strcmp(str, Th2) == 0));
				CHECK(ge_th2 -> GetGlobalID() == th2_id);
				CHECK(ge_th2 -> GetParent() == psman);
				CHECK(th2.GetBurstMode() == UTL_PB_BURST_OBJ);
				UTLBurstLoaderSupport ldr1 = th2.GetLoader();
				CHECK(ldr1.Valid());
				UTLPatternNamespaceSupport pns1 = th2.GetPatternNameSpace();
				CHECK(pns1.Valid());
				CHECK(pns1.GetName() == pns.GetName());

				CHECK(th2.GetNumDigitalSlices() == 1);
				CHECK(th2.GetNumDomains() == 1);
				CHECK(th2.GetDomainId(0) == 0);
				CHECK(th2.GetNumDataRatio(0) == 1);
				CHECK(th2.GetDataRatio(0, 0) == 1);
				CHECK(th2.GetPins() == wfc.GetPins());
				CHECK(th2.GetPins(UTLDigitalSlice(0, 1)) == th2.GetPins());
				
				slice = th2.GetPinContext(1);
				CHECK(slice.GetDomainId() == 0);
				CHECK(slice.GetDataRatio() == 1);
				int nrows = th2.GetNumRows();			// should be 1 row pointing at VPat2
				CHECK(nrows == 1);

				CHECK(th2.GetPattern(0).GetName() == "VPat2");
				UTL_PB_ROW_STATUS_FLAGS flags1 = th2.GetFlags(0);
				CHECK((flags1 & UTL_PB_ROW_HAS_PATTERN) != 0);
				CHECK((flags1 & UTL_PB_ROW_START_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_END_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_BYPASSED) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ERROR) == 0);
				CHECK((flags1 & UTL_PB_ROW_CONTIG_ROW) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ENTRY_LABEL) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_EXIT_LABEL) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_REF_PATTERN) == 0);
				CHECK(th2.GetEntryLabel(0).Valid() == false);
				CHECK(th2.GetExitLabel(0).Valid() == false);

				CHECK(th2.GetReferenceDomainId() == 0);
				CHECK(th2.GetNumPatternRow() == 1);
				CHECK(th2.GetPatternRow() == -1);
				CHECK(th2.GetIgnoreCount(slice) == 0);
				CHECK(th2.GetStopOnCount(slice) == 0);
				CHECK(th2.GetKeepAlivePattern().Valid() == false);

				UTLPatternSupport pat1;
				unsigned int vec;
				int scan_bit;
				int scan_register;
				double vec_time;
				unsigned int cycle_num = 10;
				CHECK(th2.GetUserInfo(slice, cycle_num, pat1, vec, vec_time, scan_bit, scan_register) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat2");
				CHECK_CLOSE(vec_time, (cycle_num - 1) * 100e-9, 1e-9);
				CHECK(th2.GetUserInfo(slice, vec_time, pat1, vec, cycle_num) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat2");
				CHECK(cycle_num == 10);

				EV_VSegData SegData;
				CHECK(setup -> GetSegmentInfo(slice, (int)cycle_num, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 1);
				CHECK(setup -> GetSegmentInfo(slice, vec_time, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 1);

				vec_time = setup -> FindStringInField(domainId, "Pat2", ev_FindFieldLabel, 70.0 * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, 0 * 100e-9, 1e-9);		// cycle 0
				vec_time = setup -> FindStringInField(domainId, "Clocks", ev_FindFieldLabel, 70.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 128 * 100e-9, 1e-9);		// cycle 128
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 70.0 * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, 1 * 100e-9, 1e-9);		// cycle 1
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 70.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 128 * 100e-9, 1e-9);		// cycle 128

				EV_VSegVectorMap VMap;
				int64 per_val = EV_CURTP -> Stage3() -> TimeToTicks(100e-9);
				int64 end_val = EV_CURTP -> Stage3() -> TimeToTicks((128 * 100e-9)+1e-9);
				CHECK(setup -> GetSegmentVectorMap(slice, per_val, end_val, VMap) == true);	// 2nd cycle to 64th cycle
				int expect_cycles = 127 + 1 /* for inclusive */;
				CHECK(VMap.NumCycles == expect_cycles);
				CHECK(VMap.PatData.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset[0] == 1);		// RPT 63 : starting on second cycle
				CHECK(VMap.VectorOffset[1] == 1);		// RPT 63
				CHECK(VMap.VectorOffset[62] == 1);		// RPT 63
				CHECK(VMap.VectorOffset[63] == 2);		// NOP
				CHECK(VMap.VectorOffset[64] == 3);		// NOP
				CHECK(VMap.PeriodData.GetSize() >= expect_cycles);
				CHECK(VMap.CycleCount.GetSize() >= expect_cycles);
				CHECK(VMap.CycleTime.GetSize() >= expect_cycles);
				int64 *PerVals = VMap.GetPeriodDataArray();
				int64 *CycVals = VMap.GetCycleTimeArray();
				for (ii = 0; ii < expect_cycles; ii++) {
					CHECK(PerVals[ii] == per_val);
					CHECK(CycVals[ii] == ((ii + 1) * per_val));
					CHECK(VMap.CycleCount[ii] == (ii + 2));
				}
				CHECK(VMap.RepeatNum.GetSize() >= expect_cycles);
				CHECK(VMap.RepeatNum[0] == 1);		// RPT 63 : starting on second cycle
				CHECK(VMap.RepeatNum[1] == 2);		// RPT 63
				CHECK(VMap.RepeatNum[62] == 63);	// RPT 63
				CHECK(VMap.RepeatNum[63] == 1);		// NOP
				CHECK(VMap.RepeatNum[64] == 1);		// NOP

				int64 MinPer, MaxPer;
				CHECK(setup -> GetSegmentPeriodInfo(slice, MinPer, MaxPer) == 0);
				CHECK(MinPer == per_val);
				CHECK(MaxPer == per_val);
			}


			unsigned int th3_id = psman -> Activate(Th3, "Unit Test", 10, false);
			UTLBurstExecSupport th3(th3_id);
			CHECK(th3.Valid());
			UTL_PatternBurstExec *ge_th3 = UTL_BurstManager::instance() -> GetBurstExec(th3_id);
			CHECK(ge_th3 != NULL);
			if (ge_th3 != NULL) {
				CHECK(psman -> GetActiveExec() == ge_th3);
				const char *str = ge_th3 -> GetExecStr();
				CHECK((str != NULL) && (strcmp(str, Th3) == 0));
				CHECK(ge_th3 -> GetGlobalID() == th3_id);
				CHECK(ge_th3 -> GetParent() == psman);
				CHECK(th3.GetBurstMode() == UTL_PB_BURST_OBJ);
				UTLBurstLoaderSupport ldr1 = th3.GetLoader();
				CHECK(ldr1.Valid());
				UTLPatternNamespaceSupport pns1 = th3.GetPatternNameSpace();
				CHECK(pns1.Valid());
				CHECK(pns1.GetName() == pns.GetName());

				CHECK(th3.GetNumDigitalSlices() == 1);
				CHECK(th3.GetNumDomains() == 1);
				CHECK(th3.GetDomainId(0) == 0);
				CHECK(th3.GetNumDataRatio(0) == 1);
				CHECK(th3.GetDataRatio(0, 0) == 1);
				CHECK(th3.GetPins() == wfc.GetPins());
				CHECK(th3.GetPins(UTLDigitalSlice(0, 1)) == th3.GetPins());
				
				slice = th3.GetPinContext(1);
				CHECK(slice.GetDomainId() == 0);
				CHECK(slice.GetDataRatio() == 1);
				int nrows = th3.GetNumRows();			// should be 2 rows, VPat1 followed by VPat2
				CHECK(nrows == 2);

				CHECK(th3.GetPattern(0).GetName() == "VPat2");
				CHECK(th3.GetPattern(1).GetName() == "VPat1");
				UTL_PB_ROW_STATUS_FLAGS flags1 = th3.GetFlags(0);
				CHECK((flags1 & UTL_PB_ROW_HAS_PATTERN) != 0);
				CHECK((flags1 & UTL_PB_ROW_START_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_END_LAUNCH) == 0);
				CHECK((flags1 & UTL_PB_ROW_BYPASSED) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ERROR) == 0);
				CHECK((flags1 & UTL_PB_ROW_CONTIG_ROW) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ENTRY_LABEL) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_EXIT_LABEL) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_REF_PATTERN) == 0);
				CHECK(th3.GetEntryLabel(0).Valid() == false);
				CHECK(th3.GetExitLabel(0).Valid() == false);
				UTL_PB_ROW_STATUS_FLAGS flags2 = th3.GetFlags(1);
				CHECK((flags2 & UTL_PB_ROW_HAS_PATTERN) != 0);
				CHECK((flags2 & UTL_PB_ROW_START_LAUNCH) == 0);
				CHECK((flags2 & UTL_PB_ROW_END_LAUNCH) != 0);
				CHECK((flags2 & UTL_PB_ROW_BYPASSED) == 0);
				CHECK((flags2 & UTL_PB_ROW_HAS_ERROR) == 0);
				CHECK((flags2 & UTL_PB_ROW_CONTIG_ROW) == 0);
				CHECK((flags2 & UTL_PB_ROW_HAS_ENTRY_LABEL) == 0);
				CHECK((flags2 & UTL_PB_ROW_HAS_EXIT_LABEL) == 0);
				CHECK((flags2 & UTL_PB_ROW_HAS_REF_PATTERN) == 0);
				CHECK(th3.GetEntryLabel(1).Valid() == false);
				CHECK(th3.GetExitLabel(1).Valid() == false);

				CHECK(th3.GetReferenceDomainId() == 0);
				CHECK(th3.GetNumPatternRow() == 2);
				CHECK(th3.GetPatternRow() == -1);
				CHECK(th3.GetIgnoreCount(slice) == 0);
				CHECK(th3.GetStopOnCount(slice) == 0);
				CHECK(th3.GetKeepAlivePattern().Valid() == false);

				UTLPatternSupport pat1;
				unsigned int vec;
				int scan_bit;
				int scan_register;
				double vec_time;
				unsigned int cycle_num = 10;
				CHECK(th3.GetUserInfo(slice, cycle_num, pat1, vec, vec_time, scan_bit, scan_register) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat2");
				CHECK_CLOSE(vec_time, (cycle_num - 1) * 100e-9, 1e-9);
				CHECK(th3.GetUserInfo(slice, vec_time, pat1, vec, cycle_num) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat2");
				CHECK(cycle_num == 10);
				cycle_num = 26200;
				CHECK(th3.GetUserInfo(slice, cycle_num, pat1, vec, vec_time, scan_bit, scan_register) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat1");
				CHECK_CLOSE(vec_time, (cycle_num - 1) * 100e-9, 1e-9);
				CHECK(th3.GetUserInfo(slice, vec_time, pat1, vec, cycle_num) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat1");
				CHECK(cycle_num == 26200);

				EV_VSegData SegData;
				CHECK(setup -> GetSegmentInfo(slice, (int)cycle_num, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 1);
				CHECK(setup -> GetSegmentInfo(slice, vec_time, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 1);

				// first row
				vec_time = setup -> FindStringInField(domainId, "Pat2", ev_FindFieldLabel, 70.0 * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, 0 * 100e-9, 1e-9);		// cycle 0
				vec_time = setup -> FindStringInField(domainId, "Clocks", ev_FindFieldLabel, 70.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 128 * 100e-9, 1e-9);	// cycle 128
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 70.0 * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, 1 * 100e-9, 1e-9);		// cycle 1
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 70.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 128 * 100e-9, 1e-9);	// cycle 128
				// second row
				vec_time = setup -> FindStringInField(domainId, "Pat1", ev_FindFieldLabel, (NCyclesPat2 + 40.0) * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, (NCyclesPat2 + 0) * 100e-9, 1e-9);		// cycle 0 of Pat1
				vec_time = setup -> FindStringInField(domainId, "EndSA", ev_FindFieldLabel, (NCyclesPat2 + 40.0) * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, (NCyclesPat2 + 74) * 100e-9, 1e-9);		// cycle 74 of Pat1
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, (NCyclesPat2 + 40.0) * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, (NCyclesPat2 + 1) * 100e-9, 1e-9);		// cycle 1 of Pat1
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, (NCyclesPat2 + 40.0) * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, (NCyclesPat2 + 48) * 100e-9, 1e-9);		// cycle 48 of Pat1
				// across rows
				vec_time = setup -> FindStringInField(domainId, "EndSA", ev_FindFieldLabel, 70.0 * 100e-9, 1, 1);	// start in Pat2
				CHECK_CLOSE(vec_time, (NCyclesPat2 + 74) * 100e-9, 1e-9);		// cycle 74 of Pat1
				vec_time = setup -> FindStringInField(domainId, "Clocks", ev_FindFieldLabel, (NCyclesPat2 + 40.0) * 100e-9, 0, 1);	// start in Pat1
				CHECK_CLOSE(vec_time, 128 * 100e-9, 1e-9);				// cycle 128 of Pat2

				EV_VSegVectorMap VMap;
				int64 per_val = EV_CURTP -> Stage3() -> TimeToTicks(100e-9);
				int64 start_val = EV_CURTP -> Stage3() -> TimeToTicks(((NCyclesPat2 - 40) * 100e-9));
				int64 end_val = EV_CURTP -> Stage3() -> TimeToTicks(((NCyclesPat2 + 40) * 100e-9));
				CHECK(setup -> GetSegmentVectorMap(slice, start_val, end_val, VMap) == true);
				int expect_cycles = 80 + 1 /* for inclusive */;
				CHECK(VMap.NumCycles == expect_cycles);
				CHECK(VMap.PatData.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset[0] == 79);		// RPT 63	// next to last vector in middle of repeat
				CHECK(VMap.VectorOffset[39] == 80);		// NOP
				CHECK(VMap.VectorOffset[40] == 0);		// NOP
				CHECK(VMap.VectorOffset[41] == 1);		// RPT 31
				CHECK(VMap.VectorOffset[42] == 1);		// RPT 31
				CHECK(VMap.PeriodData.GetSize() >= expect_cycles);
				CHECK(VMap.CycleCount.GetSize() >= expect_cycles);
				CHECK(VMap.CycleTime.GetSize() >= expect_cycles);
				int64 *PerVals = VMap.GetPeriodDataArray();
				int64 *CycVals = VMap.GetCycleTimeArray();
				int offset = (NCyclesPat2 - 40);
				for (ii = 0; ii < expect_cycles; ii++) {
					CHECK(PerVals[ii] == per_val);
					CHECK(CycVals[ii] == ((ii + offset) * per_val));
					CHECK(VMap.CycleCount[ii] == (ii + offset + 1));
				}
				CHECK(VMap.RepeatNum.GetSize() >= expect_cycles);
				CHECK(VMap.RepeatNum[0] == 25);		// RPT 63 : 63 - 39 + 1
				CHECK(VMap.RepeatNum[38] == 63);	// RPT 63
				CHECK(VMap.RepeatNum[39] == 1);		// NOP
				CHECK(VMap.RepeatNum[41] == 1);		// RPT 31
				CHECK(VMap.RepeatNum[42] == 2);		// RPT 31

				int64 MinPer, MaxPer;
				CHECK(setup -> GetSegmentPeriodInfo(slice, MinPer, MaxPer) == 0);
				CHECK(MinPer == per_val);
				CHECK(MaxPer == per_val);
			}

			unsigned int th4_id = psman -> Activate(Th4, "Unit Test", 10, false);
			UTLBurstExecSupport th4(th4_id);
			CHECK(th4.Valid());
			UTL_PatternBurstExec *ge_th4 = UTL_BurstManager::instance() -> GetBurstExec(th4_id);
			CHECK(ge_th4 != NULL);
			if (ge_th4 != NULL) {
				CHECK(psman -> GetActiveExec() == ge_th4);
				const char *str = ge_th4 -> GetExecStr();
				CHECK((str != NULL) && (strcmp(str, Th4) == 0));
				CHECK(ge_th4 -> GetGlobalID() == th4_id);
				CHECK(ge_th4 -> GetParent() == psman);
				CHECK(th4.GetBurstMode() == UTL_PB_BURST_OBJ);
				UTLBurstLoaderSupport ldr1 = th4.GetLoader();
				CHECK(ldr1.Valid());
				UTLPatternNamespaceSupport pns1 = th4.GetPatternNameSpace();
				CHECK(pns1.Valid());
				CHECK(pns1.GetName() == pns.GetName());

				CHECK(th4.GetNumDigitalSlices() == 1);
				CHECK(th4.GetNumDomains() == 1);
				CHECK(th4.GetDomainId(0) == 0);
				CHECK(th4.GetNumDataRatio(0) == 1);
				CHECK(th4.GetDataRatio(0, 0) == 1);
				CHECK(th4.GetPins() == wfc.GetPins());
				CHECK(th4.GetPins(UTLDigitalSlice(0, 1)) == th4.GetPins());
				
				slice = th4.GetPinContext(1);
				CHECK(slice.GetDomainId() == 0);
				CHECK(slice.GetDataRatio() == 1);
				int nrows = th4.GetNumRows();			// should be 1 rows with Labels on VPat2
				CHECK(nrows == 1);

				CHECK(th4.GetPattern(0).GetName() == "VPat2");
				UTL_PB_ROW_STATUS_FLAGS flags1 = th4.GetFlags(0);
				CHECK((flags1 & UTL_PB_ROW_HAS_PATTERN) != 0);
				CHECK((flags1 & UTL_PB_ROW_START_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_END_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_BYPASSED) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ERROR) == 0);
				CHECK((flags1 & UTL_PB_ROW_CONTIG_ROW) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ENTRY_LABEL) != 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_EXIT_LABEL) != 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_REF_PATTERN) == 0);
				UTLPatLabelSupport lab1 = th4.GetEntryLabel(0);
				CHECK(lab1.Valid() == true);
				CHECK(lab1.GetPattern().GetName() == "VPat2");
				CHECK(lab1.GetName() == "Formats");
				CHECK(lab1.GetStartVector(slice) == 2);
				CHECK(lab1.GetEndVector(slice) == 2);
				UTLPatLabelSupport lab2 = th4.GetExitLabel(0);
				CHECK(lab2.Valid() == true);
				CHECK(lab2.GetPattern().GetName() == "VPat2");
				CHECK(lab2.GetName() == "Clocks");
				CHECK(lab2.GetStartVector(slice) == 66);
				CHECK(lab2.GetEndVector(slice) == 66);

				CHECK(th4.GetReferenceDomainId() == 0);
				CHECK(th4.GetNumPatternRow() == 1);
				CHECK(th4.GetPatternRow() == -1);
				CHECK(th4.GetIgnoreCount(slice) == 10);
				CHECK(th4.GetStopOnCount(slice) == 1000);
				CHECK(th4.GetKeepAlivePattern().Valid() == false);

				UTLPatternSupport pat1;
				unsigned int vec;
				int scan_bit;
				int scan_register;
				double vec_time;
				unsigned int cycle_num = 10;
				CHECK(th4.GetUserInfo(slice, cycle_num, pat1, vec, vec_time, scan_bit, scan_register) == true);
				CHECK(vec == 11);		// two preceding vectors before Label, minus one because count starts at 1, vec at 0
				CHECK(pat1.GetName() == "VPat2");
				CHECK_CLOSE(vec_time, (cycle_num - 1) * 100e-9, 1e-9);
				CHECK(th4.GetUserInfo(slice, vec_time, pat1, vec, cycle_num) == true);
				CHECK(vec == 11);
				CHECK(pat1.GetName() == "VPat2");
				CHECK(cycle_num == 10);

				EV_VSegData SegData;
				CHECK(setup -> GetSegmentInfo(slice, (int)cycle_num, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 11);
				CHECK(setup -> GetSegmentInfo(slice, vec_time, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 11);

				vec_time = setup -> FindStringInField(domainId, "Pat2", ev_FindFieldLabel, 10.0 * 100e-9, 0, 1);
				CHECK(vec_time < 0.0);
				vec_time = setup -> FindStringInField(domainId, "Clocks", ev_FindFieldLabel, 10.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 64 * 100e-9, 1e-9);		// cycle 64
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 10.0 * 100e-9, 0, 1);
				CHECK(vec_time < 0.0);
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 10.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 64 * 100e-9, 1e-9);		// cycle 65

				EV_VSegVectorMap VMap;
				int64 per_val = EV_CURTP -> Stage3() -> TimeToTicks(100e-9);
				int64 end_val = EV_CURTP -> Stage3() -> TimeToTicks((40 * 100e-9)+1e-9);
				CHECK(setup -> GetSegmentVectorMap(slice, per_val, end_val, VMap) == true);	// 2nd cycle to 40th cycle
				int expect_cycles = 39 + 1 /* for inclusive */;
				CHECK(VMap.NumCycles == expect_cycles);
				CHECK(VMap.PatData.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset[0] == 3);		// NOP
				CHECK(VMap.VectorOffset[1] == 4);		// NOP
				CHECK(VMap.VectorOffset[20] == 23);		// NOP
				CHECK(VMap.VectorOffset[21] == 24);		// NOP
				CHECK(VMap.VectorOffset[22] == 25);		// NOP
				CHECK(VMap.PeriodData.GetSize() >= expect_cycles);
				CHECK(VMap.CycleCount.GetSize() >= expect_cycles);
				CHECK(VMap.CycleTime.GetSize() >= expect_cycles);
				int64 *PerVals = VMap.GetPeriodDataArray();
				int64 *CycVals = VMap.GetCycleTimeArray();
				for (ii = 0; ii < expect_cycles; ii++) {
					CHECK(PerVals[ii] == per_val);
					CHECK(CycVals[ii] == ((ii + 1) * per_val));
					CHECK(VMap.CycleCount[ii] == (ii + 2));
				}
				CHECK(VMap.RepeatNum.GetSize() >= expect_cycles);
				CHECK(VMap.RepeatNum[0] == 1);		// NOP
				CHECK(VMap.RepeatNum[1] == 1);		// NOP
				CHECK(VMap.RepeatNum[20] == 1);		// NOP
				CHECK(VMap.RepeatNum[21] == 1);		// NOP
				CHECK(VMap.RepeatNum[22] == 1);		// NOP

				int64 MinPer, MaxPer;
				CHECK(setup -> GetSegmentPeriodInfo(slice, MinPer, MaxPer) == 0);
				CHECK(MinPer == per_val);
				CHECK(MaxPer == per_val);
			}
		}
	}
	ev_RunTime.Zap();
}

// ***************************************************************************** 

TEST(PatternRow1)
{
	int ii = 0;
	EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
        UnitTestSetupObjects utso (Setup1);
        CHECK(utso.Valid());
        if (utso.Valid()) {

	    	PatternSetup s1 = RunTime.GetActivePatternSetup();
	    	CHECK(s1.Valid());
	
	    	UTLWFCompilerSupport wfc(s1.GetIdentifier());		// use the digital setup identifier for its wfcompiler support
		CHECK(wfc.Valid());
		UTLPatternNamespaceSupport pns = wfc.GetPatternNameSpace();

		UTL_PSBurstManager *psman = UTL_BurstManager::instance() -> GetActivePatSetup();
		CHECK(psman != NULL);
		if (psman != NULL) {
			UTLDigitalSlice slice(0, 1);
                        int domainId = slice.GetDomainId();
					// Test execution of Pattern
			unsigned int pr1_id = psman -> Activate("VPat1", "Unit Test", 10, false);
			UTLBurstExecSupport pr1(pr1_id);
			CHECK(pr1.Valid());
			UTL_PatternBurstExec *ge_pr1 = UTL_BurstManager::instance() -> GetBurstExec(pr1_id);
			CHECK(psman -> GetActiveExec() == ge_pr1);
			CHECK(ge_pr1 != NULL);
			if (ge_pr1 != NULL) {
				CHECK(psman -> GetActiveExec() == ge_pr1);
				const char *str = ge_pr1 -> GetExecStr();
				CHECK((str != NULL) && (strcmp(str, "VPat1") == 0));
				CHECK(ge_pr1 -> GetGlobalID() == pr1_id);
				CHECK(ge_pr1 -> GetParent() == psman);
				CHECK(pr1.GetBurstMode() == UTL_PB_PAT_OBJ);
				UTLBurstLoaderSupport ldr1 = pr1.GetLoader();
				CHECK(ldr1.Valid());
				UTLPatternNamespaceSupport pns1 = pr1.GetPatternNameSpace();
				CHECK(pns1.Valid());
				CHECK(pns1.GetName() == pns.GetName());

				CHECK(pr1.GetNumDigitalSlices() == 1);
				CHECK(pr1.GetNumDomains() == 1);
				CHECK(pr1.GetDomainId(0) == 0);
				CHECK(pr1.GetNumDataRatio(0) == 1);
				CHECK(pr1.GetDataRatio(0, 0) == 1);
				CHECK(pr1.GetPins() == wfc.GetPins());
				CHECK(pr1.GetPins(UTLDigitalSlice(0, 1)) == pr1.GetPins());
				
				slice = pr1.GetPinContext(1);
				CHECK(slice.GetDomainId() == 0);
				CHECK(slice.GetDataRatio() == 1);
				int nrows = pr1.GetNumRows();			// Patterns and Labels should always have 1 row
				CHECK(nrows == 1);

				CHECK(pr1.GetPattern(0).GetName() == "VPat1");
				UTL_PB_ROW_STATUS_FLAGS flags1 = pr1.GetFlags(0);
				CHECK((flags1 & UTL_PB_ROW_HAS_PATTERN) != 0);
				CHECK((flags1 & UTL_PB_ROW_START_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_END_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_BYPASSED) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ERROR) == 0);
				CHECK((flags1 & UTL_PB_ROW_CONTIG_ROW) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ENTRY_LABEL) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_EXIT_LABEL) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_REF_PATTERN) == 0);
				CHECK(pr1.GetEntryLabel(0).Valid() == false);
				CHECK(pr1.GetExitLabel(0).Valid() == false);

				CHECK(pr1.GetReferenceDomainId() == 0);
				CHECK(pr1.GetNumPatternRow() == 0);
				CHECK(pr1.GetPatternRow() == -1);
				CHECK(pr1.GetIgnoreCount(slice) == 0);
				CHECK(pr1.GetStopOnCount(slice) == 0);
				CHECK(pr1.GetKeepAlivePattern().Valid() == false);

				UTLPatternSupport pat1;
				unsigned int vec;
				int scan_bit;
				int scan_register;
				double vec_time;
				unsigned int cycle_num = 10;
				CHECK(pr1.GetUserInfo(slice, cycle_num, pat1, vec, vec_time, scan_bit, scan_register) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat1");
				CHECK_CLOSE(vec_time, (cycle_num - 1) * 100e-9, 1e-9);
				CHECK(pr1.GetUserInfo(slice, vec_time, pat1, vec, cycle_num) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat1");
				CHECK(cycle_num == 10);

				EV_VSegData SegData;
				CHECK(setup -> GetSegmentInfo(slice, (int)cycle_num, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 1);
				CHECK(setup -> GetSegmentInfo(slice, vec_time, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 1);

				vec_time = setup -> FindStringInField(domainId, "Pat1", ev_FindFieldLabel, 40.0 * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, 0 * 100e-9, 1e-9);		// cycle 0
				vec_time = setup -> FindStringInField(domainId, "EndSA", ev_FindFieldLabel, 40.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 74 * 100e-9, 1e-9);		// cycle 74
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 40.0 * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, 1 * 100e-9, 1e-9);		// cycle 1
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 40.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 48 * 100e-9, 1e-9);		// cycle 48

				EV_VSegVectorMap VMap;
				int64 per_val = EV_CURTP -> Stage3() -> TimeToTicks(100e-9);
				int64 end_val = EV_CURTP -> Stage3() -> TimeToTicks((64 * 100e-9)+1e-9);
				CHECK(setup -> GetSegmentVectorMap(slice, per_val, end_val, VMap) == true);	// 2nd cycle to 64th cycle
				int expect_cycles = 63 + 1 /* for inclusive */;
				CHECK(VMap.NumCycles == expect_cycles);
				CHECK(VMap.PatData.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset[0] == 1);		// RPT 31 : starting on second cycle
				CHECK(VMap.VectorOffset[1] == 1);		// RPT 31
				CHECK(VMap.VectorOffset[30] == 1);		// RPT 31
				CHECK(VMap.VectorOffset[31] == 2);		// NOP
				CHECK(VMap.VectorOffset[32] == 3);		// NOP
				CHECK(VMap.PeriodData.GetSize() >= expect_cycles);
				CHECK(VMap.CycleCount.GetSize() >= expect_cycles);
				CHECK(VMap.CycleTime.GetSize() >= expect_cycles);
				int64 *PerVals = VMap.GetPeriodDataArray();
				int64 *CycVals = VMap.GetCycleTimeArray();
				for (ii = 0; ii < expect_cycles; ii++) {
					CHECK(PerVals[ii] == per_val);
					CHECK(CycVals[ii] == ((ii + 1) * per_val));
					CHECK(VMap.CycleCount[ii] == (ii + 2));
				}
				CHECK(VMap.RepeatNum.GetSize() >= expect_cycles);
				CHECK(VMap.RepeatNum[0] == 1);		// RPT 31 : starting on second cycle
				CHECK(VMap.RepeatNum[1] == 2);		// RPT 31
				CHECK(VMap.RepeatNum[30] == 31);	// RPT 31
				CHECK(VMap.RepeatNum[31] == 1);		// NOP
				CHECK(VMap.RepeatNum[32] == 1);		// NOP

				int64 MinPer, MaxPer;
				CHECK(setup -> GetSegmentPeriodInfo(slice, MinPer, MaxPer) == 0);
				CHECK(MinPer == per_val);
				CHECK(MaxPer == per_val);
			}

			UTL_PB_STATUS_FLAGS gflags = pr1.GetBurstStatus();
			CHECK((gflags & UTL_PB_HAS_NO_ERRORS) != 0);
			CHECK((gflags & UTL_PB_HAS_RESOLVE_ERROR) == 0);
			CHECK((gflags & UTL_PB_HAS_ENTRY_LABEL) == 0);
			CHECK((gflags & UTL_PB_HAS_EXIT_LABEL) == 0);
			CHECK((gflags & UTL_PB_HAS_MULTI_TIME_DOMAIN) == 0);

			pr1_id = psman -> Activate("VPat1", "Unit Test", 10, false);
			UTL_PB_RTVFlags rtvflags = pr1.GetRTVFlags();
			CHECK((rtvflags & UTL_PB_BURST_CHANGE) == 0);
			CHECK(pr1.GetActiveBurstId() == pr1_id);
			CHECK((rtvflags & UTL_PB_TASK_CHANGE) == 0);
			CHECK(pr1.GetActiveTask() == 10);
			CHECK((rtvflags & UTL_PB_DLOG_CHANGE) == 0);
			CHECK(pr1.GetActiveDatalogSize() == 0);
			CHECK((rtvflags & UTL_PB_IGNCNT_CHANGE) == 0);
			CHECK((rtvflags & UTL_PB_STPCNT_CHANGE) == 0);
			CHECK((rtvflags & UTL_PB_PATROW_CHANGE) == 0);
			CHECK((rtvflags & UTL_PB_KAP_CHANGE) == 0);

			unsigned int pr2_id = psman -> Activate("VPat2", "Unit Test", 10, false);
			UTLBurstExecSupport pr2(pr2_id);
			CHECK(pr2.Valid());
			UTL_PatternBurstExec *ge_pr2 = UTL_BurstManager::instance() -> GetBurstExec(pr2_id);
			CHECK(ge_pr2 != NULL);
			if (ge_pr2 != NULL) {
				CHECK(psman -> GetActiveExec() == ge_pr2);
				const char *str = ge_pr2 -> GetExecStr();
				CHECK((str != NULL) && (strcmp(str, "VPat2") == 0));
				CHECK(ge_pr2 -> GetGlobalID() == pr2_id);
				CHECK(ge_pr2 -> GetParent() == psman);
				CHECK(pr2.GetBurstMode() == UTL_PB_PAT_OBJ);
				UTLBurstLoaderSupport ldr1 = pr2.GetLoader();
				CHECK(ldr1.Valid());
				UTLPatternNamespaceSupport pns1 = pr2.GetPatternNameSpace();
				CHECK(pns1.Valid());
				CHECK(pns1.GetName() == pns.GetName());

				CHECK(pr2.GetNumDigitalSlices() == 1);
				CHECK(pr2.GetNumDomains() == 1);
				CHECK(pr2.GetDomainId(0) == 0);
				CHECK(pr2.GetNumDataRatio(0) == 1);
				CHECK(pr2.GetDataRatio(0, 0) == 1);
				CHECK(pr2.GetPins() == wfc.GetPins());
				CHECK(pr2.GetPins(UTLDigitalSlice(0, 1)) == pr2.GetPins());
				
				slice = pr2.GetPinContext(1);
				CHECK(slice.GetDomainId() == 0);
				CHECK(slice.GetDataRatio() == 1);
				int nrows = pr2.GetNumRows();			// should be 1 row pointing at VPat2
				CHECK(nrows == 1);

				CHECK(pr2.GetPattern(0).GetName() == "VPat2");
				UTL_PB_ROW_STATUS_FLAGS flags1 = pr2.GetFlags(0);
				CHECK((flags1 & UTL_PB_ROW_HAS_PATTERN) != 0);
				CHECK((flags1 & UTL_PB_ROW_START_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_END_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_BYPASSED) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ERROR) == 0);
				CHECK((flags1 & UTL_PB_ROW_CONTIG_ROW) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ENTRY_LABEL) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_EXIT_LABEL) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_REF_PATTERN) == 0);
				CHECK(pr2.GetEntryLabel(0).Valid() == false);
				CHECK(pr2.GetExitLabel(0).Valid() == false);

				CHECK(pr2.GetReferenceDomainId() == 0);
				CHECK(pr2.GetNumPatternRow() == 0);
				CHECK(pr2.GetPatternRow() == -1);
				CHECK(pr2.GetIgnoreCount(slice) == 0);
				CHECK(pr2.GetStopOnCount(slice) == 0);
				CHECK(pr2.GetKeepAlivePattern().Valid() == false);

				UTLPatternSupport pat1;
				unsigned int vec;
				int scan_bit;
				int scan_register;
				double vec_time;
				unsigned int cycle_num = 10;
				CHECK(pr2.GetUserInfo(slice, cycle_num, pat1, vec, vec_time, scan_bit, scan_register) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat2");
				CHECK_CLOSE(vec_time, (cycle_num - 1) * 100e-9, 1e-9);
				CHECK(pr2.GetUserInfo(slice, vec_time, pat1, vec, cycle_num) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat2");
				CHECK(cycle_num == 10);

				EV_VSegData SegData;
				CHECK(setup -> GetSegmentInfo(slice, (int)cycle_num, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 1);
				CHECK(setup -> GetSegmentInfo(slice, vec_time, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 1);

				vec_time = setup -> FindStringInField(domainId, "Pat2", ev_FindFieldLabel, 70.0 * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, 0 * 100e-9, 1e-9);		// cycle 0
				vec_time = setup -> FindStringInField(domainId, "Clocks", ev_FindFieldLabel, 70.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 128 * 100e-9, 1e-9);		// cycle 128
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 70.0 * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, 1 * 100e-9, 1e-9);		// cycle 1
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 70.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 128 * 100e-9, 1e-9);		// cycle 128

				EV_VSegVectorMap VMap;
				int64 per_val = EV_CURTP -> Stage3() -> TimeToTicks(100e-9);
				int64 end_val = EV_CURTP -> Stage3() -> TimeToTicks((128 * 100e-9)+1e-9);
				CHECK(setup -> GetSegmentVectorMap(slice, per_val, end_val, VMap) == true);	// 2nd cycle to 64th cycle
				int expect_cycles = 127 + 1 /* for inclusive */;
				CHECK(VMap.NumCycles == expect_cycles);
				CHECK(VMap.PatData.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset[0] == 1);		// RPT 63 : starting on second cycle
				CHECK(VMap.VectorOffset[1] == 1);		// RPT 63
				CHECK(VMap.VectorOffset[62] == 1);		// RPT 63
				CHECK(VMap.VectorOffset[63] == 2);		// NOP
				CHECK(VMap.VectorOffset[64] == 3);		// NOP
				CHECK(VMap.PeriodData.GetSize() >= expect_cycles);
				CHECK(VMap.CycleCount.GetSize() >= expect_cycles);
				CHECK(VMap.CycleTime.GetSize() >= expect_cycles);
				int64 *PerVals = VMap.GetPeriodDataArray();
				int64 *CycVals = VMap.GetCycleTimeArray();
				for (ii = 0; ii < expect_cycles; ii++) {
					CHECK(PerVals[ii] == per_val);
					CHECK(CycVals[ii] == ((ii + 1) * per_val));
					CHECK(VMap.CycleCount[ii] == (ii + 2));
				}
				CHECK(VMap.RepeatNum.GetSize() >= expect_cycles);
				CHECK(VMap.RepeatNum[0] == 1);		// RPT 63 : starting on second cycle
				CHECK(VMap.RepeatNum[1] == 2);		// RPT 63
				CHECK(VMap.RepeatNum[62] == 63);	// RPT 63
				CHECK(VMap.RepeatNum[63] == 1);		// NOP
				CHECK(VMap.RepeatNum[64] == 1);		// NOP

				int64 MinPer, MaxPer;
				CHECK(setup -> GetSegmentPeriodInfo(slice, MinPer, MaxPer) == 0);
				CHECK(MinPer == per_val);
				CHECK(MaxPer == per_val);
			}

			unsigned int pr3_id = psman -> Activate("VPat2.Formats", "Unit Test", 10, false);
			UTLBurstExecSupport pr3(pr3_id);
			CHECK(pr3.Valid());
			UTL_PatternBurstExec *ge_pr3 = UTL_BurstManager::instance() -> GetBurstExec(pr3_id);
			CHECK(ge_pr3 != NULL);
			if (ge_pr3 != NULL) {
				CHECK(psman -> GetActiveExec() == ge_pr3);
				const char *str = ge_pr3 -> GetExecStr();
				CHECK((str != NULL) && (strcmp(str, "VPat2.Formats") == 0));
				CHECK(ge_pr3 -> GetGlobalID() == pr3_id);
				CHECK(ge_pr3 -> GetParent() == psman);
				CHECK(pr3.GetBurstMode() == UTL_PB_PAT_LABEL);
				UTLBurstLoaderSupport ldr1 = pr3.GetLoader();
				CHECK(ldr1.Valid());
				UTLPatternNamespaceSupport pns1 = pr3.GetPatternNameSpace();
				CHECK(pns1.Valid());
				CHECK(pns1.GetName() == pns.GetName());

				CHECK(pr3.GetNumDigitalSlices() == 1);
				CHECK(pr3.GetNumDomains() == 1);
				CHECK(pr3.GetDomainId(0) == 0);
				CHECK(pr3.GetNumDataRatio(0) == 1);
				CHECK(pr3.GetDataRatio(0, 0) == 1);
				CHECK(pr3.GetPins() == wfc.GetPins());
				CHECK(pr3.GetPins(UTLDigitalSlice(0, 1)) == pr3.GetPins());
				
				slice = pr3.GetPinContext(1);
				CHECK(slice.GetDomainId() == 0);
				CHECK(slice.GetDataRatio() == 1);
				int nrows = pr3.GetNumRows();			// should be 1 row pointing at VPat2
				CHECK(nrows == 1);

				CHECK(pr3.GetPattern(0).GetName() == "VPat2");
				UTL_PB_ROW_STATUS_FLAGS flags1 = pr3.GetFlags(0);
				CHECK((flags1 & UTL_PB_ROW_HAS_PATTERN) != 0);
				CHECK((flags1 & UTL_PB_ROW_START_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_END_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_BYPASSED) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ERROR) == 0);
				CHECK((flags1 & UTL_PB_ROW_CONTIG_ROW) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ENTRY_LABEL) != 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_EXIT_LABEL) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_REF_PATTERN) == 0);
				UTLPatLabelSupport lab1 = pr3.GetEntryLabel(0);
				CHECK(lab1.Valid() == true);
				CHECK(lab1.GetPattern().GetName() == "VPat2");
				CHECK(lab1.GetName() == "Formats");
				CHECK(lab1.GetStartVector(slice) == 2);
				CHECK(lab1.GetEndVector(slice) == 2);
				CHECK(pr3.GetExitLabel(0).Valid() == false);

				CHECK(pr3.GetReferenceDomainId() == 0);
				CHECK(pr3.GetNumPatternRow() == 0);
				CHECK(pr3.GetPatternRow() == -1);
				CHECK(pr3.GetIgnoreCount(slice) == 0);
				CHECK(pr3.GetStopOnCount(slice) == 0);
				CHECK(pr3.GetKeepAlivePattern().Valid() == false);

				UTLPatternSupport pat1;
				unsigned int vec;
				int scan_bit;
				int scan_register;
				double vec_time;
				unsigned int cycle_num = 10;
				CHECK(pr3.GetUserInfo(slice, cycle_num, pat1, vec, vec_time, scan_bit, scan_register) == true);
				CHECK(vec == 11);
				CHECK(pat1.GetName() == "VPat2");
				CHECK_CLOSE(vec_time, (cycle_num - 1) * 100e-9, 1e-9);
				CHECK(pr3.GetUserInfo(slice, vec_time, pat1, vec, cycle_num) == true);
				CHECK(vec == 11);
				CHECK(pat1.GetName() == "VPat2");
				CHECK(cycle_num == 10);

				EV_VSegData SegData;
				CHECK(setup -> GetSegmentInfo(slice, (int)cycle_num, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 11);
				CHECK(setup -> GetSegmentInfo(slice, vec_time, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 11);

				vec_time = setup -> FindStringInField(domainId, "Formats", ev_FindFieldLabel, 10.0 * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, 0 * 100e-9, 1e-9);		// cycle 0
				vec_time = setup -> FindStringInField(domainId, "Clocks", ev_FindFieldLabel, 10.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 64 * 100e-9, 1e-9);		// cycle 64
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 10.0 * 100e-9, 0, 1);
				CHECK(vec_time < 0.0);					// should not be found
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 10.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 64 * 100e-9, 1e-9);		// cycle 64

				EV_VSegVectorMap VMap;
				int64 per_val = EV_CURTP -> Stage3() -> TimeToTicks(100e-9);
				int64 end_val = EV_CURTP -> Stage3() -> TimeToTicks((80 * 100e-9)+1e-9);
				CHECK(setup -> GetSegmentVectorMap(slice, per_val, end_val, VMap) == true);	// 2nd cycle to 48th cycle
				int expect_cycles = 79 + 1 /* for inclusive */;
				CHECK(VMap.NumCycles == expect_cycles);
				CHECK(VMap.PatData.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset[0] == 3);		// NOP : starting on second cycle
				CHECK(VMap.VectorOffset[62] == 65);		// NOP
				CHECK(VMap.VectorOffset[63] == 66);		// RPT 2000
				CHECK(VMap.VectorOffset[64] == 66);		// RPT 2000
				CHECK(VMap.VectorOffset[65] == 66);		// RPT 2000
				CHECK(VMap.PeriodData.GetSize() >= expect_cycles);
				CHECK(VMap.CycleCount.GetSize() >= expect_cycles);
				CHECK(VMap.CycleTime.GetSize() >= expect_cycles);
				int64 *PerVals = VMap.GetPeriodDataArray();
				int64 *CycVals = VMap.GetCycleTimeArray();
				for (ii = 0; ii < expect_cycles; ii++) {
					CHECK(PerVals[ii] == per_val);
					CHECK(CycVals[ii] == ((ii + 1) * per_val));
					CHECK(VMap.CycleCount[ii] == (ii + 2));
				}
				CHECK(VMap.RepeatNum.GetSize() >= expect_cycles);
				CHECK(VMap.RepeatNum[0] == 1);		// NOP : starting on second cycle
				CHECK(VMap.RepeatNum[62] == 1);		// NOP 
				CHECK(VMap.RepeatNum[63] == 1);		// RPT 2000
				CHECK(VMap.RepeatNum[64] == 2);		// RPT 2000
				CHECK(VMap.RepeatNum[65] == 3);		// RPT 2000

				int64 MinPer, MaxPer;
				CHECK(setup -> GetSegmentPeriodInfo(slice, MinPer, MaxPer) == 0);
				CHECK(MinPer == per_val);
				CHECK(MaxPer == per_val);
			}
		}
	}
	ev_RunTime.Zap();
}

// ***************************************************************************** 

TEST(PatternBurst2)			// Setup2 uses Inherited PatternBurst objects
{
	int ii = 0;
        UnitTestSetupObjects utso (Setup2);
        EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup2);
        CHECK(utso.Valid());
        if (utso.Valid()) {

	    	PatternSetup s1 = RunTime.GetActivePatternSetup();
	    	CHECK(s1.Valid());
	    	CHECK(s1.GetNumberOfPatternBurst() == 4);
	
	    	UTLWFCompilerSupport wfc(s1.GetIdentifier());		// use the digital setup identifier for its wfcompiler support
		CHECK(wfc.Valid());
		UTLPatternNamespaceSupport pns = wfc.GetPatternNameSpace();

		UTL_PSBurstManager *psman = UTL_BurstManager::instance() -> GetActivePatSetup();
		CHECK(psman != NULL);
		if (psman != NULL) {
			UTLDigitalSlice slice(0, 1);
                        int domainId = slice.GetDomainId();
			unsigned int th1_id = psman -> Activate(Th1, "Unit Test", 10, false);
			UTLBurstExecSupport th1(th1_id);
			CHECK(th1.Valid());
			UTL_PatternBurstExec *ge_th1 = UTL_BurstManager::instance() -> GetBurstExec(th1_id);
			CHECK(psman -> GetActiveExec() == ge_th1);
			CHECK(ge_th1 != NULL);
			if (ge_th1 != NULL) {
				CHECK(psman -> GetActiveExec() == ge_th1);
				const char *str = ge_th1 -> GetExecStr();
				CHECK((str != NULL) && (strcmp(str, Th1) == 0));
				CHECK(ge_th1 -> GetGlobalID() == th1_id);
				CHECK(ge_th1 -> GetParent() == psman);
				CHECK(th1.GetBurstMode() == UTL_PB_BURST_OBJ);
				UTLBurstLoaderSupport ldr1 = th1.GetLoader();
				CHECK(ldr1.Valid());
				UTLPatternNamespaceSupport pns1 = th1.GetPatternNameSpace();
				CHECK(pns1.Valid());
				CHECK(pns1.GetName() == pns.GetName());

				CHECK(th1.GetNumDigitalSlices() == 1);
				CHECK(th1.GetNumDomains() == 1);
				CHECK(th1.GetDomainId(0) == 0);
				CHECK(th1.GetNumDataRatio(0) == 1);
				CHECK(th1.GetDataRatio(0, 0) == 1);
				CHECK(th1.GetPins() == wfc.GetPins());
				CHECK(th1.GetPins(UTLDigitalSlice(0, 1)) == th1.GetPins());
				
				slice = th1.GetPinContext(1);
				CHECK(slice.GetDomainId() == 0);
				CHECK(slice.GetDataRatio() == 1);
				int nrows = th1.GetNumRows();			// should be 1 row pointing at VPat1
				CHECK(nrows == 1);

				CHECK(th1.GetPattern(0).GetName() == "VPat1");
				UTL_PB_ROW_STATUS_FLAGS flags1 = th1.GetFlags(0);
				CHECK((flags1 & UTL_PB_ROW_HAS_PATTERN) != 0);
				CHECK((flags1 & UTL_PB_ROW_START_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_END_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_BYPASSED) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ERROR) == 0);
				CHECK((flags1 & UTL_PB_ROW_CONTIG_ROW) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ENTRY_LABEL) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_EXIT_LABEL) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_REF_PATTERN) == 0);
				CHECK(th1.GetEntryLabel(0).Valid() == false);
				CHECK(th1.GetExitLabel(0).Valid() == false);

				CHECK(th1.GetReferenceDomainId() == 0);
				CHECK(th1.GetNumPatternRow() == 1);
				CHECK(th1.GetPatternRow() == -1);
				CHECK(th1.GetIgnoreCount(slice) == 0);
				CHECK(th1.GetStopOnCount(slice) == 0);
				CHECK(th1.GetKeepAlivePattern().Valid() == false);

				UTLPatternSupport pat1;
				unsigned int vec;
				int scan_bit;
				int scan_register;
				double vec_time;
				unsigned int cycle_num = 10;
				CHECK(th1.GetUserInfo(slice, cycle_num, pat1, vec, vec_time, scan_bit, scan_register) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat1");
				CHECK_CLOSE(vec_time, (cycle_num - 1) * 100e-9, 1e-9);
				CHECK(th1.GetUserInfo(slice, vec_time, pat1, vec, cycle_num) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat1");
				CHECK(cycle_num == 10);

				EV_VSegData SegData;
				CHECK(setup -> GetSegmentInfo(slice, (int)cycle_num, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 1);
				CHECK(setup -> GetSegmentInfo(slice, vec_time, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 1);

				EV_VSegVectorMap VMap;
				int64 per_val = EV_CURTP -> Stage3() -> TimeToTicks(100e-9);
				int64 end_val = EV_CURTP -> Stage3() -> TimeToTicks((64 * 100e-9)+1e-9);
				CHECK(setup -> GetSegmentVectorMap(slice, per_val, end_val, VMap) == true);	// 2nd cycle to 64th cycle
				int expect_cycles = 63 + 1 /* for inclusive */;
				CHECK(VMap.NumCycles == expect_cycles);
				CHECK(VMap.PatData.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset[0] == 1);		// RPT 31 : starting on second cycle
				CHECK(VMap.VectorOffset[1] == 1);		// RPT 31
				CHECK(VMap.VectorOffset[30] == 1);		// RPT 31
				CHECK(VMap.VectorOffset[31] == 2);		// NOP
				CHECK(VMap.VectorOffset[32] == 3);		// NOP
				CHECK(VMap.PeriodData.GetSize() >= expect_cycles);
				CHECK(VMap.CycleCount.GetSize() >= expect_cycles);
				CHECK(VMap.CycleTime.GetSize() >= expect_cycles);
				int64 *PerVals = VMap.GetPeriodDataArray();
				int64 *CycVals = VMap.GetCycleTimeArray();
				for (ii = 0; ii < expect_cycles; ii++) {
					CHECK(PerVals[ii] == per_val);
					CHECK(CycVals[ii] == ((ii + 1) * per_val));
					CHECK(VMap.CycleCount[ii] == (ii + 2));
				}
				CHECK(VMap.RepeatNum.GetSize() >= expect_cycles);
				CHECK(VMap.RepeatNum[0] == 1);		// RPT 31 : starting on second cycle
				CHECK(VMap.RepeatNum[1] == 2);		// RPT 31
				CHECK(VMap.RepeatNum[30] == 31);	// RPT 31
				CHECK(VMap.RepeatNum[31] == 1);		// NOP
				CHECK(VMap.RepeatNum[32] == 1);		// NOP

				int64 MinPer, MaxPer;
				CHECK(setup -> GetSegmentPeriodInfo(slice, MinPer, MaxPer) == 0);
				CHECK(MinPer == per_val);
				CHECK(MaxPer == per_val);
			}

			UTL_PB_STATUS_FLAGS gflags = th1.GetBurstStatus();
			CHECK((gflags & UTL_PB_HAS_NO_ERRORS) != 0);
			CHECK((gflags & UTL_PB_HAS_RESOLVE_ERROR) == 0);
			CHECK((gflags & UTL_PB_HAS_ENTRY_LABEL) == 0);
			CHECK((gflags & UTL_PB_HAS_EXIT_LABEL) == 0);
			CHECK((gflags & UTL_PB_HAS_MULTI_TIME_DOMAIN) == 0);

			UTL_PB_RTVFlags rtvflags = th1.GetRTVFlags();
			CHECK((rtvflags & UTL_PB_BURST_CHANGE) != 0);
			CHECK((rtvflags & UTL_PB_TASK_CHANGE) != 0);
			CHECK((rtvflags & UTL_PB_DLOG_CHANGE) != 0);
			CHECK((rtvflags & UTL_PB_IGNCNT_CHANGE) != 0);
			CHECK((rtvflags & UTL_PB_STPCNT_CHANGE) != 0);
			CHECK((rtvflags & UTL_PB_PATROW_CHANGE) != 0);
			CHECK((rtvflags & UTL_PB_KAP_CHANGE) != 0);

			th1_id = psman -> Activate(Th1, "Unit Test", 10, false);
			rtvflags = th1.GetRTVFlags();
			CHECK((rtvflags & UTL_PB_BURST_CHANGE) == 0);
			CHECK(th1.GetActiveBurstId() == th1_id);
			CHECK((rtvflags & UTL_PB_TASK_CHANGE) == 0);
			CHECK(th1.GetActiveTask() == 10);
			CHECK((rtvflags & UTL_PB_DLOG_CHANGE) == 0);
			CHECK(th1.GetActiveDatalogSize() == 0);
			CHECK((rtvflags & UTL_PB_IGNCNT_CHANGE) == 0);
			CHECK((rtvflags & UTL_PB_STPCNT_CHANGE) == 0);
			CHECK((rtvflags & UTL_PB_PATROW_CHANGE) == 0);
			CHECK((rtvflags & UTL_PB_KAP_CHANGE) == 0);

			th1_id = psman -> Activate(Th1, "Unit Test", 11, false);
			CHECK((th1.GetRTVFlags() & UTL_PB_TASK_CHANGE) != 0);
			CHECK(th1.GetActiveTask() == 11);
			th1_id = psman -> Activate(Th1, "Unit Test", 11, false, 20, DIGITAL_COLLECT_PATTERN, 0);
			CHECK((th1.GetRTVFlags() & UTL_PB_IGNCNT_CHANGE) != 0);
			CHECK(th1.GetIgnoreCount(slice) == 20);

			th1_id = psman -> Activate(Th1, "Unit Test", 11, false, 20, DIGITAL_COLLECT_PATTERN, 0);
			Sites SavedSites = ActiveSites;

			th1_id = psman -> Activate(Th1, "Unit Test", 11, true, 20, DIGITAL_COLLECT_PATTERN, 0);
			CHECK((th1.GetRTVFlags() & UTL_PB_DLOG_CHANGE) == 0);		// global datalogger is disabled
			CHECK(th1.GetActiveDatalogSize() == 0);
			th1_id = psman -> Activate(Th1, "Unit Test", 11, true, 20, DIGITAL_COLLECT_PATTERN, 1);
			CHECK((th1.GetRTVFlags() & UTL_PB_DLOG_CHANGE) != 0);
			CHECK(th1.GetActiveDatalogMode() == DIGITAL_COLLECT_PATTERN);
			CHECK(th1.GetActiveDatalogSize() == 1);
			th1_id = psman -> Activate(Th1, "Unit Test", 11, true, 20, DIGITAL_COLLECT_ALL_PINS, 1);
			CHECK((th1.GetRTVFlags() & UTL_PB_DLOG_CHANGE) != 0);
			CHECK(th1.GetActiveDatalogMode() == DIGITAL_COLLECT_ALL_PINS);
			th1_id = psman -> Activate(Th1, "Unit Test", 11, true, 20, DIGITAL_COLLECT_ALL_PINS, 2);
			CHECK((th1.GetRTVFlags() & UTL_PB_DLOG_CHANGE) != 0);
			CHECK(th1.GetActiveDatalogSize() == 2);

			unsigned int th2_id = psman -> Activate(Th2, "Unit Test", 10, false);
			UTLBurstExecSupport th2(th2_id);
			CHECK(th2.Valid());
			UTL_PatternBurstExec *ge_th2 = UTL_BurstManager::instance() -> GetBurstExec(th2_id);
			CHECK(ge_th2 != NULL);
			if (ge_th2 != NULL) {
				CHECK(psman -> GetActiveExec() == ge_th2);
				const char *str = ge_th2 -> GetExecStr();
				CHECK((str != NULL) && (strcmp(str, Th2) == 0));
				CHECK(ge_th2 -> GetGlobalID() == th2_id);
				CHECK(ge_th2 -> GetParent() == psman);
				CHECK(th2.GetBurstMode() == UTL_PB_BURST_OBJ);
				UTLBurstLoaderSupport ldr1 = th2.GetLoader();
				CHECK(ldr1.Valid());
				UTLPatternNamespaceSupport pns1 = th2.GetPatternNameSpace();
				CHECK(pns1.Valid());
				CHECK(pns1.GetName() == pns.GetName());

				CHECK(th2.GetNumDigitalSlices() == 1);
				CHECK(th2.GetNumDomains() == 1);
				CHECK(th2.GetDomainId(0) == 0);
				CHECK(th2.GetNumDataRatio(0) == 1);
				CHECK(th2.GetDataRatio(0, 0) == 1);
				CHECK(th2.GetPins() == wfc.GetPins());
				CHECK(th2.GetPins(UTLDigitalSlice(0, 1)) == th2.GetPins());
				
				slice = th2.GetPinContext(1);
				CHECK(slice.GetDomainId() == 0);
				CHECK(slice.GetDataRatio() == 1);
				int nrows = th2.GetNumRows();			// should be 1 row pointing at VPat2
				CHECK(nrows == 1);

				CHECK(th2.GetPattern(0).GetName() == "VPat2");
				UTL_PB_ROW_STATUS_FLAGS flags1 = th2.GetFlags(0);
				CHECK((flags1 & UTL_PB_ROW_HAS_PATTERN) != 0);
				CHECK((flags1 & UTL_PB_ROW_START_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_END_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_BYPASSED) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ERROR) == 0);
				CHECK((flags1 & UTL_PB_ROW_CONTIG_ROW) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ENTRY_LABEL) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_EXIT_LABEL) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_REF_PATTERN) == 0);
				CHECK(th2.GetEntryLabel(0).Valid() == false);
				CHECK(th2.GetExitLabel(0).Valid() == false);

				CHECK(th2.GetReferenceDomainId() == 0);
				CHECK(th2.GetNumPatternRow() == 1);
				CHECK(th2.GetPatternRow() == -1);
				CHECK(th2.GetIgnoreCount(slice) == 0);
				CHECK(th2.GetStopOnCount(slice) == 0);
				CHECK(th2.GetKeepAlivePattern().Valid() == false);

				UTLPatternSupport pat1;
				unsigned int vec;
				int scan_bit;
				int scan_register;
				double vec_time;
				unsigned int cycle_num = 10;
				CHECK(th2.GetUserInfo(slice, cycle_num, pat1, vec, vec_time, scan_bit, scan_register) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat2");
				CHECK_CLOSE(vec_time, (cycle_num - 1) * 100e-9, 1e-9);
				CHECK(th2.GetUserInfo(slice, vec_time, pat1, vec, cycle_num) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat2");
				CHECK(cycle_num == 10);

				EV_VSegData SegData;
				CHECK(setup -> GetSegmentInfo(slice, (int)cycle_num, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 1);
				CHECK(setup -> GetSegmentInfo(slice, vec_time, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 1);

				vec_time = setup -> FindStringInField(domainId, "Pat2", ev_FindFieldLabel, 70.0 * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, 0 * 100e-9, 1e-9);		// cycle 0
				vec_time = setup -> FindStringInField(domainId, "Clocks", ev_FindFieldLabel, 70.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 128 * 100e-9, 1e-9);		// cycle 128
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 70.0 * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, 1 * 100e-9, 1e-9);		// cycle 1
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 70.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 128 * 100e-9, 1e-9);		// cycle 128

				EV_VSegVectorMap VMap;
				int64 per_val = EV_CURTP -> Stage3() -> TimeToTicks(100e-9);
				int64 end_val = EV_CURTP -> Stage3() -> TimeToTicks((128 * 100e-9)+1e-9);
				CHECK(setup -> GetSegmentVectorMap(slice, per_val, end_val, VMap) == true);	// 2nd cycle to 64th cycle
				int expect_cycles = 127 + 1 /* for inclusive */;
				CHECK(VMap.NumCycles == expect_cycles);
				CHECK(VMap.PatData.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset[0] == 1);		// RPT 63 : starting on second cycle
				CHECK(VMap.VectorOffset[1] == 1);		// RPT 63
				CHECK(VMap.VectorOffset[62] == 1);		// RPT 63
				CHECK(VMap.VectorOffset[63] == 2);		// NOP
				CHECK(VMap.VectorOffset[64] == 3);		// NOP
				CHECK(VMap.PeriodData.GetSize() >= expect_cycles);
				CHECK(VMap.CycleCount.GetSize() >= expect_cycles);
				CHECK(VMap.CycleTime.GetSize() >= expect_cycles);
				int64 *PerVals = VMap.GetPeriodDataArray();
				int64 *CycVals = VMap.GetCycleTimeArray();
				for (ii = 0; ii < expect_cycles; ii++) {
					CHECK(PerVals[ii] == per_val);
					CHECK(CycVals[ii] == ((ii + 1) * per_val));
					CHECK(VMap.CycleCount[ii] == (ii + 2));
				}
				CHECK(VMap.RepeatNum.GetSize() >= expect_cycles);
				CHECK(VMap.RepeatNum[0] == 1);		// RPT 63 : starting on second cycle
				CHECK(VMap.RepeatNum[1] == 2);		// RPT 63
				CHECK(VMap.RepeatNum[62] == 63);	// RPT 63
				CHECK(VMap.RepeatNum[63] == 1);		// NOP
				CHECK(VMap.RepeatNum[64] == 1);		// NOP

				int64 MinPer, MaxPer;
				CHECK(setup -> GetSegmentPeriodInfo(slice, MinPer, MaxPer) == 0);
				CHECK(MinPer == per_val);
				CHECK(MaxPer == per_val);
			}

			unsigned int th3_id = psman -> Activate(Th3, "Unit Test", 10, false);
			UTLBurstExecSupport th3(th3_id);
			CHECK(th3.Valid());
			UTL_PatternBurstExec *ge_th3 = UTL_BurstManager::instance() -> GetBurstExec(th3_id);
			CHECK(ge_th3 != NULL);
			if (ge_th3 != NULL) {
				CHECK(psman -> GetActiveExec() == ge_th3);
				const char *str = ge_th3 -> GetExecStr();
				CHECK((str != NULL) && (strcmp(str, Th3) == 0));
				CHECK(ge_th3 -> GetGlobalID() == th3_id);
				CHECK(ge_th3 -> GetParent() == psman);
				CHECK(th3.GetBurstMode() == UTL_PB_BURST_OBJ);
				UTLBurstLoaderSupport ldr1 = th3.GetLoader();
				CHECK(ldr1.Valid());
				UTLPatternNamespaceSupport pns1 = th3.GetPatternNameSpace();
				CHECK(pns1.Valid());
				CHECK(pns1.GetName() == pns.GetName());

				CHECK(th3.GetNumDigitalSlices() == 1);
				CHECK(th3.GetNumDomains() == 1);
				CHECK(th3.GetDomainId(0) == 0);
				CHECK(th3.GetNumDataRatio(0) == 1);
				CHECK(th3.GetDataRatio(0, 0) == 1);
				CHECK(th3.GetPins() == wfc.GetPins());
				CHECK(th3.GetPins(UTLDigitalSlice(0, 1)) == th3.GetPins());
				
				slice = th3.GetPinContext(1);
				CHECK(slice.GetDomainId() == 0);
				CHECK(slice.GetDataRatio() == 1);
				int nrows = th3.GetNumRows();			// should be 2 rows, VPat1 followed by VPat2
				CHECK(nrows == 2);

				CHECK(th3.GetPattern(0).GetName() == "VPat2");
				CHECK(th3.GetPattern(1).GetName() == "VPat1");
				UTL_PB_ROW_STATUS_FLAGS flags1 = th3.GetFlags(0);
				CHECK((flags1 & UTL_PB_ROW_HAS_PATTERN) != 0);
				CHECK((flags1 & UTL_PB_ROW_START_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_END_LAUNCH) == 0);
				CHECK((flags1 & UTL_PB_ROW_BYPASSED) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ERROR) == 0);
				CHECK((flags1 & UTL_PB_ROW_CONTIG_ROW) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ENTRY_LABEL) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_EXIT_LABEL) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_REF_PATTERN) == 0);
				CHECK(th3.GetEntryLabel(0).Valid() == false);
				CHECK(th3.GetExitLabel(0).Valid() == false);
				UTL_PB_ROW_STATUS_FLAGS flags2 = th3.GetFlags(1);
				CHECK((flags2 & UTL_PB_ROW_HAS_PATTERN) != 0);
				CHECK((flags2 & UTL_PB_ROW_START_LAUNCH) == 0);
				CHECK((flags2 & UTL_PB_ROW_END_LAUNCH) != 0);
				CHECK((flags2 & UTL_PB_ROW_BYPASSED) == 0);
				CHECK((flags2 & UTL_PB_ROW_HAS_ERROR) == 0);
				CHECK((flags2 & UTL_PB_ROW_CONTIG_ROW) == 0);
				CHECK((flags2 & UTL_PB_ROW_HAS_ENTRY_LABEL) == 0);
				CHECK((flags2 & UTL_PB_ROW_HAS_EXIT_LABEL) == 0);
				CHECK((flags2 & UTL_PB_ROW_HAS_REF_PATTERN) == 0);
				CHECK(th3.GetEntryLabel(1).Valid() == false);
				CHECK(th3.GetExitLabel(1).Valid() == false);

				CHECK(th3.GetReferenceDomainId() == 0);
				CHECK(th3.GetNumPatternRow() == 2);
				CHECK(th3.GetPatternRow() == -1);
				CHECK(th3.GetIgnoreCount(slice) == 0);
				CHECK(th3.GetStopOnCount(slice) == 0);
				CHECK(th3.GetKeepAlivePattern().Valid() == false);

				UTLPatternSupport pat1;
				unsigned int vec;
				int scan_bit;
				int scan_register;
				double vec_time;
				unsigned int cycle_num = 10;
				CHECK(th3.GetUserInfo(slice, cycle_num, pat1, vec, vec_time, scan_bit, scan_register) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat2");
				CHECK_CLOSE(vec_time, (cycle_num - 1) * 100e-9, 1e-9);
				CHECK(th3.GetUserInfo(slice, vec_time, pat1, vec, cycle_num) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat2");
				CHECK(cycle_num == 10);
				cycle_num = 26200;
				CHECK(th3.GetUserInfo(slice, cycle_num, pat1, vec, vec_time, scan_bit, scan_register) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat1");
				CHECK_CLOSE(vec_time, (cycle_num - 1) * 100e-9, 1e-9);
				CHECK(th3.GetUserInfo(slice, vec_time, pat1, vec, cycle_num) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat1");
				CHECK(cycle_num == 26200);

				EV_VSegData SegData;
				CHECK(setup -> GetSegmentInfo(slice, (int)cycle_num, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 1);
				CHECK(setup -> GetSegmentInfo(slice, vec_time, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 1);

				// first row
				vec_time = setup -> FindStringInField(domainId, "Pat2", ev_FindFieldLabel, 70.0 * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, 0 * 100e-9, 1e-9);		// cycle 0
				vec_time = setup -> FindStringInField(domainId, "Clocks", ev_FindFieldLabel, 70.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 128 * 100e-9, 1e-9);	// cycle 128
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 70.0 * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, 1 * 100e-9, 1e-9);		// cycle 1
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 70.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 128 * 100e-9, 1e-9);	// cycle 128
				// second row
				vec_time = setup -> FindStringInField(domainId, "Pat1", ev_FindFieldLabel, (NCyclesPat2 + 40.0) * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, (NCyclesPat2 + 0) * 100e-9, 1e-9);		// cycle 0 of Pat1
				vec_time = setup -> FindStringInField(domainId, "EndSA", ev_FindFieldLabel, (NCyclesPat2 + 40.0) * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, (NCyclesPat2 + 74) * 100e-9, 1e-9);		// cycle 74 of Pat1
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, (NCyclesPat2 + 40.0) * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, (NCyclesPat2 + 1) * 100e-9, 1e-9);		// cycle 1 of Pat1
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, (NCyclesPat2 + 40.0) * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, (NCyclesPat2 + 48) * 100e-9, 1e-9);		// cycle 48 of Pat1
				// across rows
				vec_time = setup -> FindStringInField(domainId, "EndSA", ev_FindFieldLabel, 70.0 * 100e-9, 1, 1);	// start in Pat2
				CHECK_CLOSE(vec_time, (NCyclesPat2 + 74) * 100e-9, 1e-9);		// cycle 74 of Pat1
				vec_time = setup -> FindStringInField(domainId, "Clocks", ev_FindFieldLabel, (NCyclesPat2 + 40.0) * 100e-9, 0, 1);	// start in Pat1
				CHECK_CLOSE(vec_time, 128 * 100e-9, 1e-9);				// cycle 128 of Pat2

				EV_VSegVectorMap VMap;
				int64 per_val = EV_CURTP -> Stage3() -> TimeToTicks(100e-9);
				int64 start_val = EV_CURTP -> Stage3() -> TimeToTicks(((NCyclesPat2 - 40) * 100e-9));
				int64 end_val = EV_CURTP -> Stage3() -> TimeToTicks(((NCyclesPat2 + 40) * 100e-9));
				CHECK(setup -> GetSegmentVectorMap(slice, start_val, end_val, VMap) == true);
				int expect_cycles = 80 + 1 /* for inclusive */;
				CHECK(VMap.NumCycles == expect_cycles);
				CHECK(VMap.PatData.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset[0] == 79);		// RPT 63	// next to last vector in middle of repeat
				CHECK(VMap.VectorOffset[39] == 80);		// NOP
				CHECK(VMap.VectorOffset[40] == 0);		// NOP
				CHECK(VMap.VectorOffset[41] == 1);		// RPT 31
				CHECK(VMap.VectorOffset[42] == 1);		// RPT 31
				CHECK(VMap.PeriodData.GetSize() >= expect_cycles);
				CHECK(VMap.CycleCount.GetSize() >= expect_cycles);
				CHECK(VMap.CycleTime.GetSize() >= expect_cycles);
				int64 *PerVals = VMap.GetPeriodDataArray();
				int64 *CycVals = VMap.GetCycleTimeArray();
				int offset = (NCyclesPat2 - 40);
				for (ii = 0; ii < expect_cycles; ii++) {
					CHECK(PerVals[ii] == per_val);
					CHECK(CycVals[ii] == ((ii + offset) * per_val));
					CHECK(VMap.CycleCount[ii] == (ii + offset + 1));
				}
				CHECK(VMap.RepeatNum.GetSize() >= expect_cycles);
				CHECK(VMap.RepeatNum[0] == 25);		// RPT 63 : 63 - 39 + 1
				CHECK(VMap.RepeatNum[38] == 63);	// RPT 63
				CHECK(VMap.RepeatNum[39] == 1);		// NOP
				CHECK(VMap.RepeatNum[41] == 1);		// RPT 31
				CHECK(VMap.RepeatNum[42] == 2);		// RPT 31

				int64 MinPer, MaxPer;
				CHECK(setup -> GetSegmentPeriodInfo(slice, MinPer, MaxPer) == 0);
				CHECK(MinPer == per_val);
			}

			unsigned int th4_id = psman -> Activate(Th4, "Unit Test", 10, false);
			UTLBurstExecSupport th4(th4_id);
			CHECK(th4.Valid());
			UTL_PatternBurstExec *ge_th4 = UTL_BurstManager::instance() -> GetBurstExec(th4_id);
			CHECK(ge_th4 != NULL);
			if (ge_th4 != NULL) {
				CHECK(psman -> GetActiveExec() == ge_th4);
				const char *str = ge_th4 -> GetExecStr();
				CHECK((str != NULL) && (strcmp(str, Th4) == 0));
				CHECK(ge_th4 -> GetGlobalID() == th4_id);
				CHECK(ge_th4 -> GetParent() == psman);
				CHECK(th4.GetBurstMode() == UTL_PB_BURST_OBJ);
				UTLBurstLoaderSupport ldr1 = th4.GetLoader();
				CHECK(ldr1.Valid());
				UTLPatternNamespaceSupport pns1 = th4.GetPatternNameSpace();
				CHECK(pns1.Valid());
				CHECK(pns1.GetName() == pns.GetName());

				CHECK(th4.GetNumDigitalSlices() == 1);
				CHECK(th4.GetNumDomains() == 1);
				CHECK(th4.GetDomainId(0) == 0);
				CHECK(th4.GetNumDataRatio(0) == 1);
				CHECK(th4.GetDataRatio(0, 0) == 1);
				CHECK(th4.GetPins() == wfc.GetPins());
				CHECK(th4.GetPins(UTLDigitalSlice(0, 1)) == th4.GetPins());
				
				slice = th4.GetPinContext(1);
				CHECK(slice.GetDomainId() == 0);
				CHECK(slice.GetDataRatio() == 1);
				int nrows = th4.GetNumRows();			// should be 1 rows with Labels on VPat2
				CHECK(nrows == 1);

				CHECK(th4.GetPattern(0).GetName() == "VPat2");
				UTL_PB_ROW_STATUS_FLAGS flags1 = th4.GetFlags(0);
				CHECK((flags1 & UTL_PB_ROW_HAS_PATTERN) != 0);
				CHECK((flags1 & UTL_PB_ROW_START_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_END_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_BYPASSED) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ERROR) == 0);
				CHECK((flags1 & UTL_PB_ROW_CONTIG_ROW) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ENTRY_LABEL) != 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_EXIT_LABEL) != 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_REF_PATTERN) == 0);
				UTLPatLabelSupport lab1 = th4.GetEntryLabel(0);
				CHECK(lab1.Valid() == true);
				CHECK(lab1.GetPattern().GetName() == "VPat2");
				CHECK(lab1.GetName() == "Formats");
				CHECK(lab1.GetStartVector(slice) == 2);
				CHECK(lab1.GetEndVector(slice) == 2);
				UTLPatLabelSupport lab2 = th4.GetExitLabel(0);
				CHECK(lab2.Valid() == true);
				CHECK(lab2.GetPattern().GetName() == "VPat2");
				CHECK(lab2.GetName() == "Clocks");
				CHECK(lab2.GetStartVector(slice) == 66);
				CHECK(lab2.GetEndVector(slice) == 66);

				CHECK(th4.GetReferenceDomainId() == 0);
				CHECK(th4.GetNumPatternRow() == 1);
				CHECK(th4.GetPatternRow() == -1);
				CHECK(th4.GetIgnoreCount(slice) == 10);
				CHECK(th4.GetStopOnCount(slice) == 1000);
				CHECK(th4.GetKeepAlivePattern().Valid() == false);

				UTLPatternSupport pat1;
				unsigned int vec;
				int scan_bit;
				int scan_register;
				double vec_time;
				unsigned int cycle_num = 10;
				CHECK(th4.GetUserInfo(slice, cycle_num, pat1, vec, vec_time, scan_bit, scan_register) == true);
				CHECK(vec == 11);		// two preceding vectors before Label, minus one because count starts at 1, vec at 0
				CHECK(pat1.GetName() == "VPat2");
				CHECK_CLOSE(vec_time, (cycle_num - 1) * 100e-9, 1e-9);
				CHECK(th4.GetUserInfo(slice, vec_time, pat1, vec, cycle_num) == true);
				CHECK(vec == 11);
				CHECK(pat1.GetName() == "VPat2");
				CHECK(cycle_num == 10);

				EV_VSegData SegData;
				CHECK(setup -> GetSegmentInfo(slice, (int)cycle_num, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 11);
				CHECK(setup -> GetSegmentInfo(slice, vec_time, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 11);

				vec_time = setup -> FindStringInField(domainId, "Pat2", ev_FindFieldLabel, 10.0 * 100e-9, 0, 1);
				CHECK(vec_time < 0.0);
				vec_time = setup -> FindStringInField(domainId, "Clocks", ev_FindFieldLabel, 10.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 64 * 100e-9, 1e-9);		// cycle 64
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 10.0 * 100e-9, 0, 1);
				CHECK(vec_time < 0.0);
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 10.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 64 * 100e-9, 1e-9);		// cycle 65

				EV_VSegVectorMap VMap;
				int64 per_val = EV_CURTP -> Stage3() -> TimeToTicks(100e-9);
				int64 end_val = EV_CURTP -> Stage3() -> TimeToTicks((40 * 100e-9)+1e-9);
				CHECK(setup -> GetSegmentVectorMap(slice, per_val, end_val, VMap) == true);	// 2nd cycle to 40th cycle
				int expect_cycles = 39 + 1 /* for inclusive */;
				CHECK(VMap.NumCycles == expect_cycles);
				CHECK(VMap.PatData.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset[0] == 3);		// NOP
				CHECK(VMap.VectorOffset[1] == 4);		// NOP
				CHECK(VMap.VectorOffset[20] == 23);		// NOP
				CHECK(VMap.VectorOffset[21] == 24);		// NOP
				CHECK(VMap.VectorOffset[22] == 25);		// NOP
				CHECK(VMap.PeriodData.GetSize() >= expect_cycles);
				CHECK(VMap.CycleCount.GetSize() >= expect_cycles);
				CHECK(VMap.CycleTime.GetSize() >= expect_cycles);
				int64 *PerVals = VMap.GetPeriodDataArray();
				int64 *CycVals = VMap.GetCycleTimeArray();
				for (ii = 0; ii < expect_cycles; ii++) {
					CHECK(PerVals[ii] == per_val);
					CHECK(CycVals[ii] == ((ii + 1) * per_val));
					CHECK(VMap.CycleCount[ii] == (ii + 2));
				}
				CHECK(VMap.RepeatNum.GetSize() >= expect_cycles);
				CHECK(VMap.RepeatNum[0] == 1);		// NOP
				CHECK(VMap.RepeatNum[1] == 1);		// NOP
				CHECK(VMap.RepeatNum[20] == 1);		// NOP
				CHECK(VMap.RepeatNum[21] == 1);		// NOP
				CHECK(VMap.RepeatNum[22] == 1);		// NOP

				int64 MinPer, MaxPer;
				CHECK(setup -> GetSegmentPeriodInfo(slice, MinPer, MaxPer) == 0);
				CHECK(MinPer == per_val);
				CHECK(MaxPer == per_val);
			}
		}
	}
	ev_RunTime.Zap();
}

// ***************************************************************************** 

TEST(PatternRow2)
{
	int ii = 0;
        UnitTestSetupObjects utso (Setup2);
        EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup2);
        CHECK(utso.Valid());
        if (utso.Valid()) {

	    	PatternSetup s1 = RunTime.GetActivePatternSetup();
	    	CHECK(s1.Valid());
	
	    	UTLWFCompilerSupport wfc(s1.GetIdentifier());		// use the digital setup identifier for its wfcompiler support
		CHECK(wfc.Valid());
		UTLPatternNamespaceSupport pns = wfc.GetPatternNameSpace();

		UTL_PSBurstManager *psman = UTL_BurstManager::instance() -> GetActivePatSetup();
		CHECK(psman != NULL);
		if (psman != NULL) {
			UTLDigitalSlice slice(0, 1);
                        int domainId = slice.GetDomainId();
					// Test execution of Pattern
			unsigned int pr1_id = psman -> Activate("VPat1", "Unit Test", 10, false);
			UTLBurstExecSupport pr1(pr1_id);
			CHECK(pr1.Valid());
			UTL_PatternBurstExec *ge_pr1 = UTL_BurstManager::instance() -> GetBurstExec(pr1_id);
			CHECK(psman -> GetActiveExec() == ge_pr1);
			CHECK(ge_pr1 != NULL);
			if (ge_pr1 != NULL) {
				CHECK(psman -> GetActiveExec() == ge_pr1);
				const char *str = ge_pr1 -> GetExecStr();
				CHECK((str != NULL) && (strcmp(str, "VPat1") == 0));
				CHECK(ge_pr1 -> GetGlobalID() == pr1_id);
				CHECK(ge_pr1 -> GetParent() == psman);
				CHECK(pr1.GetBurstMode() == UTL_PB_PAT_OBJ);
				UTLBurstLoaderSupport ldr1 = pr1.GetLoader();
				CHECK(ldr1.Valid());
				UTLPatternNamespaceSupport pns1 = pr1.GetPatternNameSpace();
				CHECK(pns1.Valid());
				CHECK(pns1.GetName() == pns.GetName());

				CHECK(pr1.GetNumDigitalSlices() == 1);
				CHECK(pr1.GetNumDomains() == 1);
				CHECK(pr1.GetDomainId(0) == 0);
				CHECK(pr1.GetNumDataRatio(0) == 1);
				CHECK(pr1.GetDataRatio(0, 0) == 1);
				CHECK(pr1.GetPins() == wfc.GetPins());
				CHECK(pr1.GetPins(UTLDigitalSlice(0, 1)) == pr1.GetPins());
				
				slice = pr1.GetPinContext(1);
				CHECK(slice.GetDomainId() == 0);
				CHECK(slice.GetDataRatio() == 1);
				int nrows = pr1.GetNumRows();			// Patterns and Labels should always have 1 row
				CHECK(nrows == 1);

				CHECK(pr1.GetPattern(0).GetName() == "VPat1");
				UTL_PB_ROW_STATUS_FLAGS flags1 = pr1.GetFlags(0);
				CHECK((flags1 & UTL_PB_ROW_HAS_PATTERN) != 0);
				CHECK((flags1 & UTL_PB_ROW_START_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_END_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_BYPASSED) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ERROR) == 0);
				CHECK((flags1 & UTL_PB_ROW_CONTIG_ROW) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ENTRY_LABEL) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_EXIT_LABEL) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_REF_PATTERN) == 0);
				CHECK(pr1.GetEntryLabel(0).Valid() == false);
				CHECK(pr1.GetExitLabel(0).Valid() == false);

				CHECK(pr1.GetReferenceDomainId() == 0);
				CHECK(pr1.GetNumPatternRow() == 0);
				CHECK(pr1.GetPatternRow() == -1);
				CHECK(pr1.GetIgnoreCount(slice) == 0);
				CHECK(pr1.GetStopOnCount(slice) == 0);
				CHECK(pr1.GetKeepAlivePattern().Valid() == false);

				UTLPatternSupport pat1;
				unsigned int vec;
				int scan_bit;
				int scan_register;
				double vec_time;
				unsigned int cycle_num = 10;
				CHECK(pr1.GetUserInfo(slice, cycle_num, pat1, vec, vec_time, scan_bit, scan_register) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat1");
				CHECK_CLOSE(vec_time, (cycle_num - 1) * 100e-9, 1e-9);
				CHECK(pr1.GetUserInfo(slice, vec_time, pat1, vec, cycle_num) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat1");
				CHECK(cycle_num == 10);

				EV_VSegData SegData;
				CHECK(setup -> GetSegmentInfo(slice, (int)cycle_num, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 1);
				CHECK(setup -> GetSegmentInfo(slice, vec_time, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 1);

				vec_time = setup -> FindStringInField(domainId, "Pat1", ev_FindFieldLabel, 40.0 * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, 0 * 100e-9, 1e-9);		// cycle 0
				vec_time = setup -> FindStringInField(domainId, "EndSA", ev_FindFieldLabel, 40.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 74 * 100e-9, 1e-9);		// cycle 74
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 40.0 * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, 1 * 100e-9, 1e-9);		// cycle 1
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 40.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 48 * 100e-9, 1e-9);		// cycle 48

				EV_VSegVectorMap VMap;
				int64 per_val = EV_CURTP -> Stage3() -> TimeToTicks(100e-9);
				int64 end_val = EV_CURTP -> Stage3() -> TimeToTicks((64 * 100e-9)+1e-9);
				CHECK(setup -> GetSegmentVectorMap(slice, per_val, end_val, VMap) == true);	// 2nd cycle to 64th cycle
				int expect_cycles = 63 + 1 /* for inclusive */;
				CHECK(VMap.NumCycles == expect_cycles);
				CHECK(VMap.PatData.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset[0] == 1);		// RPT 31 : starting on second cycle
				CHECK(VMap.VectorOffset[1] == 1);		// RPT 31
				CHECK(VMap.VectorOffset[30] == 1);		// RPT 31
				CHECK(VMap.VectorOffset[31] == 2);		// NOP
				CHECK(VMap.VectorOffset[32] == 3);		// NOP
				CHECK(VMap.PeriodData.GetSize() >= expect_cycles);
				CHECK(VMap.CycleCount.GetSize() >= expect_cycles);
				CHECK(VMap.CycleTime.GetSize() >= expect_cycles);
				int64 *PerVals = VMap.GetPeriodDataArray();
				int64 *CycVals = VMap.GetCycleTimeArray();
				for (ii = 0; ii < expect_cycles; ii++) {
					CHECK(PerVals[ii] == per_val);
					CHECK(CycVals[ii] == ((ii + 1) * per_val));
					CHECK(VMap.CycleCount[ii] == (ii + 2));
				}
				CHECK(VMap.RepeatNum.GetSize() >= expect_cycles);
				CHECK(VMap.RepeatNum[0] == 1);		// RPT 31 : starting on second cycle
				CHECK(VMap.RepeatNum[1] == 2);		// RPT 31
				CHECK(VMap.RepeatNum[30] == 31);	// RPT 31
				CHECK(VMap.RepeatNum[31] == 1);		// NOP
				CHECK(VMap.RepeatNum[32] == 1);		// NOP

				int64 MinPer, MaxPer;
				CHECK(setup -> GetSegmentPeriodInfo(slice, MinPer, MaxPer) == 0);
				CHECK(MinPer == per_val);
				CHECK(MaxPer == per_val);
			}

			UTL_PB_STATUS_FLAGS gflags = pr1.GetBurstStatus();
			CHECK((gflags & UTL_PB_HAS_NO_ERRORS) != 0);
			CHECK((gflags & UTL_PB_HAS_RESOLVE_ERROR) == 0);
			CHECK((gflags & UTL_PB_HAS_ENTRY_LABEL) == 0);
			CHECK((gflags & UTL_PB_HAS_EXIT_LABEL) == 0);
			CHECK((gflags & UTL_PB_HAS_MULTI_TIME_DOMAIN) == 0);

			pr1_id = psman -> Activate("VPat1", "Unit Test", 10, false);
			UTL_PB_RTVFlags rtvflags = pr1.GetRTVFlags();
			CHECK((rtvflags & UTL_PB_BURST_CHANGE) == 0);
			CHECK(pr1.GetActiveBurstId() == pr1_id);
			CHECK((rtvflags & UTL_PB_TASK_CHANGE) == 0);
			CHECK(pr1.GetActiveTask() == 10);
			CHECK((rtvflags & UTL_PB_DLOG_CHANGE) == 0);
			CHECK(pr1.GetActiveDatalogSize() == 0);
			CHECK((rtvflags & UTL_PB_IGNCNT_CHANGE) == 0);
			CHECK((rtvflags & UTL_PB_STPCNT_CHANGE) == 0);
			CHECK((rtvflags & UTL_PB_PATROW_CHANGE) == 0);
			CHECK((rtvflags & UTL_PB_KAP_CHANGE) == 0);

			unsigned int pr2_id = psman -> Activate("VPat2", "Unit Test", 10, false);
			UTLBurstExecSupport pr2(pr2_id);
			CHECK(pr2.Valid());
			UTL_PatternBurstExec *ge_pr2 = UTL_BurstManager::instance() -> GetBurstExec(pr2_id);
			CHECK(ge_pr2 != NULL);
			if (ge_pr2 != NULL) {
				CHECK(psman -> GetActiveExec() == ge_pr2);
				const char *str = ge_pr2 -> GetExecStr();
				CHECK((str != NULL) && (strcmp(str, "VPat2") == 0));
				CHECK(ge_pr2 -> GetGlobalID() == pr2_id);
				CHECK(ge_pr2 -> GetParent() == psman);
				CHECK(pr2.GetBurstMode() == UTL_PB_PAT_OBJ);
				UTLBurstLoaderSupport ldr1 = pr2.GetLoader();
				CHECK(ldr1.Valid());
				UTLPatternNamespaceSupport pns1 = pr2.GetPatternNameSpace();
				CHECK(pns1.Valid());
				CHECK(pns1.GetName() == pns.GetName());

				CHECK(pr2.GetNumDigitalSlices() == 1);
				CHECK(pr2.GetNumDomains() == 1);
				CHECK(pr2.GetDomainId(0) == 0);
				CHECK(pr2.GetNumDataRatio(0) == 1);
				CHECK(pr2.GetDataRatio(0, 0) == 1);
				CHECK(pr2.GetPins() == wfc.GetPins());
				CHECK(pr2.GetPins(UTLDigitalSlice(0, 1)) == pr2.GetPins());
				
				slice = pr2.GetPinContext(1);
				CHECK(slice.GetDomainId() == 0);
				CHECK(slice.GetDataRatio() == 1);
				int nrows = pr2.GetNumRows();			// should be 1 row pointing at VPat2
				CHECK(nrows == 1);

				CHECK(pr2.GetPattern(0).GetName() == "VPat2");
				UTL_PB_ROW_STATUS_FLAGS flags1 = pr2.GetFlags(0);
				CHECK((flags1 & UTL_PB_ROW_HAS_PATTERN) != 0);
				CHECK((flags1 & UTL_PB_ROW_START_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_END_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_BYPASSED) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ERROR) == 0);
				CHECK((flags1 & UTL_PB_ROW_CONTIG_ROW) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ENTRY_LABEL) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_EXIT_LABEL) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_REF_PATTERN) == 0);
				CHECK(pr2.GetEntryLabel(0).Valid() == false);
				CHECK(pr2.GetExitLabel(0).Valid() == false);

				CHECK(pr2.GetReferenceDomainId() == 0);
				CHECK(pr2.GetNumPatternRow() == 0);
				CHECK(pr2.GetPatternRow() == -1);
				CHECK(pr2.GetIgnoreCount(slice) == 0);
				CHECK(pr2.GetStopOnCount(slice) == 0);
				CHECK(pr2.GetKeepAlivePattern().Valid() == false);

				UTLPatternSupport pat1;
				unsigned int vec;
				int scan_bit;
				int scan_register;
				double vec_time;
				unsigned int cycle_num = 10;
				CHECK(pr2.GetUserInfo(slice, cycle_num, pat1, vec, vec_time, scan_bit, scan_register) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat2");
				CHECK_CLOSE(vec_time, (cycle_num - 1) * 100e-9, 1e-9);
				CHECK(pr2.GetUserInfo(slice, vec_time, pat1, vec, cycle_num) == true);
				CHECK(vec == 1);
				CHECK(pat1.GetName() == "VPat2");
				CHECK(cycle_num == 10);

				EV_VSegData SegData;
				CHECK(setup -> GetSegmentInfo(slice, (int)cycle_num, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 1);
				CHECK(setup -> GetSegmentInfo(slice, vec_time, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 1);

				vec_time = setup -> FindStringInField(domainId, "Pat2", ev_FindFieldLabel, 70.0 * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, 0 * 100e-9, 1e-9);		// cycle 0
				vec_time = setup -> FindStringInField(domainId, "Clocks", ev_FindFieldLabel, 70.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 128 * 100e-9, 1e-9);		// cycle 128
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 70.0 * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, 1 * 100e-9, 1e-9);		// cycle 1
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 70.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 128 * 100e-9, 1e-9);		// cycle 128

				EV_VSegVectorMap VMap;
				int64 per_val = EV_CURTP -> Stage3() -> TimeToTicks(100e-9);
				int64 end_val = EV_CURTP -> Stage3() -> TimeToTicks((128 * 100e-9)+1e-9);
				CHECK(setup -> GetSegmentVectorMap(slice, per_val, end_val, VMap) == true);	// 2nd cycle to 64th cycle
				int expect_cycles = 127 + 1 /* for inclusive */;
				CHECK(VMap.NumCycles == expect_cycles);
				CHECK(VMap.PatData.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset[0] == 1);		// RPT 63 : starting on second cycle
				CHECK(VMap.VectorOffset[1] == 1);		// RPT 63
				CHECK(VMap.VectorOffset[62] == 1);		// RPT 63
				CHECK(VMap.VectorOffset[63] == 2);		// NOP
				CHECK(VMap.VectorOffset[64] == 3);		// NOP
				CHECK(VMap.PeriodData.GetSize() >= expect_cycles);
				CHECK(VMap.CycleCount.GetSize() >= expect_cycles);
				CHECK(VMap.CycleTime.GetSize() >= expect_cycles);
				int64 *PerVals = VMap.GetPeriodDataArray();
				int64 *CycVals = VMap.GetCycleTimeArray();
				for (ii = 0; ii < expect_cycles; ii++) {
					CHECK(PerVals[ii] == per_val);
					CHECK(CycVals[ii] == ((ii + 1) * per_val));
					CHECK(VMap.CycleCount[ii] == (ii + 2));
				}
				CHECK(VMap.RepeatNum.GetSize() >= expect_cycles);
				CHECK(VMap.RepeatNum[0] == 1);		// RPT 63 : starting on second cycle
				CHECK(VMap.RepeatNum[1] == 2);		// RPT 63
				CHECK(VMap.RepeatNum[62] == 63);	// RPT 63
				CHECK(VMap.RepeatNum[63] == 1);		// NOP
				CHECK(VMap.RepeatNum[64] == 1);		// NOP

				int64 MinPer, MaxPer;
				CHECK(setup -> GetSegmentPeriodInfo(slice, MinPer, MaxPer) == 0);
				CHECK(MinPer == per_val);
				CHECK(MaxPer == per_val);
			}

			unsigned int pr3_id = psman -> Activate("VPat2.Formats", "Unit Test", 10, false);
			UTLBurstExecSupport pr3(pr3_id);
			CHECK(pr3.Valid());
			UTL_PatternBurstExec *ge_pr3 = UTL_BurstManager::instance() -> GetBurstExec(pr3_id);
			CHECK(ge_pr3 != NULL);
			if (ge_pr3 != NULL) {
				CHECK(psman -> GetActiveExec() == ge_pr3);
				const char *str = ge_pr3 -> GetExecStr();
				CHECK((str != NULL) && (strcmp(str, "VPat2.Formats") == 0));
				CHECK(ge_pr3 -> GetGlobalID() == pr3_id);
				CHECK(ge_pr3 -> GetParent() == psman);
				CHECK(pr3.GetBurstMode() == UTL_PB_PAT_LABEL);
				UTLBurstLoaderSupport ldr1 = pr3.GetLoader();
				CHECK(ldr1.Valid());
				UTLPatternNamespaceSupport pns1 = pr3.GetPatternNameSpace();
				CHECK(pns1.Valid());
				CHECK(pns1.GetName() == pns.GetName());

				CHECK(pr3.GetNumDigitalSlices() == 1);
				CHECK(pr3.GetNumDomains() == 1);
				CHECK(pr3.GetDomainId(0) == 0);
				CHECK(pr3.GetNumDataRatio(0) == 1);
				CHECK(pr3.GetDataRatio(0, 0) == 1);
				CHECK(pr3.GetPins() == wfc.GetPins());
				CHECK(pr3.GetPins(UTLDigitalSlice(0, 1)) == pr3.GetPins());
				
				slice = pr3.GetPinContext(1);
				CHECK(slice.GetDomainId() == 0);
				CHECK(slice.GetDataRatio() == 1);
				int nrows = pr3.GetNumRows();			// should be 1 row pointing at VPat2
				CHECK(nrows == 1);

				CHECK(pr3.GetPattern(0).GetName() == "VPat2");
				UTL_PB_ROW_STATUS_FLAGS flags1 = pr3.GetFlags(0);
				CHECK((flags1 & UTL_PB_ROW_HAS_PATTERN) != 0);
				CHECK((flags1 & UTL_PB_ROW_START_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_END_LAUNCH) != 0);
				CHECK((flags1 & UTL_PB_ROW_BYPASSED) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ERROR) == 0);
				CHECK((flags1 & UTL_PB_ROW_CONTIG_ROW) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_ENTRY_LABEL) != 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_EXIT_LABEL) == 0);
				CHECK((flags1 & UTL_PB_ROW_HAS_REF_PATTERN) == 0);
				UTLPatLabelSupport lab1 = pr3.GetEntryLabel(0);
				CHECK(lab1.Valid() == true);
				CHECK(lab1.GetPattern().GetName() == "VPat2");
				CHECK(lab1.GetName() == "Formats");
				CHECK(lab1.GetStartVector(slice) == 2);
				CHECK(lab1.GetEndVector(slice) == 2);
				CHECK(pr3.GetExitLabel(0).Valid() == false);

				CHECK(pr3.GetReferenceDomainId() == 0);
				CHECK(pr3.GetNumPatternRow() == 0);
				CHECK(pr3.GetPatternRow() == -1);
				CHECK(pr3.GetIgnoreCount(slice) == 0);
				CHECK(pr3.GetStopOnCount(slice) == 0);
				CHECK(pr3.GetKeepAlivePattern().Valid() == false);

				UTLPatternSupport pat1;
				unsigned int vec;
				int scan_bit;
				int scan_register;
				double vec_time;
				unsigned int cycle_num = 10;
				CHECK(pr3.GetUserInfo(slice, cycle_num, pat1, vec, vec_time, scan_bit, scan_register) == true);
				CHECK(vec == 11);
				CHECK(pat1.GetName() == "VPat2");
				CHECK_CLOSE(vec_time, (cycle_num - 1) * 100e-9, 1e-9);
				CHECK(pr3.GetUserInfo(slice, vec_time, pat1, vec, cycle_num) == true);
				CHECK(vec == 11);
				CHECK(pat1.GetName() == "VPat2");
				CHECK(cycle_num == 10);

				EV_VSegData SegData;
				CHECK(setup -> GetSegmentInfo(slice, (int)cycle_num, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 11);
				CHECK(setup -> GetSegmentInfo(slice, vec_time, SegData) == TRUE);
				CHECK(SegData.Count == cycle_num);
				CHECK(SegData.Offset == 11);

				vec_time = setup -> FindStringInField(domainId, "Formats", ev_FindFieldLabel, 10.0 * 100e-9, 0, 1);
				CHECK_CLOSE(vec_time, 0 * 100e-9, 1e-9);		// cycle 0
				vec_time = setup -> FindStringInField(domainId, "Clocks", ev_FindFieldLabel, 10.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 64 * 100e-9, 1e-9);		// cycle 64
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 10.0 * 100e-9, 0, 1);
				CHECK(vec_time < 0.0);					// should not be found
				vec_time = setup -> FindStringInField(domainId, "RPT", ev_FindFieldUInst, 10.0 * 100e-9, 1, 1);
				CHECK_CLOSE(vec_time, 64 * 100e-9, 1e-9);		// cycle 64

				EV_VSegVectorMap VMap;
				int64 per_val = EV_CURTP -> Stage3() -> TimeToTicks(100e-9);
				int64 end_val = EV_CURTP -> Stage3() -> TimeToTicks((80 * 100e-9)+1e-9);
				CHECK(setup -> GetSegmentVectorMap(slice, per_val, end_val, VMap) == true);	// 2nd cycle to 48th cycle
				int expect_cycles = 79 + 1 /* for inclusive */;
				CHECK(VMap.NumCycles == expect_cycles);
				CHECK(VMap.PatData.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset.GetSize() >= expect_cycles);
				CHECK(VMap.VectorOffset[0] == 3);		// NOP : starting on second cycle
				CHECK(VMap.VectorOffset[62] == 65);		// NOP
				CHECK(VMap.VectorOffset[63] == 66);		// RPT 2000
				CHECK(VMap.VectorOffset[64] == 66);		// RPT 2000
				CHECK(VMap.VectorOffset[65] == 66);		// RPT 2000
				CHECK(VMap.PeriodData.GetSize() >= expect_cycles);
				CHECK(VMap.CycleCount.GetSize() >= expect_cycles);
				CHECK(VMap.CycleTime.GetSize() >= expect_cycles);
				int64 *PerVals = VMap.GetPeriodDataArray();
				int64 *CycVals = VMap.GetCycleTimeArray();
				for (ii = 0; ii < expect_cycles; ii++) {
					CHECK(PerVals[ii] == per_val);
					CHECK(CycVals[ii] == ((ii + 1) * per_val));
					CHECK(VMap.CycleCount[ii] == (ii + 2));
				}
				CHECK(VMap.RepeatNum.GetSize() >= expect_cycles);
				CHECK(VMap.RepeatNum[0] == 1);		// NOP : starting on second cycle
				CHECK(VMap.RepeatNum[62] == 1);		// NOP 
				CHECK(VMap.RepeatNum[63] == 1);		// RPT 2000
				CHECK(VMap.RepeatNum[64] == 2);		// RPT 2000
				CHECK(VMap.RepeatNum[65] == 3);		// RPT 2000

				int64 MinPer, MaxPer;
				CHECK(setup -> GetSegmentPeriodInfo(slice, MinPer, MaxPer) == 0);
				CHECK(MinPer == per_val);
				CHECK(MaxPer == per_val);
			}
		}
	}
	ev_RunTime.Zap();
}

// ***************************************************************************** 

TEST(BasicDlogCache)
{
    UnitTestSetupObjects utso (Setup1);
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
    CHECK(utso.Valid());
    if (utso.Valid()) {
	PatternSetup setup1(setup -> GetName());
	CHECK(setup1.Valid());
        PinML DataPins("DataPins");

    	UTL_BurstManager *bman = UTL_BurstManager::instance();
	UTL_PSBurstManager *psman = bman -> GetActivePatSetup();
	CHECK(psman != NULL);
	if (psman != NULL) {
	    Pattern p1(Pat1);
	    CHECK(p1.Valid());
	    Pattern p2(Pat2);
	    CHECK(p2.Valid());
	    PatternBurst b1(DSTh1);
	    CHECK(b1.Valid());
            EV_Pgid setup_pgid(UTL_GetPgidFromPinML(setup1.GetPatternPins()));
            int npins = 0;
            int *pins = setup_pgid.GetPinList(npins);
	    UTLDigitalDlogCache *dlman = UTLDigitalDlogCache::instance();
	    UTLDigitalDlogSliceCache *Cache = dlman -> GetDriverCache(120, UTLDigitalSlice(0, 1));	// 120 is an arbitrary hw_type number
	    CHECK(Cache != NULL);

		// ***************************************************************************** 
		// Verify Datalog off operation
	    psman -> Activate(Th1, "DlogCache", 20, false);		// should disable datalog
	    Cache -> Initialize();
	    CHECK(Cache -> Valid() == false);

		// ***************************************************************************** 
		// Verify PatternBurst collection
	    psman -> Activate(Th1, "DlogCache", 20, true, 0, DIGITAL_COLLECT_ALL_PINS, 4);
	    Cache -> Initialize();
	    CHECK(Cache -> GetPatternSetup().Valid());
	    CHECK(Cache -> GetPatternSetup() == setup1);
    	    CHECK(Cache -> GetPatternBurstString() == Th1);
	    CHECK(Cache -> GetPatternBurst() == b1);
	    CHECK(Cache -> GetMaxRecords() == 4);
	    CHECK(Cache -> GetCollectMode() == DIGITAL_COLLECT_ALL_PINS);
	    PinML Pins = Cache -> GetPatternPins();
	    CHECK(Pins == setup1.GetPatternPins());
	    CHECK(Pins.GetNumPins() == 48);
	    int cnt = 1;
	    SiteIter s1;
	    for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
	        for (int ii = 0; ii < 4; ii++) {
	    	    UTLDigitalDlogSiteCache *SRec = Cache -> GetSiteRecord(*s1, ii);
		    CHECK(SRec != NULL);
		    if (SRec != NULL) {
		    	bool is_pass = (*s1 & 1) ? true : false;
		    	CHECK(SRec -> Valid() == false);
		    	CHECK(SRec -> GetPins() == Pins);
		    	CHECK(SRec -> GetSite() == *s1);
		    	CHECK(SRec -> GetRecNum() == ii);
		    	SRec -> SetPatternInfo(is_pass, cnt, p1, cnt, 1);
		    	SRec -> SetScanInfo(cnt, cnt * 10);
		    	SRec -> SetPinStatus(pins[cnt], is_pass, 'a' + cnt);
		    	if (is_pass == false)
		    	    SRec -> SetPinFail(pins[cnt + 16], 'a' + cnt);
		}
		cnt++;
	    }
 	}
							// test DIGITAL.GetNumPatternInfoRecs()
	IntM nrecs = DIGITAL.GetNumPatternInfoRecs();
	CHECK(nrecs == 4);
	for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
	    CHECK(nrecs[*s1] == 4);
	}
							// test DIGITAL.GetPatternInfo()
	DigitalPatternInfoStruct patinfo = DIGITAL.GetPatternInfo();
	CHECK(patinfo.Burst == b1);
	    CHECK(patinfo.BurstName == Th1);
	    CHECK(patinfo.Setup == setup1);
	for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
	    TM_RESULT rstat = (*s1 & 1) ? TM_PASS : TM_FAIL;
	    CHECK(patinfo.Result[*s1] == rstat);
 	}
	CHECK(patinfo.Mode == DIGITAL_COLLECT_ALL_PINS);
	CHECK(patinfo.NumRecords == nrecs);
        CHECK(patinfo.FailOverflow == false);

							// and test DIGITAL.GetPatternPinInfo()
	DigitalPatternPinStruct pininfo = DIGITAL.GetPatternPinInfo();
	CHECK(pininfo.Pins == Pins);
	CHECK(pininfo.NumRecords == patinfo.NumRecords);

	BoolS1D PassStat(Pins.GetNumPins(), true);
	    StringS PassChar = "................................................";
	    cnt = 1;
	for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
	    	for (int ii = 0; ii < nrecs; ii++) {
		    bool is_pass = (*s1 & 1) ? true : false;
		    CHECK(patinfo.Count[*s1][ii] == cnt);
		    CHECK(patinfo.PatternObject[*s1][ii] == p1);
		    CHECK(patinfo.VecOffset[*s1][ii] == cnt);
		    CHECK(patinfo.SourceFile[*s1][ii] == PatFile1);
		    CHECK(patinfo.SourceLine[*s1][ii] == (12 + cnt));
		    CHECK(patinfo.ScanRegister[*s1][ii] == cnt);
		    CHECK(patinfo.ScanBit[*s1][ii] == (cnt * 10));
                    PinML HeaderPins;
                    CHECK(pininfo.StuffHeaderPins(*s1, ii, HeaderPins) == true);
                    CHECK(HeaderPins.GetNumPins() == 48);
                    CHECK(HeaderPins == DataPins);
		    if (is_pass) {
		    	CHECK(pininfo.FailingPinsCount[*s1][ii] == 0);
		    	CHECK(pininfo.PinStatus[*s1][ii] == PassStat);
		    	StringS dlchar = PassChar;
		    	dlchar[cnt] = ('a' + cnt);
		    	CHECK(pininfo.DatalogChar[*s1][ii] == dlchar);
		    }
		    else {
		    	CHECK(pininfo.FailingPinsCount[*s1][ii] == 2);
		    	BoolS1D failstat = PassStat;
		    	failstat[cnt] = false;
		    	failstat[cnt + 16] = false;
		    	CHECK(pininfo.PinStatus[*s1][ii] == failstat);
		    	StringS dlchar = PassChar;
		    	dlchar[cnt] = ('a' + cnt);
		    	dlchar[cnt + 16] = ('a' + cnt);
		    	CHECK(pininfo.DatalogChar[*s1][ii] == dlchar);
		    }
		    cnt++;
	    	}
	    }

		// ***************************************************************************** 
		// Verify incremental datalog off / on
	    psman -> Activate(Th1, "DlogCache", 20, false);		// should disable datalog
	    b1 = UTL::PatternBurst(DSTh1);
	    Cache -> Initialize();
	    CHECK(Cache -> Valid() == false);
	    nrecs = DIGITAL.GetNumPatternInfoRecs();
	    CHECK(nrecs == 0);
	    patinfo = DIGITAL.GetPatternInfo();
	    CHECK(patinfo.NumRecords == 0);
            CHECK(patinfo.FailOverflow == false);
	    pininfo = DIGITAL.GetPatternPinInfo();
	    CHECK(pininfo.NumRecords == patinfo.NumRecords);

		// ***************************************************************************** 
		// Try another PatternBurst
	    psman -> Activate(Th2, "DlogCache", 20, true, 0, DIGITAL_COLLECT_PATTERN, 3);
	    b1 = UTL::PatternBurst(DSTh2);
	    Cache -> Initialize();
	    CHECK(Cache -> GetMaxRecords() == 3);
	    CHECK(Cache -> GetPatternBurstString() == Th2);
	    CHECK(Cache -> GetPatternBurst() == b1);
	    Pins = Cache -> GetPatternPins();
	    CHECK(Pins != setup1.GetPatternPins());
	CHECK(Pins.GetNumPins() == 0);
	    cnt = 1;
	for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
	    for (int ii = 0; ii < 3; ii++) {
	    	    UTLDigitalDlogSiteCache *SRec = Cache -> GetSiteRecord(*s1, ii);
		CHECK(SRec != NULL);
		if (SRec != NULL) {
		    bool is_pass = (*s1 & 1) ? true : false;
		    CHECK(SRec -> Valid() == false);
		    CHECK(SRec -> GetPins() == Pins);
		    CHECK(SRec -> GetSite() == *s1);
		    CHECK(SRec -> GetRecNum() == ii);
                    SRec -> SetPatternInfo(is_pass, cnt, p2, cnt, 1);
		    SRec -> SetScanInfo(cnt, cnt * 10);
		}
		cnt++;
	    }
 	}
							// test DIGITAL.GetNumPatternInfoRecs()
	nrecs = DIGITAL.GetNumPatternInfoRecs();
	CHECK(nrecs == 3);
	for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
	    CHECK(nrecs[*s1] == 3);
	}
							// test DIGITAL.GetPatternInfo()
	patinfo = DIGITAL.GetPatternInfo();
	CHECK(patinfo.Burst == b1);
	    CHECK(patinfo.BurstName == Th2);
	    CHECK(patinfo.Setup == setup1);
	for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
	    TM_RESULT rstat = (*s1 & 1) ? TM_PASS : TM_FAIL;
	    CHECK(patinfo.Result[*s1] == rstat);
 	}
	CHECK(patinfo.Mode == DIGITAL_COLLECT_PATTERN);
	CHECK(patinfo.NumRecords == nrecs);
        CHECK(patinfo.FailOverflow == false);

							// and test DIGITAL.GetPatternPinInfo()
	pininfo = DIGITAL.GetPatternPinInfo();
	CHECK(pininfo.Pins == Pins);
	CHECK(pininfo.NumRecords == 0);

	    cnt = 1;
	for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
	    	for (int ii = 0; ii < nrecs; ii++) {
		    bool is_pass = (*s1 & 1) ? true : false;
		    CHECK(patinfo.Count[*s1][ii] == cnt);
		    CHECK(patinfo.PatternObject[*s1][ii] == p2);
		    CHECK(patinfo.VecOffset[*s1][ii] == cnt);
		    CHECK(patinfo.SourceFile[*s1][ii] == PatFile2);
		    int soffs = (cnt < 2) ? 12 : 13;
		    CHECK(patinfo.SourceLine[*s1][ii] == (soffs + cnt));
		    CHECK(patinfo.ScanRegister[*s1][ii] == cnt);
		    CHECK(patinfo.ScanBit[*s1][ii] == (cnt * 10));
		    cnt++;
	    	}
	    }


		// ***************************************************************************** 
		// Verify Pattern Row interface
	    psman -> Activate(Pat2, "DlogCache", 20, true, 0, DIGITAL_COLLECT_ALL_PINS, 7);
	    Cache -> Initialize();
	    CHECK(Cache -> GetPatternSetup().Valid());
	    CHECK(Cache -> GetPatternSetup() == setup1);
    	    CHECK(Cache -> GetPatternBurstString() == Pat2);
	    CHECK(Cache -> GetPatternBurst() == UTL_VOID);
	    CHECK(Cache -> GetMaxRecords() == 7);
	    CHECK(Cache -> GetCollectMode() == DIGITAL_COLLECT_ALL_PINS);
            Cache -> SetFailOverflow(SITE_2);
	    Pins = Cache -> GetPatternPins();
	    CHECK(Pins == setup1.GetPatternPins());
	    CHECK(Pins.GetNumPins() == 48);
	    cnt = 1;
	    for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
	        for (int ii = 0; ii < 7; ii++) {
	    	    UTLDigitalDlogSiteCache *SRec = Cache -> GetSiteRecord(*s1, ii);
		    CHECK(SRec != NULL);
		    if (SRec != NULL) {
		    	bool is_pass = (*s1 & 1) ? true : false;
		    	CHECK(SRec -> Valid() == false);
		    	CHECK(SRec -> GetPins() == Pins);
		    	CHECK(SRec -> GetSite() == *s1);
		    	CHECK(SRec -> GetRecNum() == ii);
		    	SRec -> SetPatternInfo(is_pass, cnt, p2, cnt, 1);
		    	SRec -> SetScanInfo(cnt, cnt * 10);
		    	SRec -> SetPinStatus(pins[cnt], is_pass, 'a' + cnt);
		    	if (is_pass == false)
		    	    SRec -> SetPinFail(pins[cnt + 16], 'a' + cnt);
		    }
		    cnt++;
	    	}
 	    }
							// test DIGITAL.GetNumPatternInfoRecs()
	    nrecs = DIGITAL.GetNumPatternInfoRecs();
	    CHECK(nrecs == 7);
	    for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
	    	CHECK(nrecs[*s1] == 7);
	    }
							// test DIGITAL.GetPatternInfo()
	    patinfo = DIGITAL.GetPatternInfo();
	    CHECK(patinfo.Burst.Valid() == false);
	    CHECK(patinfo.BurstName == Pat2);
	    CHECK(patinfo.Setup == setup1);
	    for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
	    	TM_RESULT rstat = (*s1 & 1) ? TM_PASS : TM_FAIL;
	    	CHECK(patinfo.Result[*s1] == rstat);
 	    }
	    CHECK(patinfo.Mode == DIGITAL_COLLECT_ALL_PINS);
	    CHECK(patinfo.NumRecords == nrecs);
            CHECK(patinfo.FailOverflow[SITE_1] == false);
            CHECK(patinfo.FailOverflow[SITE_2] == true);

							// and test DIGITAL.GetPatternPinInfo()
	    pininfo = DIGITAL.GetPatternPinInfo();
	    CHECK(pininfo.Pins == Pins);
	    CHECK(pininfo.NumRecords == patinfo.NumRecords);

	    cnt = 1;
	    for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
	    	for (int ii = 0; ii < nrecs; ii++) {
		    bool is_pass = (*s1 & 1) ? true : false;
		    CHECK(patinfo.Count[*s1][ii] == cnt);
		    CHECK(patinfo.PatternObject[*s1][ii] == p2);
		    CHECK(patinfo.VecOffset[*s1][ii] == cnt);
		    CHECK(patinfo.SourceFile[*s1][ii] == PatFile2);
		    int soffs = (cnt < 2) ? 12 : ((cnt < 11) ? 13 : 14);
		    CHECK_EQUAL((soffs + cnt), patinfo.SourceLine[*s1][ii]);
		    CHECK(patinfo.ScanRegister[*s1][ii] == cnt);
		    CHECK(patinfo.ScanBit[*s1][ii] == (cnt * 10));
                    PinML HeaderPins;
                    CHECK(pininfo.StuffHeaderPins(*s1, ii, HeaderPins) == true);
                    CHECK(HeaderPins.GetNumPins() == 48);
                    CHECK(HeaderPins == DataPins);
		    if (is_pass) {
		    	CHECK(pininfo.FailingPinsCount[*s1][ii] == 0);
		    	CHECK(pininfo.PinStatus[*s1][ii] == PassStat);
		    	StringS dlchar = PassChar;
		    	dlchar[cnt] = ('a' + cnt);
		    	CHECK(pininfo.DatalogChar[*s1][ii] == dlchar);
		    }
		    else {
		    	CHECK(pininfo.FailingPinsCount[*s1][ii] == 2);
		    	BoolS1D failstat = PassStat;
		    	failstat[cnt] = false;
		    	failstat[cnt + 16] = false;
		    	CHECK(pininfo.PinStatus[*s1][ii] == failstat);
		    	StringS dlchar = PassChar;
		    	dlchar[cnt] = ('a' + cnt);
		    	dlchar[cnt + 16] = ('a' + cnt);
		    	CHECK(pininfo.DatalogChar[*s1][ii] == dlchar);
                        StringS pfstring;
                        CHECK(pininfo.StuffPassFailString(pfstring, site, ii, '.', ('a' + cnt)) == true);
                        CHECK(dlchar == pfstring);
// fprintf(stdout, "PassFail: %s == %s\n", (const char *)pfstring, (const char *)dlchar);
                        StringS compl_string;
                        CHECK(pininfo.StuffComplexString(compl_string, site, ii) == true);
                        CHECK(dlchar == compl_string);
// fprintf(stdout, "Complex: %s == %s\n", (const char *)compl_string, (const char *)dlchar);
		    }
		    cnt++;
	    	}
	    }
		// Test Pass Dlog support
            psman -> Activate(Th1, "DlogCache", 20, true, 0, DIGITAL_COLLECT_ALL_PINS, 4);
            Cache -> Initialize();
	    b1 = UTL::PatternBurst(DSTh1);
            for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
                for (int ii = 0; ii < 1; ii++) {
                    UTLDigitalDlogSiteCache *SRec = Cache -> GetSiteRecord(*s1, ii);
                    CHECK(SRec != NULL);
                    if (SRec != NULL) {
                        CHECK(SRec -> Valid() == false);
                        CHECK(SRec -> GetPins() == Pins);
                        CHECK(SRec -> GetSite() == *s1);
                        CHECK(SRec -> GetRecNum() == ii);
                        SRec -> SetPatternInfo(true, (*s1 == SITE_1) ? 10000 : 0, UTL::Pattern(), 0, 1);
                    }
                }
            }
            nrecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(nrecs == 1);
            patinfo = DIGITAL.GetPatternInfo();
            CHECK(patinfo.Burst == b1);
            CHECK(patinfo.BurstName == Th1);
            CHECK(patinfo.Setup == setup1);
            for (s1 = LoadedSites.Begin(); !s1.End(); ++s1)
                CHECK(patinfo.Result[*s1] == TM_PASS);
            CHECK(patinfo.Mode == DIGITAL_COLLECT_ALL_PINS);
            CHECK(patinfo.NumRecords == nrecs);
            CHECK(patinfo.FailOverflow == false);
    
            pininfo = DIGITAL.GetPatternPinInfo();
            CHECK(pininfo.Pins == Pins);
            CHECK(pininfo.NumRecords == patinfo.NumRecords);
    
            for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
                SITE site = s1.GetValue();
                for (int ii = 0; ii < nrecs; ii++) {
                    bool is_pass = (*s1 & 1) ? true : false;
                    cnt = (site == SITE_1) ? 10000 : 85;
                    CHECK(patinfo.Count[*s1][ii] == cnt);
                    CHECK(patinfo.PatternObject[*s1][ii] == p1);
                    CHECK(patinfo.VecOffset[*s1][ii] == 20);
                    CHECK(patinfo.SourceFile[*s1][ii] == PatFile1);
                    CHECK(patinfo.SourceLine[*s1][ii] == 34);
// fprintf(stdout, "SITE%d Count %d, VecOffet %d, SourceFile %s, SourceLine %d\n", site, patinfo.Count[*s1][ii], patinfo.VecOffset[*s1][ii], (const char *)patinfo.SourceFile[*s1][ii], patinfo.SourceLine[*s1][ii]);
                }
            }
            psman -> Activate(Th4, "DlogCache", 20, true, 0, DIGITAL_COLLECT_ALL_PINS, 4);
            Cache -> Initialize();
	    b1 = UTL::PatternBurst(DSTh4);
            for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
                for (int ii = 0; ii < 1; ii++) {
                    UTLDigitalDlogSiteCache *SRec = Cache -> GetSiteRecord(*s1, ii);
                    CHECK(SRec != NULL);
                    if (SRec != NULL)
                        SRec -> SetPatternInfo(true, (*s1 == SITE_1) ? 20000 : 0, UTL::Pattern(), 0, 1);
                }
            }
            nrecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(nrecs == 1);
            patinfo = DIGITAL.GetPatternInfo();
            CHECK(patinfo.Burst == b1);
            CHECK(patinfo.BurstName == Th4);
            CHECK(patinfo.Setup == setup1);
            for (s1 = LoadedSites.Begin(); !s1.End(); ++s1)
                CHECK(patinfo.Result[*s1] == TM_PASS);
            CHECK(patinfo.Mode == DIGITAL_COLLECT_ALL_PINS);
            CHECK(patinfo.NumRecords == nrecs);
            CHECK(patinfo.FailOverflow == false);
    
            pininfo = DIGITAL.GetPatternPinInfo();
            CHECK(pininfo.Pins == Pins);
            CHECK(pininfo.NumRecords == patinfo.NumRecords);
    
            for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
                SITE site = s1.GetValue();
                for (int ii = 0; ii < nrecs; ii++) {
                    bool is_pass = (*s1 & 1) ? true : false;
                    cnt = (site == SITE_1) ? 20000 : 1000;
                    CHECK(patinfo.Count[*s1][ii] == cnt);
                    CHECK(patinfo.PatternObject[*s1][ii] == p2);
                    CHECK(patinfo.VecOffset[*s1][ii] == 66);
                    CHECK(patinfo.SourceFile[*s1][ii] == PatFile2);
                    CHECK(patinfo.SourceLine[*s1][ii] == 81);
// fprintf(stdout, "SITE%d Count %d, VecOffet %d, SourceFile %s, SourceLine %d\n", site, patinfo.Count[*s1][ii], patinfo.VecOffset[*s1][ii], (const char *)patinfo.SourceFile[*s1][ii], patinfo.SourceLine[*s1][ii]);
                }
            }
        }
    }
    ev_RunTime.Zap();
}

// ***************************************************************************** 

TEST(MixedDigitalDlogCache)
{
    UnitTestSetupObjects utso (Setup2);
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup2);
    CHECK(utso.Valid());
    if (utso.Valid()) {
	PatternSetup setup2(setup -> GetName());
	CHECK(setup2.Valid());
        PinML DataPins("DataPins");

    	UTL_BurstManager *bman = UTL_BurstManager::instance();
	UTL_PSBurstManager *psman = bman -> GetActivePatSetup();
	CHECK(psman != NULL);
	if (psman != NULL) {
	    Pattern p1(Pat1);
	    CHECK(p1.Valid());
	    Pattern p2(Pat2);
	    CHECK(p2.Valid());
	    PatternBurst b3(DS2Th3);
	    CHECK(b3.Valid());
            EV_Pgid setup_pgid(UTL_GetPgidFromPinML(setup2.GetPatternPins()));
            int npins = 0;
            int *pins = setup_pgid.GetPinList(npins);
	    UTLDigitalDlogCache *dlman = UTLDigitalDlogCache::instance();
	    UTLDigitalDlogSliceCache *Cache1 = dlman -> GetDriverCache(121, UTLDigitalSlice(0, 1));	// 121 is an arbitrary hw_type number
	    CHECK(Cache1 != NULL);
	    UTLDigitalDlogSliceCache *Cache2 = dlman -> GetDriverCache(122, UTLDigitalSlice(0, 1));	// 122 is an arbitrary hw_type number
	    CHECK(Cache2 != NULL);

		// ***************************************************************************** 
		// Verify Datalog off operation
	    psman -> Activate(Th3, "DlogCache", 20, false);		// should disable datalog
	    Cache1 -> Initialize();
	    CHECK(Cache1 -> Valid() == false);
            CHECK(Cache1 -> GetFailOverflow() == false);
	    Cache2 -> Initialize();
	    CHECK(Cache2 -> Valid() == false);
            CHECK(Cache2 -> GetFailOverflow() == false);

		// ***************************************************************************** 
		// Verify PatternBurst collection
	    psman -> Activate(Th3, "DlogCache", 20, true, 0, DIGITAL_COLLECT_ALL_PINS, 6);
	    Cache1 -> Initialize();
	    CHECK(Cache1 -> GetPatternSetup().Valid());
	    CHECK(Cache1 -> GetPatternSetup() == setup2);
    	    CHECK(Cache1 -> GetPatternBurstString() == Th3);
	    CHECK(Cache1 -> GetPatternBurst() == b3);
	    CHECK(Cache1 -> GetMaxRecords() == 6);
	    CHECK(Cache1 -> GetCollectMode() == DIGITAL_COLLECT_ALL_PINS);
	    PinML Pins1 = Cache1 -> GetPatternPins();
	    CHECK(Pins1 == setup2.GetPatternPins());
	    CHECK(Pins1.GetNumPins() == 48);
            Cache1 -> SetFailOverflow(SITE_1);
            CHECK(Cache1 -> GetFailOverflow()[SITE_1] == true);
            CHECK(Cache1 -> GetFailOverflow()[SITE_2] == false);

	    Cache2 -> Initialize();
	    CHECK(Cache2 -> GetPatternSetup().Valid());
	    CHECK(Cache2 -> GetPatternSetup() == setup2);
    	    CHECK(Cache2 -> GetPatternBurstString() == Th3);
	    CHECK(Cache2 -> GetPatternBurst() == b3);
	    CHECK(Cache2 -> GetMaxRecords() == 6);
	    CHECK(Cache2 -> GetCollectMode() == DIGITAL_COLLECT_ALL_PINS);
	    PinML Pins2 = Cache2 -> GetPatternPins();
	    CHECK(Pins2 == setup2.GetPatternPins());
	    CHECK(Pins2.GetNumPins() == 48);
            CHECK(Cache2 -> GetFailOverflow() == false);

	    std::vector<std::vector<int> > FCounts(LoadedSites.GetNumSites());
	    std::vector<std::vector<int> > FromWhich(LoadedSites.GetNumSites());
	    int cnt = 1;
	    SiteIter s1;
	    for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
		FromWhich[site - 1].resize(100, 0);
	        for (int ii = 0; ii < 4; ii++) {
	    	    UTLDigitalDlogSiteCache *SRec = Cache1 -> GetSiteRecord(site, ii);
		    CHECK(SRec != NULL);
		    if (SRec != NULL) {
		    	bool is_pass = false;
		    	CHECK(SRec -> Valid() == false);
		    	CHECK(SRec -> GetPins() == Pins1);
		    	CHECK(SRec -> GetSite() == site);
		    	CHECK(SRec -> GetRecNum() == ii);
		    	SRec -> SetPatternInfo(is_pass, cnt, p2, cnt, 1);
		    	SRec -> SetScanInfo(cnt, cnt * 10);
		    	SRec -> SetPinStatus(pins[(cnt & 0xF) * 2], is_pass, 'a' + cnt);
		    	if (is_pass == false)
		    	    SRec -> SetPinFail(pins[((cnt + 1) & 0xF) * 2], 'a' + cnt);
		    }
		    FCounts[site - 1].push_back(cnt);
		    FromWhich[site - 1][cnt] |= 1;
		    cnt += 2;
	    	}
 	    }

	    cnt = 1;
	    for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
	        for (int ii = 0; ii < 4; ii++) {
	    	    UTLDigitalDlogSiteCache *SRec = Cache2 -> GetSiteRecord(site, ii);
		    CHECK(SRec != NULL);
		    if (SRec != NULL) {
		    	bool is_pass = false;
		    	CHECK(SRec -> Valid() == false);
		    	CHECK(SRec -> GetPins() == Pins2);
		    	CHECK(SRec -> GetSite() == site);
		    	CHECK(SRec -> GetRecNum() == ii);
		    	SRec -> SetPatternInfo(is_pass, cnt, p2, cnt, 1);
		    	SRec -> SetScanInfo(cnt, cnt * 10);
		    	SRec -> SetPinStatus(pins[((cnt & 0xF) * 2) + 1], is_pass, 'a' + cnt);
		    	if (is_pass == false)
		    	    SRec -> SetPinFail(pins[(((cnt + 1) & 0xF) * 2) + 1], 'a' + cnt);
		    }
		    FCounts[site - 1].push_back(cnt);
		    FromWhich[site - 1][cnt] |= 2;
		    cnt += 3;
	    	}
 	    }
							// sort the failures
	    std::vector<std::vector<int> > SFCounts(LoadedSites.GetNumSites());
	    for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
		int nfail = FCounts[site - 1].size();
		std::vector<bool> marks(nfail, false);
		int min_loc = 0;
		while(min_loc >= 0) {
		    int min = 1000000;
		    min_loc = -1;
	            for (int ii = 0; ii < nfail; ii++) {
		    	if ((marks[ii] == false) && (FCounts[site -1][ii] < min)) {
			    min = FCounts[site -1][ii];
			    min_loc = ii;
			}
		    }
		    if (min_loc >= 0) {
			marks[min_loc] = true;
			int loc = SFCounts[site - 1].size();
			SFCounts[site - 1].push_back(min);
	            	for (int zz = 0; zz < nfail; zz++)
			    if ((marks[zz] == false) && (FCounts[site -1][zz] == min))
				marks[zz] = true;
		    }
		}
	    }
	    
							// test DIGITAL.GetNumPatternInfoRecs()
	    IntM nrecs = DIGITAL.GetNumPatternInfoRecs();
	    CHECK(nrecs[SITE_1] == 5);		// Fail overflow should remove the last fail on Cache2
	    CHECK(nrecs[SITE_2] == 6);
							// test DIGITAL.GetPatternInfo()
	    DigitalPatternInfoStruct patinfo = DIGITAL.GetPatternInfo();
	    CHECK(patinfo.Burst == b3);
	    CHECK(patinfo.BurstName == Th3);
	    CHECK(patinfo.Setup == setup2);
	    for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
	    	TM_RESULT rstat = TM_FAIL;
	    	CHECK(patinfo.Result[*s1] == rstat);
 	    }
	    CHECK(patinfo.Mode == DIGITAL_COLLECT_ALL_PINS);
	    CHECK(patinfo.NumRecords == nrecs);
            CHECK(patinfo.FailOverflow[SITE_1] == true);
            CHECK(patinfo.FailOverflow[SITE_2] == false);

							// and test DIGITAL.GetPatternPinInfo()
	    DigitalPatternPinStruct pininfo = DIGITAL.GetPatternPinInfo();
	    CHECK(pininfo.Pins == Pins1);
	    CHECK(pininfo.NumRecords == patinfo.NumRecords);

	    BoolS1D PassStat(Pins1.GetNumPins(), true);
	    StringS PassChar = "................................................";
	    for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
	    	for (int ii = 0; ii < nrecs; ii++) {
		    bool is_pass = false;
		    int cnt = SFCounts[site-1][ii];
		    CHECK(patinfo.Count[*s1][ii] == cnt);
		    CHECK(patinfo.PatternObject[*s1][ii] == p2);
		    CHECK(patinfo.VecOffset[*s1][ii] == cnt);
		    CHECK(patinfo.SourceFile[*s1][ii] == PatFile2);
		    int soffs = (cnt < 2) ? 12 : ((cnt < 11) ? 13 : 14);
		    CHECK_EQUAL((soffs + cnt), patinfo.SourceLine[*s1][ii]);
		    CHECK(patinfo.ScanRegister[*s1][ii] == cnt);
		    CHECK(patinfo.ScanBit[*s1][ii] == (cnt * 10));
                    PinML HeaderPins;
                    CHECK(pininfo.StuffHeaderPins(*s1, ii, HeaderPins) == true);
                    CHECK(HeaderPins.GetNumPins() == 48);
                    CHECK(HeaderPins == DataPins);
		    int from_which = FromWhich[site - 1][cnt];
		    int nexpect = (from_which < 1) ? 0 : (from_which < 3) ? 2 : 4;
		    CHECK(pininfo.FailingPinsCount[*s1][ii] == nexpect);
		    BoolS1D failstat = PassStat;
		    StringS dlchar = PassChar;
		    if (from_which & 1) {
		    	failstat[(cnt & 0xF) * 2] = false;
		    	failstat[((cnt + 1) & 0xF) * 2] = false;
		    	dlchar[(cnt & 0xF) * 2] = ('a' + cnt);
		    	dlchar[((cnt + 1) & 0xF) * 2] = ('a' + cnt);
		    }
		    if (from_which & 2) {
		    	failstat[((cnt & 0xF) * 2) + 1] = false;
		    	failstat[(((cnt + 1) & 0xF) * 2) + 1] = false;
		    	dlchar[((cnt & 0xF) * 2) + 1] = ('a' + cnt);
		    	dlchar[(((cnt + 1) & 0xF) * 2) + 1] = ('a' + cnt);
		    }
		    CHECK(pininfo.PinStatus[*s1][ii] == failstat);
		    CHECK(pininfo.DatalogChar[*s1][ii] == dlchar);
                    StringS pfstring;
                    CHECK(pininfo.StuffPassFailString(pfstring, site, ii, '.', ('a' + cnt)) == true);
                    CHECK(dlchar == pfstring);
 // fprintf(stdout, "PassFail: %s == %s\n", (const char *)pfstring, (const char *)dlchar);
                    StringS compl_string;
                    CHECK(pininfo.StuffComplexString(compl_string, site, ii) == true);
                    CHECK(dlchar == compl_string);
//  fprintf(stdout, "Complex: %s == %s\n", (const char *)compl_string, (const char *)dlchar);
	    	}
	    }

		// ***************************************************************************** 
		// Verify incremental datalog off / on
	    psman -> Activate(Th3, "DlogCache", 20, false);		// should disable datalog
	    Cache1 -> Initialize();
	    CHECK(Cache1 -> Valid() == false);
            CHECK(Cache1 -> GetFailOverflow() == false);
	    Cache2 -> Initialize();
	    CHECK(Cache2 -> Valid() == false);
            CHECK(Cache2 -> GetFailOverflow() == false);
	    nrecs = DIGITAL.GetNumPatternInfoRecs();
	    CHECK(nrecs == 0);
	    patinfo = DIGITAL.GetPatternInfo();
	    CHECK(patinfo.NumRecords == 0);
	    pininfo = DIGITAL.GetPatternPinInfo();
	    CHECK(pininfo.NumRecords == patinfo.NumRecords);
            CHECK(patinfo.FailOverflow == false);
	}
    }
}

// ***************************************************************************** 
// As for 10/8/13 Setup3 has 3 domains and a single Data Ratio (1) for each domain.
// This is because the DataRatio support has not quite been finished but the
// Multiple domains have. The intent was for Setup3 to have two domains with the
// the first supporting 40MHz (1) / 80MHz (2) and the second supporting 50MHz (1).
// You should retool Setup3 and this routine to work correctly as part of the
// DataRatio integration.

static UTL::StringS FilterDlogString(const UTL::StringS &ref, char PassChar, char FailChar)
{
    UTL::StringS str(ref);
    int num = ref.Length();
    for (int ii = 0; ii < num; ii++)
        str[ii] = (ref[ii] == '.') ? PassChar : FailChar;
    return str;
}

TEST(MTDDigitalDlogCache)
{
    UnitTestSetupObjects utso (Setup3);
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup3);
    CHECK(utso.Valid());
    if (utso.Valid()) {
	PatternSetup setup3(setup -> GetName());
	CHECK(setup3.Valid());
        PinML DataPins("DataPins");

    	UTL_BurstManager *bman = UTL_BurstManager::instance();
	UTL_PSBurstManager *psman = bman -> GetActivePatSetup();
	CHECK(psman != NULL);
	if (psman != NULL) {
            UTLDigitalSetupSupport dig3(setup3.GetIdentifier());
            CHECK(dig3.Valid()); 
	    Pattern p3(Pat3);
	    CHECK(p3.Valid());
	    Pattern p4(Pat4);
	    CHECK(p4.Valid());
	    PatternBurst b3(DS3Th3);
	    CHECK(b3.Valid());
	    UTLPatternSupport up3(p3.GetIdentifier());
            CHECK(up3.Valid());
            std::vector<UTLDigitalSlice> slices;
            for (UTLDigitalSliceIter sli = up3.GetDigitalSliceIter(); !sli.End(); ++sli)
                slices.push_back(*sli);
            CHECK(slices.size() == 3);
            int ci;
            std::vector<int *> pins(slices.size(), NULL);
            for (ci = 0; ci < slices.size(); ci++) {
                EV_Pgid pgid(UTL_GetPgidFromPinML(dig3.GetPins(slices[ci])));
                int npins = 0;
                pins[ci] = pgid.GetPinList(npins);
            }
            std::vector<UTLDigitalDlogSliceCache *> caches(slices.size(), NULL);
	    UTLDigitalDlogCache *dlman = UTLDigitalDlogCache::instance();
            for (ci = 0; ci < slices.size(); ci++) {
	        caches[ci] = dlman -> GetDriverCache(124, slices[ci]);		// 124 is an arbitrary hw_type number 
	        CHECK(caches[ci] != NULL);
	    }

		// ***************************************************************************** 
		// Verify Datalog off operation
	    psman -> Activate(Th3, "DlogCache", 20, false);		// should disable datalog
            for (ci = 0; ci < slices.size(); ci++) {
	        caches[ci] -> Initialize();
	        CHECK(caches[ci] -> Valid() == false);
                CHECK(caches[ci] -> GetFailOverflow() == false);
            }

		// ***************************************************************************** 
		// Verify PatternBurst collection
	    psman -> Activate(Th3, "DlogCache", 20, true, 0, DIGITAL_COLLECT_ALL_PINS, 10);

            std::vector<UTL::PinML> Pins(slices.size(), UTL::UTL_VOID);
            for (ci = 0; ci < slices.size(); ci++) {
	        caches[ci] -> Initialize();
	        CHECK(caches[ci] -> GetPatternSetup().Valid());
	        CHECK(caches[ci] -> GetPatternSetup() == setup3);
    	        CHECK(caches[ci] -> GetPatternBurstString() == Th3);
	        CHECK(caches[ci] -> GetPatternBurst() == b3);
	        CHECK(caches[ci] -> GetMaxRecords() == 10);
	        CHECK(caches[ci] -> GetCollectMode() == DIGITAL_COLLECT_ALL_PINS);
	        Pins[ci] = caches[ci] -> GetPatternPins();
	        CHECK(Pins[ci] == dig3.GetPins(slices[ci]));
	        CHECK(Pins[ci].GetNumPins() == 16);			// Each domain has 16 pins in it
                if (ci == 1) {
                    caches[ci] -> SetFailOverflow(SITE_2);
                    CHECK(caches[ci] -> GetFailOverflow()[SITE_1] == false);
                    CHECK(caches[ci] -> GetFailOverflow()[SITE_2] == true);
                }
                else
                    CHECK(caches[ci] -> GetFailOverflow() == false);
            }

	    int cnt;
	    SiteIter s1;
            static int Offs[][3] = { { 1, 3, 3 }, { 4, 7, 6 }, { 5, 9, 7 }, { 7, 10, 10 } };	// A fixed set of failures across 2 frames
            static int SiteOffs[] = { 60, 120, 75 };                            		// 2 frames per site for each set of failures, first in p4, second in both p4 and p3
            static int P3Size[] = { 100, 200, 125 };
            static int P4Size[] = { 68, 136, 85 };						// Where p4 ends and p3 starts in cycle counts
            static int P4SrcOff[][3] = { { 27, 108, 257 }, { 54, 113, 73 }, { 63, 127, 79 }, { 27, 140, 346 } };
            static int Expect[][3] = { { 1, 1, 1 }, { 2, 3, 2 }, { 2, 4, 3 }, { 4, 7, 4 }, { 5, 9, 6 }, { 5, 10, 6 }, { 5, 10, 7 }, { 7, 13, 8 }, { 8, 15, 10 } };
            static int ScanIn[][3] = { { 1, 2, 2 }, { 4, 4, 5 }, { 5, 5, 5 }, { 7, 5, 8 } };
            static int ScanReg[] = { 1, 2, 2, 4, 5, 5, 5, 7, 8 };
            static const char *DFails[] = { "TFF", "FTF", "FFT", "TTF", "TTT", "TTT", "TTT", "TFF", "FFT" };
//	|-F-------|---------|---------|-F-------|-F-------|---------|-F-------|---------| Next two frames, site 2 fails
// 40MHz| 1       | 2       | 3       | 4       | 5       | 6       | 7       | 8       |
//	|----|----| F  |----|----|----|-F--|----|-F--|-F--|----|----|----|----|----|----|
// 80MHz| 1  | 2  | 3  | 4  | 5  | 6  | 7  | 8  | 9  | 10 | 11 | 12 | 13 | 14 | 15 | 16 |
//	|---------|-----|-F-----|-------|-------|-F-----|-F-----|-------|-------|-F-----|
// 50MHz| 1     | 2     | 3     | 4     | 5     | 6     | 7     | 8     | 9     | 10    |
//	|---------------------------------------|---------------------------------------|
//      ^         ^     ^             ^         ^    ^  ^           ^           ^
//      |         |     |             |         |    |  |           |           |
//      F1        F2    F3            F4        F5   F6 F7          F8          F9
            for (ci = 0; ci < 3; ci++) {							// for each cache index
	        for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
		    SITE site = s1.GetValue();
	            for (int ii = 0; ii < sizeof(Offs)/sizeof(Offs[0]); ii++) {
	    	        UTLDigitalDlogSiteCache *SRec = caches[ci] -> GetSiteRecord(site, ii);
		        CHECK(SRec != NULL);
		        if (SRec != NULL) {
		    	    CHECK(SRec -> Valid() == false);
		    	    CHECK(SRec -> GetPins() == Pins[ci]);
		    	    CHECK(SRec -> GetSite() == site);
		    	    CHECK(SRec -> GetRecNum() == ii);
                            int cnt = (SiteOffs[ci] * (site - 1)) + Offs[ii][ci];
			    int vec = (cnt <= P4Size[ci]) ? cnt - 1 : (cnt - P4Size[ci]) - 1;
                            Pattern pat = (cnt <= P4Size[ci]) ? p4 : p3;
                            int scan_reg = (SiteOffs[0] * (site - 1)) + ScanIn[ii][ci];
                            CHECK(pat.Valid());
// fprintf(stdout, "Site %d, count %2d, pat %s, vec %2d, scan_reg %d\n", site, cnt, (const char *)pat.GetName(), vec, scan_reg);
		    	    SRec -> SetPatternInfo(false, cnt, pat, vec, 1);
		    	    SRec -> SetScanInfo(scan_reg, scan_reg * 10);
		    	    SRec -> SetPinStatus(pins[ci][(cnt & 0xF)], false, 'a' + (cnt & 0xF));
		    	    SRec -> SetPinFail(pins[ci][((cnt + 1) & 0xF)], 'a' + ((cnt + 1) & 0xF));
                        }
		    }
	    	}
 	    }
							// test DIGITAL.GetNumPatternInfoRecs()
	    IntM nrecs = DIGITAL.GetNumPatternInfoRecs();
 // fprintf(stdout, "nrecs = %s\n", (const char *)nrecs.GetText());
	    CHECK(nrecs[SITE_1] == 9);
	    CHECK(nrecs[SITE_2] == 7);		// should have terminated early due to fail overflow

							// test DIGITAL.GetPatternInfo()
	    DigitalPatternInfoStruct patinfo = DIGITAL.GetPatternInfo();
	    CHECK(patinfo.Burst == b3);
	    CHECK(patinfo.BurstName == Th3);
	    CHECK(patinfo.Setup == setup3);
	    for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
	    	TM_RESULT rstat = TM_FAIL;
	    	CHECK(patinfo.Result[*s1] == rstat);
 	    }
	    CHECK(patinfo.Mode == DIGITAL_COLLECT_ALL_PINS);
	    CHECK(patinfo.NumRecords == nrecs);
            CHECK(patinfo.DomainName.GetSize() == 3);
            CHECK(patinfo.DomainName[0] == "D40M");
            CHECK(patinfo.DomainName[1] == "D80M");
            CHECK(patinfo.DomainName[2] == "D50M");
            CHECK(patinfo.DataRatio.GetSize() == 3);
            CHECK(patinfo.DataRatio[0] == 1);
            CHECK(patinfo.DataRatio[1] == 1);
            CHECK(patinfo.DataRatio[2] == 1);

							// and test DIGITAL.GetPatternPinInfo()
	    UTL::PinML Pins1 = dig3.GetPins();
	    DigitalPatternPinStruct pininfo = DIGITAL.GetPatternPinInfo();
	    CHECK(pininfo.Pins == Pins1);
	    CHECK(pininfo.NumRecords == patinfo.NumRecords);
            CHECK(patinfo.FailOverflow[SITE_1] == false);
            CHECK(patinfo.FailOverflow[SITE_2] == true);

	    BoolS1D PassStat(Pins1.GetNumPins(), true);
	    StringS PassChar = "................................................";
	    for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
	    	for (int ii = 0; ii < nrecs[site]; ii++) {
		    int cnt = Expect[ii][0] + (SiteOffs[0] * (site - 1));
		    int vec = (cnt <= P4Size[0]) ? cnt - 1 : (cnt - P4Size[0]) - 1;
                    int scan_reg = (SiteOffs[0] * (site - 1)) + ScanReg[ii];
                    int sline = vec + ((vec > P4SrcOff[1][0]) ? ((vec > P4SrcOff[2][0]) ? P4SrcOff[0][0] + 2 : P4SrcOff[0][0] + 1) : P4SrcOff[0][0]);
		    CHECK(patinfo.Count[*s1][ii] == cnt);		// First domain is reference slice
		    CHECK(patinfo.PatternObject[*s1][ii] == (cnt <= P4Size[0] ? p4 : p3));
		    CHECK(patinfo.VecOffset[*s1][ii] == vec);
		    CHECK(patinfo.SourceFile[*s1][ii] == (cnt <= P4Size[0] ? PatFile4 : PatFile3));
		    CHECK(patinfo.SourceLine[*s1][ii] == sline);
		    CHECK(patinfo.ScanRegister[*s1][ii] == scan_reg);
		    CHECK(patinfo.ScanBit[*s1][ii] == (scan_reg * 10));
		    BoolS1D failstat = PassStat;
		    StringS dlchar = PassChar;
		    int expect_fails = 0;
		    for (ci = 0; ci < slices.size(); ci++) {
                        if (DFails[ii][ci] == 'T') {
                            expect_fails += 2;
                            int dcount = Expect[ii][ci] + (SiteOffs[ci] * (site - 1));
                            failstat[(ci * 16) + (dcount & 0xF)] = false;                
                            failstat[(ci * 16) + ((dcount + 1) & 0xF)] = false;                
    			    dlchar[(ci * 16) + (dcount & 0xF)] = ('a' + (dcount & 0xF));
    			    dlchar[(ci * 16) + ((dcount + 1) & 0xF)] = ('a' + ((dcount + 1) & 0xF));
                        } 
                    }
                    PinML HeaderPins;
                    CHECK(pininfo.StuffHeaderPins(*s1, ii, HeaderPins) == true);
                    CHECK(HeaderPins.GetNumPins() == 48);		// 3 times 16 pins
                    CHECK(HeaderPins == DataPins);
                    PinML RefPins = "Lbus";
                    int pi, num_ref_pins = RefPins.GetNumPins();
                    CHECK(num_ref_pins == 16);
                    for (pi = 0; pi < num_ref_pins; pi++)
                        CHECK(HeaderPins[pi] == RefPins[pi]);
                    RefPins = "Mbus";
                    num_ref_pins = RefPins.GetNumPins();
                    CHECK(num_ref_pins == 16);
                    for (pi = 0; pi < num_ref_pins; pi++)
                        CHECK(HeaderPins[pi + 16] == RefPins[pi]);
                    RefPins = "Hbus";
                    num_ref_pins = RefPins.GetNumPins();
                    CHECK(num_ref_pins == 16);
                    for (pi = 0; pi < num_ref_pins; pi++)
                        CHECK(HeaderPins[pi + 32] == RefPins[pi]);
		    CHECK(pininfo.FailingPinsCount[*s1][ii] == expect_fails);
		    CHECK(pininfo.PinStatus[*s1][ii] == failstat);
		    CHECK(pininfo.DatalogChar[*s1][ii] == dlchar);
                    StringS pfstring, pfcompare;
                    pfcompare = FilterDlogString(dlchar, '.', 'F');
                    CHECK(pininfo.StuffPassFailString(pfstring, site, ii, '.', 'F') == true);
                    CHECK(pfcompare == pfstring);
// fprintf(stdout, "PassFail: %s == %s\n", (const char *)pfstring, (const char *)pfcompare);
                    StringS compl_string;
                    CHECK(pininfo.StuffComplexString(compl_string, site, ii) == true);
                    CHECK(dlchar == compl_string);
// fprintf(stdout, "Complex: %s == %s\n", (const char *)compl_string, (const char *)dlchar);
                    for (ci = 0; ci < slices.size(); ci++) {
		        cnt = Expect[ii][ci] + (SiteOffs[ci] * (site - 1));
		        vec = (cnt <= P4Size[ci]) ? cnt - 1 : (cnt - P4Size[ci]) - 1;
                        sline = vec + ((vec > P4SrcOff[1][ci]) ? ((vec > P4SrcOff[2][ci]) ? P4SrcOff[0][ci] + 2 : P4SrcOff[0][ci] + 1) : P4SrcOff[0][ci]);
                        if (cnt > P4Size[ci])
                            sline = vec + P4SrcOff[3][ci];		// Offset into p3
                        CHECK(patinfo.MTDCount[ii][site][ci] == cnt);
                        CHECK(patinfo.MTDVecOffset[ii][site][ci] == vec);
                        CHECK(patinfo.MTDSourceLine[ii][site][ci] == sline);
// fprintf(stdout, "site %d, fail %d, si %d: Expect %d, %d, %d: Got %d, %d, %d\n", site, ii, ci, cnt, vec, sline, patinfo.MTDCount[ii][site][ci], patinfo.MTDVecOffset[ii][site][ci], patinfo.MTDSourceLine[ii][site][ci]);
                    }
// fprintf(stdout, "\nSite %d, fail %d: cnt %d, vec %d, source_line %d, scan_reg %d\n", site, ii, cnt, vec, sline, scan_reg);
// fprintf(stdout, "    patinfo.Count = %d\n", patinfo.Count[*s1][ii]);
// fprintf(stdout, "    patinfo.PatternObject = %s\n", (const char *)patinfo.PatternObject[*s1][ii].GetName());
// fprintf(stdout, "    patinfo.Vec = %d\n", patinfo.VecOffset[*s1][ii]);
// fprintf(stdout, "    patinfo.SourceFile = %s\n", (const char *)patinfo.SourceFile[*s1][ii]);
// fprintf(stdout, "    patinfo.SourceLine = %d\n", patinfo.SourceLine[*s1][ii]);
// fprintf(stdout, "    patinfo.ScanRegister = %d\n", patinfo.ScanRegister[*s1][ii]);
// fprintf(stdout, "    patinfo.ScanBit = %d\n", patinfo.ScanBit[*s1][ii]);
// fprintf(stdout, "    pininfo.FailingPinsCount[*s1][ii] = %d\n", pininfo.FailingPinsCount[*s1][ii]);
// fprintf(stdout, "    pininfo.DatalogChar[*s1][ii] = %s\n", (const char *)pininfo.DatalogChar[*s1][ii]);
// fprintf(stdout, "                                   %s\n", (const char *)dlchar);
	    	}
	    }
	    psman -> Activate(Th3, "DlogCache", 20, true, 0, DIGITAL_COLLECT_ALL_PINS, 10);
            for (ci = 0; ci < slices.size(); ci++) {
	        caches[ci] -> Initialize();
                if (ci == 0) {
                    caches[ci] -> SetFailOverflow(SITE_1);
                    caches[ci] -> SetFailOverflow(SITE_2);
                }
            }
            static int vecs_per_frame[] = { 4, 8, 5 };
            for (ci = 0; ci < slices.size(); ci++) {							// for each cache index
	        for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
		    SITE site = s1.GetValue();
	    	    UTLDigitalDlogSiteCache *SRec = caches[ci] -> GetSiteRecord(site, 0);
		    CHECK(SRec != NULL);
		    if (SRec != NULL) {
                        int cnt = (site == SITE_1) ? 100 * vecs_per_frame[ci] : 0;
// fprintf(stdout, "Site %d, count %2d, pat %s, vec %2d, scan_reg %d\n", site, cnt, (const char *)pat.GetName(), vec, scan_reg);
		    	SRec -> SetPatternInfo(true, cnt, UTL::Pattern(), 0, 1);
		    }
	    	}
 	    }
	    nrecs = DIGITAL.GetNumPatternInfoRecs();
	    CHECK(nrecs == 1);

	    patinfo = DIGITAL.GetPatternInfo();
            CHECK(patinfo.FailOverflow == true);
	    for (s1 = LoadedSites.Begin(); !s1.End(); ++s1)
	    	CHECK(patinfo.Result[*s1] == TM_PASS);
	    CHECK(patinfo.Mode == DIGITAL_COLLECT_ALL_PINS);
	    CHECK(patinfo.NumRecords == nrecs);
            CHECK(patinfo.DomainName.GetSize() == 3);
            CHECK(patinfo.DataRatio.GetSize() == 3);
            CHECK(patinfo.MTDCount.GetSize() == 1);
            CHECK(patinfo.MTDVecOffset.GetSize() == 1);
            CHECK(patinfo.MTDSourceLine.GetSize() == 1);
            static int src_line_vals[] = { 128, 341, 502 };
	    for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
                SITE site = s1.GetValue();
                cnt = (site == SITE_1) ? 100 * vecs_per_frame[0] : 42 * vecs_per_frame[0];
                CHECK(patinfo.Count[0][site] == cnt);
                CHECK(patinfo.VecOffset[0][site] == (P3Size[0] - 1));
                CHECK(patinfo.PatternObject[0][site] == p3);
                CHECK(patinfo.SourceFile[0][site] == PatFile3);
                CHECK(patinfo.SourceLine[0][site] == src_line_vals[0]);
                for (ci = 0; ci < slices.size(); ci++) {
                    cnt = (site == SITE_1) ? 100 * vecs_per_frame[ci] : 42 * vecs_per_frame[ci];
                    int vec = P3Size[ci] - 1;
                    CHECK(patinfo.MTDCount[0][site][ci] == cnt);
                    CHECK(patinfo.MTDVecOffset[0][site][ci] == vec);
                    CHECK(patinfo.MTDSourceLine[0][site][ci] == src_line_vals[ci]);
// fprintf(stdout, "SITE%d, slice %d, MTDCount %d, MTDVecOffset %d, MTDSourceLine %d\n", site, ci, (unsigned int)patinfo.MTDCount[0][site][ci], (unsigned int)patinfo.MTDVecOffset[0][site][ci], (unsigned int)patinfo.MTDSourceLine[0][site][ci]);
                }
            }
	}
    }
}

// *****************************************************************************

TEST(MTDMixedDigitalDlogCache)
{
    UnitTestSetupObjects utso (Setup3);
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup3);
    CHECK(utso.Valid());
    if (utso.Valid()) {
	PatternSetup setup3(setup -> GetName());
	CHECK(setup3.Valid());
        PinML DataPins("DataPins");

    	UTL_BurstManager *bman = UTL_BurstManager::instance();
	UTL_PSBurstManager *psman = bman -> GetActivePatSetup();
	CHECK(psman != NULL);
	if (psman != NULL) {
            UTLDigitalSetupSupport dig3(setup3.GetIdentifier());
            CHECK(dig3.Valid()); 
	    Pattern p3(Pat3);
	    CHECK(p3.Valid());
	    Pattern p4(Pat4);
	    CHECK(p4.Valid());
	    PatternBurst b3(DS3Th3);
	    CHECK(b3.Valid());
	    UTLPatternSupport up3(p3.GetIdentifier());
            CHECK(up3.Valid());
            std::vector<UTLDigitalSlice> slices;
            for (UTLDigitalSliceIter sli = up3.GetDigitalSliceIter(); !sli.End(); ++sli)
                slices.push_back(*sli);
            CHECK(slices.size() == 3);
            int ci;
            std::vector<int *> pins(slices.size(), NULL);
            for (ci = 0; ci < slices.size(); ci++) {
                EV_Pgid pgid(UTL_GetPgidFromPinML(dig3.GetPins(slices[ci])));
                int npins = 0;
                pins[ci] = pgid.GetPinList(npins);
            }
            std::vector<UTLDigitalDlogSliceCache *> caches(slices.size(), NULL);
            std::vector<UTLDigitalDlogSliceCache *> caches2(slices.size(), NULL);
	    UTLDigitalDlogCache *dlman = UTLDigitalDlogCache::instance();
            for (ci = 0; ci < slices.size(); ci++) {
	        caches[ci] = dlman -> GetDriverCache(125, slices[ci]);		// 125 is an arbitrary hw_type number 
	        CHECK(caches[ci] != NULL);
	        caches2[ci] = dlman -> GetDriverCache(126, slices[ci]);		// 126 is an arbitrary hw_type number 
	        CHECK(caches2[ci] != NULL);
	    }

		// ***************************************************************************** 
		// Verify Datalog off operation
	    psman -> Activate(Th3, "DlogCache", 20, false);		// should disable datalog
            for (ci = 0; ci < slices.size(); ci++) {
	        caches[ci] -> Initialize();
	        CHECK(caches[ci] -> Valid() == false);
                CHECK(caches[ci] -> GetFailOverflow() == false);
	        caches2[ci] -> Initialize();
	        CHECK(caches2[ci] -> Valid() == false);
                CHECK(caches2[ci] -> GetFailOverflow() == false);
            }

		// ***************************************************************************** 
		// Verify PatternBurst collection
	    psman -> Activate(Th3, "DlogCache", 20, true, 0, DIGITAL_COLLECT_ALL_PINS, 10);

            std::vector<UTL::PinML> Pins(slices.size(), UTL::UTL_VOID);
            for (ci = 0; ci < slices.size(); ci++) {
	        caches[ci] -> Initialize();
	        CHECK(caches[ci] -> GetPatternSetup().Valid());
	        CHECK(caches[ci] -> GetPatternSetup() == setup3);
    	        CHECK(caches[ci] -> GetPatternBurstString() == Th3);
	        CHECK(caches[ci] -> GetPatternBurst() == b3);
	        CHECK(caches[ci] -> GetMaxRecords() == 10);
	        CHECK(caches[ci] -> GetCollectMode() == DIGITAL_COLLECT_ALL_PINS);
	        Pins[ci] = caches[ci] -> GetPatternPins();
	        CHECK(Pins[ci] == dig3.GetPins(slices[ci]));
	        CHECK(Pins[ci].GetNumPins() == 16);			// Each domain has 16 pins in it
                if (ci == 1) {
                    caches[ci] -> SetFailOverflow(SITE_2);
                    CHECK(caches[ci] -> GetFailOverflow()[SITE_1] == false);
                    CHECK(caches[ci] -> GetFailOverflow()[SITE_2] == true);
                }
                else
                    CHECK(caches[ci] -> GetFailOverflow() == false);
	        caches2[ci] -> Initialize();
	        CHECK(caches2[ci] -> GetPatternSetup().Valid());
	        CHECK(caches2[ci] -> GetPatternSetup() == setup3);
    	        CHECK(caches2[ci] -> GetPatternBurstString() == Th3);
	        CHECK(caches2[ci] -> GetPatternBurst() == b3);
	        CHECK(caches2[ci] -> GetMaxRecords() == 10);
	        CHECK(caches2[ci] -> GetCollectMode() == DIGITAL_COLLECT_ALL_PINS);
	        CHECK(caches2[ci] -> GetPatternPins() == dig3.GetPins(slices[ci]));
                CHECK(caches2[ci] -> GetFailOverflow() == false);
            }

	    int cnt;
	    SiteIter s1;
            static int Offs[][3] = { { 1, 3, 3 }, { 4, 7, 6 }, { 5, 9, 7 }, { 7, 10, 10 } };	// A fixed set of failures across 2 frames
            static int SiteOffs[] = { 60, 120, 75 };                            		// 2 frames per site for each set of failures, first in p4, second in both p4 and p3
            static int P3Size[] = { 100, 200, 125 };
            static int P4Size[] = { 68, 136, 85 };						// Where p4 ends and p3 starts in cycle counts
            static int P4SrcOff[][3] = { { 27, 108, 257 }, { 54, 113, 73 }, { 63, 127, 79 }, { 27, 140, 346 } };
            static int Expect[][3] = { { 1, 1, 1 }, { 2, 3, 2 }, { 2, 4, 3 }, { 4, 7, 4 }, { 5, 9, 6 }, { 5, 10, 6 }, { 5, 10, 7 }, { 7, 13, 8 }, { 8, 15, 10 } };
            static int ScanIn[][3] = { { 1, 2, 2 }, { 4, 4, 5 }, { 5, 5, 5 }, { 7, 5, 8 } };
            static int ScanReg[] = { 1, 2, 2, 4, 5, 5, 5, 7, 8 };
            static const char *DFails[] = { "TFF", "FTF", "FFT", "TTF", "TTT", "TTT", "TTT", "TFF", "FFT" };
//	|-F-------|---------|---------|-F-------|-F-------|---------|-F-------|---------| Next two frames, site 2 fails
// 40MHz| 1       | 2       | 3       | 4       | 5       | 6       | 7       | 8       |
//	|----|----| F  |----|----|----|-F--|----|-F--|-F--|----|----|----|----|----|----|
// 80MHz| 1  | 2  | 3  | 4  | 5  | 6  | 7  | 8  | 9  | 10 | 11 | 12 | 13 | 14 | 15 | 16 |
//	|---------|-----|-F-----|-------|-------|-F-----|-F-----|-------|-------|-F-----|
// 50MHz| 1     | 2     | 3     | 4     | 5     | 6     | 7     | 8     | 9     | 10    |
//	|---------------------------------------|---------------------------------------|
//      ^         ^     ^             ^         ^    ^  ^           ^           ^
//      |         |     |             |         |    |  |           |           |
//      F1        F2    F3            F4        F5   F6 F7          F8          F9
            for (ci = 0; ci < 3; ci++) {							// for each cache index
	        for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
		    SITE site = s1.GetValue();
	            for (int ii = 0; ii < sizeof(Offs)/sizeof(Offs[0]); ii++) {
	    	        UTLDigitalDlogSiteCache *SRec = caches[ci] -> GetSiteRecord(site, ii);
		        CHECK(SRec != NULL);
		        if (SRec != NULL) {
		    	    CHECK(SRec -> Valid() == false);
		    	    CHECK(SRec -> GetPins() == Pins[ci]);
		    	    CHECK(SRec -> GetSite() == site);
		    	    CHECK(SRec -> GetRecNum() == ii);
                            int cnt = (SiteOffs[ci] * (site - 1)) + Offs[ii][ci];
			    int vec = (cnt <= P4Size[ci]) ? cnt - 1 : (cnt - P4Size[ci]) - 1;
                            Pattern pat = (cnt <= P4Size[ci]) ? p4 : p3;
                            int scan_reg = (SiteOffs[0] * (site - 1)) + ScanIn[ii][ci];
                            CHECK(pat.Valid());
// fprintf(stdout, "Site %d, count %2d, pat %s, vec %2d, scan_reg %d\n", site, cnt, (const char *)pat.GetName(), vec, scan_reg);
		    	    SRec -> SetPatternInfo(false, cnt, pat, vec, 1);
		    	    SRec -> SetScanInfo(scan_reg, scan_reg * 10);
		    	    SRec -> SetPinStatus(pins[ci][(cnt & 0xF)], false, 'a' + (cnt & 0xF));
		    	    SRec -> SetPinFail(pins[ci][((cnt + 1) & 0xF)], 'a' + ((cnt + 1) & 0xF));
                        }
	    	        UTLDigitalDlogSiteCache *SRec2 = caches2[ci] -> GetSiteRecord(site, ii);
		        if (SRec2 != NULL) {
		    	    CHECK(SRec2 -> Valid() == false);
		    	    CHECK(SRec2 -> GetPins() == Pins[ci]);
		    	    CHECK(SRec2 -> GetSite() == site);
		    	    CHECK(SRec2 -> GetRecNum() == ii);
                            int cnt = (SiteOffs[ci] * (site - 1)) + Offs[ii][ci];
			    int vec = (cnt <= P4Size[ci]) ? cnt - 1 : (cnt - P4Size[ci]) - 1;
                            Pattern pat = (cnt <= P4Size[ci]) ? p4 : p3;
                            int scan_reg = (SiteOffs[0] * (site - 1)) + ScanIn[ii][ci];
                            CHECK(pat.Valid());
// fprintf(stdout, "Site %d, count %2d, pat %s, vec %2d, scan_reg %d\n", site, cnt, (const char *)pat.GetName(), vec, scan_reg);
		    	    SRec2 -> SetPatternInfo(false, cnt, pat, vec, 1);
		    	    SRec2 -> SetScanInfo(scan_reg, scan_reg * 10);
		    	    SRec2 -> SetPinStatus(pins[ci][((cnt + 2) & 0xF)], false, 'a' + (cnt & 0xF));
		    	    SRec2 -> SetPinFail(pins[ci][((cnt + 3) & 0xF)], 'a' + ((cnt + 1) & 0xF));
                        }
		    }
	    	}
 	    }
							// test DIGITAL.GetNumPatternInfoRecs()
	    IntM nrecs = DIGITAL.GetNumPatternInfoRecs();
 // fprintf(stdout, "nrecs = %s\n", (const char *)nrecs.GetText());
	    CHECK(nrecs[SITE_1] == 9);
	    CHECK(nrecs[SITE_2] == 7);		// should have terminated early due to fail overflow

							// test DIGITAL.GetPatternInfo()
	    DigitalPatternInfoStruct patinfo = DIGITAL.GetPatternInfo();
	    CHECK(patinfo.Burst == b3);
	    CHECK(patinfo.BurstName == Th3);
	    CHECK(patinfo.Setup == setup3);
	    for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
	    	TM_RESULT rstat = TM_FAIL;
	    	CHECK(patinfo.Result[*s1] == rstat);
 	    }
	    CHECK(patinfo.Mode == DIGITAL_COLLECT_ALL_PINS);
	    CHECK(patinfo.NumRecords == nrecs);
            CHECK(patinfo.DomainName.GetSize() == 3);
            CHECK(patinfo.DomainName[0] == "D40M");
            CHECK(patinfo.DomainName[1] == "D80M");
            CHECK(patinfo.DomainName[2] == "D50M");
            CHECK(patinfo.DataRatio.GetSize() == 3);
            CHECK(patinfo.DataRatio[0] == 1);
            CHECK(patinfo.DataRatio[1] == 1);
            CHECK(patinfo.DataRatio[2] == 1);

							// and test DIGITAL.GetPatternPinInfo()
	    UTL::PinML Pins1 = dig3.GetPins();
	    DigitalPatternPinStruct pininfo = DIGITAL.GetPatternPinInfo();
	    CHECK(pininfo.Pins == Pins1);
	    CHECK(pininfo.NumRecords == patinfo.NumRecords);
            CHECK(patinfo.FailOverflow[SITE_1] == false);
            CHECK(patinfo.FailOverflow[SITE_2] == true);

	    BoolS1D PassStat(Pins1.GetNumPins(), true);
	    StringS PassChar = "................................................";
	    for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
	    	for (int ii = 0; ii < nrecs[site]; ii++) {
		    int cnt = Expect[ii][0] + (SiteOffs[0] * (site - 1));
		    int vec = (cnt <= P4Size[0]) ? cnt - 1 : (cnt - P4Size[0]) - 1;
                    int scan_reg = (SiteOffs[0] * (site - 1)) + ScanReg[ii];
                    int sline = vec + ((vec > P4SrcOff[1][0]) ? ((vec > P4SrcOff[2][0]) ? P4SrcOff[0][0] + 2 : P4SrcOff[0][0] + 1) : P4SrcOff[0][0]);
		    CHECK(patinfo.Count[*s1][ii] == cnt);		// First domain is reference slice
		    CHECK(patinfo.PatternObject[*s1][ii] == (cnt <= P4Size[0] ? p4 : p3));
		    CHECK(patinfo.VecOffset[*s1][ii] == vec);
		    CHECK(patinfo.SourceFile[*s1][ii] == (cnt <= P4Size[0] ? PatFile4 : PatFile3));
		    CHECK(patinfo.SourceLine[*s1][ii] == sline);
		    CHECK(patinfo.ScanRegister[*s1][ii] == scan_reg);
		    CHECK(patinfo.ScanBit[*s1][ii] == (scan_reg * 10));
		    BoolS1D failstat = PassStat;
		    StringS dlchar = PassChar;
		    int expect_fails = 0;
		    for (ci = 0; ci < slices.size(); ci++) {
                        if (DFails[ii][ci] == 'T') {
                            expect_fails += 4;
                            int dcount = Expect[ii][ci] + (SiteOffs[ci] * (site - 1));
                            failstat[(ci * 16) + (dcount & 0xF)] = false;                
                            failstat[(ci * 16) + ((dcount + 1) & 0xF)] = false;                
                            failstat[(ci * 16) + ((dcount + 2) & 0xF)] = false;                
                            failstat[(ci * 16) + ((dcount + 3) & 0xF)] = false;                
    			    dlchar[(ci * 16) + (dcount & 0xF)] = ('a' + (dcount & 0xF));
    			    dlchar[(ci * 16) + ((dcount + 1) & 0xF)] = ('a' + ((dcount + 1) & 0xF));
    			    dlchar[(ci * 16) + ((dcount + 2) & 0xF)] = ('a' + (dcount & 0xF));
    			    dlchar[(ci * 16) + ((dcount + 3) & 0xF)] = ('a' + ((dcount + 1) & 0xF));
                        } 
                    }
                    PinML HeaderPins;
                    CHECK(pininfo.StuffHeaderPins(*s1, ii, HeaderPins) == true);
                    CHECK(HeaderPins.GetNumPins() == 48);		// 3 times 16 pins
                    CHECK(HeaderPins == DataPins);
                    PinML RefPins = "Lbus";
                    int pi, num_ref_pins = RefPins.GetNumPins();
                    CHECK(num_ref_pins == 16);
                    for (pi = 0; pi < num_ref_pins; pi++)
                        CHECK(HeaderPins[pi] == RefPins[pi]);
                    RefPins = "Mbus";
                    num_ref_pins = RefPins.GetNumPins();
                    CHECK(num_ref_pins == 16);
                    for (pi = 0; pi < num_ref_pins; pi++)
                        CHECK(HeaderPins[pi + 16] == RefPins[pi]);
                    RefPins = "Hbus";
                    num_ref_pins = RefPins.GetNumPins();
                    CHECK(num_ref_pins == 16);
                    for (pi = 0; pi < num_ref_pins; pi++)
                        CHECK(HeaderPins[pi + 32] == RefPins[pi]);
		    CHECK(pininfo.FailingPinsCount[*s1][ii] == expect_fails);
		    CHECK(pininfo.PinStatus[*s1][ii] == failstat);
		    CHECK(pininfo.DatalogChar[*s1][ii] == dlchar);
                    StringS pfstring, pfcompare;
                    pfcompare = FilterDlogString(dlchar, '.', 'F');
                    CHECK(pininfo.StuffPassFailString(pfstring, site, ii, '.', 'F') == true);
                    CHECK(pfcompare == pfstring);
// fprintf(stdout, "PassFail: %s == %s\n", (const char *)pfstring, (const char *)pfcompare);
                    StringS compl_string;
                    CHECK(pininfo.StuffComplexString(compl_string, site, ii) == true);
                    CHECK(dlchar == compl_string);
// fprintf(stdout, "Complex: %s == %s\n", (const char *)compl_string, (const char *)dlchar);
                    for (ci = 0; ci < slices.size(); ci++) {
		        cnt = Expect[ii][ci] + (SiteOffs[ci] * (site - 1));
		        vec = (cnt <= P4Size[ci]) ? cnt - 1 : (cnt - P4Size[ci]) - 1;
                        sline = vec + ((vec > P4SrcOff[1][ci]) ? ((vec > P4SrcOff[2][ci]) ? P4SrcOff[0][ci] + 2 : P4SrcOff[0][ci] + 1) : P4SrcOff[0][ci]);
                        if (cnt > P4Size[ci])
                            sline = vec + P4SrcOff[3][ci];		// Offset into p3
                        CHECK(patinfo.MTDCount[ii][site][ci] == cnt);
                        CHECK(patinfo.MTDVecOffset[ii][site][ci] == vec);
                        CHECK(patinfo.MTDSourceLine[ii][site][ci] == sline);
// fprintf(stdout, "site %d, fail %d, si %d: Expect %d, %d, %d: Got %d, %d, %d\n", site, ii, ci, cnt, vec, sline, patinfo.MTDCount[ii][site][ci], patinfo.MTDVecOffset[ii][site][ci], patinfo.MTDSourceLine[ii][site][ci]);
                    }
// fprintf(stdout, "\nSite %d, fail %d: cnt %d, vec %d, source_line %d, scan_reg %d\n", site, ii, cnt, vec, sline, scan_reg);
// fprintf(stdout, "    patinfo.Count = %d\n", patinfo.Count[*s1][ii]);
// fprintf(stdout, "    patinfo.PatternObject = %s\n", (const char *)patinfo.PatternObject[*s1][ii].GetName());
// fprintf(stdout, "    patinfo.Vec = %d\n", patinfo.VecOffset[*s1][ii]);
// fprintf(stdout, "    patinfo.SourceFile = %s\n", (const char *)patinfo.SourceFile[*s1][ii]);
// fprintf(stdout, "    patinfo.SourceLine = %d\n", patinfo.SourceLine[*s1][ii]);
// fprintf(stdout, "    patinfo.ScanRegister = %d\n", patinfo.ScanRegister[*s1][ii]);
// fprintf(stdout, "    patinfo.ScanBit = %d\n", patinfo.ScanBit[*s1][ii]);
// fprintf(stdout, "    pininfo.FailingPinsCount[*s1][ii] = %d\n", pininfo.FailingPinsCount[*s1][ii]);
// fprintf(stdout, "    pininfo.DatalogChar[*s1][ii] = %s\n", (const char *)pininfo.DatalogChar[*s1][ii]);
// fprintf(stdout, "                                   %s\n", (const char *)dlchar);
	    	}
	    }

	}
    }
}

// ***************************************************************************** 

TEST(MTDPinInfoService)
{
    UnitTestSetupObjects utso (Setup3);
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup3);
    CHECK(utso.Valid());
    if (utso.Valid()) {
	PatternSetup setup3(setup -> GetName());
	CHECK(setup3.Valid());
        PinML DataPins("DataPins");

    	UTL_BurstManager *bman = UTL_BurstManager::instance();
	UTL_PSBurstManager *psman = bman -> GetActivePatSetup();
	CHECK(psman != NULL);
	if (psman != NULL) {
            UTLDigitalSetupSupport dig3(setup3.GetIdentifier());
            CHECK(dig3.Valid()); 
	    Pattern p3(Pat3);
	    CHECK(p3.Valid());
	    Pattern p4(Pat4);
	    CHECK(p4.Valid());
	    Pattern p5(Pat5);
	    CHECK(p5.Valid());
	    UTLPatternSupport up3(p3.GetIdentifier());
            CHECK(up3.Valid());
            std::vector<UTLDigitalSlice> slices;
            for (UTLDigitalSliceIter sli = up3.GetDigitalSliceIter(); !sli.End(); ++sli)
                slices.push_back(*sli);
            CHECK(slices.size() == 3);
            int ci;
            std::vector<int *> pins(slices.size(), NULL);
            for (ci = 0; ci < slices.size(); ci++) {
                EV_Pgid pgid(UTL_GetPgidFromPinML(dig3.GetPins(slices[ci])));
                int npins = 0;
                pins[ci] = pgid.GetPinList(npins);
            }
            std::vector<UTLDigitalDlogSliceCache *> caches(slices.size(), NULL);
	    UTLDigitalDlogCache *dlman = UTLDigitalDlogCache::instance();
            for (ci = 0; ci < slices.size(); ci++) {
	        caches[ci] = dlman -> GetDriverCache(125, slices[ci]);		// 125 is an arbitrary hw_type number 
	        CHECK(caches[ci] != NULL);
	    }
	    psman -> Activate(Pat3, "DlogCache", 20, true, 0, DIGITAL_COLLECT_ALL_PINS, 10);

            std::vector<UTL::PinML> Pins(slices.size(), UTL::UTL_VOID);
            for (ci = 0; ci < slices.size(); ci++) {
	        caches[ci] -> Initialize();
	        Pins[ci] = caches[ci] -> GetPatternPins();
	        CHECK(Pins[ci] == dig3.GetPins(slices[ci]));
	        CHECK(Pins[ci].GetNumPins() == 16);			// Each domain has 16 pins in it
            }

	    int cnt;
	    SiteIter s1;
            static int Offs[][3] = { { 1, 3, 3 }, { 4, 7, 6 }, { 5, 9, 7 }, { 7, 10, 10 } };	// A fixed set of failures across 2 frames
            static int SiteOffs[] = { 40, 80, 50 };                            		// 2 frames per site for each set of failures, first in p4, second in both p4 and p3
            static int P3Size[] = { 100, 200, 125 };
            static int P4Size[] = { 68, 136, 85 };						// Where p4 ends and p3 starts in cycle counts
            static int P4SrcOff[][3] = { { 27, 108, 257 }, { 54, 113, 73 }, { 63, 127, 79 }, { 27, 140, 346 } };
            static int Expect[][3] = { { 1, 1, 1 }, { 2, 3, 2 }, { 2, 4, 3 }, { 4, 7, 4 }, { 5, 9, 6 }, { 5, 10, 6 }, { 5, 10, 7 }, { 7, 13, 8 }, { 8, 15, 10 } };
            static int ScanIn[][3] = { { 1, 2, 2 }, { 4, 4, 5 }, { 5, 5, 5 }, { 7, 5, 8 } };
            static int ScanReg[] = { 1, 2, 2, 4, 5, 5, 5, 7, 8 };
            static const char *DFails[] = { "TFF", "FTF", "FFT", "TTF", "TTT", "TTT", "TTT", "TFF", "FFT" };
//	|-F-------|---------|---------|-F-------|-F-------|---------|-F-------|---------| Next two frames, site 2 fails
// 40MHz| 1       | 2       | 3       | 4       | 5       | 6       | 7       | 8       |
//	|----|----| F  |----|----|----|-F--|----|-F--|-F--|----|----|----|----|----|----|
// 80MHz| 1  | 2  | 3  | 4  | 5  | 6  | 7  | 8  | 9  | 10 | 11 | 12 | 13 | 14 | 15 | 16 |
//	|---------|-----|-F-----|-------|-------|-F-----|-F-----|-------|-------|-F-----|
// 50MHz| 1     | 2     | 3     | 4     | 5     | 6     | 7     | 8     | 9     | 10    |
//	|---------------------------------------|---------------------------------------|
//      ^         ^     ^             ^         ^    ^  ^           ^           ^
//      |         |     |             |         |    |  |           |           |
//      F1        F2    F3            F4        F5   F6 F7          F8          F9
            for (ci = 0; ci < 3; ci++) {							// for each cache index
	        for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
		    SITE site = s1.GetValue();
	            for (int ii = 0; ii < sizeof(Offs)/sizeof(Offs[0]); ii++) {
	    	        UTLDigitalDlogSiteCache *SRec = caches[ci] -> GetSiteRecord(site, ii);
		        CHECK(SRec != NULL);
		        if (SRec != NULL) {
		    	    CHECK(SRec -> Valid() == false);
		    	    CHECK(SRec -> GetPins() == Pins[ci]);
		    	    CHECK(SRec -> GetSite() == site);
		    	    CHECK(SRec -> GetRecNum() == ii);
                            int cnt = (SiteOffs[ci] * (site - 1)) + Offs[ii][ci];
			    int vec = cnt - 1;
                            Pattern pat = p3;
                            CHECK(pat.Valid());
// fprintf(stdout, "Site %d, count %2d, pat %s, vec %2d, scan_reg %d\n", site, cnt, (const char *)pat.GetName(), vec, scan_reg);
		    	    SRec -> SetPatternInfo(false, cnt, pat, vec, 1);
		    	    SRec -> SetPinStatus(pins[ci][(cnt & 0xF)], false, 'a' + (cnt & 0xF));
		    	    SRec -> SetPinFail(pins[ci][((cnt + 1) & 0xF)], 'a' + ((cnt + 1) & 0xF));
                        }
		    }
	    	}
 	    }
							// test DIGITAL.GetNumPatternInfoRecs()
	    IntM nrecs = DIGITAL.GetNumPatternInfoRecs();
	    CHECK(nrecs[SITE_1] == 9);
	    CHECK(nrecs[SITE_2] == 9);

							// test DIGITAL.GetPatternInfo()
	    DigitalPatternInfoStruct patinfo = DIGITAL.GetPatternInfo();
	    CHECK(patinfo.BurstName == Pat3);
	    CHECK(patinfo.Setup == setup3);
	    for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
	    	TM_RESULT rstat = TM_FAIL;
	    	CHECK(patinfo.Result[*s1] == rstat);
 	    }
	    CHECK(patinfo.NumRecords == nrecs);

							// and test DIGITAL.GetPatternPinInfo()
	    UTL::PinML Pins1 = dig3.GetPins();
	    DigitalPatternPinStruct pininfo = DIGITAL.GetPatternPinInfo();
	    CHECK(pininfo.Pins == Pins1);

            static const char *P3Expect1[2][9] = {
                { "aBBaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
                  "aaaaaaaaaaaaaaaaaaaBBaaaaaaaaaaaaaaaaaaaaaaaaaaa",
                  "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaBBaaaaaaaaaaa",
                  "aaaaBBaaaaaaaaaaaaaaaaaBBaaaaaaaaaaaaaaaaaaaaaaa",
                  "aaaaaBBaaaaaaaaaaaaaaaaaaBBaaaaaaaaaaaBBaaaaaaaa",
                  "aaaaaBBaaaaaaaaaaaaaaaaaaaBBaaaaaaaaaaBBaaaaaaaa",
                  "aaaaaBBaaaaaaaaaaaaaaaaaaaBBaaaaaaaaaaaBBaaaaaaa",
                  "aaaaaaaBBaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
                  "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaBBaaaa" },
                { "aaaaaaaaaBBaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
                  "aaaaaaaaaaaaaaaaaaaBBaaaaaaaaaaaaaaaaaaaaaaaaaaa",
                  "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaBBaaaaaaaaa",
                  "aaaaaaaaaaaaBBaaaaaaaaaBBaaaaaaaaaaaaaaaaaaaaaaa",
                  "aaaaaaaaaaaaaBBaaaaaaaaaaBBaaaaaaaaaaaaaBBaaaaaa",
                  "aaaaaaaaaaaaaBBaaaaaaaaaaaBBaaaaaaaaaaaaBBaaaaaa",
                  "aaaaaaaaaaaaaBBaaaaaaaaaaaBBaaaaaaaaaaaaaBBaaaaa",
                  "BaaaaaaaaaaaaaaBaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
                  "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaBBaa" }
            };

            static const char *P3Expect2[2][9] = {
                { ".bc.............................................",
                  "...................de...........................",
                  "...................................de...........",
                  "....ef.................hi.......................",
                  ".....fg..................jk...........gh........",
                  ".....fg...................kl..........gh........",
                  ".....fg...................kl...........hi.......",
                  ".......hi.......................................",
                  "..........................................kl...." },
                { ".........jk.....................................",
                  "...................de...........................",
                  ".....................................fg.........",
                  "............mn.........hi.......................",
                  ".............no..........jk.............ij......",
                  ".............no...........kl............ij......",
                  ".............no...........kl.............jk.....",
                  "a..............p................................",
                  "............................................mn.." }
            };

	    for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
                int nfails = pininfo.NumRecords[*s1];
                for (int ii = 0; ii < nfails; ii++) {
                    PinML hdpins;
                    CHECK(pininfo.StuffHeaderPins(*s1, ii, hdpins) == true);
                    CHECK(hdpins.HasSameOrderAndPins(Pins1));
                    StringS dlstr;
                    CHECK(pininfo.StuffPassFailString(dlstr, *s1, ii, 'a', 'B') == true);
                    CHECK(dlstr == P3Expect1[*s1 - 1][ii]);
                    CHECK(pininfo.StuffComplexString(dlstr, *s1, ii) == true);
                    CHECK(dlstr == P3Expect2[*s1 - 1][ii]);
                }
            }




	    psman -> Activate(Pat5, "DlogCache", 20, true, 0, DIGITAL_COLLECT_ALL_PINS, 10);

            for (ci = 0; ci < slices.size(); ci++) {
	        caches[ci] -> Initialize();
	        Pins[ci] = caches[ci] -> GetPatternPins();
	        CHECK(Pins[ci] == dig3.GetPins(slices[ci]));
	        CHECK(Pins[ci].GetNumPins() == 16);			// Each domain has 16 pins in it
            }

            for (ci = 0; ci < 3; ci++) {							// for each cache index
	        for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
		    SITE site = s1.GetValue();
	            for (int ii = 0; ii < sizeof(Offs)/sizeof(Offs[0]); ii++) {
	    	        UTLDigitalDlogSiteCache *SRec = caches[ci] -> GetSiteRecord(site, ii);
		        CHECK(SRec != NULL);
		        if (SRec != NULL) {
		    	    CHECK(SRec -> Valid() == false);
		    	    CHECK(SRec -> GetPins() == Pins[ci]);
		    	    CHECK(SRec -> GetSite() == site);
		    	    CHECK(SRec -> GetRecNum() == ii);
                            int cnt = (SiteOffs[ci] * (site - 1)) + Offs[ii][ci];
			    int vec = (ci < 2) ? cnt - 1 : (cnt > 45) ? (cnt - 21) : (cnt > 25) ? 20 + (cnt % 5) : cnt - 1;
                            Pattern pat = p5;
                            CHECK(pat.Valid());
// fprintf(stdout, "Site %d, count %2d, pat %s, vec %2d, scan_reg %d\n", site, cnt, (const char *)pat.GetName(), vec, scan_reg);
		    	    SRec -> SetPatternInfo(false, cnt, pat, vec, 1);
		    	    SRec -> SetPinStatus(pins[ci][(cnt & 0xF)], false, 'a' + (cnt & 0xF));
		    	    SRec -> SetPinFail(pins[ci][((cnt + 1) & 0xF)], 'a' + ((cnt + 1) & 0xF));
                        }
		    }
	    	}
 	    }
							// test DIGITAL.GetNumPatternInfoRecs()
	    nrecs = DIGITAL.GetNumPatternInfoRecs();
	    CHECK(nrecs[SITE_1] == 9);
	    CHECK(nrecs[SITE_2] == 9);

							// test DIGITAL.GetPatternInfo()
	    patinfo = DIGITAL.GetPatternInfo();
	    CHECK(patinfo.BurstName == Pat5);
	    CHECK(patinfo.Setup == setup3);
	    for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
	    	TM_RESULT rstat = TM_FAIL;
	    	CHECK(patinfo.Result[*s1] == rstat);
 	    }
	    CHECK(patinfo.NumRecords == nrecs);

            static const char *P5Expect1[2][9] = {
                { "aBBaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
                  "aaaaaaaaaaaaaaaaaaaBBaaaaaaaaaaaaaaaaaaaaaaaaaaa",
                  "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaBBaaa",
                  "aaaaBBaaaaaaaaaaaaaaaaaBBaaaaaaaaaaaaaaaaaaaaaaa",
                  "aaaaaBBaaaaaaaaaaaaaaaaaaBBaaaaaaaaaaaaaBBaaaaaa",
                  "aaaaaBBaaaaaaaaaaaaaaaaaaaBBaaaaaaaaaaaaBBaaaaaa",
                  "aaaaaBBaaaaaaaaaaaaaaaaaaaBBaaaaaaaaaaaBBaaaaaaa",
                  "aaaaaaaBBaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
                  "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaBBaaaaaaaaaa" },
                { "aaaaaaaaaBBaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
                  "aaaaaaaaaaaaaaaaaaaBBaaaaaaaaaaaaaaaaaaaaaaaaaaa",
                  "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaBBaaaaa",
                  "aaaaaaaaaaaaBBaaaaaaaaaBBaaaaaaaaaaaaaaaaaaaaaaa",
                  "aaaaaaaaaaaaaBBaaaaaaaaaaBBaaaaaaaaaaaBBaaaaaaaa",
                  "aaaaaaaaaaaaaBBaaaaaaaaaaaBBaaaaaaaaaaBBaaaaaaaa",
                  "aaaaaaaaaaaaaBBaaaaaaaaaaaBBaaaaaaaaaBBaaaaaaaaa",
                  "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaBBaa",
                  "BaaaaaaaaaaaaaaBaaaaaaaaaaaaaaaa????????????????" }
            };
            static const char *P5Expect2[2][9] = {
                { ".bc.............................................",
                  "...................de...........................",
                  "...........................................ed...",
                  "....ef.................hi.......................",
                  ".....fg..................jk.............hg......",
                  ".....fg...................kl............hg......",
                  ".....fg...................kl...........ih.......",
                  ".......hi.......................................",
                  "....................................lk.........." },
                { ".........jk.....................................",
                  "...................de...........................",
                  ".........................................gf.....",
                  "............mn.........hi.......................",
                  ".............no..........jk...........ji........",
                  ".............no...........kl..........ji........",
                  ".............no...........kl.........kj.........",
                  "............................................mn..",
                  "a..............p................????????????????" }
            };

	    PinML Pins2 = "DataPinsAlt";
	    pininfo = DIGITAL.GetPatternPinInfo();
	    CHECK(pininfo.Pins == Pins1);

	    for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
                int nfails = pininfo.NumRecords[*s1];
                for (int ii = 0; ii < nfails; ii++) {
                    PinML hdpins;
                    CHECK(pininfo.StuffHeaderPins(*s1, ii, hdpins) == true);
                    if ((*s1 == SITE_2) && (ii >= 7))
                        CHECK(hdpins.HasSameOrderAndPins(Pins1));
                    else
                        CHECK(hdpins.HasSameOrderAndPins(Pins2));
                    StringS dlstr;
                    CHECK(pininfo.StuffPassFailString(dlstr, *s1, ii, 'a', 'B') == true);
                    CHECK(dlstr == P5Expect1[*s1 - 1][ii]);
                    CHECK(pininfo.StuffComplexString(dlstr, *s1, ii) == true);
                    CHECK(dlstr == P5Expect2[*s1 - 1][ii]);
                }
            }

        }
    }
}

// ***************************************************************************** 

TEST(MTDEnhancedChars)
{
    UnitTestSetupObjects utso (Setup3);
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup3);
    CHECK(utso.Valid());
    if (utso.Valid()) {
        bool save1 = EV_CURTP -> GetFuncDlogPinsEnable();
        bool save2 = EV_CURTP -> GetEnableEnhancedChars();
        EV_CURTP -> SetFuncDlogPinsEnable(true);
        EV_CURTP -> SetEnableEnhancedChars(true);
	PatternSetup setup3(setup -> GetName());
	CHECK(setup3.Valid());
        PinML DataPins("DataPins");

    	UTL_BurstManager *bman = UTL_BurstManager::instance();
	UTL_PSBurstManager *psman = bman -> GetActivePatSetup();
	CHECK(psman != NULL);
	if (psman != NULL) {
            UTLDigitalSetupSupport dig3(setup3.GetIdentifier());
            CHECK(dig3.Valid()); 
	    Pattern p3(Pat3);
	    CHECK(p3.Valid());
	    Pattern p4(Pat4);
	    CHECK(p4.Valid());
	    Pattern p5(Pat5);
	    CHECK(p5.Valid());
	    UTLPatternSupport up3(p3.GetIdentifier());
            CHECK(up3.Valid());
            std::vector<UTLDigitalSlice> slices;
            for (UTLDigitalSliceIter sli = up3.GetDigitalSliceIter(); !sli.End(); ++sli)
                slices.push_back(*sli);
            CHECK(slices.size() == 3);
            int ci;
            std::vector<int *> pins(slices.size(), NULL);
            for (ci = 0; ci < slices.size(); ci++) {
                EV_Pgid pgid(UTL_GetPgidFromPinML(dig3.GetPins(slices[ci])));
                int npins = 0;
                pins[ci] = pgid.GetPinList(npins);
            }
            std::vector<UTLDigitalDlogSliceCache *> caches(slices.size(), NULL);
	    UTLDigitalDlogCache *dlman = UTLDigitalDlogCache::instance();
            for (ci = 0; ci < slices.size(); ci++) {
	        caches[ci] = dlman -> GetDriverCache(125, slices[ci]);		// 125 is an arbitrary hw_type number 
	        CHECK(caches[ci] != NULL);
	    }
	    psman -> Activate(Pat3, "DlogCache", 20, true, 0, DIGITAL_COLLECT_ALL_PINS, 10);

            std::vector<UTL::PinML> Pins(slices.size(), UTL::UTL_VOID);
            for (ci = 0; ci < slices.size(); ci++) {
	        caches[ci] -> Initialize();
	        Pins[ci] = caches[ci] -> GetPatternPins();
	        CHECK(Pins[ci] == dig3.GetPins(slices[ci]));
	        CHECK(Pins[ci].GetNumPins() == 16);			// Each domain has 16 pins in it
            }

	    int cnt;
	    SiteIter s1;
            static int Offs[][3] = { { 1, 3, 3 }, { 4, 7, 6 }, { 5, 9, 7 }, { 7, 10, 10 } };	// A fixed set of failures across 2 frames
            static int SiteOffs[] = { 40, 80, 50 };                            		// 2 frames per site for each set of failures, first in p4, second in both p4 and p3
            static int P3Size[] = { 100, 200, 125 };
            static int P4Size[] = { 68, 136, 85 };						// Where p4 ends and p3 starts in cycle counts
            static int P4SrcOff[][3] = { { 27, 108, 257 }, { 54, 113, 73 }, { 63, 127, 79 }, { 27, 140, 346 } };
            static int Expect[][3] = { { 1, 1, 1 }, { 2, 3, 2 }, { 2, 4, 3 }, { 4, 7, 4 }, { 5, 9, 6 }, { 5, 10, 6 }, { 5, 10, 7 }, { 7, 13, 8 }, { 8, 15, 10 } };
            static int ScanIn[][3] = { { 1, 2, 2 }, { 4, 4, 5 }, { 5, 5, 5 }, { 7, 5, 8 } };
            static int ScanReg[] = { 1, 2, 2, 4, 5, 5, 5, 7, 8 };
            static const char *DFails[] = { "TFF", "FTF", "FFT", "TTF", "TTT", "TTT", "TTT", "TFF", "FFT" };
//	|-F-------|---------|---------|-F-------|-F-------|---------|-F-------|---------| Next two frames, site 2 fails
// 40MHz| 1       | 2       | 3       | 4       | 5       | 6       | 7       | 8       |
//	|----|----| F  |----|----|----|-F--|----|-F--|-F--|----|----|----|----|----|----|
// 80MHz| 1  | 2  | 3  | 4  | 5  | 6  | 7  | 8  | 9  | 10 | 11 | 12 | 13 | 14 | 15 | 16 |
//	|---------|-----|-F-----|-------|-------|-F-----|-F-----|-------|-------|-F-----|
// 50MHz| 1     | 2     | 3     | 4     | 5     | 6     | 7     | 8     | 9     | 10    |
//	|---------------------------------------|---------------------------------------|
//      ^         ^     ^             ^         ^    ^  ^           ^           ^
//      |         |     |             |         |    |  |           |           |
//      F1        F2    F3            F4        F5   F6 F7          F8          F9
            for (ci = 0; ci < 3; ci++) {							// for each cache index
	        for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
		    SITE site = s1.GetValue();
	            for (int ii = 0; ii < sizeof(Offs)/sizeof(Offs[0]); ii++) {
	    	        UTLDigitalDlogSiteCache *SRec = caches[ci] -> GetSiteRecord(site, ii);
		        CHECK(SRec != NULL);
		        if (SRec != NULL) {
		    	    CHECK(SRec -> Valid() == false);
		    	    CHECK(SRec -> GetPins() == Pins[ci]);
		    	    CHECK(SRec -> GetSite() == site);
		    	    CHECK(SRec -> GetRecNum() == ii);
                            int cnt = (SiteOffs[ci] * (site - 1)) + Offs[ii][ci];
			    int vec = cnt - 1;
                            Pattern pat = p3;
                            CHECK(pat.Valid());
// fprintf(stdout, "Site %d, count %2d, pat %s, vec %2d, scan_reg %d\n", site, cnt, (const char *)pat.GetName(), vec, scan_reg);
		    	    SRec -> SetPatternInfo(false, cnt, pat, vec, 1);
		    	    SRec -> SetPinStatus(pins[ci][(cnt & 0xF)], false, 'F');
		    	    SRec -> SetPinFail(pins[ci][((cnt + 1) & 0xF)], 'F');
                        }
		    }
	    	}
 	    }
							// test DIGITAL.GetNumPatternInfoRecs()
	    IntM nrecs = DIGITAL.GetNumPatternInfoRecs();
	    CHECK(nrecs[SITE_1] == 9);
	    CHECK(nrecs[SITE_2] == 9);

							// test DIGITAL.GetPatternInfo()
	    DigitalPatternInfoStruct patinfo = DIGITAL.GetPatternInfo();
	    CHECK(patinfo.BurstName == Pat3);
	    CHECK(patinfo.Setup == setup3);
	    for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
	    	TM_RESULT rstat = TM_FAIL;
	    	CHECK(patinfo.Result[*s1] == rstat);
 	    }
	    CHECK(patinfo.NumRecords == nrecs);

							// and test DIGITAL.GetPatternPinInfo()
	    UTL::PinML Pins1 = dig3.GetPins();
	    DigitalPatternPinStruct pininfo = DIGITAL.GetPatternPinInfo();
	    CHECK(pininfo.Pins == Pins1);

            static const char *P3Expect1[2][9] = {
                { "aBBaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
                  "aaaaaaaaaaaaaaaaaaaBBaaaaaaaaaaaaaaaaaaaaaaaaaaa",
                  "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaBBaaaaaaaaaaa",
                  "aaaaBBaaaaaaaaaaaaaaaaaBBaaaaaaaaaaaaaaaaaaaaaaa",
                  "aaaaaBBaaaaaaaaaaaaaaaaaaBBaaaaaaaaaaaBBaaaaaaaa",
                  "aaaaaBBaaaaaaaaaaaaaaaaaaaBBaaaaaaaaaaBBaaaaaaaa",
                  "aaaaaBBaaaaaaaaaaaaaaaaaaaBBaaaaaaaaaaaBBaaaaaaa",
                  "aaaaaaaBBaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
                  "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaBBaaaa" },
                { "aaaaaaaaaBBaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
                  "aaaaaaaaaaaaaaaaaaaBBaaaaaaaaaaaaaaaaaaaaaaaaaaa",
                  "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaBBaaaaaaaaa",
                  "aaaaaaaaaaaaBBaaaaaaaaaBBaaaaaaaaaaaaaaaaaaaaaaa",
                  "aaaaaaaaaaaaaBBaaaaaaaaaaBBaaaaaaaaaaaaaBBaaaaaa",
                  "aaaaaaaaaaaaaBBaaaaaaaaaaaBBaaaaaaaaaaaaBBaaaaaa",
                  "aaaaaaaaaaaaaBBaaaaaaaaaaaBBaaaaaaaaaaaaaBBaaaaa",
                  "BaaaaaaaaaaaaaaBaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
                  "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaBBaa" }
            };

            static const char *P3Expect2[2][9] = {
                { ".FF.............................................",		// This vector has X characters on it so it does not get translated
                  "...................HL...........................",
                  "...................................LH...........",
                  "....LH.................HL.......................",
                  ".....HL..................HL...........HL........",
                  ".....HL...................HL..........HL........",
                  ".....HL...................HL...........HL.......",
                  ".......HL.......................................",
                  "..........................................HL...." },
                { ".........LH.....................................",
                  "...................HH...........................",
                  ".....................................HL.........",
                  "............LL.........HL.......................",
                  ".............HL..........LH.............HH......",
                  ".............HL...........HL............HH......",
                  ".............HL...........HL.............LH.....",
                  "L..............H................................",
                  "............................................LL.." }
            };

            static const char *P3Expect3[2][9] = {
                { ".FF.............................................",		// This vector has X characters on it so it does not get translated
                  "...................hl...........................",
                  "...................................lh...........",
                  "....lh.................hl.......................",
                  ".....hl..................hl...........hl........",
                  ".....hl...................hl..........hl........",
                  ".....hl...................hl...........hl.......",
                  ".......hl.......................................",
                  "..........................................hl...." },
                { ".........lh.....................................",
                  "...................hh...........................",
                  ".....................................hl.........",
                  "............ll.........hl.......................",
                  ".............hl..........lh.............hh......",
                  ".............hl...........hl............hh......",
                  ".............hl...........hl.............lh.....",
                  "l..............h................................",
                  "............................................ll.." }
            };

	    for (s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
                int nfails = pininfo.NumRecords[*s1];
                for (int ii = 0; ii < nfails; ii++) {
                    PinML hdpins;
                    CHECK(pininfo.StuffHeaderPins(*s1, ii, hdpins) == true);
                    CHECK(hdpins.HasSameOrderAndPins(Pins1));
                    StringS dlstr;
                    CHECK(pininfo.StuffPassFailString(dlstr, *s1, ii, 'a', 'B') == true);
                    CHECK(dlstr == P3Expect1[*s1 - 1][ii]);
                    CHECK(pininfo.StuffComplexString(dlstr, *s1, ii) == true);
// fprintf(stdout, "s%d, %d: Count %3d, Vec %2d, ScanBit %2d, %s\n", *s1, ii, patinfo.Count[*s1][ii], patinfo.VecOffset[*s1][ii], patinfo.ScanBit[*s1][ii], (const char *)dlstr);
                    CHECK(dlstr == P3Expect2[*s1 - 1][ii]);
                    StringS enhanced_chars = "lhmv";
                    CHECK(pininfo.StuffComplexString(dlstr, *s1, ii, enhanced_chars) == true);
                    CHECK(dlstr == P3Expect3[*s1 - 1][ii]);
                }
            }

        }
        EV_CURTP -> SetFuncDlogPinsEnable(save1);
        EV_CURTP -> SetEnableEnhancedChars(save2);
    }
}

// *****************************************************************************

TEST(DigitalFailCache)
{
    UnitTestSetupObjects utso (Setup1);
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
    CHECK(utso.Valid());
    if (utso.Valid()) {
        PatternSetup setup1(setup -> GetName());
	CHECK(setup1.Valid());

        UTLWFCompilerSupport wfc(setup1.GetIdentifier());
        CHECK(wfc.Valid());
        UTLPatternNamespaceSupport pns = wfc.GetPatternNameSpace();
        UTLDigitalSlice slice(0, 1);				// this PatSetup should have a single slice
        int domainId = slice.GetDomainId();
        UTL::PinML pins = wfc.GetPins();
        CHECK(pins.Valid());
        int npins = pins.GetNumPins();
        CHECK(npins > 0);
	int npin_words = (npins + 31) / 32;

    	UTL_BurstManager *bman = UTL_BurstManager::instance();
	UTL_PSBurstManager *psman = bman -> GetActivePatSetup();
	CHECK(psman != NULL);
	if (psman != NULL) {				// Valid context
	    int ii;
	    int nsites = ActiveSites.GetLargestSite() + 1;
	// Test basic single segment capability
            UTLDigitalFailsCache FC;
		// Stuff fails into FC - do an algorithm of ascending pin spacing and ascending fail spacing
	    UTL_DRIVER *drv = (UTL_DRIVER *)0xffff0123;		// Any pointer will do
	    UTLDigitalFailArray *arr1 = FC.GetArray(*drv, 1);
	    CHECK(arr1 != NULL);
            UTLDigitalFailArray &rec1 = *arr1;
	    rec1.resize(1);				// one slice
	    rec1[0].resize(nsites);
	    int nfails = 10;
	    SiteIter s1;
	    for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
	    	for (ii = 0; ii < (nfails + (site - SITE_1)); ii++) {
		    UTL_DigitalFailRecord frec;
		    frec.SetFail(site + (1 << ii), npins);
		    frec.SetPinFail(site + ii + (ii * 3));
		    rec1[0][site].push_back(frec);
		}
	    }
		// Test FailCycles - PackByCycle
            FC.Configure(UTLDigitalFailsCache::FailCycles, pins, nfails * 2, 1);
	    DigitalPackedFailsStructArray FS;
	    CHECK(FC.ProcessFails(UTLDigitalFailsCache::PackByCycle, FS));
//	    utl_DumpFailCacheResults(FS);
	    CHECK(FS.Data.GetSize() == 1);
	    CHECK(FS.DataWordSize.GetSize() == 1);
	    CHECK(FS.CycleCount.GetSize() == 1);
	    CHECK(FS.FailCycles.GetSize() == 1);
	    CHECK(FS.DomainNames.GetSize() == 1);
	    CHECK(FS.DataRatio.GetSize() == 1);
	    CHECK(FS.DataWordSize[0] == npin_words);
	    CHECK(FS.Data[0].GetSize() == ((nfails + (nsites - 2)) * npin_words));
	    CHECK(FS.FailCycles[0].GetSize() == (nfails + (nsites - 2)));
	    for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
		CHECK(FS.CycleCount[0][site] == (nfails + (site - SITE_1)));
		for (ii = 0; ii < (nfails + (site - SITE_1)); ii++) {
		    CHECK(FS.FailCycles[0][site][ii] == (site + (1 << ii)));
		    int offs = ii * npin_words;
		    for (int zz = 0; zz < npin_words; zz++)
		        CHECK(FS.Data[0][site][offs + zz] == rec1[0][site][ii].PinIndex[zz]);
		}
	    }
		// Test FailCycles - PackByPins
	    CHECK(FC.ProcessFails(UTLDigitalFailsCache::PackByPins, FS));
//	    utl_DumpFailCacheResults(FS);
	    CHECK(FS.Data.GetSize() == 1);
	    CHECK(FS.DataWordSize.GetSize() == 1);
	    CHECK(FS.CycleCount.GetSize() == 1);
	    CHECK(FS.FailCycles.GetSize() == 1);
	    CHECK(FS.DomainNames.GetSize() == 1);
	    CHECK(FS.DataRatio.GetSize() == 1);
	    int fail_words = ((nfails + (nsites - 2)) + 31) / 32;
	    CHECK(FS.Data[0].GetSize() == fail_words * npins);
	    CHECK(FS.FailCycles[0].GetSize() == (nfails + (nsites - 2)));
	    for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
		CHECK(FS.CycleCount[0][site] == (nfails + (site - SITE_1)));
	        CHECK(FS.DataWordSize[0][site] == (((nfails + (site - SITE_1)) + 31) / 32));
		for (ii = 0; ii < (nfails + (site - SITE_1)); ii++) {
		    unsigned int cycle = (site + (1 << ii));
		    CHECK(FS.FailCycles[0][site][ii] == cycle);
		    for (int pw = 0; pw < npin_words; pw++) {
			unsigned int fword = rec1[0][site][ii].PinIndex[pw];
		    	for (int pi = 0; pi < 32; pi++) {
			    if (fword & (0x80000000 >> pi)) {
				int pin = (pw * 32) + pi;
				CHECK(FS.Data[0][site][(pin * fail_words) + (ii >> 5)] & (0x80000000 >> (ii & 0x1F)));
			    }
			}
		    }
		}
	    }
		// Test AllCycles - PackByCycle
	    unsigned int start_cyc = 3;
	    unsigned int num_cyc = 128;
            FC.Configure(UTLDigitalFailsCache::AllCycles, pins, num_cyc, start_cyc);
	    CHECK(FC.ProcessFails(UTLDigitalFailsCache::PackByCycle, FS));
//	    utl_DumpFailCacheResults(FS);
	    CHECK(FS.Data.GetSize() == 1);
	    CHECK(FS.DataWordSize.GetSize() == 1);
	    CHECK(FS.CycleCount.GetSize() == 1);
	    CHECK(FS.FailCycles.GetSize() == 1);
	    CHECK(FS.FailCycles[0].GetSize() == 0);			// Not applicable on AllCycles
	    CHECK(FS.DomainNames.GetSize() == 1);
	    CHECK(FS.DataRatio.GetSize() == 1);
	    CHECK(FS.DataWordSize[0] == npin_words);
	    CHECK(FS.Data[0].GetSize() == (num_cyc * npin_words));
	    for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
		CHECK(FS.CycleCount[0][site] == num_cyc);
		for (ii = 0; ii < num_cyc; ii++) {
		    int floc = -1;
		    for (int zz = 0; zz < rec1[0][site].size(); zz++) {
			if (rec1[0][site][zz].FailCount == (ii + start_cyc)) {
			    floc = zz;
			    break;
			}
		    }
		    if (floc >= 0) {
			int offs = ii * npin_words;
			for (int zz = 0; zz < npin_words; zz++)
		            CHECK(FS.Data[0][site][offs + zz] == rec1[0][site][floc].PinIndex[zz]);
		    }
		    else {
			int offs = ii * npin_words;
			for (int zz = 0; zz < npin_words; zz++)
			    CHECK(FS.Data[0][site][offs + zz] == 0);
		    }
		}
	    }
		// Test AllCycles - PackByPins
	    CHECK(FC.ProcessFails(UTLDigitalFailsCache::PackByPins, FS));
//	    utl_DumpFailCacheResults(FS);
	    CHECK(FS.Data.GetSize() == 1);
	    CHECK(FS.DataWordSize.GetSize() == 1);
	    CHECK(FS.CycleCount.GetSize() == 1);
	    CHECK(FS.FailCycles.GetSize() == 1);
	    CHECK(FS.FailCycles[0].GetSize() == 0);			// Not applicable on AllCycles
	    CHECK(FS.DomainNames.GetSize() == 1);
	    CHECK(FS.DataRatio.GetSize() == 1);
	    unsigned int cyc_words = (num_cyc + 31) / 32;
	    CHECK(FS.DataWordSize[0] == cyc_words);
	    CHECK(FS.Data[0].GetSize() == (npins * cyc_words));
	    for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
		CHECK(FS.CycleCount[0][site] == num_cyc);
		for (unsigned int cyc = 0; cyc < num_cyc; cyc++) {
		    int floc = -1;
		    for (int zz = 0; zz < rec1[0][site].size(); zz++) {
			if (rec1[0][site][zz].FailCount == (cyc + start_cyc)) {
			    floc = zz;
			    break;
			}
		    }
		    unsigned int cycbit = 0x80000000 >> (cyc & 0x1F);
		    unsigned int cycword = cyc >> 5;
		    if (floc >= 0) {
		    	for (ii = 0; ii < npins; ii++) {
			    int pinbit = 0x80000000 >> (ii & 0x1F);
			    if (rec1[0][site][floc].PinIndex[ii >> 5] & pinbit)
				CHECK(FS.Data[0][site][(ii * cyc_words) + cycword] & cycbit);
			    else
				CHECK((FS.Data[0][site][(ii * cyc_words) + cycword] & cycbit) == 0);
			}
		    }
		    else {
		    	for (ii = 0; ii < npins; ii++)
			    CHECK((FS.Data[0][site][(ii * cyc_words) + cycword] & cycbit) == 0);
		    }
		}
	    }
        }
    }
}

// The Cache supports multiple phases which allows the Physical driver to be simple. The caller can loop through
// the phases and collect more fails than can be captured in a single execution. The Cache puts is back together
// to look like a single capture.
TEST(DigitalFailCacheMultiPhase)
{
    UnitTestSetupObjects utso (Setup1);
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
    CHECK(utso.Valid());
    if (utso.Valid()) {
	PatternSetup setup1(setup -> GetName());
	CHECK(setup1.Valid());

        UTLWFCompilerSupport wfc(setup1.GetIdentifier());
        CHECK(wfc.Valid());
        UTLPatternNamespaceSupport pns = wfc.GetPatternNameSpace();
        UTLDigitalSlice slice(0, 1);				// this PatSetup should have a single slice
        int domainId = slice.GetDomainId();
        UTL::PinML pins = wfc.GetPins();
        CHECK(pins.Valid());
        int npins = pins.GetNumPins();
        CHECK(npins > 0);
	int npin_words = (npins + 31) / 32;

    	UTL_BurstManager *bman = UTL_BurstManager::instance();
	UTL_PSBurstManager *psman = bman -> GetActivePatSetup();
	CHECK(psman != NULL);
	if (psman != NULL) {				// Valid context
	    int ii;
	    int nsites = ActiveSites.GetLargestSite() + 1;
	// Test basic single segment capability
            UTLDigitalFailsCache FC;
		// Stuff fails into FC - do an algorithm of ascending pin spacing and ascending fail spacing
	    UTL_DRIVER *drv = (UTL_DRIVER *)0xffff0123;		// Any pointer will do
	    UTLDigitalFailArray *arr1 = FC.GetArray(*drv, 1);		// Get the cache for Phase 1
	    CHECK(arr1 != NULL);
            UTLDigitalFailArray &rec1 = *arr1;
	    rec1.resize(1);				// one slice
	    rec1[0].resize(nsites);
	    UTLDigitalFailArray *arr2 = FC.GetArray(*drv, 2);		// Get the cache for Phase 2
	    CHECK(arr2 != NULL);
            UTLDigitalFailArray &rec2 = *arr2;
	    rec2.resize(1);				// one slice
	    rec2[0].resize(nsites);
	    int nfails = 10;
	    int hfails = nfails / 2;			// Half of the fails will go into each cache
	    SiteIter s1;
	    for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
	    	for (ii = 0; ii < (nfails + (site - SITE_1)); ii++) {
		    UTL_DigitalFailRecord frec;
		    frec.SetFail(site + (1 << ii), npins);
		    frec.SetPinFail(site + ii + (ii * 3));
		    if (ii < hfails)
		    	rec1[0][site].push_back(frec);
		    else
		    	rec2[0][site].push_back(frec);
		}
	    }
		// Test FailCycles - PackByCycle
            FC.Configure(UTLDigitalFailsCache::FailCycles, pins, nfails * 2, 1);
	    DigitalPackedFailsStructArray FS;
	    CHECK(FC.ProcessFails(UTLDigitalFailsCache::PackByCycle, FS));
//	    utl_DumpFailCacheResults(FS);
	    CHECK(FS.Data.GetSize() == 1);
	    CHECK(FS.DataWordSize.GetSize() == 1);
	    CHECK(FS.CycleCount.GetSize() == 1);
	    CHECK(FS.FailCycles.GetSize() == 1);
	    CHECK(FS.DomainNames.GetSize() == 1);
	    CHECK(FS.DataRatio.GetSize() == 1);
	    CHECK(FS.DataWordSize[0] == npin_words);
	    CHECK(FS.Data[0].GetSize() == ((nfails + (nsites - 2)) * npin_words));
	    CHECK(FS.FailCycles[0].GetSize() == (nfails + (nsites - 2)));
	    for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
		CHECK(FS.CycleCount[0][site] == (nfails + (site - SITE_1)));
		for (ii = 0; ii < (nfails + (site - SITE_1)); ii++) {
		    CHECK(FS.FailCycles[0][site][ii] == (site + (1 << ii)));
		    int offs = ii * npin_words;
		    for (int zz = 0; zz < npin_words; zz++) {
			if (ii < hfails)
		            CHECK(FS.Data[0][site][offs + zz] == rec1[0][site][ii].PinIndex[zz]);
			else {
		            CHECK(FS.Data[0][site][offs + zz] == rec2[0][site][ii - hfails].PinIndex[zz]);
			}
		    }
		}
	    }
		// Test FailCycles - PackByPins
	    CHECK(FC.ProcessFails(UTLDigitalFailsCache::PackByPins, FS));
//	    utl_DumpFailCacheResults(FS);
	    CHECK(FS.Data.GetSize() == 1);
	    CHECK(FS.DataWordSize.GetSize() == 1);
	    CHECK(FS.CycleCount.GetSize() == 1);
	    CHECK(FS.FailCycles.GetSize() == 1);
	    CHECK(FS.DomainNames.GetSize() == 1);
	    CHECK(FS.DataRatio.GetSize() == 1);
	    int fail_words = ((nfails + (nsites - 2)) + 31) / 32;
	    CHECK(FS.Data[0].GetSize() == fail_words * npins);
	    CHECK(FS.FailCycles[0].GetSize() == (nfails + (nsites - 2)));
	    for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
		CHECK(FS.CycleCount[0][site] == (nfails + (site - SITE_1)));
	        CHECK(FS.DataWordSize[0][site] == (((nfails + (site - SITE_1)) + 31) / 32));
		for (ii = 0; ii < (nfails + (site - SITE_1)); ii++) {
		    unsigned int cycle = (site + (1 << ii));
		    CHECK(FS.FailCycles[0][site][ii] == cycle);
		    for (int pw = 0; pw < npin_words; pw++) {
			unsigned int fword = (ii < hfails) ? rec1[0][site][ii].PinIndex[pw] : rec2[0][site][ii - hfails].PinIndex[pw];
		    	for (int pi = 0; pi < 32; pi++) {
			    if (fword & (0x80000000 >> pi)) {
				int pin = (pw * 32) + pi;
				CHECK(FS.Data[0][site][(pin * fail_words) + (ii >> 5)] & (0x80000000 >> (ii & 0x1F)));
			    }
			}
		    }
		}
	    }
		// Test AllCycles - PackByCycle
	    unsigned int start_cyc = 3;
	    unsigned int num_cyc = 128;
            FC.Configure(UTLDigitalFailsCache::AllCycles, pins, num_cyc, start_cyc);
	    CHECK(FC.ProcessFails(UTLDigitalFailsCache::PackByCycle, FS));
//	    utl_DumpFailCacheResults(FS);
	    CHECK(FS.Data.GetSize() == 1);
	    CHECK(FS.DataWordSize.GetSize() == 1);
	    CHECK(FS.CycleCount.GetSize() == 1);
	    CHECK(FS.FailCycles.GetSize() == 1);
	    CHECK(FS.FailCycles[0].GetSize() == 0);			// Not applicable on AllCycles
	    CHECK(FS.DomainNames.GetSize() == 1);
	    CHECK(FS.DataRatio.GetSize() == 1);
	    CHECK(FS.DataWordSize[0] == npin_words);
	    CHECK(FS.Data[0].GetSize() == (num_cyc * npin_words));
	    for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
		CHECK(FS.CycleCount[0][site] == num_cyc);
		for (ii = 0; ii < num_cyc; ii++) {
		    int floc = -1, zz;
		    for (zz = 0; zz < rec1[0][site].size(); zz++) {
			if (rec1[0][site][zz].FailCount == (ii + start_cyc)) {
			    floc = zz;
			    break;
			}
		    }
		    if (floc < 0) {
		    	for (zz = 0; zz < rec2[0][site].size(); zz++) {
			    if (rec2[0][site][zz].FailCount == (ii + start_cyc)) {
			    	floc = 100000 + zz;
			    	break;
			    }
			}
		    }
		    if (floc >= 0) {
			int offs = ii * npin_words;
			for (int zz = 0; zz < npin_words; zz++)
			    if (floc < 100000)
		            	CHECK(FS.Data[0][site][offs + zz] == rec1[0][site][floc].PinIndex[zz]);
			    else	
		            	CHECK(FS.Data[0][site][offs + zz] == rec2[0][site][floc - 100000].PinIndex[zz]);
		    }
		    else {
			int offs = ii * npin_words;
			for (int zz = 0; zz < npin_words; zz++)
			    CHECK(FS.Data[0][site][offs + zz] == 0);
		    }
		}
	    }
		// Test AllCycles - PackByPins
	    CHECK(FC.ProcessFails(UTLDigitalFailsCache::PackByPins, FS));
//	    utl_DumpFailCacheResults(FS);
	    CHECK(FS.Data.GetSize() == 1);
	    CHECK(FS.DataWordSize.GetSize() == 1);
	    CHECK(FS.CycleCount.GetSize() == 1);
	    CHECK(FS.FailCycles.GetSize() == 1);
	    CHECK(FS.FailCycles[0].GetSize() == 0);			// Not applicable on AllCycles
	    CHECK(FS.DomainNames.GetSize() == 1);
	    CHECK(FS.DataRatio.GetSize() == 1);
	    unsigned int cyc_words = (num_cyc + 31) / 32;
	    CHECK(FS.DataWordSize[0] == cyc_words);
	    CHECK(FS.Data[0].GetSize() == (npins * cyc_words));
	    for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
		CHECK(FS.CycleCount[0][site] == num_cyc);
		for (unsigned int cyc = 0; cyc < num_cyc; cyc++) {
		    int floc = -1, zz;
		    for (zz = 0; zz < rec1[0][site].size(); zz++) {
			if (rec1[0][site][zz].FailCount == (cyc + start_cyc)) {
			    floc = zz;
			    break;
			}
		    }
		    if (floc < 0) {
		    	for (zz = 0; zz < rec2[0][site].size(); zz++) {
			    if (rec2[0][site][zz].FailCount == (cyc + start_cyc)) {
			    	floc = 100000 + zz;
			    	break;
			    }
			}
		    }
		    unsigned int cycbit = 0x80000000 >> (cyc & 0x1F);
		    unsigned int cycword = cyc >> 5;
		    if (floc >= 0) {
			UTL_DigitalFailRecord &frec = (floc < 100000) ? rec1[0][site][floc] : rec2[0][site][floc - 100000];
		    	for (ii = 0; ii < npins; ii++) {
			    int pinbit = 0x80000000 >> (ii & 0x1F);
			    if (frec.PinIndex[ii >> 5] & pinbit)
				CHECK(FS.Data[0][site][(ii * cyc_words) + cycword] & cycbit);
			    else
				CHECK((FS.Data[0][site][(ii * cyc_words) + cycword] & cycbit) == 0);
			}
		    }
		    else {
		    	for (ii = 0; ii < npins; ii++)
			    CHECK((FS.Data[0][site][(ii * cyc_words) + cycword] & cycbit) == 0);
		    }
		}
	    }
        }
    }
}

// The Cache supports multiple DigitalType instruments. The Cache will combine the data records by FailCount
// which makes the Physical driver much more simple.
TEST(DigitalFailCacheMergedDigital)
{
    UnitTestSetupObjects utso (Setup1);
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
    CHECK(utso.Valid());
    if (utso.Valid()) {
	PatternSetup setup1(setup -> GetName());
	CHECK(setup1.Valid());

        UTLWFCompilerSupport wfc(setup1.GetIdentifier());
        CHECK(wfc.Valid());
        UTLPatternNamespaceSupport pns = wfc.GetPatternNameSpace();
        UTLDigitalSlice slice(0, 1);				// this PatSetup should have a single slice
        int domainId = slice.GetDomainId();
        UTL::PinML pins = wfc.GetPins();
        CHECK(pins.Valid());
        int npins = pins.GetNumPins();
        CHECK(npins > 0);
	int npin_words = (npins + 31) / 32;

    	UTL_BurstManager *bman = UTL_BurstManager::instance();
	UTL_PSBurstManager *psman = bman -> GetActivePatSetup();
	CHECK(psman != NULL);
	if (psman != NULL) {				// Valid context
	    int ii;
	    int nsites = ActiveSites.GetLargestSite() + 1;
	// Test basic single segment capability
            UTLDigitalFailsCache FC;
		// Stuff fails into FC - do an algorithm of ascending pin spacing and ascending fail spacing
	    UTL_DRIVER *drv1 = (UTL_DRIVER *)0xffff0123;		// Any pointer will do
	    UTLDigitalFailArray *arr1 = FC.GetArray(*drv1, 1);
	    CHECK(arr1 != NULL);
            UTLDigitalFailArray &rec1 = *arr1;
	    rec1.resize(1);				// one slice
	    rec1[0].resize(nsites);
	    UTL_DRIVER *drv2 = (UTL_DRIVER *)0xffff0456;		// Any pointer will do
	    UTLDigitalFailArray *arr2 = FC.GetArray(*drv2, 1);
	    CHECK(arr2 != NULL);
            UTLDigitalFailArray &rec2 = *arr2;
	    rec2.resize(1);				// one slice
	    rec2[0].resize(nsites);

	    int nfails = 10;
							// put both unique and intersecting fail cycles in each, keep the pins separate which is consistent with usage
	    SiteIter s1;
	    for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
	    	for (ii = 0; ii < (nfails + (site - SITE_1)); ii++) {
		    UTL_DigitalFailRecord frec;
		    frec.SetFail(site + 1 + (ii * 2), npins);
		    frec.SetPinFail(site + (ii * 2));
		    rec1[0][site].push_back(frec);
		}
	    }
	    for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
	    	for (ii = 0; ii < (nfails + (site - SITE_1)); ii++) {
		    UTL_DigitalFailRecord frec;
		    frec.SetFail(site + (ii * 3), npins);
		    frec.SetPinFail(site + (ii * 2) + 1);
		    rec2[0][site].push_back(frec);
		}
	    }

	    UTLDigitalFailArray recm;			// sort the failures together and compare against them
	    recm.resize(1);
	    recm[0].resize(nsites);
	    int max_len = 0;
	    for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
		std::map<unsigned int, UTL_DigitalFailRecord> map1;
		std::map<unsigned int, UTL_DigitalFailRecord>::iterator itx;
		for (ii = 0; ii < rec1[0][site].size(); ii++)
		    map1[rec1[0][site][ii].FailCount] = rec1[0][site][ii];
		for (ii = 0; ii < rec2[0][site].size(); ii++) {
		    itx = map1.find(rec2[0][site][ii].FailCount);
		    if (itx != map1.end())
			itx -> second |= rec2[0][site][ii];			// Merged fail
		    else
			map1[rec2[0][site][ii].FailCount] = rec2[0][site][ii];	// Unique fail
		}
		recm[0][site].resize(map1.size());
		int cnt = 0;
		for (itx = map1.begin(); itx != map1.end(); itx++)
		    recm[0][site][cnt++] = itx -> second;
                if (cnt > max_len)
                    max_len = cnt;
	    }

		// Test FailCycles - PackByCycle
            FC.Configure(UTLDigitalFailsCache::FailCycles, pins, nfails * 2, 1);
	    DigitalPackedFailsStructArray FS;
	    CHECK(FC.ProcessFails(UTLDigitalFailsCache::PackByCycle, FS));
//	    utl_DumpFailCacheResults(FS);
	    CHECK(FS.Data.GetSize() == 1);
	    CHECK(FS.DataWordSize.GetSize() == 1);
	    CHECK(FS.CycleCount.GetSize() == 1);
	    CHECK(FS.FailCycles.GetSize() == 1);
	    CHECK(FS.DomainNames.GetSize() == 1);
	    CHECK(FS.DataRatio.GetSize() == 1);
	    CHECK(FS.DataWordSize[0] == npin_words);
	    CHECK(FS.Data[0].GetSize() == (max_len * npin_words));
	    CHECK(FS.FailCycles[0].GetSize() == max_len);
	    for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
		int rec_size = recm[0][site].size();
		CHECK(FS.CycleCount[0][site] == rec_size);
		for (ii = 0; ii < rec_size; ii++) {
		    CHECK(FS.FailCycles[0][site][ii] == recm[0][site][ii].FailCount);
		    int offs = ii * npin_words;
		    for (int zz = 0; zz < npin_words; zz++)
		        CHECK(FS.Data[0][site][offs + zz] == recm[0][site][ii].PinIndex[zz]);
		}
	    }
		// Test FailCycles - PackByPins
	    CHECK(FC.ProcessFails(UTLDigitalFailsCache::PackByPins, FS));
//	    utl_DumpFailCacheResults(FS);
	    CHECK(FS.Data.GetSize() == 1);
	    CHECK(FS.DataWordSize.GetSize() == 1);
	    CHECK(FS.CycleCount.GetSize() == 1);
	    CHECK(FS.FailCycles.GetSize() == 1);
	    CHECK(FS.DomainNames.GetSize() == 1);
	    CHECK(FS.DataRatio.GetSize() == 1);
	    int fail_words = (max_len + 31) / 32;
	    CHECK(FS.Data[0].GetSize() == fail_words * npins);
	    CHECK(FS.FailCycles[0].GetSize() == max_len);
	    for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
		int rec_size = recm[0][site].size();
		CHECK(FS.CycleCount[0][site] == rec_size);
	        CHECK(FS.DataWordSize[0][site] == fail_words);
		for (ii = 0; ii < rec_size; ii++) {
		    unsigned int cycle = recm[0][site][ii].FailCount;
		    CHECK(FS.FailCycles[0][site][ii] == cycle);
		    for (int pw = 0; pw < npin_words; pw++) {
			unsigned int fword = recm[0][site][ii].PinIndex[pw];
		    	for (int pi = 0; pi < 32; pi++) {
			    if (fword & (0x80000000 >> pi)) {
				int pin = (pw * 32) + pi;
				CHECK(FS.Data[0][site][(pin * fail_words) + (ii >> 5)] & (0x80000000 >> (ii & 0x1F)));
			    }
			}
		    }
		}
	    }
		// Test AllCycles - PackByCycle
	    unsigned int start_cyc = 3;
	    unsigned int num_cyc = 128;
            FC.Configure(UTLDigitalFailsCache::AllCycles, pins, num_cyc, start_cyc);
	    CHECK(FC.ProcessFails(UTLDigitalFailsCache::PackByCycle, FS));
//	    utl_DumpFailCacheResults(FS);
	    CHECK(FS.Data.GetSize() == 1);
	    CHECK(FS.DataWordSize.GetSize() == 1);
	    CHECK(FS.CycleCount.GetSize() == 1);
	    CHECK(FS.FailCycles.GetSize() == 1);
	    CHECK(FS.FailCycles[0].GetSize() == 0);			// Not applicable on AllCycles
	    CHECK(FS.DomainNames.GetSize() == 1);
	    CHECK(FS.DataRatio.GetSize() == 1);
	    CHECK(FS.DataWordSize[0] == npin_words);
	    CHECK(FS.Data[0].GetSize() == (num_cyc * npin_words));
	    for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
		CHECK(FS.CycleCount[0][site] == num_cyc);
		for (ii = 0; ii < num_cyc; ii++) {
		    int floc = -1;
		    for (int zz = 0; zz < recm[0][site].size(); zz++) {
			if (recm[0][site][zz].FailCount == (ii + start_cyc)) {
			    floc = zz;
			    break;
			}
		    }
		    if (floc >= 0) {
			int offs = ii * npin_words;
			for (int zz = 0; zz < npin_words; zz++)
		            CHECK(FS.Data[0][site][offs + zz] == recm[0][site][floc].PinIndex[zz]);
		    }
		    else {
			int offs = ii * npin_words;
			for (int zz = 0; zz < npin_words; zz++)
			    CHECK(FS.Data[0][site][offs + zz] == 0);
		    }
		}
	    }
		// Test AllCycles - PackByPins
	    CHECK(FC.ProcessFails(UTLDigitalFailsCache::PackByPins, FS));
//	    utl_DumpFailCacheResults(FS);
	    CHECK(FS.Data.GetSize() == 1);
	    CHECK(FS.DataWordSize.GetSize() == 1);
	    CHECK(FS.CycleCount.GetSize() == 1);
	    CHECK(FS.FailCycles.GetSize() == 1);
	    CHECK(FS.FailCycles[0].GetSize() == 0);			// Not applicable on AllCycles
	    CHECK(FS.DomainNames.GetSize() == 1);
	    CHECK(FS.DataRatio.GetSize() == 1);
	    unsigned int cyc_words = (num_cyc + 31) / 32;
	    CHECK(FS.DataWordSize[0] == cyc_words);
	    CHECK(FS.Data[0].GetSize() == (npins * cyc_words));
	    for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
		SITE site = s1.GetValue();
		CHECK(FS.CycleCount[0][site] == num_cyc);
		for (unsigned int cyc = 0; cyc < num_cyc; cyc++) {
		    int floc = -1;
		    for (int zz = 0; zz < recm[0][site].size(); zz++) {
			if (recm[0][site][zz].FailCount == (cyc + start_cyc)) {
			    floc = zz;
			    break;
			}
		    }
		    unsigned int cycbit = 0x80000000 >> (cyc & 0x1F);
		    unsigned int cycword = cyc >> 5;
		    if (floc >= 0) {
		    	for (ii = 0; ii < npins; ii++) {
			    int pinbit = 0x80000000 >> (ii & 0x1F);
			    if (recm[0][site][floc].PinIndex[ii >> 5] & pinbit)
				CHECK(FS.Data[0][site][(ii * cyc_words) + cycword] & cycbit);
			    else
				CHECK((FS.Data[0][site][(ii * cyc_words) + cycword] & cycbit) == 0);
			}
		    }
		    else {
		    	for (ii = 0; ii < npins; ii++)
			    CHECK((FS.Data[0][site][(ii * cyc_words) + cycword] & cycbit) == 0);
		    }
		}
	    }
        }
    }
}

// Testing the MTD interface cannot be done until the pins can be split into multiple Slices. That can't
// happen until the test case has the pins properly sliced. So this test will need to be developed once
// the basic MTD support is implemented.
TEST(DigitalFailCacheMTD)
{
    UnitTestSetupObjects utso (Setup3);
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup3);
    CHECK(utso.Valid());
    if (utso.Valid()) {
	PatternSetup setup3(setup -> GetName());
	CHECK(setup3.Valid());

        UTLWFCompilerSupport wfc(setup3.GetIdentifier());
        CHECK(wfc.Valid());
        UTLPatternNamespaceSupport pns = wfc.GetPatternNameSpace();
        UTLDigitalSlice slice(0, 1);				// this PatSetup should have a single slice
        int domainId = slice.GetDomainId();
        UTL::PinML pins = wfc.GetPins();
        CHECK(pins.Valid());
        int npins = pins.GetNumPins();
        CHECK(npins > 0);
	int npin_words = (npins + 31) / 32;

    	UTL_BurstManager *bman = UTL_BurstManager::instance();
	UTL_PSBurstManager *psman = bman -> GetActivePatSetup();
	CHECK(psman != NULL);
	if (psman != NULL) {				// Valid context
	}
    }
}

// *****************************************************************************

TEST(ProcessMemoryBISTDataExecutionTime)
{
    UnitTestSetupObjects utso (Setup1);
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
    CHECK(utso.Valid());
    if (utso.Valid()) {

	//----------------------------------------------
	// Notes:
	// Enable Datalog for debug output

	//----------------------------------------------
	// Shared variables
	const int NUM_BIST_TIME_TESTS = 10000;
	BitMap Map("BM1");
	Map.SetMemoryDescriptor("MD2");
	BitMapSparseFailS sparseS1;
	const DigitalBISTStatusM StatAllSitesDone(DIGITAL_BIST_DONE);
	double StartTime = 0, EndTime = 0;
	const StringS FrameDescriptorLargeXYMQ = 
	    //   10 words
	    //      nibble 1                nibble 2                 nibble 3               nible 4
	    //      nibble 5                nibble 6                 nibble 7               nible 8
	    //----------------------  ----------------------  ----------------------  ----------------------  
	    "   X7,   X6,   X5,   X4,   X3,   X2,   X1,   X0,   Y7,   Y6,   Y5,   Y4,   Y3,   Y2,   Y1,   Y0,"
	    "   NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,"

	    "  M31,  M30,  M29,  M28,  M27,  M26,  M25,  M24,  M23,  M22,  M21,  M20,  M19,  M18,  M17,  M16,"
	    "  M15,  M14,  M13,  M12,  M11,  M10,   M9,   M8,   M7,   M6,   M5,   M4,   M3,   M2,   M1,   M0,"

	    "   NA  Q254, Q253, Q252, Q251, Q250, Q249, Q248, Q247, Q246, Q245, Q244, Q243, Q242, Q241, Q240,"
	    " Q239, Q238, Q237, Q236, Q235, Q234, Q233, Q232, Q231, Q230, Q229, Q228, Q227, Q226, Q225, Q224,"

	    " Q223, Q222, Q221, Q220, Q219, Q218, Q217, Q216, Q215, Q214, Q213, Q212, Q211, Q210, Q209, Q208," 
	    " Q207, Q206, Q205, Q204, Q203, Q202, Q201, Q200, Q199, Q198, Q197, Q196, Q195, Q194, Q193, Q192,"

	    " Q191, Q190, Q189, Q188, Q187, Q186, Q185, Q184, Q183, Q182, Q181, Q180, Q179, Q178, Q177, Q176," 
	    " Q175, Q174, Q173, Q172, Q171, Q170, Q169, Q168, Q167, Q166, Q165, Q164, Q163, Q162, Q161, Q160," 

	    " Q159, Q158, Q157, Q156, Q155, Q154, Q153, Q152, Q151, Q150, Q149, Q148, Q147, Q146, Q145, Q144," 
	    " Q143, Q142, Q141, Q140, Q139, Q138, Q137, Q136, Q135, Q134, Q133, Q132, Q131, Q130, Q129, Q128," 

	    " Q127, Q126, Q125, Q124, Q123, Q122, Q121, Q120, Q119, Q118, Q117, Q116, Q115, Q114, Q113, Q112," 
	    " Q111, Q110, Q109, Q108, Q107, Q106, Q105, Q104, Q103, Q102, Q101, Q100,  Q99,  Q98,  Q97,  Q96,"  

	    "  Q95,  Q94,  Q93,  Q92,  Q91,  Q90,  Q89,  Q88,  Q87,  Q86,  Q85,  Q84,  Q83,  Q82,  Q81,  Q80,"  
	    "  Q79,  Q78,  Q77,  Q76,  Q75,  Q74,  Q73,  Q72,  Q71,  Q70,  Q69,  Q68,  Q67,  Q66,  Q65,  Q64,"  

	    "  Q63,  Q62,  Q61,  Q60,  Q59,  Q58,  Q57,  Q56,  Q55,  Q54,  Q53,  Q52,  Q51,  Q50,  Q49,  Q48,"  
	    "  Q47,  Q46,  Q45,  Q44,  Q43,  Q42,  Q41,  Q40,  Q39,  Q38,  Q37,  Q36,  Q35,  Q34,  Q33,  Q32," 

	    "  Q31,  Q30,  Q29,  Q28,  Q27,  Q26,  Q25,  Q24,  Q23,  Q22,  Q21,  Q20,  Q19,  Q18,  Q17,  Q16,"
	    "  Q15,  Q14,  Q13,  Q12,  Q11,  Q10,   Q9,   Q8,   Q7,   Q6,   Q5,   Q4,   Q3,   Q2,   Q1,   Q0 ";

	//----------------------------------------------
	// Test: 0 Fails
	Map.Reset();
	DigitalMemoryResultM Result0Fails = DIGITAL_MEM_PASS;
	DigitalBISTDataStruct DataStruct0Fails;
	DataStruct0Fails.Stat = StatAllSitesDone;
	StartTime = ev_GetTime();
	for (int i = 0; i < NUM_BIST_TIME_TESTS; ++i)
	    DIGITAL.ProcessMemoryBISTData (DataStruct0Fails, Map, COLLECT_RESET, FrameDescriptorLargeXYMQ, 0, Result0Fails);
	EndTime = ev_GetTime();
	printf ("ProcessMemoryBISTData 'Test: 0 Fails' %d times took %f seconds\n", NUM_BIST_TIME_TESTS, EndTime - StartTime);
	CHECK(Result0Fails == DIGITAL_MEM_PASS);
	CHECK_EQUAL( 0, Map.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));

	//----------------------------------------------
	// Test: Site 1 has 1 fail on MemNum 0.
	Map.Reset();
	DigitalMemoryResultM Result1Fails = DIGITAL_MEM_PASS;
	DigitalBISTDataStruct DataStruct1Fails;
	DataStruct1Fails.Stat = StatAllSitesDone;
	UnsignedM1D Data1Fails(10, 0);
	DataStruct1Fails.Data = Data1Fails;
	DataStruct1Fails.Data[SITE_1][0] = 0x80800000; // X7 Y7
	DataStruct1Fails.Data[SITE_1][1] = 0x80000000; // M31
	DataStruct1Fails.Data[SITE_1][2] = 0x40000000; // Q254
	StartTime = ev_GetTime();
	for (int i = 0; i < NUM_BIST_TIME_TESTS; ++i)
	    DIGITAL.ProcessMemoryBISTData (DataStruct1Fails, Map, COLLECT_RESET, FrameDescriptorLargeXYMQ, 0x80000000, Result1Fails);
	EndTime = ev_GetTime();
	printf ("ProcessMemoryBISTData 'Test: Site 1 has 1 fail on MemNum 0' %d times took %f seconds\n", NUM_BIST_TIME_TESTS, EndTime - StartTime);
	CHECK(Result1Fails[SITE_1] == DIGITAL_MEM_FAIL);
	CHECK(Result1Fails[SITE_2] == DIGITAL_MEM_PASS);
	CHECK_EQUAL( 1, Map.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));	
	CHECK_EQUAL( 0, Map.GetNumberOfRawFails( SITE_2, BITMAP_LOGICAL ));
	sparseS1 = Map.GetRawFails( SITE_1, BITMAP_LOGICAL, -1);
	CHECK_EQUAL( 1, sparseS1.NumRecords );
	if (sparseS1.NumRecords == 1) {
	    CHECK_EQUAL(128, sparseS1.XVals[0] );
	    CHECK_EQUAL(128, sparseS1.YVals[0] );
	    CHECK_EQUAL(  0, sparseS1.ZVals[0] );
	    CHECK_EQUAL(254, sparseS1.QVals[0] );
	}
    }
    ev_RunTime.Zap();
}

// ***************************************************************************** 

TEST(ProcessMemoryBISTDataPass)
{
    UnitTestSetupObjects utso (Setup1);
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
    CHECK(utso.Valid());
    if (utso.Valid()) {

	//----------------------------------------------
	// Notes:
	// Enable Datalog for debug output

	//----------------------------------------------
	// Shared variables
	BitMap Map("BM1");
	Map.SetMemoryDescriptor("MD2");
	const UnsignedS MemoryNumber0 = 0;
	const UnsignedS MemoryNumber1 = 1;
	const DigitalBISTStatusM StatAllSitesDone(DIGITAL_BIST_DONE);

	//                         Pin = P03 P19 P18 P17 P16 P00             P27 P26 P25 P24 P01 P02
	//                      Site 1 =  03  19  18  17  16  00              27  26  25  24  01  02
	//                      Site 2 =  35  51  50  49  48  32              59  58  57  56  33  34
	const StringS FrameDescriptor1 = "Q3, X3, X2, X1, X0, Q0, M1, M0, NA, Y3, Y2, Y1, Y0, Q1, Q2";
	//                                --------------  --------------  --------------  --------------
	//                                    nibble 1       nibble 2        nibble 3        nibble 4
	DigitalBISTDataStruct DataStructEmpty;
	DataStructEmpty.Stat = StatAllSitesDone;
	BitMapSparseFailS sparseS1;

	//----------------------------------------------
	// Test: No Fails
	Map.Reset();
	DigitalMemoryResultM ResultNoFails = DIGITAL_MEM_PASS;
	DIGITAL.ProcessMemoryBISTData (DataStructEmpty, Map, COLLECT_RESET, FrameDescriptor1, MemoryNumber0, ResultNoFails);
	CHECK(ResultNoFails == DIGITAL_MEM_PASS);
	CHECK_EQUAL( 0, Map.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));

	//----------------------------------------------
	// Test: No Q or D
	const StringS FrameDescriptorNoQD = 
	    " X0, Y0, M0";

	Map.Reset();
	DigitalMemoryResultM ResultNoQD = DIGITAL_MEM_PASS;
	DIGITAL.ProcessMemoryBISTData (DataStructEmpty, Map, COLLECT_RESET, FrameDescriptorNoQD, MemoryNumber0, ResultNoQD);
	CHECK(ResultNoQD == DIGITAL_MEM_PASS);
	CHECK_EQUAL( 0, Map.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));

	//----------------------------------------------
	// Test: No X or Y
	const StringS FrameDescriptorNoXY = 
	    " Q0, D0, M0";

	Map.Reset();
	DigitalMemoryResultM ResultNoXY = DIGITAL_MEM_PASS;
	DIGITAL.ProcessMemoryBISTData (DataStructEmpty, Map, COLLECT_RESET, FrameDescriptorNoXY, MemoryNumber0, ResultNoXY);
	CHECK(ResultNoXY == DIGITAL_MEM_PASS);
	CHECK_EQUAL( 0, Map.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));

	//----------------------------------------------
	// Test: No M
	const StringS FrameDescriptorNoM = 
	    " X1, X0, Y1, Y0, D0, Q1, Q0";

	Map.Reset();
	DigitalMemoryResultM ResultNoM = DIGITAL_MEM_PASS;
	DIGITAL.ProcessMemoryBISTData (DataStructEmpty, Map, COLLECT_RESET, FrameDescriptorNoM, MemoryNumber0, ResultNoM);
	CHECK(ResultNoM == DIGITAL_MEM_PASS);
	CHECK_EQUAL( 0, Map.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));

	//----------------------------------------------
	// Test: Site 1 has 1 fail on MemNum 0 at X=0, Y=1, Q=3. Process MemNum 0.
	Map.Reset();
	DigitalMemoryResultM Result1FailMem0 = DIGITAL_MEM_PASS;
	DigitalBISTDataStruct DataStruct1;
	DataStruct1.Stat = StatAllSitesDone;
	UnsignedM1D Data1(1, 0);
	DataStruct1.Data = Data1;
	DataStruct1.Data[SITE_1][0] = 0x80080000;
	DIGITAL.ProcessMemoryBISTData (DataStruct1, Map, COLLECT_RESET, FrameDescriptor1, MemoryNumber0, Result1FailMem0);
	CHECK(Result1FailMem0[SITE_1] == DIGITAL_MEM_FAIL);
	CHECK(Result1FailMem0[SITE_2] == DIGITAL_MEM_PASS);
	CHECK_EQUAL( 1, Map.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));	
	CHECK_EQUAL( 0, Map.GetNumberOfRawFails( SITE_2, BITMAP_LOGICAL ));
	sparseS1 = Map.GetRawFails( SITE_1, BITMAP_LOGICAL, -1);
	CHECK_EQUAL( 1, sparseS1.NumRecords );
	if (sparseS1.NumRecords == 1) {
	    CHECK_EQUAL( 0, sparseS1.XVals[0] );
	    CHECK_EQUAL( 1, sparseS1.YVals[0] );
	    CHECK_EQUAL( 0, sparseS1.ZVals[0] );
	    CHECK_EQUAL( 3, sparseS1.QVals[0] );
	}

	//----------------------------------------------
	// Test: Site 1 has 1 fail on MemNum 0 at X=0, Y=1, Q=3. Process MemNum 1.
	Map.Reset();
	DigitalMemoryResultM Result0FailMem1 = DIGITAL_MEM_PASS;
	DIGITAL.ProcessMemoryBISTData (DataStruct1, Map, COLLECT_RESET, FrameDescriptor1, MemoryNumber1, Result0FailMem1);
	CHECK(Result0FailMem1[SITE_1] == DIGITAL_MEM_PASS);
	CHECK(Result0FailMem1[SITE_2] == DIGITAL_MEM_PASS);
	CHECK_EQUAL( 0, Map.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));	
	CHECK_EQUAL( 0, Map.GetNumberOfRawFails( SITE_2, BITMAP_LOGICAL ));
	sparseS1 = Map.GetRawFails( SITE_1, BITMAP_LOGICAL, -1);
	CHECK_EQUAL( 0, sparseS1.NumRecords );

	//----------------------------------------------
	// Test: Site 1 has 3 fails on MemNum 0 and 2 fails on MemNum 1.
	Map.Reset();
	DigitalMemoryResultM Result3FailsMem0 = DIGITAL_MEM_PASS;
	DigitalMemoryResultM Result2FailsMem1 = DIGITAL_MEM_PASS;

	DigitalBISTDataStruct DataStruct3FailsMem0And2FailsMem1;
	DataStruct3FailsMem0And2FailsMem1.Stat = StatAllSitesDone;
	UnsignedM1D Data3FailsMem0And2FailsMem1(5, 0);
	DataStruct3FailsMem0And2FailsMem1.Data = Data3FailsMem0And2FailsMem1;

	DataStruct3FailsMem0And2FailsMem1.Data[SITE_1][0] = 0x80080000; // X0 Y1 Q3 M0
	DataStruct3FailsMem0And2FailsMem1.Data[SITE_1][1] = 0x18140000; // X3 Y2 Q1 M0
	DataStruct3FailsMem0And2FailsMem1.Data[SITE_1][2] = 0x38420000; // X7 Y8 Q2 M0
	DataStruct3FailsMem0And2FailsMem1.Data[SITE_1][3] = 0x81100000; // X0 Y2 Q3 M1
	DataStruct3FailsMem0And2FailsMem1.Data[SITE_1][4] = 0x81080000; // X0 Y1 Q3 M1

	DIGITAL.ProcessMemoryBISTData (DataStruct3FailsMem0And2FailsMem1, Map, COLLECT_RESET, FrameDescriptor1, MemoryNumber0, Result3FailsMem0);
	CHECK(Result3FailsMem0[SITE_1] == DIGITAL_MEM_FAIL);
	CHECK(Result3FailsMem0[SITE_2] == DIGITAL_MEM_PASS);
	CHECK_EQUAL( 3, Map.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));	
	CHECK_EQUAL( 0, Map.GetNumberOfRawFails( SITE_2, BITMAP_LOGICAL ));
	sparseS1 = Map.GetRawFails( SITE_1, BITMAP_LOGICAL, -1);
	CHECK_EQUAL( 3, sparseS1.NumRecords );
	if (sparseS1.NumRecords == 3) {          // Sparse is sorted by Q, X, Y, Z
	    CHECK_EQUAL( 3, sparseS1.XVals[0] ); // X3 Y2 Q1 M0
	    CHECK_EQUAL( 2, sparseS1.YVals[0] );
	    CHECK_EQUAL( 0, sparseS1.ZVals[0] );
	    CHECK_EQUAL( 1, sparseS1.QVals[0] );

	    CHECK_EQUAL( 7, sparseS1.XVals[1] ); // X7 Y8 Q2 M0
	    CHECK_EQUAL( 8, sparseS1.YVals[1] );
	    CHECK_EQUAL( 0, sparseS1.ZVals[1] );
	    CHECK_EQUAL( 2, sparseS1.QVals[1] );

	    CHECK_EQUAL( 0, sparseS1.XVals[2] ); // X0 Y1 Q3 M0
	    CHECK_EQUAL( 1, sparseS1.YVals[2] );
	    CHECK_EQUAL( 0, sparseS1.ZVals[2] );
	    CHECK_EQUAL( 3, sparseS1.QVals[2] );
	}

	DIGITAL.ProcessMemoryBISTData (DataStruct3FailsMem0And2FailsMem1, Map, COLLECT_RESET, FrameDescriptor1, MemoryNumber1, Result2FailsMem1);
	CHECK(Result2FailsMem1[SITE_1] == DIGITAL_MEM_FAIL);
	CHECK(Result2FailsMem1[SITE_2] == DIGITAL_MEM_PASS);
	CHECK_EQUAL( 2, Map.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));	
	CHECK_EQUAL( 0, Map.GetNumberOfRawFails( SITE_2, BITMAP_LOGICAL ));
	sparseS1 = Map.GetRawFails( SITE_1, BITMAP_LOGICAL, -1);
	CHECK_EQUAL( 2, sparseS1.NumRecords );
	if (sparseS1.NumRecords == 2) {          // Sparse is sorted by Q, X, Y, Z
	    CHECK_EQUAL( 0, sparseS1.XVals[0] ); // X0 Y1 Q3 M1
	    CHECK_EQUAL( 1, sparseS1.YVals[0] );
	    CHECK_EQUAL( 0, sparseS1.ZVals[0] );
	    CHECK_EQUAL( 3, sparseS1.QVals[0] );

	    CHECK_EQUAL( 0, sparseS1.XVals[1] ); // X0 Y2 Q3 M1
	    CHECK_EQUAL( 2, sparseS1.YVals[1] );
	    CHECK_EQUAL( 0, sparseS1.ZVals[1] );
	    CHECK_EQUAL( 3, sparseS1.QVals[1] );
	}

	//----------------------------------------------
	// Test: Stat: 1 Site Done 1 Site None
	Map.Reset();
	DigitalMemoryResultM ResultOneSiteDoneOneSiteNone = DIGITAL_MEM_PASS;

	DigitalBISTDataStruct DataStructOneSiteDoneOneSiteNone;
	DigitalBISTStatusM StatOneSiteDoneOneSiteNone(DIGITAL_BIST_DONE);
	UnsignedM1D DataOneSiteDoneOneSiteNone(1, 0);

	DataStructOneSiteDoneOneSiteNone.Stat = StatOneSiteDoneOneSiteNone;
	DataStructOneSiteDoneOneSiteNone.Stat[SITE_2] = DIGITAL_BIST_NONE;

	DataStructOneSiteDoneOneSiteNone.Data = DataOneSiteDoneOneSiteNone;
	DataStructOneSiteDoneOneSiteNone.Data[SITE_1][0] = 0x80080000;

	DIGITAL.ProcessMemoryBISTData (DataStructOneSiteDoneOneSiteNone, Map, COLLECT_RESET, FrameDescriptor1, MemoryNumber0, ResultOneSiteDoneOneSiteNone);
	CHECK(ResultOneSiteDoneOneSiteNone[SITE_1] == DIGITAL_MEM_FAIL);
	CHECK(ResultOneSiteDoneOneSiteNone[SITE_2] == DIGITAL_MEM_PASS);
	CHECK_EQUAL( 1, Map.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));	
	CHECK_EQUAL( 0, Map.GetNumberOfRawFails( SITE_2, BITMAP_LOGICAL ));
	sparseS1 = Map.GetRawFails( SITE_1, BITMAP_LOGICAL, -1);
	CHECK_EQUAL( 1, sparseS1.NumRecords );
	if (sparseS1.NumRecords == 1) {
	    CHECK_EQUAL( 0, sparseS1.XVals[0] );
	    CHECK_EQUAL( 1, sparseS1.YVals[0] );
	    CHECK_EQUAL( 0, sparseS1.ZVals[0] );
	    CHECK_EQUAL( 3, sparseS1.QVals[0] );
	}

	//----------------------------------------------
	// Test: Stat: 1 Site Has 1 Fail with Timeout
	Map.Reset();
	DigitalMemoryResultM ResultOneSite1FailWithTimeout = DIGITAL_MEM_PASS;

	DigitalBISTDataStruct DataStructOneSite1FailWithTimeout;
	DigitalBISTStatusM StatOneSite1FailWithTimeout(DIGITAL_BIST_DONE);
	UnsignedM1D DataOneSite1FailWithTimeout(1, 0);

	DataStructOneSite1FailWithTimeout.Stat = StatOneSite1FailWithTimeout;
	DataStructOneSite1FailWithTimeout.Stat[SITE_1] = DIGITAL_BIST_TIMEOUT;

	DataStructOneSite1FailWithTimeout.Data = DataOneSite1FailWithTimeout;
	DataStructOneSite1FailWithTimeout.Data[SITE_1][0] = 0x80080000;

	DIGITAL.ProcessMemoryBISTData (DataStructOneSite1FailWithTimeout, Map, COLLECT_RESET, FrameDescriptor1, MemoryNumber0, ResultOneSite1FailWithTimeout);
	CHECK(ResultOneSite1FailWithTimeout[SITE_1] == DIGITAL_MEM_TIMEOUT);
	CHECK(ResultOneSite1FailWithTimeout[SITE_2] == DIGITAL_MEM_PASS);
	CHECK_EQUAL( 1, Map.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));	
	CHECK_EQUAL( 0, Map.GetNumberOfRawFails( SITE_2, BITMAP_LOGICAL ));
	sparseS1 = Map.GetRawFails( SITE_1, BITMAP_LOGICAL, -1);
	CHECK_EQUAL( 1, sparseS1.NumRecords );
	if (sparseS1.NumRecords == 1) {
	    CHECK_EQUAL( 0, sparseS1.XVals[0] );
	    CHECK_EQUAL( 1, sparseS1.YVals[0] );
	    CHECK_EQUAL( 0, sparseS1.ZVals[0] );
	    CHECK_EQUAL( 3, sparseS1.QVals[0] );
	}
    }
    ev_RunTime.Zap();
}

// *****************************************************************************

TEST(ProcessMemoryBISTDataFail)
{
    UnitTestSetupObjects utso (Setup1);
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
    CHECK(utso.Valid());
    if (utso.Valid()) {

	//----------------------------------------------
	// Notes:
	// Enable Datalog for debug output

	//----------------------------------------------
	// Shared variables
	BitMap Map("BM1");
	Map.SetMemoryDescriptor("MD2");
	const UnsignedS MemoryNumber0 = 0;
	const UnsignedS MemoryNumber1 = 1;
	const DigitalBISTStatusM StatAllSitesDone(DIGITAL_BIST_DONE);
	DigitalBISTDataStruct DataStructEmpty;
	DataStructEmpty.Stat = StatAllSitesDone;

	//----------------------------------------------
	// Test: No XYDQ
	const StringS FrameDescriptorNoXYDQ = 
	    " M1, M0";

	Map.Reset();
	DigitalMemoryResultM ResultNoXYDQ = DIGITAL_MEM_PASS;
	DIGITAL.ProcessMemoryBISTData (DataStructEmpty, Map, COLLECT_RESET, FrameDescriptorNoXYDQ, MemoryNumber0, ResultNoXYDQ);
	CHECK(ResultNoXYDQ == DIGITAL_MEM_FAIL);
	CHECK_EQUAL( 0, Map.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));

	//----------------------------------------------
	// Test: Invalid Char
	const StringS FrameDescriptorInvalidChar = 
	    " X1, X0, Y1, W0, Y0, M0, D0, Q1, Q0";

	Map.Reset();
	DigitalMemoryResultM ResultInvalidChar = DIGITAL_MEM_PASS;
	DIGITAL.ProcessMemoryBISTData (DataStructEmpty, Map, COLLECT_RESET, FrameDescriptorInvalidChar, MemoryNumber0, ResultInvalidChar);
	CHECK(ResultInvalidChar == DIGITAL_MEM_FAIL);
	CHECK_EQUAL( 0, Map.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));

	//----------------------------------------------
	// Test: Too Many X
	const StringS FrameDescriptorTooManyX = 
	    " X16, X15, X14, X13, X12, X11, X10, X9, X8, X7, X6, X5, X4, X3, X2, X1, X0"
	    "  Y0,  M0,  Q0";

	Map.Reset();
	DigitalMemoryResultM ResultTooManyX = DIGITAL_MEM_PASS;
	DIGITAL.ProcessMemoryBISTData (DataStructEmpty, Map, COLLECT_RESET, FrameDescriptorTooManyX, MemoryNumber0, ResultTooManyX);
	CHECK(ResultTooManyX == DIGITAL_MEM_FAIL);
	CHECK_EQUAL( 0, Map.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));

	//----------------------------------------------
	// Test: Too Many Y
	const StringS FrameDescriptorTooManyY = 
	    " Y16, Y15, Y14, Y13, Y12, Y11, Y10, Y9, Y8, Y7, Y6, Y5, Y4, Y3, Y2, Y1, Y0"
	    "  X0,  M0,  Q0";

	Map.Reset();
	DigitalMemoryResultM ResultTooManyY = DIGITAL_MEM_PASS;
	DIGITAL.ProcessMemoryBISTData (DataStructEmpty, Map, COLLECT_RESET, FrameDescriptorTooManyY, MemoryNumber0, ResultTooManyY);
	CHECK(ResultTooManyY == DIGITAL_MEM_FAIL);
	CHECK_EQUAL( 0, Map.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));

	//----------------------------------------------
	// Test: Too Many M
	const StringS FrameDescriptorTooManyM = 
	    " M32, M31, M30, M29, M28, M27, M26, M25, M24, M23, M22, M21, M20, M19, M18, M17, M16,"
	    " M15, M14, M13, M12, M11, M10,  M9,  M8,  M7,  M6,  M5,  M4,  M3,  M2,  M1,  M0,"
	    "  X0,  Y0,  Q0";

	Map.Reset();
	DigitalMemoryResultM ResultTooManyM = DIGITAL_MEM_PASS;
	DIGITAL.ProcessMemoryBISTData (DataStructEmpty, Map, COLLECT_RESET, FrameDescriptorTooManyM, MemoryNumber0, ResultTooManyM);
	CHECK(ResultTooManyM == DIGITAL_MEM_FAIL);
	CHECK_EQUAL( 0, Map.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));

	//----------------------------------------------
	// Test: Too Many D
	const StringS FrameDescriptorTooManyD = 
	    " D8, D7, D6, D5, D4, D3, D2, D1, D0"
	    " X0, Y0, M0";

	Map.Reset();
	DigitalMemoryResultM ResultTooManyD = DIGITAL_MEM_PASS;
	DIGITAL.ProcessMemoryBISTData (DataStructEmpty, Map, COLLECT_RESET, FrameDescriptorTooManyD, MemoryNumber0, ResultTooManyD);
	CHECK(ResultTooManyD == DIGITAL_MEM_FAIL);
	CHECK_EQUAL( 0, Map.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));

	//----------------------------------------------
	// Test: Too Many Q
	const StringS FrameDescriptorTooManyQ = 
	    "  NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,   M0,   NA,   NA,"
	    "  NA,   NA,   X3,   X2,   X1,   X0, Q257, Q256, Q255, Q254, Q253, Q252, Q251, Q250, Q249, Q248,"
	    "Q247, Q246, Q245, Q244, Q243, Q242, Q241, Q240, Q239, Q238, Q237, Q236, Q235, Q234, Q233, Q232,"
	    "Q231, Q230, Q229, Q228, Q227, Q226, Q225, Q224, Q223, Q222, Q221, Q220, Q219, Q218, Q217, Q216,"
	    "Q215, Q214, Q213, Q212, Q211, Q210, Q209, Q208, Q207, Q206, Q205, Q204, Q203, Q202, Q201, Q200," 
	    "Q199, Q198, Q197, Q196, Q195, Q194, Q193, Q192, Q191, Q190, Q189, Q188, Q187, Q186, Q185, Q184,"
	    "Q183, Q182, Q181, Q180, Q179, Q178, Q177, Q176, Q175, Q174, Q173, Q172, Q171, Q170, Q169, Q168," 
	    "Q167, Q166, Q165, Q164, Q163, Q162, Q161, Q160, Q159, Q158, Q157, Q156, Q155, Q154, Q153, Q152," 
	    "Q151, Q150, Q149, Q148, Q147, Q146, Q145, Q144, Q143, Q142, Q141, Q140, Q139, Q138, Q137, Q136," 
	    "Q135, Q134, Q133, Q132, Q131, Q130, Q129, Q128, Q127, Q126, Q125, Q124, Q123, Q122, Q121, Q120," 
	    "Q119, Q118, Q117, Q116, Q115, Q114, Q113, Q112, Q111, Q110, Q109, Q108, Q107, Q106, Q105, Q104," 
	    "Q103, Q102, Q101, Q100,  Q99,  Q98,  Q97,  Q96,  Q95,  Q94,  Q93,  Q92,  Q91,  Q90,  Q89,  Q88,"  
	    " Q87,  Q86,  Q85,  Q84,  Q83,  Q82,  Q81,  Q80,  Q79,  Q78,  Q77,  Q76,  Q75,  Q74,  Q73,  Q72,"  
	    " Q71,  Q70,  Q69,  Q68,  Q67,  Q66,  Q65,  Q64,  Q63,  Q62,  Q61,  Q60,  Q59,  Q58,  Q57,  Q56,"  
	    " Q55,  Q54,  Q53,  Q52,  Q51,  Q50,  Q49,  Q48,  Q47,  Q46,  Q45,  Q44,  Q43,  Q42,  Q41,  Q40,"  
	    " Q39,  Q38,  Q37,  Q36,  Q35,  Q34,  Q33,  Q32,  Q31,  Q30,  Q29,  Q28,  Q27,  Q26,  Q25,  Q24," 
	    " Q23,  Q22,  Q21,  Q20,  Q19,  Q18,  Q17,  Q16,  Q15,  Q14,  Q13,  Q12,  Q11,  Q10,   Q9,   Q8,"   
	    "  Q7,   Q6,   Q5,   Q4,   Q3,   Q2,   Q1,   Q0,   NA,   NA,   NA,   NA,   NA,   NA";

	Map.Reset();
	DigitalMemoryResultM ResultTooManyQ = DIGITAL_MEM_PASS;
	DIGITAL.ProcessMemoryBISTData (DataStructEmpty, Map, COLLECT_RESET, FrameDescriptorTooManyQ, MemoryNumber0, ResultTooManyQ);
	CHECK(ResultTooManyQ == DIGITAL_MEM_FAIL);
	CHECK_EQUAL( 0, Map.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));
    }
    ev_RunTime.Zap();
}

// ***************************************************************************** 

static void GenScanFails(int num, std::set<std::pair<unsigned int, int> > &fails)
{
    static std::vector<int> pgids;
    if (pgids.empty()) {
       pgids.resize(2, -1);
       pgids[0] = UTL_GetPgidFromPinM("P08");
       pgids[1] = UTL_GetPgidFromPinM("P24");
    }
    static std::vector<unsigned int> cycles;
    if (cycles.empty()) {
        int offs = 3;
        for (int sv = 0; sv < 8; sv++) {
            for (int ii = 0; ii < 80; ii++)
                cycles.push_back(offs++);
            offs += 2;		// two parallel vectors
        }
    }
    int max = (num < 1280) ? num : 1280;
    int nfails = 0;
    while(nfails < max) {
        int next = rand();
        std::pair<unsigned int, int> f1(cycles[(next >> 1) % cycles.size()], pgids[next % pgids.size()]);
        if (fails.find(f1) == fails.end()) {
            fails.insert(f1);
            nfails++;
        }
    }
}

static int find_loc(const UnsignedS1D &arr, unsigned int val)
{
    int len = arr.GetSize();
    for (int ii = 0; ii < len; ii++)
        if (arr[ii] == val)
            return ii;
    return -1;
}

TEST(ScanFailCache)
{
    int d96_hwtype = UTL_RESOURCE_MANAGER::instance() -> GetHardwareType("DD1096_32");
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
    if (setup != NULL) {
	((BaseSymbol *)setup) -> ExecPrep();
	setup -> RegisterPatSetup();
        UTLDigitalScanFailCache &SCache = *(UTLDigitalScanFailCache::instance());
        UTLDigitalSlice slice(0, 1);
        UTLDigitalDlogCache &FuncCache = *(UTLDigitalDlogCache::instance());
        PatternSetup seq1 = RunTime.GetActivePatternSetup();
        CHECK(seq1.Valid());
        PatternBurst b1 = DSTh5;
        CHECK(b1.Valid());
        Pattern p1 = ScanPat1;
        CHECK(p1.Valid());
       int p8_pgid = UTL_GetPgidFromPinM("P08");
       int p24_pgid = UTL_GetPgidFromPinM("P24");

        static int num_fails[] = { 10, 100, 200, 500, 1000 };
        for (int tn = 0; tn < sizeof(num_fails)/sizeof(num_fails[0]); tn++) {
            bool stat1 = UTLBurstExecSupport::ActivateBurst(Th5, "Dummy1", 20, true, 0, UTL::DIGITAL_COLLECT_SCAN, num_fails[tn]);		// point to Th5 which contains ScanPat1
            CHECK(SCache.ScanFailsAvailable() == false);
            CHECK(SCache.GetMaxFailCycles() == num_fails[tn]);
            UTLDigitalScanFailSliceCache &Cache = *(SCache.GetDriverCache(d96_hwtype, slice));
            Cache.SetHWTypes(utl_HWAttr(d96_hwtype));
            std::vector<std::set<std::pair<unsigned int, int> > > fails(ActiveSites.GetLargestSite() + 1);
            SiteIter s1;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                GenScanFails(num_fails[tn], fails[*s1]);
                Cache.AddTotalFails(*s1, fails[*s1].size() + (10 * (*s1)));
    
                for (std::set<std::pair<unsigned int, int> >::iterator it1 = fails[*s1].begin(); it1 != fails[*s1].end(); ++it1)
                    Cache.AddFail(*s1, it1 -> first, it1 -> second);
                CHECK(SCache.GetNumFails(*s1) == fails[*s1].size());
            }
            IntM NFails;
            CHECK(SCache.StuffNumFails(NFails) == true);
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) 
                CHECK(NFails[*s1] = fails[*s1].size());
    
            UTL::DigitalScanInfoStruct rec;
            CHECK(SCache.StuffScanFails(rec) == true);
    
            CHECK(rec.BurstName == Th5);
            CHECK(rec.Burst == b1);
            CHECK(rec.Setup == seq1);
            CHECK(rec.Patterns.GetSize() == 1);
            CHECK(rec.Patterns[0] == ScanPat1);
            CHECK(rec.PatternCounts.GetSize() == 1);
            CHECK(rec.Pins.GetNumPins() >= 2);
            int p08_index = rec.Pins.Find(PinM("P08"));
            CHECK(p08_index >= 0);
            int p24_index = rec.Pins.Find(PinM("P24"));
            CHECK(p24_index >= 0);
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK(rec.TotalFails[*s1] == fails[*s1].size() + (10 * (*s1)));
                CHECK(rec.NumRecords[*s1] == fails[*s1].size());
                int numf = rec.NumRecords[*s1];
                CHECK(numf == fails[*s1].size());
                int cnt = 0;
                for (std::set<std::pair<unsigned int, int> >::iterator it1 = fails[*s1].begin(); it1 != fails[*s1].end(); ++it1) {
                    if (cnt < numf) {
                        CHECK(rec.FailCount[*s1][cnt] == it1 -> first);
                        CHECK(rec.FailPin[*s1][cnt] == ((it1 -> second == p8_pgid) ? p08_index : p24_index));
                        CHECK(rec.ExpectAlias[*s1][cnt] == ((it1 -> first & 1) ? (it1 -> second == p8_pgid) ? 'L' : 'H' : (it1 -> second == p8_pgid) ? 'H' : 'L'));
// cout << "cnt " << cnt << ": FailCount " << rec.FailCount[*s1][cnt] << " (" << it1 -> first << "), FailPin " << rec.FailPin[*s1][cnt] << " (" << ((it1 -> second == p8_pgid) ? p08_index : p24_index) << "), ExpectAlias " << rec.ExpectAlias[*s1][cnt] << " (" << ((it1 -> first & 1) ? (it1 -> second == p8_pgid) ? 'L' : 'H' : (it1 -> second == p8_pgid) ? 'H' : 'L') << "), ScanReg " << rec.ScanRegister[*s1][cnt] << ", ScanBit " << rec.ScanBit[*s1][cnt] << endl;
                        CHECK(rec.PatternVec[*s1][cnt] >= 0);
                        CHECK(rec.PatternVec[*s1][cnt] < p1.GetNumberOfVectors());
                        CHECK(rec.ScanRegister[*s1][cnt] > 0);
                        CHECK(rec.ScanRegister[*s1][cnt] <= 8);
                        CHECK(rec.ScanBit[*s1][cnt] > 0);
                        CHECK(rec.ScanBit[*s1][cnt] <= 80);
                    }
                    cnt++;
                }
            }
		// Test translation to FunctionalFails
            DigitalPatternInfoStruct frec;
            DigitalPatternPinStruct fprec;
            UTLDigitalDlogSliceCache *RC = FuncCache.GetResultCache();
            CHECK(RC != NULL);
            if (RC != NULL) {
                RC -> StuffPatternInfo(frec);
                RC -> StuffPatternPinInfo(fprec);
                int fp08_index = fprec.Pins.Find(PinM("P08"));
                CHECK(fp08_index >= 0);
                int fp24_index = fprec.Pins.Find(PinM("P24"));
                CHECK(fp24_index >= 0);
                CHECK(frec.BurstName == rec.BurstName);
                CHECK(frec.Burst == rec.Burst);
                CHECK(frec.Setup == rec.Setup);
                CHECK(frec.Result == TM_FAIL);
                int npins = fprec.Pins.GetNumPins();
                CHECK(npins > 0);
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    CHECK(frec.NumRecords[*s1] == 5);
                    CHECK(fprec.NumRecords[*s1] == 5);
                    for (int ii = 0; ii < 5; ii++) {
                        int loc = find_loc(rec.FailCount[*s1], frec.Count[*s1][ii]);
                        CHECK(loc >= 0);
                        if (loc >= 0) {
                            CHECK(frec.Count[*s1][ii] == rec.FailCount[*s1][loc]);
                            CHECK(frec.PatternObject[*s1][ii] == p1);
                            CHECK(frec.VecOffset[*s1][ii] == rec.PatternVec[*s1][loc]);
                            CHECK(frec.SourceFile[*s1][ii] == ScanPat1);
                            CHECK(frec.SourceLine[*s1][ii] > 0);
                            CHECK(frec.ScanRegister[*s1][ii] == rec.ScanRegister[*s1][loc]);
                            CHECK(frec.ScanBit[*s1][ii] == rec.ScanBit[*s1][loc]);
        
                            CHECK(fprec.FailingPinsCount[*s1][ii] > 0);
                            int nf = (fprec.PinStatus[*s1][ii][fp08_index] == false ? 1 : 0) + (fprec.PinStatus[*s1][ii][fp24_index] == false ? 1 : 0);;
                            CHECK(fprec.FailingPinsCount[*s1][ii] == nf);
                            CHECK(fprec.DatalogChar[*s1][ii][fp08_index] == (fprec.PinStatus[*s1][ii][fp08_index] == false ? 'F' : '.'));
                            CHECK(fprec.DatalogChar[*s1][ii][fp24_index] == (fprec.PinStatus[*s1][ii][fp24_index] == false ? 'F' : '.'));
                            for (int pi = 0; pi < npins; pi++) {
                                if ((pi != fp08_index) && (pi != fp24_index)) {
                                    CHECK(fprec.PinStatus[*s1][ii][pi] == true);
                                    CHECK(fprec.DatalogChar[*s1][ii][pi] == '.');
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

// ***************************************************************************** 

// s1, 181: Count 651, Vec 23, ScanBit 75, ........F.......................................
// s2, 180: Count 656, Vec 23, ScanBit 80, ........................F.......................

static void GenScanPatFails(int site, int num, std::set<std::pair<unsigned int, int> > &fails)
{
    static std::vector<int> pgids;
    if (pgids.empty()) {
       pgids.resize(2, -1);
       pgids[0] = UTL_GetPgidFromPinM("P08");
       pgids[1] = UTL_GetPgidFromPinM("P24");
    }
    static unsigned int cycles1[] = { 651, 657, 658, 659, 660 };
    static unsigned int cycles2[] = { 61, 480, 651, 657, 659 };
    if (site == 1) {
        for (int ii = 0; ii < sizeof(cycles1)/sizeof(unsigned int); ii++) {
            std::pair<unsigned int, int> f1(cycles1[ii], pgids[0]);
            fails.insert(f1);
            std::pair<unsigned int, int> f2(cycles1[ii], pgids[1]);
            fails.insert(f2);
        }
    }
    else {
        for (int ii = 0; ii < sizeof(cycles2)/sizeof(unsigned int); ii++) {
            std::pair<unsigned int, int> f1(cycles2[ii], pgids[0]);
            fails.insert(f1);
            std::pair<unsigned int, int> f2(cycles2[ii], pgids[1]);
            fails.insert(f2);
        }
    }
}

TEST(EnhancedAliasChars)
{
    int d96_hwtype = UTL_RESOURCE_MANAGER::instance() -> GetHardwareType("DD1096_32");
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
    if (setup != NULL) {
        bool save1 = EV_CURTP -> GetFuncDlogPinsEnable();
        bool save2 = EV_CURTP -> GetEnableEnhancedChars();
        EV_CURTP -> SetFuncDlogPinsEnable(true);
        EV_CURTP -> SetEnableEnhancedChars(true);
	((BaseSymbol *)setup) -> ExecPrep();
	setup -> RegisterPatSetup();
        UTLDigitalScanFailCache &SCache = *(UTLDigitalScanFailCache::instance());
        UTLDigitalSlice slice(0, 1);
        UTLDigitalDlogCache &FuncCache = *(UTLDigitalDlogCache::instance());
        PatternSetup seq1 = RunTime.GetActivePatternSetup();
        CHECK(seq1.Valid());
        PatternBurst b1 = DSTh5;
        CHECK(b1.Valid());
        Pattern p1 = ScanPat1;
        CHECK(p1.Valid());
       int p8_pgid = UTL_GetPgidFromPinM("P08");
       int p24_pgid = UTL_GetPgidFromPinM("P24");

        static int num_fails[] = { 20 };
        for (int tn = 0; tn < sizeof(num_fails)/sizeof(num_fails[0]); tn++) {
            bool stat1 = UTLBurstExecSupport::ActivateBurst(Th5, "Dummy1", 21, true, 0, UTL::DIGITAL_COLLECT_SCAN, num_fails[tn]);		// point to Th5 which contains ScanPat1
            CHECK(SCache.ScanFailsAvailable() == false);
            CHECK(SCache.GetMaxFailCycles() == num_fails[tn]);
            UTLDigitalScanFailSliceCache &Cache = *(SCache.GetDriverCache(d96_hwtype, slice));
            Cache.SetHWTypes(utl_HWAttr(d96_hwtype));
            std::vector<std::set<std::pair<unsigned int, int> > > fails(ActiveSites.GetLargestSite() + 1);
            SiteIter s1;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                GenScanPatFails(*s1, num_fails[tn], fails[*s1]);
                Cache.AddTotalFails(*s1, fails[*s1].size() + (10 * (*s1)));
    
                for (std::set<std::pair<unsigned int, int> >::iterator it1 = fails[*s1].begin(); it1 != fails[*s1].end(); ++it1)
                    Cache.AddFail(*s1, it1 -> first, it1 -> second);
                CHECK(SCache.GetNumFails(*s1) == fails[*s1].size());
            }
            IntM NFails;
            CHECK(SCache.StuffNumFails(NFails) == true);
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) 
                CHECK(NFails[*s1] = fails[*s1].size());
    
            UTL::DigitalScanInfoStruct rec;
            CHECK(SCache.StuffScanFails(rec) == true);
    
            CHECK(rec.BurstName == Th5);
            CHECK(rec.Burst == b1);
            CHECK(rec.Setup == seq1);
            CHECK(rec.Patterns.GetSize() == 1);
            CHECK(rec.Patterns[0] == ScanPat1);
            CHECK(rec.PatternCounts.GetSize() == 1);
            CHECK(rec.Pins.GetNumPins() >= 2);
            int p08_index = rec.Pins.Find(PinM("P08"));
            CHECK(p08_index >= 0);
            int p24_index = rec.Pins.Find(PinM("P24"));
            CHECK(p24_index >= 0);
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK(rec.TotalFails[*s1] == fails[*s1].size() + (10 * (*s1)));
                CHECK(rec.NumRecords[*s1] == fails[*s1].size());
                int numf = rec.NumRecords[*s1];
                CHECK(numf == fails[*s1].size());
                int cnt = 0;
                for (std::set<std::pair<unsigned int, int> >::iterator it1 = fails[*s1].begin(); it1 != fails[*s1].end(); ++it1) {
                    if (cnt < numf) {
                        CHECK(rec.PatternVec[*s1][cnt] >= 0);
                        CHECK(rec.PatternVec[*s1][cnt] < p1.GetNumberOfVectors());
                    }
                    cnt++;
                }
            }
		// Test translation to FunctionalFails
            DigitalPatternInfoStruct frec;
            DigitalPatternPinStruct fprec;
            UTLDigitalDlogSliceCache *RC = FuncCache.GetResultCache();
            CHECK(RC != NULL);
            if (RC != NULL) {
                RC -> StuffPatternInfo(frec);
                RC -> StuffPatternPinInfo(fprec);
                int fp08_index = fprec.Pins.Find(PinM("P08"));
                CHECK(fp08_index >= 0);
                int fp24_index = fprec.Pins.Find(PinM("P24"));
                CHECK(fp24_index >= 0);
                CHECK(frec.BurstName == rec.BurstName);
                CHECK(frec.Burst == rec.Burst);
                CHECK(frec.Setup == rec.Setup);
                CHECK(frec.Result == TM_FAIL);
                int npins = fprec.Pins.GetNumPins();
                CHECK(npins > 0);
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    CHECK(frec.NumRecords[*s1] == 5);
                    CHECK(fprec.NumRecords[*s1] == 5);
                    for (int ii = 0; ii < 5; ii++) {
// fprintf(stdout, "s%d, %d: Count %3d, Vec %2d, ScanBit %2d, %s\n", *s1, ii, frec.Count[*s1][ii], frec.VecOffset[*s1][ii], frec.ScanBit[*s1][ii], (const char *)fprec.DatalogChar[*s1][ii]);
                        int loc = find_loc(rec.FailCount[*s1], frec.Count[*s1][ii]);
                        CHECK(loc >= 0);
                        if (loc >= 0) {
                            static const char *expect_str[2][5] = {
                                {  "........L...............H.......................",
                                   "........L...............H.......................",
                                   "........H...............L.......................",
                                   "........V...............M.......................",
                                   "........M...............V......................." },
                                {  "........L...............H.......................",
                                   "........H...............L.......................",
                                   "........L...............H.......................",
                                   "........L...............H.......................",
                                   "........V...............M......................." }
                            };
                            CHECK(frec.Count[*s1][ii] == rec.FailCount[*s1][loc]);
                            CHECK(frec.PatternObject[*s1][ii] == p1);
                            CHECK(frec.VecOffset[*s1][ii] == rec.PatternVec[*s1][loc]);
                            CHECK(frec.SourceFile[*s1][ii] == ScanPat1);
                            CHECK(frec.SourceLine[*s1][ii] > 0);
                            CHECK(frec.ScanRegister[*s1][ii] == rec.ScanRegister[*s1][loc]);
                            CHECK(frec.ScanBit[*s1][ii] == rec.ScanBit[*s1][loc]);
        
                            CHECK(fprec.FailingPinsCount[*s1][ii] > 0);
                            int nf = (fprec.PinStatus[*s1][ii][fp08_index] == false ? 1 : 0) + (fprec.PinStatus[*s1][ii][fp24_index] == false ? 1 : 0);;
                            CHECK(fprec.FailingPinsCount[*s1][ii] == nf);
                            CHECK(fprec.DatalogChar[*s1][ii] == expect_str[*s1 - 1][ii]);
                            static const char *expect_str2[2][5] = {
                                {  ".l.h",		// scan vector
                                   "........l...............h.......................",
                                   "........h...............l.......................",
                                   "........v...............m.......................",
                                   "........m...............v......................." },
                                {  ".l.h",		// scan vector
                                   ".h.l",		// scan vector
                                   ".l.h",		// scan vector
                                   "........l...............h.......................",
                                   "........v...............m......................." }
                            };
                            StringS dlstr;
                            StringS enhanced_chars = "lhmv";
                            CHECK(fprec.StuffComplexString(dlstr, *s1, ii, enhanced_chars) == true);
                            CHECK(dlstr == expect_str2[*s1 - 1][ii]);
                        }
                    }
                }
            }
        }
        EV_CURTP -> SetFuncDlogPinsEnable(save1);
        EV_CURTP -> SetEnableEnhancedChars(save2);
    }
}

TEST(StopIdleSegmentInfoTest)
{
    UnitTestSetupObjects utso(Setup1);
    CHECK_ABORT_FAIL(utso.Valid());

    DIGITAL.ExecutePattern(ThStopIdle);

    UTLDigitalSlice slice(0, 1);
    EV_VSegData SegData;
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
    CHECK_ABORT_FAIL(setup);

    //
    // Pattern burst stops after 18 cycles due to a STOP_IDLE instruction in the first pattern
    // We call it twice because the nvGetStartStopTime function has a cache, which had a bug in it
    // So make sure it returns the correct result the second time.
    const int stopIdleCount = 18;
    CHECK_EQUAL(FALSE, setup -> GetSegmentInfo(slice, 50, SegData)); // cycle 50 was not found, so return status is false
    CHECK_EQUAL(stopIdleCount, SegData.Count);
    CHECK_EQUAL(FALSE, setup -> GetSegmentInfo(slice, 50, SegData));
    CHECK_EQUAL(stopIdleCount, SegData.Count);
}
// *****************************************************************************
