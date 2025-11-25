////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Mark Deome
// Module:  PatSetupSupportTest.cpp
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//
////////////////////////////////////////////////////////////////////////////////

#include <RunTimeData.hxx>

#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
#include <dev/UTL_ModelSupport.h>
#include <UTL_ModelInterface.h>
#include "UTL_GenBurstExec.h"
#include "TestProg_Stage3.hxx"
#include "utl_PinML.h"
#include "UTLSureTestSupport.h"

const char *Setup1 = "DigSetup";
const char *Setup2 = "DigSetup2";
const char *Setup3 = "DigSetup3";
const char *Setup4 = "DigSetup4";
const char *LB1 = "Site2";
const char *Th1 = "Th1";
const char *Th2 = "Th2";
const char *Th3 = "Th3";
const char *Th4 = "Th4";
const char* pm_name[] = { "A15", "B15" };

const int NCyclesPat1 = 85;
const int NCyclesPat2 = 26192;

// TEST PatternSetup ******************************************************
TEST(PatternSetup)
{
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
    if (setup != NULL) {
	((BaseSymbol *)setup) -> ExecPrep();
	setup -> RegisterPatSetup();
	int cid = ev_RunTime.GetLastSpecCxt ();
	setup -> LoadTiming();

    	PatternSetup s1 = RunTime.GetActivePatternSetup();
    	CHECK(s1.Valid());
    	CHECK(s1.GetNumberOfPatternBurst() == 7);

    	UTLWFCompilerSupport wfc(s1.GetIdentifier());		// use the digital setup identifier for its wfcompiler support
	CHECK(wfc.Valid());
	CHECK(wfc.GetParentName() == Setup1);
	UTLPatternNamespaceSupport pns = wfc.GetPatternNameSpace();
	CHECK(pns.Valid());
	CHECK(pns.GetName() == "VLSI");
	CHECK(wfc.GetNumDigitalSlices() == 1);
	CHECK(wfc.GetNumDomains() == 1);
	CHECK(wfc.GetDomainId(0) == 0);
	CHECK(wfc.GetNumDataRatio(0) == 1);
	CHECK(wfc.GetDataRatio(0, 0) == 1);
	CHECK(wfc.GetPeriodRatio(0) == 1);
	CHECK(wfc.GetPeriodRatio(UTLDigitalSlice(0, 1)) == 1);
	CHECK(wfc.GetDomainRatio(0) == 1);
	CHECK(wfc.GetDomainRatio(UTLDigitalSlice(0, 1)) == 1);
            
	PinML pins = wfc.GetPins();
	CHECK(pins.Valid());
        int num_setup_pins = pins.GetNumPins();
	CHECK(num_setup_pins == 48);

        UTLDigitalSetupSupport dig1(s1.GetIdentifier());
        CHECK(dig1.Valid());
	CHECK(dig1.GetName() == Setup1);
	pns = dig1.GetPatternNameSpace();
	CHECK(pns.Valid());
	CHECK(pns.GetName() == "VLSI");
	CHECK(dig1.GetNumDigitalSlices() == 1);
	CHECK(dig1.HasHardwareMultisite() == false);
	CHECK(dig1.GetNumDomains() == 1);
	CHECK(dig1.GetDomainId(0) == 0);
	CHECK(dig1.GetNumDataRatio(0) == 1);
	CHECK(dig1.GetDataRatio(0, 0) == 1);
	CHECK(dig1.GetPeriodRatio(0) == 1);
	CHECK(dig1.GetPeriodRatio(UTLDigitalSlice(0, 1)) == 1);
	CHECK(dig1.GetDomainRatio(0) == 1);
	CHECK(dig1.GetDomainRatio(UTLDigitalSlice(0, 1)) == 1);
        CHECK(dig1.GetReferenceSlice().GetDomainId() == 0);
        CHECK(dig1.GetReferenceSlice().GetDataRatio() == 1);
        CHECK(dig1.GetReferenceSliceIndex() == 0);

	utl_IPinML iPins = UTL_GetInternalPinML( pins );
        int ii = 0, pin = 0, min_pgid = 0xFFFF, max_pgid = 0;
        for (utl_IPinMLIter it1 = iPins.Begin(NO_SITES); !it1.End(); ++it1) {
            int pin_pgid = (*it1).GetPgid();
            // std::cout << "Pin: " << pin << ", is Pgid: " << pin_pgid << std::endl;
            if (min_pgid > pin_pgid) {
                min_pgid = pin_pgid;
            }
            if (max_pgid < pin_pgid) {
                max_pgid = pin_pgid;
            }
        }
		// This test was inserted to insure the PatternSetup pin pgids don't start until after 2048.
		// The test was added in response to an issue found through a bug. The Site2 Adapterboard
		// has an array of NULL_PIN pins before the start of the valid Pattern pins. If you feel 
		// you need to change this downward please consult with Niraj to discuss the reason why.
        CHECK(min_pgid == 2048);
        CHECK(max_pgid == min_pgid+num_setup_pins-1);
        
	utl_IPinMLIter pinIter	 = iPins.Begin();
	int hwType = (*pinIter).GetHardwareType();
	for (pin = 0; pin < pins.GetNumPins(); pin++) {
	    CHECK(wfc.IsValidPinForHwType(utl_PinMCast(pins[pin]).GetPgid(), hwType) == true);		// unit test should only have this driver
	    CHECK(wfc.GetPinExpr(utl_PinMCast(pins[pin]).GetPgid()).Valid());
	}

					// test Care pin interface
	PinML Apins = wfc.GetCachedTestPins();
	CHECK(Apins.GetNumPins() == num_setup_pins);				// Care pins should show all pins due to setup
	for (ii = 0; ii < Apins.GetNumPins(); ii++)
	    CHECK(utl_PinMCast(Apins[ii]).GetPgid() == utl_PinMCast(pins[ii]).GetPgid());

	s1.SetActivePins(pins);
	Apins = wfc.GetCachedTestPins();
	CHECK(Apins == pins);

	PinML ChanB = "ChanB";
	PinML ChanC = "ChanC";
	PinML Lbus = "Lbus";
	PinML DataPins = "DataPins";
					// Check non expression based interface
	s1.SetActivePins(ChanC);
	Apins = wfc.GetCachedTestPins();
	CHECK(Apins.GetNumPins() == ChanC.GetNumPins());
	CHECK(Apins == ChanC);
					// Check single pin interface
	s1.SetActivePins(ChanC[1]);
	Apins = wfc.GetCachedTestPins();
	CHECK(Apins == ChanC[1]);
					// Check expression based interface
	s1.SetActivePins(ChanB);		// ChanB is defined as EVO_PinGroup
	Apins = wfc.GetCachedTestPins();
	CHECK(Apins.GetNumPins() == ChanB.GetNumPins());
	s1.SetActivePins(DataPins);		// DataPins is defined as EVO_PinGroup
	Apins = wfc.GetCachedTestPins();
	CHECK(Apins == DataPins);
	s1.SetActivePins(Lbus);			// Lbus is defined as EVO_PinGroup
	Apins = wfc.GetCachedTestPins();
	CHECK(Apins.GetNumPins() == Lbus.GetNumPins());

 	s1.SetActivePins(UTL_VOID);		// should reset to the Care pins
	Apins = wfc.GetCachedTestPins();
	CHECK(Apins.GetNumPins() == num_setup_pins);				// Care pins should show all pins due to setup
	for (ii = 0; ii < Apins.GetNumPins(); ii++)
	    CHECK(utl_PinMCast(Apins[ii]).GetPgid() == utl_PinMCast(pins[ii]).GetPgid());


							// test WFCGroup services
	UTLDigitalSlice slice;
	CHECK(wfc.GetNumGroups(slice) == 3);
	for (ii = 0; ii < wfc.GetNumGroups(slice); ii++) {
	    UTLWFCGroupSupport wcg = wfc.GetGroup(slice, ii);
	    CHECK(wcg.Valid());
	    CHECK(wcg.GetPins() == pins);
	    CHECK(wcg.GetGroupIndex() == ii);
	    CHECK(wcg.GetName() == ((ii == 0) ? "W0" : (ii == 2) ? "S0" : "W1"));
            std::vector<int> wftableids = wcg.GetWaveformTableIds();
            CHECK(wftableids.size() == 1);
            for (int zz = 0; zz < wftableids.size(); zz++) {
                CHECK(wftableids[zz] >= 0);
                const UNO_WaveformTable *wftable = EV_CURTP -> GetWaveformTable(wftableids[zz]);
                CHECK(wftable != NULL);
            }
	    UTL::Expression pere = wcg.GetPeriod(UTLWFCGroupSupport::VECTOR, 0);
	    CHECK(pere.Valid());
	    CHECK(pere.GetFloatValue() >= 0.0);
	    CHECK(pere.GetFloatValue() < 1.0);
	    UTLWFTNameSupport wftn = wcg.GetWFTName();
	    CHECK(wftn.Valid());
	    CHECK(strcmp(wftn.GetName(), ((ii == 0) ? "W0" : (ii == 2) ? "S0" : "W1")) == 0);
	    for (pin = 0; pin < pins.GetNumPins(); pin++) {
	    	int numgcell = wcg.GetNumGCells(utl_PinMCast(pins[pin]).GetPgid());
		CHECK(numgcell > 0);
		for (int zz = 0; zz < numgcell; zz++) {
		    UTLGCellSupport gcell = wcg.GetGCell(utl_PinMCast(pins[pin]).GetPgid(), zz);
		    CHECK(gcell.Valid());
                    int pin_pgid = utl_PinMCast(pins[pin]).GetPgid();
		    CHECK(gcell.GetWFTName(pin_pgid) == wftn);
		    CHECK(gcell.GetAlias(pin_pgid) != ' ');
		    CHECK(wcg.GetWaveformSlot(pin_pgid, zz) >= 0);
		    CHECK(wcg.GetWFCellID(pin_pgid, zz) >= 0);
                    CHECK(gcell.GetPatternNameSpace(pin_pgid).GetName() == "VLSI");
                    for (int pinb = 0; pinb < pins.GetNumPins(); pinb++) {
                        int pinb_pgid = utl_PinMCast(pins[pinb]).GetPgid();
                        UTLGCellSupport gcellb = gcell.ConvertGCell(pin_pgid, pinb_pgid);
                        CHECK(gcellb.Valid());
                        CHECK(gcellb.GetWFTName(pinb_pgid) == wftn);
		        CHECK(gcellb.GetAlias(pinb_pgid) == gcell.GetAlias(pin_pgid));
                    }
		}
	    }
							// test GWid interface
	    int ngwids = wcg.GetNumGWids();
	    CHECK(ngwids >= (ii == 2) ? 1 : 10);	// test case should have 10 but....
	    for (int zz = 0; zz < ngwids; zz++) {
	    	UTLGWidSupport gwid = wcg.GetGWid(zz);
	     	CHECK(gwid.Valid());
	    	for (pin = 0; pin < pins.GetNumPins(); pin++) {
		    CHECK(wcg.GetWaveformSlot(utl_PinMCast(pins[pin]).GetPgid(), gwid) >= 0);
		    CHECK(gwid.GetAliasGroupId(utl_PinMCast(pins[pin]).GetPgid()) >= 0);
		}
	    }
	}
	CHECK(wfc.GetGroup(slice, 3).Valid() == false);
							// test PinMode services
	for (pin = 0; pin < pins.GetNumPins(); pin++) {
	    UTLPinModeInfoSupport pm = wfc.GetPinModeInfo(utl_PinMCast(pins[pin]).GetPgid());
	    CHECK(pm.Valid());
	    PinML pins = pm.GetPinModeRowPins();
	    UTL::PINMODE_MUX mux = pm.GetMuxMode();
	    UTL::PINMODE_DIFF diff = pm.GetDiffMode();
	    UTL::PINMODE_DRIVE drv = pm.GetDriveMode();
	    UTL::PINMODE_COMPARE cmp = pm.GetCompareMode();
	    UTL::PINMODE_LOAD ld = pm.GetLoadMode();
	    UTL::PINMODE_CLOCK clk = pm.GetClockMode();
	    CHECK(mux == UTL::PMMUX_NONE);
	    CHECK(diff == UTL::PMDIF_NONE);
	    CHECK(drv == UTL::PMDRV_PATTERN);
	    CHECK(cmp == UTL::PMCMP_PATTERN);
	    CHECK(ld == UTL::PMLD_OFF);
	    CHECK(clk == PMCLK_T0);
	}
							// test CompositeCell services
	for (pin = 0; pin < pins.GetNumPins(); pin++) {
	    int num_wfs = wfc.GetNumCCells(utl_PinMCast(pins[pin]).GetPgid());
	    CHECK(num_wfs > 0);
	    std::vector<int> WFRowIds(20, -2);
	    for (int zz = 0; zz < num_wfs; zz++) {
		UTLCCellSupport ccell = wfc.GetCompositeCell(utl_PinMCast(pins[pin]).GetPgid(), zz);
	    	CHECK(ccell.Valid());
		CHECK(ccell.GetGCell().Valid());
		CHECK(ccell.GetWFCellName().Length() > 0);
		int wfcgnum = ccell.GetWFCGroupIndex();
		CHECK(wfcgnum >= 0);
		CHECK(wfcgnum < 3);
		UTLCCellSupport::UCellAliasInfoStruct ainfo = ccell.GetAliasInfo();
		CHECK(ainfo.AliasGroupId < 20);
		CHECK(ainfo.IsKap == false);
		CHECK(ainfo.Alias > '\0');
		CHECK(ainfo.WFRowId >= 0);
		CHECK((WFRowIds[ainfo.AliasGroupId] == -2) || (WFRowIds[ainfo.AliasGroupId] == ainfo.WFRowId));
		WFRowIds[ainfo.AliasGroupId] = ainfo.WFRowId;

		std::vector<std::pair<UTL_StateType, UTL::Expression> > devents;
		int num_dr = ccell.GetWaveformInfo(UTL_DriveWFType, devents);;
		CHECK(num_dr > 0);
		for (int aa = 1; aa < num_dr; aa++) {
		    CHECK(devents[aa].first > 0);
		    CHECK(devents[aa].second.Valid());
		    CHECK(devents[aa].second.GetFloatValue() >= 0.0);
		}

		std::vector<std::pair<UTL_StateType, UTL::Expression> > cevents;
		int num_cp = ccell.GetWaveformInfo(UTL_CompareWFType, cevents);;
		CHECK(num_cp == cevents.size());
	    }
	}
							// test MCL interface
	int mcl_handle = wfc.AllocateMclHandle();
	CHECK(mcl_handle >= 0);
	int hw_type = UTL_RESOURCE_MANAGER::instance() -> GetHardwareType("DD1096_32");
	CHECK(hw_type >= 0);
	Expression ee1 = Expression::Find("zt1");
	for (pin = 0; pin < pins.GetNumPins(); pin++) {
	    wfc.AddMarkerHardwareCell(mcl_handle, hw_type, -1, 0, DIG_TG1, wfc.GetPinExpr(utl_PinMCast(pins[pin]).GetPgid()), ee1, 1);
	}
	wfc.ResetMCL(mcl_handle);
								// Test TimingValidate services
	setup -> TimingValidate();
	for (pin = 0; pin < pins.GetNumPins(); pin++) {
	    int num_tr = wfc.GetNumTransitions(utl_PinMCast(pins[pin]).GetPgid());
	    CHECK(num_tr > 0);
	    int num_wfs = wfc.GetNumCCells(utl_PinMCast(pins[pin]).GetPgid());
	    UTLWFCompilerSupport::UTLTVTransition TR;
	    for (int tr = 0; tr < num_tr; tr++) {
		CHECK(wfc.GetTransition(utl_PinMCast(pins[pin]).GetPgid(), tr, TR) == true);
		CHECK(TR.FromSlot >= -1);
		CHECK(TR.FromSlot < num_wfs);
		CHECK(TR.ToSlot >= -1);
		CHECK(TR.ToSlot < num_wfs);
		CHECK(UTLPatternSupport(TR.FromPat).Valid());
		CHECK(UTLPatternSupport(TR.ToPat).Valid());
	    }
	}
		// Test the UTLDigitalSetupSupport class
	UTLDigitalSetupSupport ds1(s1.GetIdentifier());
	CHECK(ds1.Valid());
	CHECK(ds1.GetName() == Setup1);
	pns = ds1.GetPatternNameSpace();
	CHECK(pns.Valid());
	CHECK(pns.GetName() == "VLSI");
	CHECK(ds1.GetNumDigitalSlices() == 1);
	CHECK(ds1.GetNumDomains() == 1);
	CHECK(ds1.GetDomainId(0) == 0);
	CHECK(ds1.GetNumDataRatio(0) == 1);
	CHECK(ds1.GetDataRatio(0, 0) == 1);
	CHECK(ds1.GetPeriodRatio(0) == 1);
	CHECK(ds1.GetPeriodRatio(UTLDigitalSlice(0, 1)) == 1);
	CHECK(ds1.GetDomainRatio(0) == 1);
	CHECK(ds1.GetDomainRatio(UTLDigitalSlice(0, 1)) == 1);
	pins = ds1.GetPins();
	CHECK(pins.Valid());
        num_setup_pins = pins.GetNumPins();
	CHECK(num_setup_pins == 48);

	int num_pats = ds1.GetNumPatterns();
	CHECK(num_pats == 6);
	for (ii = 0; ii < num_pats; ii++) {
	    UTLPatternSupport pat = ds1.GetPattern(ii);
	    CHECK(pat.Valid());
	}
        UTL::FloatS period;
        CHECK(ds1.GetA0Period("SyncRef1", period));
        CHECK_CLOSE(period, 100e-9, 1e-9);

    }
    ev_RunTime.Zap();
}

// ***************************************************************************** 

TEST(PatternBurst1)
{
	int ii = 0;
	EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
	if (setup != NULL) {
		((BaseSymbol *)setup) -> ExecPrep();
		setup -> RegisterPatSetup();
		int cid = ev_RunTime.GetLastSpecCxt ();
		setup -> LoadTiming();
		setup -> EvaluatePatternExecs();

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
                                EV_Plid startLabel = Expr("VPat2.Format2").GetPlid();
                                CHECK(setup -> GetSegmentInfo(slice, startLabel, SegData) == TRUE);
                                CHECK(SegData.Count == 74);
                                CHECK(SegData.Offset == 11);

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
                                EV_Plid startLabel = Expr("VPat2.Format2").GetPlid();
                                CHECK(setup -> GetSegmentInfo(slice, startLabel, SegData) == TRUE);
                                CHECK_EQUAL(cycle_num, SegData.Count);
                                CHECK_EQUAL(11, SegData.Offset);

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
	if (setup != NULL) {
		((BaseSymbol *)setup) -> ExecPrep();
		setup -> RegisterPatSetup();
		int cid = ev_RunTime.GetLastSpecCxt ();
		setup -> LoadTiming();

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
                                EV_Plid startLabel = Expr("VPat2.Format2").GetPlid();
                                CHECK(setup -> GetSegmentInfo(slice, startLabel, SegData) == TRUE);
                                CHECK(SegData.Count == 74);
                                CHECK(SegData.Offset == 11);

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
                                EV_Plid startLabel = Expr("VPat2.Format2").GetPlid();
                                CHECK(setup -> GetSegmentInfo(slice, startLabel, SegData) == TRUE);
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

// TEST PatternSetup ******************************************************
TEST(PatternSetup2)
{
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup2);
    if (setup != NULL) {
	((BaseSymbol *)setup) -> ExecPrep();
	setup -> RegisterPatSetup();
	int cid = ev_RunTime.GetLastSpecCxt ();
	setup -> LoadTiming();

    	PatternSetup s1 = RunTime.GetActivePatternSetup();
    	CHECK(s1.Valid());
    	CHECK(s1.GetNumberOfPatternBurst() == 4);

    	UTLWFCompilerSupport wfc(s1.GetIdentifier());		// use the digital setup identifier for its wfcompiler support
	CHECK(wfc.Valid());
	CHECK(wfc.GetParentName() == Setup2);
	UTLPatternNamespaceSupport pns = wfc.GetPatternNameSpace();
	CHECK(pns.Valid());
	CHECK(pns.GetName() == "VLSI");
	CHECK(wfc.GetNumDigitalSlices() == 1);
	CHECK(wfc.GetNumDomains() == 1);
	CHECK(wfc.GetDomainId(0) == 0);
	CHECK(wfc.GetNumDataRatio(0) == 1);
	CHECK(wfc.GetDataRatio(0, 0) == 1);
	PinML pins = wfc.GetPins();
	CHECK(pins.Valid());
	CHECK(pins.GetNumPins() == 48);

        UTLDigitalSetupSupport dig1(s1.GetIdentifier());
        CHECK(dig1.Valid());
	CHECK(dig1.GetName() == Setup2);
	pns = dig1.GetPatternNameSpace();
	CHECK(pns.Valid());
	CHECK(pns.GetName() == "VLSI");
	CHECK(dig1.GetNumDigitalSlices() == 1);
	CHECK(dig1.HasHardwareMultisite() == false);
	CHECK(dig1.GetNumDomains() == 1);
	CHECK(dig1.GetDomainId(0) == 0);
	CHECK(dig1.GetNumDataRatio(0) == 1);
	CHECK(dig1.GetDataRatio(0, 0) == 1);
	CHECK(dig1.GetPeriodRatio(0) == 1);
	CHECK(dig1.GetPeriodRatio(UTLDigitalSlice(0, 1)) == 1);
	CHECK(dig1.GetDomainRatio(0) == 1);
	CHECK(dig1.GetDomainRatio(UTLDigitalSlice(0, 1)) == 1);
        CHECK(dig1.GetReferenceSlice().GetDomainId() == 0);
        CHECK(dig1.GetReferenceSlice().GetDataRatio() == 1);
        CHECK(dig1.GetReferenceSliceIndex() == 0);

	utl_IPinML		iPins	 = UTL_GetInternalPinML( pins );
	utl_IPinMLIter	pinIter	 = iPins.Begin();
	int		  		hwType   = (*pinIter).GetHardwareType();
	int ii = 0, pin = 0;
	for (pin = 0; pin < pins.GetNumPins(); pin++) {
	    CHECK(wfc.IsValidPinForHwType(utl_PinMCast(pins[pin]).GetPgid(), hwType) == true);		// unit test should only have this driver
	    CHECK(wfc.GetPinExpr(utl_PinMCast(pins[pin]).GetPgid()).Valid());
	}
		// Test the UTLDigitalSetupSupport class
	UTLDigitalSetupSupport ds2(s1.GetIdentifier());
	CHECK(ds2.Valid());
	CHECK(ds2.GetName() == Setup2);
	pns = ds2.GetPatternNameSpace();
	CHECK(pns.Valid());
	CHECK(pns.GetName() == "VLSI");
	CHECK(ds2.GetNumDigitalSlices() == 1);
	CHECK(ds2.GetNumDomains() == 1);
	CHECK(ds2.GetDomainId(0) == 0);
	CHECK(ds2.GetNumDataRatio(0) == 1);
	CHECK(ds2.GetDataRatio(0, 0) == 1);
	CHECK(ds2.GetPeriodRatio(0) == 1);
	CHECK(ds2.GetPeriodRatio(UTLDigitalSlice(0, 1)) == 1);
	CHECK(ds2.GetDomainRatio(0) == 1);
	CHECK(ds2.GetDomainRatio(UTLDigitalSlice(0, 1)) == 1);
	pins = ds2.GetPins();
	CHECK(pins.Valid());
        int num_setup_pins = pins.GetNumPins();
	CHECK(num_setup_pins == 48);

	int num_pats = ds2.GetNumPatterns();
	CHECK(num_pats == 2);
	for (ii = 0; ii < num_pats; ii++) {
	    UTLPatternSupport pat = ds2.GetPattern(ii);
	    CHECK(pat.Valid());
	}

							// test WFCGroup services (W0: User input in period, W1: User input in frequency)
	UTLDigitalSlice slice;
	CHECK(wfc.GetNumGroups(slice) == 2);
	for (ii = 0; ii < wfc.GetNumGroups(slice); ii++) {
	    UTLWFCGroupSupport wcg = wfc.GetGroup(slice, ii);
	    CHECK(wcg.Valid());
	    CHECK(wcg.GetPins() == pins);
	    CHECK(wcg.GetGroupIndex() == ii);
	    CHECK(wcg.GetName() == ((ii == 0) ? "W0" : "W1"));
            std::vector<int> wftableids = wcg.GetWaveformTableIds();
            CHECK(wftableids.size() == 1);
            for (int zz = 0; zz < wftableids.size(); zz++) {
                CHECK(wftableids[zz] >= 0);
                const UNO_WaveformTable *wftable = EV_CURTP -> GetWaveformTable(wftableids[zz]);
                CHECK(wftable != NULL);
            }
	    UTL::Expression pere = wcg.GetPeriod(UTLWFCGroupSupport::VECTOR, 0);
	    CHECK(pere.Valid());
	    CHECK(pere.GetFloatValue() >= 0.0);
	    CHECK(pere.GetFloatValue() < 1.0);
	    UTLWFTNameSupport wftn = wcg.GetWFTName();
	    CHECK(wftn.Valid());
	    CHECK(strcmp(wftn.GetName(), ((ii == 0) ? "W0" : "W1")) == 0);
	}
    }
}

// ***************************************************************************** 

TEST(PatternBurst2)			// Setup2 uses Inherited PatternBurst objects
{
	int ii = 0;
	EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup2);
	if (setup != NULL) {
		((BaseSymbol *)setup) -> ExecPrep();
		setup -> RegisterPatSetup();
		int cid = ev_RunTime.GetLastSpecCxt ();
		setup -> LoadTiming();
		setup -> EvaluatePatternExecs();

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
	EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup2);		// Setup2 uses inherited PatternRows
	if (setup != NULL) {
		((BaseSymbol *)setup) -> ExecPrep();
		setup -> RegisterPatSetup();
		int cid = ev_RunTime.GetLastSpecCxt ();
		setup -> LoadTiming();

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
                                EV_Plid startLabel = Expr("VPat2.Format2").GetPlid();
                                CHECK(setup -> GetSegmentInfo(slice, startLabel, SegData) == TRUE);
                                CHECK(SegData.Count == 74);
                                CHECK(SegData.Offset == 11);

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
                                EV_Plid startLabel = Expr("VPat2.Format2").GetPlid();
                                CHECK(setup -> GetSegmentInfo(slice, startLabel, SegData) == TRUE);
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

TEST(NamespaceAndAliasMap) 
{
	int ii = 0;
	EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
	if (setup != NULL) {
		((BaseSymbol *)setup) -> ExecPrep();
		setup -> RegisterPatSetup();
		int cid = ev_RunTime.GetLastSpecCxt ();
		setup -> LoadTiming();

	    	PatternSetup s1 = RunTime.GetActivePatternSetup();
	    	CHECK(s1.Valid());
		UTLWFCompilerSupport wfc(s1.GetIdentifier());		// use the digital setup identifier for its wfcompiler support
		CHECK(wfc.Valid());
		CHECK(wfc.GetParentName() == Setup1);
		UTLPatternNamespaceSupport pns = wfc.GetPatternNameSpace();
		CHECK(pns.Valid());
		CHECK(pns.GetName() == "VLSI");
		CHECK(pns.GetNumDomains() == 1);
		CHECK(pns.GetDomainId(0) == 0);
		CHECK(pns.GetPeriodRatio(0) == 1);
		CHECK(pns.GetPeriodRatio(UTLDigitalSlice(0, 1)) == 1);
		CHECK(pns.GetDomainRatio(0) == 1);
		CHECK(pns.GetDomainRatio(UTLDigitalSlice(0, 1)) == 1);
		CHECK(pns.GetNumDataRatio(0) == 1);
		CHECK(pns.GetDataRatio(0, 0) == 1);
		int num_ns_pins = pns.GetPins().GetNumPins();
		CHECK(num_ns_pins == 48);
		CHECK(pns.GetPins(UTLDigitalSlice(pns.GetDomainId(0), pns.GetDataRatio(0, 0))).GetNumPins() == 48);

                int handle = pns.AllocateLocalPinGroupExpression();
		CHECK(handle >= 0);
		Expression ee = pns.GetLocalExpression(handle);
                CHECK(ee.Valid());
                CHECK(pns.ChangeLocalExpression(handle, "P00+P01"));
		ee = pns.GetLocalExpression(handle);
                CHECK(ee.Valid());
		CHECK(ee.GetType() == SV_PIN);
		PinML ee_pins = ee.GetPinValue();
		CHECK(ee_pins.GetNumPins() == 2);
                CHECK(pns.DeleteLocalExpression(handle));

		int num_ps = pns.GetNumPatternSetups();
		CHECK(num_ps == 2);					// Setup1 and Setup2
		for (ii = 0; ii < num_ps; ii++) {
			UTL::PatternSetup psetup = pns.GetPatternSetup(ii);
			CHECK(psetup.Valid());
			CHECK(((psetup.GetName() == Setup1) || (psetup.GetName() == Setup2)));
			if (psetup.GetName() == Setup1)
				CHECK(pns.GetPatternSetupId(ii) == s1.GetIdentifier());
		}
	
		const UTL::PinML pgpins = pns.GetPins();
		utl_IPinML iPins = UTL_GetInternalPinML(pgpins );
		for (utl_IPinMLIter it1 = iPins.Begin(NO_SITES); !it1.End(); ++it1) {
		    int pin_pgid = (*it1).GetPgid();
			UTLAliasMapSupport am = pns.GetAliasMap(pin_pgid);
			CHECK(am.Valid());
			int ngroups = am.GetNumAliasGroups();
			CHECK(ngroups == 8);				// WFCompilerAliasMap AliasMap
			for (int gr = 0; gr < ngroups; gr++) {
				int nalias = am.GetNumAliases(gr);
                                static int expect_num_alias[] = { 2, 2, 4, 2, 2, 3, 1, 1, 0, 0, 0, 0, 0, 0 };	// only 8 are valid at this time
				CHECK(nalias == expect_num_alias[gr]);
				int aliasgroupid = am.GetAliasGroupId(gr);
				CHECK(aliasgroupid >= 0);
				CHECK(am.GetNumAliasesForAliasGroupId(aliasgroupid) == nalias);
				for (int ai = 0; ai < nalias; ai++) {
					UTLAliasMapSupport::UTLAliasInfo ainfo = am.GetAliasInfo(gr, ai);
					char aliasChar = ainfo.Alias;
					CHECK(((aliasChar >= 'A') && (aliasChar <= 'z')) || (aliasChar == '0') || (aliasChar == '1'));
					CHECK(ainfo.RefAlias == '\0');
					CHECK(ainfo.AliasGroupId >= aliasgroupid);
					CHECK(am.GetAliasGroupIndex(aliasChar) == gr);
					CHECK(am.GetAliasIndexInGroup(aliasChar) == ai);
					CHECK(am.GetAliasGroupIdIndex(ainfo.AliasGroupId) == gr);
				}
			}		
		}
	}
	ev_RunTime.Zap();
}

// ***************************************************************************** 

#if 0
#include "TIPattern.hxx"
#include "WFTData.hxx"

static void PrintWFTid(const EV_WFTid &id)
{
    EV_WFTData *data = id.GetData();
    if (data != NULL) {
        int segnum = data -> GetSegmentId();
        int dataratio = data -> GetDataRatio();
        int numpins = data -> GetNumPins();
        int nc516 = data -> GetNumCells(516);
        int nc532 = data -> GetNumCells(532);
        int nc548 = data -> GetNumCells(548);
        fprintf(stdout, "    WFTid %3d - DI %d, DR %d, NPins %d, NCells: 516 %d, 532 %d, 548 %d\n", (int)id, segnum, dataratio, numpins, nc516, nc532, nc548);
    }
    else
        fprintf(stdout, "    WFTid %3d (empty)\n", (int)id);
}

TEST(WFTids) 
{
    EV_WFTidReqArray req_array(BASE_SHMINFO);
    std::vector<int> segnums;
    int di, ii;
    for (int pat = 0; pat < 2; pat++) {
        EVO_TIPattern *tipat = (EVO_TIPattern *)TR_FindSymbol((pat == 0) ? "VPat3" : "VPat4");
        if (tipat != NULL) {
            int num_domains = tipat -> GetNumDomains();
            segnums.resize(num_domains, 0);
            for (di = 0; di < num_domains; di++) {
                segnums[di] = tipat -> GetDomainId(di);
                EV_WFTidReqArray *wftreq_array = tipat -> GetGenericWFTReqArray();
                if (wftreq_array != NULL)
                    req_array.AddArray(*wftreq_array);
#if 0
                PatternLV *patlv = tipat -> GetGenericPatternLVI(di);
                if (patlv != NULL) {
                    const EV_WFTidArray &wftids = patlv -> GetWFTidArray();
                    int num = wftids.LargestDefined() + 1;
                    int segnum = 0;
                    fprintf(stdout, "Domain index %d has %d WFTids\n", di, num);
                    for (int ii = 0; ii < num; ii++) 
                        PrintWFTid(wftids[ii]);
                    req_array.AddArray(wftids);
                }
#endif
            }
        }
    }
    EV_WFTid2dArray wftids(BASE_SHMINFO, segnums.size());
    for (di = 0; di < segnums.size(); di++) {
        int num_convert = req_array.GetWFTidArray(wftids[di], segnums[di], 1, NULL);
        fprintf(stdout, "Domain %d, found %d WFTids\n", segnums[di], num_convert);
    }
    for (di = 0; di < segnums.size(); di++) {
        int num_all = wftids[di].LargestDefined() + 1;
        fprintf(stdout, "Num WFTids for domain_id %d = %d\n", segnums[di], num_all);
        for (ii = 0; ii < num_all; ii++) 
            PrintWFTid(wftids[di][ii]);
        EV_WFTid *vwftids = wftids[di].GetArray();
	std::vector<EV_WFTid> cwftids(vwftids, vwftids + num_all);
        for (ii = 0; ii < num_all; ii++) 
            PrintWFTid(cwftids[ii]);
    } 
}
#endif

TEST(MTDSupport) 
{
	int ii = 0;
	EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup3);
	if (setup != NULL) {
		((BaseSymbol *)setup) -> ExecPrep();
		setup -> RegisterPatSetup();
		int cid = ev_RunTime.GetLastSpecCxt ();
		setup -> LoadTiming();

	    	PatternSetup s1 = RunTime.GetActivePatternSetup();
	    	CHECK(s1.Valid());

        	UTLDigitalSetupSupport dig1(s1.GetIdentifier());
	        CHECK(dig1.Valid());
		CHECK(dig1.GetName() == Setup3);
		UTLPatternNamespaceSupport pns = dig1.GetPatternNameSpace();
		CHECK(pns.Valid());
		CHECK(pns.GetName() == "MTD");
		CHECK(dig1.GetNumDigitalSlices() == 3);
		CHECK(dig1.HasHardwareMultisite() == false);
		CHECK(dig1.GetNumDomains() == 3);
		CHECK(dig1.GetDomainId(0) != 0);
		CHECK(dig1.GetDomainId(1) != 0);
		CHECK(dig1.GetDomainId(2) != 0);
		CHECK(dig1.GetNumDataRatio(0) == 1);
		CHECK(dig1.GetNumDataRatio(1) == 1);
		CHECK(dig1.GetNumDataRatio(2) == 1);
		CHECK(dig1.GetDataRatio(0, 0) == 1);
		CHECK(dig1.GetDataRatio(1, 0) == 1);
		CHECK(dig1.GetDataRatio(2, 0) == 1);
		CHECK(dig1.GetPeriodRatio(0) == 4);
		CHECK(dig1.GetPeriodRatio(0) == 4);
		CHECK(dig1.GetPeriodRatio(0) == 4);
		CHECK(dig1.GetDomainRatio(0) == 10);
		CHECK(dig1.GetDomainRatio(1) == 5);
		CHECK(dig1.GetDomainRatio(2) == 8);
		CHECK(dig1.GetDomainRatio(UTLDigitalSlice(dig1.GetDomainId(0), 1)) == 10);
		CHECK(dig1.GetDomainRatio(UTLDigitalSlice(dig1.GetDomainId(1), 1)) == 5);
		CHECK(dig1.GetDomainRatio(UTLDigitalSlice(dig1.GetDomainId(2), 1)) == 8);
		CHECK(dig1.GetDomainName(0) == "D40M");
		CHECK(dig1.GetDomainName(1) == "D80M");
		CHECK(dig1.GetDomainName(2) == "D50M");
		CHECK(dig1.GetDomainName(UTLDigitalSlice(dig1.GetDomainId(0), 1)) == "D40M");
		CHECK(dig1.GetDomainName(UTLDigitalSlice(dig1.GetDomainId(1), 1)) == "D80M");
		CHECK(dig1.GetDomainName(UTLDigitalSlice(dig1.GetDomainId(2), 1)) == "D50M");
		CHECK(dig1.GetDomainGroupName(0) == "DG1");
		CHECK(dig1.GetDomainGroupName(1) == "DG1");
		CHECK(dig1.GetDomainGroupName(2) == "DG1");
		CHECK(dig1.GetDomainGroupName(UTLDigitalSlice(dig1.GetDomainId(0), 1)) == "DG1");
		CHECK(dig1.GetDomainGroupName(UTLDigitalSlice(dig1.GetDomainId(1), 1)) == "DG1");
		CHECK(dig1.GetDomainGroupName(UTLDigitalSlice(dig1.GetDomainId(2), 1)) == "DG1");
	        CHECK(dig1.GetReferenceSlice().GetDomainId() == dig1.GetDomainId(0));
	        CHECK(dig1.GetReferenceSlice().GetDataRatio() == dig1.GetDataRatio(0, 0));
	        CHECK(dig1.GetReferenceSliceIndex() == 0);

		UTLWFCompilerSupport wfc(s1.GetIdentifier());		// use the digital setup identifier for its wfcompiler support
		CHECK(wfc.Valid());
		CHECK(wfc.GetParentName() == Setup3);
		CHECK(wfc.GetNumDigitalSlices() == 3);
		CHECK(wfc.GetNumDomains() == 3);
		CHECK(wfc.GetDomainId(0) != 0);
		CHECK(wfc.GetDomainId(1) != 0);
		CHECK(wfc.GetDomainId(2) != 0);
		CHECK(wfc.GetNumDataRatio(0) == 1);
		CHECK(wfc.GetNumDataRatio(1) == 1);
		CHECK(wfc.GetNumDataRatio(2) == 1);
		CHECK(wfc.GetDataRatio(0, 0) == 1);
		CHECK(wfc.GetDataRatio(1, 0) == 1);
		CHECK(wfc.GetDataRatio(2, 0) == 1);
		CHECK(wfc.GetPeriodRatio(0) == 4);
		CHECK(wfc.GetPeriodRatio(1) == 4);
		CHECK(wfc.GetPeriodRatio(2) == 4);
		CHECK(wfc.GetPeriodRatio(UTLDigitalSlice(wfc.GetDomainId(0), 1)) == 4);
		CHECK(wfc.GetPeriodRatio(UTLDigitalSlice(wfc.GetDomainId(1), 1)) == 4);
		CHECK(wfc.GetPeriodRatio(UTLDigitalSlice(wfc.GetDomainId(2), 1)) == 4);
		CHECK(wfc.GetDomainRatio(0) == 10);
		CHECK(wfc.GetDomainRatio(1) == 5);
		CHECK(wfc.GetDomainRatio(2) == 8);
		CHECK(wfc.GetDomainRatio(UTLDigitalSlice(wfc.GetDomainId(0), 1)) == 10);
		CHECK(wfc.GetDomainRatio(UTLDigitalSlice(wfc.GetDomainId(1), 1)) == 5);
		CHECK(wfc.GetDomainRatio(UTLDigitalSlice(wfc.GetDomainId(2), 1)) == 8);
		CHECK(wfc.GetDomainName(0) == "D40M");
		CHECK(wfc.GetDomainName(1) == "D80M");
		CHECK(wfc.GetDomainName(2) == "D50M");
		CHECK(wfc.GetDomainName(UTLDigitalSlice(wfc.GetDomainId(0), 1)) == "D40M");
		CHECK(wfc.GetDomainName(UTLDigitalSlice(wfc.GetDomainId(1), 1)) == "D80M");
		CHECK(wfc.GetDomainName(UTLDigitalSlice(wfc.GetDomainId(2), 1)) == "D50M");
		CHECK(wfc.GetDomainGroupName(0) == "DG1");
		CHECK(wfc.GetDomainGroupName(1) == "DG1");
		CHECK(wfc.GetDomainGroupName(2) == "DG1");
		CHECK(wfc.GetDomainGroupName(UTLDigitalSlice(wfc.GetDomainId(0), 1)) == "DG1");
		CHECK(wfc.GetDomainGroupName(UTLDigitalSlice(wfc.GetDomainId(1), 1)) == "DG1");
		CHECK(wfc.GetDomainGroupName(UTLDigitalSlice(wfc.GetDomainId(2), 1)) == "DG1");
		UTLDigitalSliceIter slit = wfc.GetDigitalSliceIter();
                int domain_index = 0;
                double ExpectedPers[] = { 250e-9, 125e-9, 200e-9 };
                for (slit.Begin(); !slit.End(); ++slit) {
                    UTLDigitalSlice slice = *slit;
	            CHECK(wfc.GetNumGroups(slice) == 1);
	            for (ii = 0; ii < wfc.GetNumGroups(slice); ii++) {
	                UTLWFCGroupSupport wcg = wfc.GetGroup(slice, ii);
	                CHECK(wcg.Valid());
	                CHECK(wcg.GetPins().GetNumPins() == 16);
	                CHECK(wcg.GetGroupIndex() == ii);
	                CHECK(wcg.GetName() == "W0");
                        std::vector<int> wftableids = wcg.GetWaveformTableIds();
                        CHECK(wftableids.size() == 1);
                        for (int zz = 0; zz < wftableids.size(); zz++) {
                            CHECK(wftableids[zz] >= 0);
                            const UNO_WaveformTable *wftable = EV_CURTP -> GetWaveformTable(wftableids[zz]);
                            CHECK(wftable != NULL);
                        }
	                UTL::Expression pere = wcg.GetPeriod(UTLWFCGroupSupport::VECTOR, 0);
	                CHECK(pere.Valid());
                        CHECK(pere.GetFloatValue() >= (ExpectedPers[domain_index] - 1e-12));
                        CHECK(pere.GetFloatValue() <= (ExpectedPers[domain_index] + 1e-12));
	                UTLWFTNameSupport wftn = wcg.GetWFTName();
	                CHECK(wftn.Valid());
	                CHECK(strcmp(wftn.GetName(), "W0") == 0);
	            }
                    domain_index++;
                }
		pns = wfc.GetPatternNameSpace();
		CHECK(pns.Valid());
		CHECK(pns.GetName() == "MTD");
		CHECK(pns.GetNumDomains() == 3);
		CHECK(pns.GetDomainId(0) != 0);
		CHECK(pns.GetDomainId(1) != 0);
		CHECK(pns.GetDomainId(2) != 0);
		CHECK(pns.GetPeriodRatio(0) == 4);
		CHECK(pns.GetPeriodRatio(1) == 4);
		CHECK(pns.GetPeriodRatio(2) == 4);
		CHECK(pns.GetPeriodRatio(UTLDigitalSlice(pns.GetDomainId(0), 1)) == 4);
		CHECK(pns.GetPeriodRatio(UTLDigitalSlice(pns.GetDomainId(1), 1)) == 4);
		CHECK(pns.GetPeriodRatio(UTLDigitalSlice(pns.GetDomainId(2), 1)) == 4);
		CHECK(pns.GetDomainRatio(0) == 10);
		CHECK(pns.GetDomainRatio(1) == 5);
		CHECK(pns.GetDomainRatio(2) == 8);
		CHECK(pns.GetDomainName(0) == "D40M");
		CHECK(pns.GetDomainName(1) == "D80M");
		CHECK(pns.GetDomainName(2) == "D50M");
		CHECK(pns.GetDomainName(UTLDigitalSlice(pns.GetDomainId(0), 1)) == "D40M");
		CHECK(pns.GetDomainName(UTLDigitalSlice(pns.GetDomainId(1), 1)) == "D80M");
		CHECK(pns.GetDomainName(UTLDigitalSlice(pns.GetDomainId(2), 1)) == "D50M");
		CHECK(pns.GetDomainGroupName(0) == "DG1");
		CHECK(pns.GetDomainGroupName(1) == "DG1");
		CHECK(pns.GetDomainGroupName(2) == "DG1");
		CHECK(pns.GetDomainGroupName(UTLDigitalSlice(pns.GetDomainId(0), 1)) == "DG1");
		CHECK(pns.GetDomainGroupName(UTLDigitalSlice(pns.GetDomainId(1), 1)) == "DG1");
		CHECK(pns.GetDomainGroupName(UTLDigitalSlice(pns.GetDomainId(2), 1)) == "DG1");
		CHECK(pns.GetDomainRatio(UTLDigitalSlice(pns.GetDomainId(0), 1)) == 10);
		CHECK(pns.GetDomainRatio(UTLDigitalSlice(pns.GetDomainId(1), 1)) == 5);
		CHECK(pns.GetDomainRatio(UTLDigitalSlice(pns.GetDomainId(2), 1)) == 8);
		CHECK(pns.GetNumDataRatio(0) == 1);
		CHECK(pns.GetNumDataRatio(1) == 1);
		CHECK(pns.GetNumDataRatio(2) == 1);
		CHECK(pns.GetDataRatio(0, 0) == 1);
		CHECK(pns.GetDataRatio(1, 0) == 1);
		CHECK(pns.GetDataRatio(2, 0) == 1);
		int num_ns_pins = pns.GetPins().GetNumPins();
		CHECK(num_ns_pins == 48);
		CHECK(pns.GetPins(UTLDigitalSlice(pns.GetDomainId(0), pns.GetDataRatio(0, 0))).GetNumPins() == 16);
		CHECK(pns.GetPins(UTLDigitalSlice(pns.GetDomainId(1), pns.GetDataRatio(1, 0))).GetNumPins() == 16);
		CHECK(pns.GetPins(UTLDigitalSlice(pns.GetDomainId(2), pns.GetDataRatio(2, 0))).GetNumPins() == 16);

		CHECK(pns.GetNumPatternSetups() == 1);
		UTL::PatternSetup psetup = pns.GetPatternSetup(0);
		CHECK(psetup.Valid());
		CHECK(psetup.GetName() == Setup3);
	}
	ev_RunTime.Zap();
}

// ***************************************************************************** 

extern int   ev_i_am_utlrt;

TEST(PatSetupErrors) 
{
	int ii = 0;
	EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
	if (setup != NULL) {
		ev_i_am_utlrt = 1;
		((BaseSymbol *)setup) -> ExecPrep();
		setup -> RegisterPatSetup();
		int cid = ev_RunTime.GetLastSpecCxt ();
		setup -> LoadTiming();
	    	PatternSetup s1 = RunTime.GetActivePatternSetup();
	    	CHECK(s1.Valid());
		UTLWFCompilerSupport wfc(s1.GetIdentifier());		// use the digital setup identifier for its wfcompiler support
		CHECK(wfc.Valid());
		UTL::PinML pins = wfc.GetPins();
		(void)wfc.GetNumGroups(UTLDigitalSlice(0, 1));		// needed to get the internal caches setup

		wfc.SetFailStatus(-1);					// should not cause an extra error line
                for (ii = 0; ii < 4; ii++) {
			char buff[1024];
			sprintf(buff, "WFC Error %d", ii);
			if (ii & 1)
				wfc.CompileError(-1, UTLBaseWrapper::Critical, buff);
			else
				wfc.CompileError(-1, UTLBaseWrapper::Critical, buff, pins);
		}
		wfc.SetFailStatus(-1);					// should cause an extra error line
		((BaseSymbol *)setup) -> ExecPrep();			// this should reset the error count
                for (ii = 0; ii < 21; ii++) {
			char buff[1024];
			sprintf(buff, "WFC Error %d", ii);
			if (ii & 1)
				wfc.CompileError(-1, UTLBaseWrapper::Critical, buff);
			else
				wfc.CompileError(-1, UTLBaseWrapper::Critical, buff, pins);
		}
		wfc.SetFailStatus(-1);					// should not cause an extra error line
		ev_i_am_utlrt = 0;
	}
}

// ***************************************************************************** 

static SITE my_func_site = NO_SITES;
static std::vector<double> my_func_values;
static double my_func1(SITE site, const std::vector<double> &vals)
{
    my_func_site = site;
    my_func_values = vals;
    double ret = 0.0;
    for (int ii = 0; ii < vals.size(); ii++)
        ret += vals[ii];
    return ret;
}

TEST(ExprSupport)
{
    std::vector<int> handles;
    int ii;
    for (ii = 0; ii < 32; ii++) {
        handles.push_back(UTLExpressionSupport::AllocateExpression());
        CHECK(handles[ii] >= 0);
    }
    CHECK(UTLExpressionSupport::DeleteExpression(handles[25]) == true);
    CHECK(UTLExpressionSupport::DeleteExpression(handles[25]) == false);
    for (ii = 0; ii < 25; ii++)
        CHECK(UTLExpressionSupport::GetExpression(handles[ii]).Valid());
    CHECK(UTLExpressionSupport::GetExpression(handles[25]).Valid() == false);
    for (ii = 26; ii < 32; ii++)
        CHECK(UTLExpressionSupport::GetExpression(handles[ii]).Valid());
    CHECK(UTLExpressionSupport::ChangeExpression(handles[1], "1.34s") == true);
    UTL::Expression ee1 = UTLExpressionSupport::GetExpression(handles[1]);
    CHECK(ee1.Valid());
    CHECK(ee1.GetFloatValue() == 1.34);
    const char *ee1_name = UTLExpressionSupport::GetExpressionName(ee1);
    CHECK(ee1_name != NULL);
    const char *ee12_name = UTLExpressionSupport::GetExpressionName(UTLExpressionSupport::GetExpression(handles[12]));
    CHECK(ee12_name != NULL);
    CHECK(strcmp(ee12_name, ee1_name) != 0);

    int cb_handle1 = UTLExpressionSupport::AllocateCallbackFunction(23, my_func1);
    CHECK(cb_handle1 >= 0);
    CHECK(UTLExpressionSupport::ChangeExpression(handles[8], cb_handle1, "1s, 2s, 3s") == true);
    CHECK(my_func_site == NO_SITES);
    CHECK(my_func_values.size() == 3);
    CHECK(my_func_values[0] == 1.0);
    CHECK(my_func_values[1] == 2.0);
    CHECK(my_func_values[2] == 3.0);
    UTL::Expression ee8 = UTLExpressionSupport::GetExpression(handles[8]);
    CHECK(ee8.GetFloatValue() == 6.0);

    UTL::Expression ee2 = UTLExpressionSupport::GetExpression(handles[2]);
    UTL::Expression ee3 = UTLExpressionSupport::GetExpression(handles[3]);
    UTLExpressionSupport::ChangeExpression(handles[3], "2.1s");
    UTL::Expression ee4 = UTLExpressionSupport::GetExpression(handles[4]);
    std::string str1 = UTLExpressionSupport::GetExpressionName(ee1);
    str1 += ",";
    str1 += UTLExpressionSupport::GetExpressionName(ee8);
    str1 += ",";
    str1 += UTLExpressionSupport::GetExpressionName(ee3);
    UTLExpressionSupport::ChangeExpression(handles[4], cb_handle1, str1.c_str());
    CHECK(my_func_site == NO_SITES);
    CHECK(my_func_values.size() == 3);
    CHECK(my_func_values[0] == 1.34);
    CHECK(my_func_values[1] == 6.0);
    CHECK(my_func_values[2] == 2.1);
    CHECK(ee4.GetFloatValue() == 9.44);
}

// ***************************************************************************** 

struct WFDef {
    int NEvents;
    UTL_StateType Events[4];
};

static WFDef DrEvents[] = {
	// IONone and IOOutput events
{	0,	{ 	UTL_NO_STATE,	UTL_NO_STATE,	UTL_NO_STATE,	UTL_NO_STATE }},
{	1,	{ 	UTL_DR_SET_L,	UTL_NO_STATE,	UTL_NO_STATE,	UTL_NO_STATE }},
{	1,	{ 	UTL_DR_SET_H,	UTL_NO_STATE,	UTL_NO_STATE,	UTL_NO_STATE }},
{	1,	{ 	UTL_DR_SET_D,	UTL_NO_STATE,	UTL_NO_STATE,	UTL_NO_STATE }},
{	2,	{ 	UTL_DR_SET_D,	UTL_DR_SET_L,	UTL_NO_STATE,	UTL_NO_STATE }},
{	2,	{ 	UTL_DR_SET_D,	UTL_DR_SET_H,	UTL_NO_STATE,	UTL_NO_STATE }},
{	2,	{ 	UTL_DR_SET_D,	UTL_DR_SET_DNOT,UTL_NO_STATE,	UTL_NO_STATE }},
{	3,	{ 	UTL_DR_SET_DNOT,UTL_DR_SET_D,	UTL_DR_SET_DNOT,UTL_NO_STATE }},
	// IOBidirect events
{	1,	{ 	UTL_DR_P,	UTL_NO_STATE,	UTL_NO_STATE,	UTL_NO_STATE }},
{	2,	{ 	UTL_DR_P,	UTL_DR_SET_L,	UTL_NO_STATE,	UTL_NO_STATE }},
{	2,	{ 	UTL_DR_P,	UTL_DR_SET_H,	UTL_NO_STATE,	UTL_NO_STATE }},
{	2,	{ 	UTL_DR_P,	UTL_DR_SET_D,	UTL_NO_STATE,	UTL_NO_STATE }},
{	3,	{ 	UTL_DR_P,	UTL_DR_SET_D,	UTL_DR_SET_L,	UTL_NO_STATE }},
{	3,	{ 	UTL_DR_P,	UTL_DR_SET_D,	UTL_DR_SET_H,	UTL_NO_STATE }},
{	3,	{ 	UTL_DR_P,	UTL_DR_SET_D,	UTL_DR_SET_DNOT,UTL_NO_STATE }},
	// IOInput events
{	2,	{ 	UTL_DR_P,	UTL_DR_OFF,	UTL_NO_STATE,	UTL_NO_STATE }},
{	3,	{ 	UTL_DR_P,	UTL_DR_SET_L,	UTL_DR_OFF,	UTL_NO_STATE }},
{	3,	{ 	UTL_DR_P,	UTL_DR_SET_H,	UTL_DR_OFF,	UTL_NO_STATE }},
{	3,	{ 	UTL_DR_P,	UTL_DR_SET_D,	UTL_DR_OFF,	UTL_NO_STATE }},
{	4,	{ 	UTL_DR_P,	UTL_DR_SET_D,	UTL_DR_SET_L,	UTL_DR_OFF }},
{	4,	{ 	UTL_DR_P,	UTL_DR_SET_D,	UTL_DR_SET_H,	UTL_DR_OFF }},
{	4,	{ 	UTL_DR_P,	UTL_DR_SET_D,	UTL_DR_SET_DNOT,UTL_DR_OFF }},
{	4,	{ 	UTL_DR_SET_DNOT,UTL_DR_SET_D,	UTL_DR_SET_DNOT,UTL_DR_OFF }},
};

static WFDef CpEvents[] = {
	// IONone and IOInput events
{	0,	{ 	UTL_NO_STATE,	UTL_NO_STATE,	UTL_NO_STATE,	UTL_NO_STATE }},
{	1,	{ 	UTL_CP_L,	UTL_NO_STATE,	UTL_NO_STATE,	UTL_NO_STATE }},
{	1,	{ 	UTL_CP_H,	UTL_NO_STATE,	UTL_NO_STATE,	UTL_NO_STATE }},
{	1,	{ 	UTL_CP_D,	UTL_NO_STATE,	UTL_NO_STATE,	UTL_NO_STATE }},
{	1,	{ 	UTL_CP_F,	UTL_NO_STATE,	UTL_NO_STATE,	UTL_NO_STATE }},
{	1,	{ 	UTL_CP_FNOT,	UTL_NO_STATE,	UTL_NO_STATE,	UTL_NO_STATE }},
	// IOBidirect events
{	1,	{ 	UTL_DR_OFF,	UTL_NO_STATE,	UTL_NO_STATE,	UTL_NO_STATE }},
{	2,	{ 	UTL_DR_OFF,	UTL_CP_L,	UTL_NO_STATE,	UTL_NO_STATE }},
{	2,	{ 	UTL_DR_OFF,	UTL_CP_H,	UTL_NO_STATE,	UTL_NO_STATE }},
{	2,	{ 	UTL_DR_OFF,	UTL_CP_D,	UTL_NO_STATE,	UTL_NO_STATE }},
{	2,	{ 	UTL_DR_OFF,	UTL_CP_F,	UTL_NO_STATE,	UTL_NO_STATE }},
{	2,	{ 	UTL_DR_OFF,	UTL_CP_FNOT,	UTL_NO_STATE,	UTL_NO_STATE }},
	// IOOutput events
{	2,	{ 	UTL_DR_OFF,	UTL_DR_P,	UTL_NO_STATE,	UTL_NO_STATE }},
{	3,	{ 	UTL_DR_OFF,	UTL_CP_L,	UTL_DR_P,	UTL_NO_STATE }},
{	3,	{ 	UTL_DR_OFF,	UTL_CP_H,	UTL_DR_P,	UTL_NO_STATE }},
{	3,	{ 	UTL_DR_OFF,	UTL_CP_D,	UTL_DR_P,	UTL_NO_STATE }},
{	3,	{ 	UTL_DR_OFF,	UTL_CP_F,	UTL_DR_P,	UTL_NO_STATE }},
{	3,	{ 	UTL_DR_OFF,	UTL_CP_FNOT,	UTL_DR_P,	UTL_NO_STATE }},
};

TEST(WaveformLib)
{
	int nwfs = 0, nevts = 0, ii = 0;
	UTL_WaveformLib dtable(UTL_DriveWFType);
	CHECK(dtable.GetNumWaveforms() == 0);
	int ndr = sizeof(DrEvents) / sizeof(DrEvents[0]);
	for (ii = 0; ii < ndr; ii++) {
		UTL_BaseWaveformData *wfd = new UTL_BaseWaveformData();
		wfd -> AddEvents(DrEvents[ii].Events, DrEvents[ii].NEvents);
		nevts = wfd -> NumEvents();
		CHECK(nevts == DrEvents[ii].NEvents);
		nwfs = dtable.AddWaveform(*wfd);
		CHECK(nwfs > 0);
// fprintf(stdout, "Added Waveform ");
// PrintWF(wfd -> GetEventString());
// int nunique = dtable.GetNumWaveforms();
// for (int zz = 0; zz < nunique; zz++) {
//     fprintf(stdout, "    WF %3d = ", zz);
//     PrintWF(dtable[zz].GetEventString());
// }
	}
	nwfs = dtable.GetNumWaveforms();
	CHECK(nwfs >= ndr);

	UTL_WaveformLib ctable(UTL_CompareWFType);
	CHECK(ctable.GetNumWaveforms() == 0);
	int ncp = sizeof(CpEvents) / sizeof(CpEvents[0]);
	for (ii = 0; ii < ncp; ii++) {
		UTL_BaseWaveformData *wfd = new UTL_BaseWaveformData();
		wfd -> AddEvents(CpEvents[ii].Events, CpEvents[ii].NEvents);
		nevts = wfd -> NumEvents();
		CHECK(nevts == CpEvents[ii].NEvents);
		nwfs = ctable.AddWaveform(*wfd);
		CHECK(nwfs > 0);
	}
	nwfs = ctable.GetNumWaveforms();
	CHECK(nwfs >= ncp);

	int hwtype = UTL_RESOURCE_MANAGER::instance()->RegisterHardwareType("temp_ut_hwt");
	dtable.SubmitToUnison(hwtype, "ABC");
	ctable.SubmitToUnison(hwtype, "ABC");

	EV_WaveformValidate &dr_val = EV_CURTP -> GetDriveWFValidate();
	nwfs = dtable.GetNumWaveforms();
	CHECK(dr_val.GetNumWaveforms() >= nwfs);
	int dr_index = dr_val.GetHardwareIndex(hwtype, "ABC");
	CHECK(dr_val.GetHardwareIndex(hwtype) == dr_index);		// NULL user name should return first instance
	for (ii = 0; ii < nwfs; ii++) {
		const UTL_UniqueWaveform &wf = dtable[ii];
		const char *str = wf.GetEventString();
		if (str != NULL) {
			int id = dr_val.FindWaveform(str);
			CHECK(id >= 0);
			CHECK(dr_val.ValidWaveform(id, hwtype) == true);
			CHECK(dr_val.GetHWTypeData(id, dr_index) == ii);
		}
	}
	
	EV_WaveformValidate &cp_val = EV_CURTP -> GetCompareWFValidate();
	nwfs = ctable.GetNumWaveforms();
	CHECK(cp_val.GetNumWaveforms() >= nwfs);
	int cp_index = cp_val.GetHardwareIndex(hwtype, "ABC");
	CHECK(cp_val.GetHardwareIndex(hwtype) == cp_index);		// NULL user name should return first instance
	for (ii = 0; ii < nwfs; ii++) {
		const UTL_UniqueWaveform &wf = ctable[ii];
		const char *str = wf.GetEventString();
		if (str != NULL) {
			int id = cp_val.FindWaveform(str);
			CHECK(id >= 0);
			CHECK(cp_val.ValidWaveform(id, hwtype) == true);
			CHECK(cp_val.GetHWTypeData(id, cp_index) == ii);
		}
	}
}

// ***************************************************************************** 

#include "UNO_WaveformTable.h"

TEST(GetAvailableType)
{
    // this test requires EV_WaveformValidate setup so put after the WaveformLib test above

    UNO_WaveformTable *wtbl = static_cast<UNO_WaveformTable *>(TR_FindSymbol("Waveform0"));
    CHECK(wtbl);
    if (!wtbl)
        return;

    CHECK_EQUAL("ABC", wtbl->GetRowCell(UNO_WaveformRow::WS_AVAILABLE_TYPE, 0, -1, UNO_WaveformRow::WSC_DRV));
    CHECK_EQUAL("ABC", wtbl->GetRowCell(UNO_WaveformRow::WS_AVAILABLE_TYPE, 0, -1, UNO_WaveformRow::WSC_CMP));

    wtbl = static_cast<UNO_WaveformTable *>(TR_FindSymbol("Event_TS1")); CHECK(wtbl);
    if (!wtbl)
        return;

    CHECK_EQUAL("ABC", wtbl->GetRowCell(UNO_WaveformRow::WS_AVAILABLE_TYPE, 0, -1, UNO_WaveformRow::WSC_DRV));
}

TEST(GetActiveBurstPatternList)
{
    // this test requires active PatSetup

    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1); CHECK(setup);
    if (!setup)
        return;

    ((BaseSymbol *)setup)->ExecPrep();
    setup->RegisterPatSetup();
    int cid = ev_RunTime.GetLastSpecCxt();
    setup->LoadTiming();
    UTL_PSBurstManager *psman = UTL_BurstManager::instance()->GetActivePatSetup();
    CHECK(psman);
    unsigned int id = psman->Activate(Th1, "Unit Test", 1000, false);

    // active namespace
    CHECK_EQUAL("VLSI",  EVO_PatSetup::GetActiveBurstNamespace());

    // active pattern burst's patterns
    std::vector<std::string> names = EVO_PatSetup::GetActiveBurstPatternList();
    CHECK_EQUAL(1,       names.size());
    CHECK_EQUAL("VPat1", names[0]);

    // test Reference APIs
    PatternSetup psetup(Setup3); CHECK(psetup.Valid());
    CHECK_EQUAL("D40M",  psetup.GetReferenceDomainName());
    CHECK_EQUAL(1,       psetup.GetReferenceDataRatio());
}

// ***************************************************************************** 

TEST(FixedMarkerSet)
{
    UTLMarkerSetArray MA(256);
    CHECK(MA.GetNumMarkers() == 256);
    CHECK(MA.GetNumSets() == 256);

    UTLMarkerFixedSet ms1;
    CHECK(ms1.GetNumMarkers() == 0);
    ms1.Config(256);
    CHECK(ms1.GetNumMarkers() == 256);
    CHECK(ms1.GetNumMarkersSet() == 0);

    ms1 = 22;
    CHECK(ms1.GetNumMarkersSet() == 1);
    int num = 0;
    int *list1 = ms1.GetList(num);
    CHECK(num == 1);
    CHECK(list1 != NULL);
    if (list1 != NULL)
	CHECK(list1[0] == 22);
    CHECK(ms1.GetSignature() != 0);

    ms1.Clear();
    CHECK(ms1.GetNumMarkers() == 256);
    CHECK(ms1.GetNumMarkersSet() == 0);

    ms1 = 222;
    CHECK(ms1.GetNumMarkersSet() == 1);
    list1 = ms1.GetList(num);
    CHECK(num == 1);
    CHECK(list1 != NULL);
    if (list1 != NULL)
	CHECK(list1[0] == 222);
    CHECK(ms1.GetSignature() != 0);
    ms1 += 22;
    CHECK(ms1.GetNumMarkersSet() == 2);
    list1 = ms1.GetList(num);
    CHECK(num == 2);
    CHECK(list1 != NULL);
    if (list1 != NULL) {
	CHECK(list1[0] == 22);
	CHECK(list1[1] == 222);
    }
    ms1 -= 222;
    CHECK(ms1.GetNumMarkersSet() == 1);
    ms1 -= 223;
    CHECK(ms1.GetNumMarkersSet() == 1);

    UTLMarkerFixedSet ms2(256);
    ms2 = 23;
    UTLMarkerFixedSet ms3(256);
    ms3 = 22;
    CHECK((ms1 == ms2) == false);
    CHECK((ms1 == ms3) == true);
    ms2 = ms3;
    CHECK((ms1 == ms2) == true);

    int id = MA.Submit(ms1);
    CHECK(id == 22);
    ms2 += 100;
    ms2 += 150;
    ms2 += 200;
    id = MA.Submit(ms2);
    CHECK(id == 256);
    CHECK(MA.GetNumSets() == 257);

    CHECK(MA[id] == ms2);

    UTLMarkerFixedSet ms4(256);
    for (int idx = 0; idx < 256; ++idx) {
      ms4 += idx;
    }

    id = MA.Submit(ms4);

    CHECK(MA[id] == ms4);

    int *list2 = ms4.GetList(num);
    for (int idx2 = 0; idx2 < num; ++idx2) {
      CHECK(list2[idx2] == idx2);
    }    
}

// *****************************************************************************
TEST(InstrumentModes)
{
    //// UTLInstrumentModes test

    std::set<int> hwTypes;
    hwTypes.insert(3000);
    hwTypes.insert(3001);

    std::vector<std::string> values, valueTooltips;
    values.push_back("TMPVAL1"); valueTooltips.push_back("Tmp Val 1");
    values.push_back("TMPVAL2"); valueTooltips.push_back("Tmp Val 2");
    values.push_back("TMPVAL3"); valueTooltips.push_back("Tmp Val 3");

    UTLInstrumentModes::AddInstrumentMode("TMPINSTR", hwTypes, "TMPMODE", 10, "Temp Mode",
                                          "TMPVAL2", values, valueTooltips);

    hwTypes.clear();
    int field, value;
    CHECK(UTLInstrumentModes::ParseString("TMPINSTR:TMPMODE:TMPVal3", hwTypes, field, value));
    std::set<int>::iterator itr = hwTypes.begin();
    CHECK_EQUAL(2,    hwTypes.size());
    CHECK_EQUAL(3000, *itr++);
    CHECK_EQUAL(3001, *itr);
    CHECK_EQUAL(10,   field);
    CHECK_EQUAL(2,    value);

    CHECK_EQUAL("TMPINSTR:TMPMODE:TMPVAL1", UTLInstrumentModes::BuildString(3000, 10, 0));
    CHECK_EQUAL("TMPINSTR:TMPMODE:TMPVAL2", UTLInstrumentModes::BuildString(3001, 10, 1));
    CHECK_EQUAL("TMPINSTR:TMPMODE:TMPVAL3", UTLInstrumentModes::BuildString(3001, 10, 2));

    //// UTLPinModeInfoSupport test

    // create patSetup and add row 0
    EVO_PatSetup *patSetup = new(BASE_SHMINFO) EVO_PatSetup("PatSetupTmp"); CHECK(patSetup);
    patSetup->ObtainPinModesRow(0);
    patSetup->SetPinModesRowCell(0, -1, EV_PM_BUSPIN, "AllPins");

    // get pin mode info
    PatternSetup          psetup("PatSetupTmp");       CHECK(psetup.Valid());
    UTLWFCompilerSupport  wfc(psetup.GetIdentifier()); CHECK(wfc.Valid());
    PinML                 pins(wfc.GetPins());         CHECK(pins.Valid());
    UTLPinModeInfoSupport pinMode = wfc.GetPinModeInfo(utl_PinMCast(pins[0]).GetPgid());
    CHECK(pinMode.Valid());

    // check instrument modes
    CHECK_EQUAL("TMPINSTR:TMPMODE:TMPVAL2", pinMode.GetInstrumentRow("TMPINSTR:TMPMODE"));
    CHECK_EQUAL(1,                          pinMode.GetInstrumentRow(3000, 10));

    // negative
    CHECK_EQUAL(UTL_VOID,                   pinMode.GetInstrumentRow("TMPINSTR:MODE"));
    CHECK_EQUAL(-1,                         pinMode.GetInstrumentRow(4000, 10));
}

// TEST NonDeterministicPattern ******************************************************
TEST(NonDeterministicPattern)
{
    //---------------------------------------
    // Setup
    //---------------------------------------
	ev_RunTime.Zap();

    EVO_PatSetup *patSetup = (EVO_PatSetup *)TR_FindSymbol(Setup4);
    CHECK(patSetup != NULL);
    ((BaseSymbol *)patSetup) -> ExecPrep();
    patSetup -> RegisterPatSetup();
    patSetup -> LoadTiming();
    patSetup -> EvaluatePatternExecs();

    UTL_PSBurstManager *pSBurstManager = UTL_BurstManager::instance() -> GetActivePatSetup();
    CHECK(pSBurstManager != NULL);

    int cycleOffset(45);
    double refTimeOffset(0.1);
    EV_Plid plid = Expr("VPatCEndLoop.EndSA").GetPlid();
    EV_VSegData vSegData;
    UTLDigitalSlice slice(0, 1);

    std::string expStr("A non deterministic pattern condition was detected in Pattern VPat1 at offset 10. The CJMP, CJSR, CRET, ENDLOOP_CPU, REPEAT_CPU, or CENDLOOPn micro-instruction for condition None can not be simulated by system software.\n");

    //---------------------------------------
    // Check the Pattern
    //---------------------------------------
    unsigned int pr_id = pSBurstManager -> Activate("VPatCEndLoop", "Unit Test", 10, false);
    UTLBurstExecSupport pr(pr_id);
    CHECK(pr.Valid());

    CHECK(patSetup->GetSegmentInfo (slice, refTimeOffset, vSegData) == false);
    CHECK_EQUAL(expStr, vSegData.GetErrorString());

    CHECK(patSetup->GetSegmentInfo (slice, cycleOffset, vSegData) == false);
    CHECK_EQUAL(expStr, vSegData.GetErrorString());

    CHECK(patSetup->GetSegmentInfo (slice, plid, vSegData) == false);
    CHECK_EQUAL(expStr, vSegData.GetErrorString());

    //---------------------------------------
    // Check the PatternBurst
    //---------------------------------------
    int th1_id = pSBurstManager -> Activate(Th1, "Unit Test", 10, false);
    UTLBurstExecSupport th1(th1_id);
    CHECK(th1.Valid());

    CHECK(patSetup->GetSegmentInfo (slice, refTimeOffset, vSegData) == false);
    CHECK_EQUAL(expStr, vSegData.GetErrorString());

    CHECK(patSetup->GetSegmentInfo (slice, cycleOffset, vSegData) == false);
    CHECK_EQUAL(expStr, vSegData.GetErrorString());

    CHECK(patSetup->GetSegmentInfo (slice, plid, vSegData) == false);
    CHECK_EQUAL(expStr, vSegData.GetErrorString());

	ev_RunTime.Zap();
}

TEST(SureTestSupportMethods)
    
{
    // before active PatSetup, should all return false;

    {
        bool containsCpuInst = UTLSureTestSupport::ContainsCpuMicroInstruction(StringS("Th2"));
        CHECK_EQUAL(false, containsCpuInst);
        
        containsCpuInst = UTLSureTestSupport::ContainsCpuMicroInstruction(StringS("Th4"));
        CHECK_EQUAL(false, containsCpuInst);
        
        containsCpuInst = UTLSureTestSupport::ContainsCpuMicroInstruction(StringS("ThWithLoopCpu"));
        CHECK_EQUAL(false, containsCpuInst);
        
        UnitTestSetupObjects utso (Setup1);
        
        containsCpuInst = UTLSureTestSupport::ContainsCpuMicroInstruction(StringS("Th2"));
        CHECK_EQUAL(false, containsCpuInst);
        
        containsCpuInst = UTLSureTestSupport::ContainsCpuMicroInstruction(StringS("Th4"));
        CHECK_EQUAL(false, containsCpuInst);
        
        // burst name which contains CPU instructions
        containsCpuInst = UTLSureTestSupport::ContainsCpuMicroInstruction(StringS("ThWithLoopCpu"));
        CHECK_EQUAL(true, containsCpuInst);
        
        
        // burst not in the active PatSetup
        containsCpuInst = UTLSureTestSupport::ContainsCpuMicroInstruction(StringS("ThMTD"));
        CHECK_EQUAL(false, containsCpuInst);
        
        
        
        // pattern  name which contains CPU instructions
        containsCpuInst = UTLSureTestSupport::ContainsCpuMicroInstruction(StringS("VPatLoopCpu"));
        CHECK_EQUAL(true, containsCpuInst);
        
        // pattern  name which does not contains CPU instructions
        containsCpuInst = UTLSureTestSupport::ContainsCpuMicroInstruction(StringS("VPat2"));
        CHECK_EQUAL(false, containsCpuInst);
        
        // pattern  with label which does not contains CPU instructions
        containsCpuInst = UTLSureTestSupport::ContainsCpuMicroInstruction(StringS("VPat2.Pat2"));
        CHECK_EQUAL(false, containsCpuInst);
        
        // pattern  with label which does contains CPU instructions
        containsCpuInst = UTLSureTestSupport::ContainsCpuMicroInstruction(StringS("VPatRptCpu.Format2"));
        CHECK_EQUAL(true, containsCpuInst);
    }
    {
        bool containsCpuInst = UTLSureTestSupport::ContainsCpuMicroInstruction(StringS("ThWithLoopCpu"));
        CHECK_EQUAL(false, containsCpuInst);

        UnitTestSetupObjects utso (Setup3);

        containsCpuInst = UTLSureTestSupport::ContainsCpuMicroInstruction(StringS("Th1"));
        CHECK_EQUAL(false, containsCpuInst);

        containsCpuInst = UTLSureTestSupport::ContainsCpuMicroInstruction(StringS("Th2"));
        CHECK_EQUAL(false, containsCpuInst);

        containsCpuInst = UTLSureTestSupport::ContainsCpuMicroInstruction(StringS("ThMTD"));
        CHECK_EQUAL(true, containsCpuInst);
        
        // burst not in the active PatSetup
        containsCpuInst = UTLSureTestSupport::ContainsCpuMicroInstruction(StringS("ThWithLoopCpu"));
        CHECK_EQUAL(false, containsCpuInst);

        containsCpuInst = UTLSureTestSupport::ContainsCpuMicroInstruction(StringS("ThMTD"));
        CHECK_EQUAL(true, containsCpuInst);
        
    }

    

}


// *****************************************************************************
bool SetupForTests()
{
    {
    	SharedMemory::lock shmLock;
	EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
	UTL_GateModelDriverCalls(true);
      	Loadboard* lb = (Loadboard *)TR_FindSymbol(LB1, EV_LOADBOARD);
      	if (lb != NULL)
            EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

	EVO_PatSetup::CheckAndBindPatterns(TRUE);

	EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
	if (setup != NULL) {
	    setup -> ClearPatterns();				// causes PatternTranslate to happen
        }

	setup = (EVO_PatSetup *)TR_FindSymbol(Setup2);
	if (setup != NULL) {
	    setup -> ClearPatterns();				// causes PatternTranslate to happen
        }
        SetUnitTestCheckAdvisory(true);
    }

    return true;
}

bool PresetupPattern()
{
    CompilePatterns("PatSetupSupport.una", "D96", "-subr");
    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("PatSetupSupport.una", PresetupPattern, SetupForTests);
