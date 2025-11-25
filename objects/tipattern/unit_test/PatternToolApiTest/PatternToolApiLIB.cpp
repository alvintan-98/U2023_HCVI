////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren
// Module:      PatternToolApiSUT.cpp
//
// Description:
//  Hardware unit test for testing patternTool APIS
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <TIPattern.hxx>
#include <WFTData.hxx>

// Unison includes
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <dev/UTLDigitalSupport.h>
#include <unit_test/LtxSutMacros.h>
#include <memory>
#include <TriggerRefId.hxx>
#include <PatternMap.hxx>
#include <object_load.hxx> // for getUnisonString
#include <BaseObjSupport.h>
#include "fileapi/FileStream.h"

using namespace stgcore;

int GetGWid (PatternLV* patlv, int vector_offset)
{
    IMPORT_UT_CONTEXT();

    CHECK(patlv != NULL);
    if (!patlv) return -1;

    EVP_VectorID vectorId = patlv->GetVectorID(vector_offset);
    EV_WFTNameId wftnameid;
    EV_HeaderId headerid;
    EVP_DomainGWID vectorGWid;
    vectorId.GetData(wftnameid, headerid, vectorGWid);

    return vectorGWid.GetID();
}

void GetCellidUsages (PatternLV* patlv, std::vector<std::vector<int> >& cellidUsages)
{
    if (patlv == NULL) return;
    if (patlv->EditSupportDataPagedIn() == FALSE) {
	patlv->ReadEditSupportData();
    }
	
    // create a 2d array with pins by usage per gcell 

    const EV_WFTidArray& wftidArray = patlv->GetWFTidArray();
    int num_wftids = wftidArray.LargestDefined() +1;
    for (int wftid_index = 0; wftid_index < num_wftids; wftid_index++) {
	EV_WFTid wftid = wftidArray[wftid_index];
	EV_WFTData* wftdata = wftid.GetData();
	if (wftdata != NULL) {
	     EVP_PatRefReqTable& patrefreq = wftdata->GetPatRefReqTable();
	     int num_pins = patrefreq.GetNumPins();
	     if (cellidUsages.size() < num_pins)
		 cellidUsages.resize(num_pins);
	     for (int pin = 0; pin < num_pins; pin++) {
		 std::vector<int>& pinCellIdUsages = cellidUsages[pin];
		 int num_gcells = patrefreq.GetNumGCellIdsUsed(pin);
		 int* gcellids = patrefreq.GetGCellIDList (pin);
		 int* usages = patrefreq.GetGCellUsageList(pin);
		 for (int gcell_index = 0; gcell_index < num_gcells; gcell_index++) {
		     EVP_GCellID gcellid(gcellids[gcell_index]);
		     int gcellv = gcellid.GetIdIndex();
		     if (pinCellIdUsages.size() < gcellv+1)
			 pinCellIdUsages.resize(gcellv+1);
		     pinCellIdUsages[gcellv] = usages[gcell_index];
		 }
	     }
	}
    }
}

bool CheckCellUsages(std::vector<std::vector<int> >& cellidUsages1, std::vector<std::vector<int> >& cellidUsages2)
{
    bool same_usages = true;
    int num_pins1 = cellidUsages1.size();
    int num_pins2 = cellidUsages2.size();
    if (num_pins1 != num_pins2) return false;

    for(int pin = 0; pin < num_pins1 && same_usages; pin++) {
	std::vector<int>& PincellidUsages1 = cellidUsages1[pin];
	std::vector<int>& PincellidUsages2 = cellidUsages2[pin];
	if (PincellidUsages1 != PincellidUsages2) 
	    same_usages = false;
    }

    return same_usages;    
}


bool GetExpectedCellTransitions(PatternLV* genpat, std::vector<std::vector<std::vector<int> > >& cellTransitions) 
{
    if (genpat == NULL) return false;
    EV_Pgid patPins = genpat->GetLVPins();
    int num_pins = 0;
    int* pinlist = patPins.GetPinList(num_pins);
    int largestPin = patPins.Largest();
    int vec_offset = 0;
    int block_start  = 0;
    int block_size = 0;
    std::vector<int> prev_block_cellid(largestPin+1, -1);
    int numVecs = genpat->GetPatternSize();
    if (cellTransitions.size() < largestPin+1)
	cellTransitions.resize(largestPin+1);
    
    const Int2dArray* ltogcellid = genpat->GetLtoGCellIds();
    if (ltogcellid == NULL) return false;
  
    while (vec_offset + block_size < numVecs) {
	for (int pin_index = 0; pin_index < num_pins; pin_index++) {
	    int pin = pinlist[pin_index];
	    std::vector<std::vector<int> >& pinTransitions = cellTransitions[pin];
	    unique_ptr<int16[]> cellids(genpat->GetPinVectorBlock(vec_offset, pin, block_start, block_size));
	    if (cellids == NULL) return false;
	    int from_lcellid =-1;
	    int to_lcellid =-1;

	    if (prev_block_cellid[pin] != -1) {
		from_lcellid = (*ltogcellid)[pin].FindValue(prev_block_cellid[pin]);
		to_lcellid = (*ltogcellid)[pin].FindValue(cellids[0]);
		if (pinTransitions.size() < from_lcellid+1)
		    pinTransitions.resize(from_lcellid+1);
		std::vector<int>& pinTransUsages = pinTransitions[from_lcellid];
		if (pinTransUsages.size() < to_lcellid+1)
		    pinTransUsages.resize(to_lcellid+1, 0);
		pinTransUsages[to_lcellid]++;
	    }

	    for (int voffset = block_start; voffset < block_size-1; voffset++) {
		from_lcellid = (*ltogcellid)[pin].FindValue(cellids[voffset]);
		to_lcellid = (*ltogcellid)[pin].FindValue(cellids[voffset+1]);
		if (pinTransitions.size() < from_lcellid+1)
		    pinTransitions.resize(from_lcellid+1);
		std::vector<int>& pinTransUsages = pinTransitions[from_lcellid];
		if (pinTransUsages.size() < to_lcellid+1)
		    pinTransUsages.resize(to_lcellid+1, 0);
		pinTransUsages[to_lcellid]++;
	    }
	    prev_block_cellid[pin] = to_lcellid;

	}
	vec_offset = block_start + block_size;
    }
    return true;
}


bool GetPatObjCellTransitions(PatternLV* genpat, std::vector<std::vector<std::vector<int> > >& cellTransitions) 
{
    if (genpat == NULL) return false;
    int istatus = genpat->ReadCellTransitions();
    if (istatus != 0) return false;

    EV_Pgid patPins = genpat->GetLVPins();
    int largestPin = patPins.Largest();
    int num_pins = 0;
    int* pinlist = patPins.GetPinList(num_pins);

    if (cellTransitions.size() < largestPin+1)
	cellTransitions.resize(largestPin+1);

    for (int pin_index = 0; pin_index < num_pins; pin_index++) {
	int pin = pinlist[pin_index];
	EV_IdTransitTbl* pinTrans = genpat->GetCellTransitionTable(pin);
	if (pinTrans == NULL) return false;
	int num_from_cells = pinTrans->LargestDefined()+1;
	std::vector<std::vector<int> >& pinTransitions = cellTransitions[pin];
	if (pinTransitions.size() < num_from_cells)
	    pinTransitions.resize(num_from_cells);
	
	EV_IdTransitArray *arys = pinTrans->GetIdTransitArrays();
	for (int from_cellid = 0; from_cellid < num_from_cells; from_cellid++) {
	    if (!arys[from_cellid].IsNull()) {
		std::vector<int>& pinTransUsages = pinTransitions[from_cellid];
		EV_IdTransitArray & cellTrans = arys[from_cellid];
		int num_to_cells = cellTrans.GetSize();
		IdTransitCell *cells = cellTrans.GetArray();
		for (int cell_index = 0; cell_index< num_to_cells; cell_index++) {
		    int to_cell = cells[cell_index].to_id;
		    int usage = cells[cell_index].usage;
		    if (pinTransUsages.size() < to_cell+1)
			pinTransUsages.resize(to_cell+1,0);
		    pinTransUsages[to_cell] += usage;
		}
	    }
	}
    }
    return true;
}

void DumpCellTransitions(std::string msg, std::vector<std::vector<std::vector<int> > >& cellTransitions)
{
    int num_pins = cellTransitions.size();
    cout << "DumpCellTransitions " << msg << ", num pins = " << num_pins << endl;
    for (int pin = 0; pin < num_pins; pin++) {
	cout << "   PinTransitions pin = " << pin << endl;
	std::vector<std::vector<int> >& pinTransitions = cellTransitions[pin];
	int num_from_cells = pinTransitions.size();
	cout << "   PinTransitions pin = " << pin << ", num from cells = " << num_from_cells << endl;
	
	for(int from_cellid = 0; from_cellid < num_from_cells; from_cellid++) {
	    std::vector<int>& pinTransUsages = pinTransitions[from_cellid];
	    int num_tocellids = pinTransUsages.size();
	    cout << "     From Cellid = " << from_cellid << ", num toCellids = " << num_tocellids << endl;
	    for (int to_cellid = 0; to_cellid < num_tocellids; to_cellid++) {
		if (pinTransUsages[to_cellid] > 0)
		    cout << "      To Cellid = " << to_cellid << ", usage = " << pinTransUsages[to_cellid] << endl;
	    }
	}
    }
    cout << endl;
}

bool CheckPatObjCellTransitions(std::vector<std::vector<std::vector<int> > >& cellTransitions1, std::vector<std::vector<std::vector<int> > >& cellTransitions2)
{
    bool same_transitions = true;
    if (cellTransitions1.size() != cellTransitions2.size()) return false;
    int num_pins = cellTransitions1.size();
    for (int pin = 0; pin < num_pins; pin++) {
	std::vector<std::vector<int> >& pinTransitions1 = cellTransitions1[pin];
	std::vector<std::vector<int> >& pinTransitions2 = cellTransitions2[pin];
	if (pinTransitions1.size() != pinTransitions2.size()) return false;
	int num_from_cells = pinTransitions1.size();
	for(int from_cellid = 0; from_cellid < num_from_cells; from_cellid++) {
	    std::vector<int>& pinTransUsages1 = pinTransitions1[from_cellid];
	    std::vector<int>& pinTransUsages2 = pinTransitions2[from_cellid];
	    if (pinTransUsages1 != pinTransUsages2) return false;
	}
    }
    return true;
}

void MaskVecStr(std::vector<int> maskLocs, std::string& vecString)
{
    std::vector<int>::iterator loc_iter;
    for (loc_iter = maskLocs.begin(); loc_iter < maskLocs.end(); loc_iter++) {
	int mask_index = *loc_iter;
	if (mask_index < vecString.size()) 
	    vecString[mask_index] = ' ';
    }
}

TEST(TestAccessMethod)
{
    EVO_PatSetup* patsetup = (EVO_PatSetup*)TR_FindSymbol("VPSA");
    CHECK(patsetup != NULL);
    patsetup->CheckAndBindPatterns(true);


    UnitTestSetupObjects setup ("Test1__0", "ACMask", "DCMask", "FuncLevels", "VPSA");
    CHECK(setup.Valid());
    if (!setup.Valid()) return;
    DIGITAL.SetTimeout(10);
    PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;


//---------------------------------------------------------------------------------------------------------- 
    cout << "-------------------------------" << endl;
    cout << "  Performing TestPattern(VPatA)" << endl;
    cout << "-------------------------------" << endl;
    
    // force resolve of ScanPat which is contiguosly linked to ScanPat2 in ThScan. ThFunc
    // only contains ScanPat2 (non scan pattern) but it will also resolve ScanPat because
    // on the Contiguous hook up in ThScan. This was causing a problem with resolve for
    // ScanPat. This execute is to verify that this issue is fixed.
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);


    std::cout << std::endl << "TestAccessMethod:" << std::endl;

    EVO_TIPattern *vpat = (EVO_TIPattern*) TR_FindSymbol ( "VPatA", EV_TI_PATTERN);
    CHECK(vpat != NULL);
    PatternLV* generic_patlv = vpat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);
    // prevent translation because of SUT environment (phyiscal drivers are not present);
    //    generic_patlv->SetTranslationState(LV_TranslationNeeded);

    bool status = false;

    // Check CellTransitions
    std::vector<std::vector<std::vector<int> > > expected_cell_trans;
    status = GetExpectedCellTransitions(generic_patlv, expected_cell_trans);
    //    DumpCellTransitions("ExpectedTrans", expected_cell_trans);
    CHECK(status == true);
    
    std::vector<std::vector<std::vector<int> > > pat_cell_trans;
    status = GetPatObjCellTransitions(generic_patlv, pat_cell_trans);
    //    DumpCellTransitions("PatObjTrans", pat_cell_trans);
    CHECK(status == true);
    generic_patlv->RemoveCellTransitions();
    

    status = CheckPatObjCellTransitions(expected_cell_trans, pat_cell_trans);
    CHECK(status == true);
    
    
    EVO_TIPattern *mpat = (EVO_TIPattern*) TR_FindSymbol ( "MPatA", EV_TI_PATTERN);
    CHECK(mpat != NULL);
    // prevent translation because of SUT environment (phyiscal drivers are not present);
    PatternLV* generic_patlv2 = mpat->GetGenericPatternLVI(0);
    CHECK(generic_patlv2 != NULL);
    // prevent translation because of SUT environment (phyiscal drivers are not present);
    //    generic_patlv2->SetTranslationState(LV_TranslationNeeded);

    // Check CellTransitions
    std::vector<std::vector<std::vector<int> > > expected_cell_trans2;
    status = GetExpectedCellTransitions(generic_patlv2, expected_cell_trans2);
    // DumpCellTransitions("ExpectedTrans", expected_cell_trans);
    CHECK(status == true);
    
    std::vector<std::vector<std::vector<int> > > pat_cell_trans2;
    status = GetPatObjCellTransitions(generic_patlv2, pat_cell_trans2);
    //  DumpCellTransitions("PatObjTrans", pat_cell_trans);
    CHECK(status == true);
    generic_patlv2->RemoveCellTransitions();
    

    status = CheckPatObjCellTransitions(expected_cell_trans2, pat_cell_trans2);
    CHECK(status == true);
    


    
    // Check Label Access methods

    std::string label_name;
    status = generic_patlv->GetLabel(0, label_name);
    CHECK(status == true);
    CHECK(label_name.empty() ==false);
    CHECK(label_name == std::string("first_vector_label"));

    status = generic_patlv->GetLabel(1, label_name);
    CHECK(status == true);
    CHECK(label_name.empty() == true);

    status = generic_patlv->GetLabel(7, label_name);
    CHECK(status == true);
    CHECK(label_name.empty() ==false);
    CHECK(label_name == std::string("label1"));

     // Check Is GlobalLabelMethod
    bool global_label = false;
    global_label = mpat->IsGlobalLabel(NULL); // invalid label name
    CHECK(global_label == false);

    global_label = mpat->IsGlobalLabel(""); // invalid label name
    CHECK(global_label == false);

    global_label = mpat->IsGlobalLabel("Label1", 0);
    CHECK(global_label == true);

   // Check SignalHeader access method
    EV_HeaderId headerid;
    EVO_SignalHeader* sh = NULL;
    CHECK(headerid.Valid() == false);
    
    headerid = generic_patlv->GetSignalHeaderId(0);
    CHECK(headerid.Valid() == true);
    sh = headerid.GetHeader();
    CHECK(sh != NULL);
    CHECK(sh->GetNumSignals() == 32);

    headerid = generic_patlv->GetSignalHeaderId(5);
    CHECK(headerid.Valid() == true);
    sh = headerid.GetHeader();
    CHECK(sh != NULL);
    CHECK(sh->GetNumSignals() == 32);

    headerid = generic_patlv->GetSignalHeaderId(26);
    CHECK(headerid.Valid() == true);
    sh = headerid.GetHeader();
    CHECK(sh != NULL);
    CHECK(sh->GetNumSignals() == 8);

    headerid = generic_patlv->GetSignalHeaderId(31);
    CHECK(headerid.Valid() == true);
    sh = headerid.GetHeader();
    CHECK(sh != NULL);
    CHECK(sh->GetNumSignals() == 16);

    headerid = generic_patlv->GetSignalHeaderId(36);
    CHECK(headerid.Valid() == true);
    sh = headerid.GetHeader();
    CHECK(sh != NULL);
    CHECK(sh->GetNumSignals() == 32);

    // test VectorData access methods
    std::string vectorData;

    status = generic_patlv->GetVectorAliases(5, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    std::string expected;
    expected = "LHHHHHHH 01111111 LHHHHHHH 01111111";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);


    status = generic_patlv->GetVectorAliases(21, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    expected = "HLLLLLLL 10000000 HLLLLLLL 10000000";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);


    

    int maskInLocations[] = {9,10,11,12,13,14,15,16};
    int maskOutLocations[] = {0,1, 2, 3, 4, 5, 6, 7};
    int maskBidirLocations[] = {18,19,20,21,22,23,24,25,27,28,29,30,31,32,33,34};

    std::vector<int> maskInLocs;
    std::vector<int> maskOutLocs;
    std::vector<int> maskBidirLocs;
    maskInLocs.assign(maskInLocations, maskInLocations+8);
    maskOutLocs.assign(maskOutLocations, maskOutLocations+8);
    maskBidirLocs.assign(maskBidirLocations, maskBidirLocations+16);

    std::string defaultVecPat;

    std::string defaultVector("XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX");

    std::string defVectorString;
    status = generic_patlv->GetDefaultVectorAliases(defVectorString);
    CHECK(status == true);
    CHECK(defVectorString.empty() == false);
    CHECK(strcmp(defVectorString.c_str(), defaultVector.c_str()) == 0);


    MaskVecStr( maskInLocs, defaultVector);

    // Check SubsetAllIns
    status = generic_patlv->GetVectorAliasesDoNotCleanupVectorData(28, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    expected = "00000001";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);

    // check the default vector contents
    defaultVecPat.clear();
    status = generic_patlv->GetDecompiledVectorAliases(defaultVecPat);
    CHECK(status == true);
    CHECK(defaultVecPat.empty() == false);
    MaskVecStr(maskInLocs, defaultVecPat);
    CHECK(strcmp(defaultVecPat.c_str(), defaultVector.c_str()) == 0);
    generic_patlv->CleanupVectorData();



    // Check SubsetAllBidirs
    defaultVector = "XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX";
    MaskVecStr( maskBidirLocs, defaultVector);

    status = generic_patlv->GetVectorAliasesDoNotCleanupVectorData(32, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    expected = "LLLHLLLL 00010000";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);


    // check the default vector contents
    defaultVecPat.clear();
    status = generic_patlv->GetDecompiledVectorAliases(defaultVecPat);
    CHECK(status == true);
    CHECK(defaultVecPat.empty() == false);
    MaskVecStr(maskBidirLocs, defaultVecPat);
    CHECK(strcmp(defaultVecPat.c_str(), defaultVector.c_str()) == 0);
    generic_patlv->CleanupVectorData();


    // Check SubsetAllOuts
    defaultVector = "XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX";
    MaskVecStr( maskOutLocs, defaultVector);

    status = generic_patlv->GetVectorAliasesDoNotCleanupVectorData(25, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    expected = "LLLLHLLL";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);


    // check the default vector contents
    defaultVecPat.clear();
    status = generic_patlv->GetDecompiledVectorAliases(defaultVecPat);
    CHECK(status == true);
    CHECK(defaultVecPat.empty() == false);
    MaskVecStr(maskOutLocs, defaultVecPat);
    CHECK(strcmp(defaultVecPat.c_str(), defaultVector.c_str()) == 0);
    generic_patlv->CleanupVectorData();



    status = generic_patlv->GetVectorAliases(37, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    expected = "LHHHHHHH 01111111 01111111 LHHHHHHH";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);

    //  Check WFTRef access method
    std::string wftrefname;
    CHECK(wftrefname.empty() == true);

    status = generic_patlv->GetWFRef(0, wftrefname);
    CHECK(status == true);
    CHECK(wftrefname.empty() == false);
    expected = "TS01";
    CHECK(strcmp(wftrefname.c_str(), expected.c_str()) == 0);
    
    status = generic_patlv->GetWFRef(6, wftrefname);
    CHECK(status == true);
    CHECK(wftrefname.empty() == false);
    expected = "wft1";
    CHECK(strcmp(wftrefname.c_str(), expected.c_str()) == 0);

    status = generic_patlv->GetWFRef(12, wftrefname);
    CHECK(status == true);
    CHECK(wftrefname.empty() == false);  
    expected = "wft2";
    CHECK(strcmp(wftrefname.c_str(), expected.c_str()) == 0);

    status = generic_patlv->GetWFRef(26, wftrefname);
    CHECK(status == true);
    CHECK(wftrefname.empty() == false);
    expected = "WF1";
    CHECK(strcmp(wftrefname.c_str(), expected.c_str()) == 0);


    // test DSPRef access methods
    std::string dspRefs;
    status = generic_patlv->GetPinReferences(0, dspRefs);
    CHECK(status == true);
    CHECK(dspRefs.empty() == false);
    expected = "   ";
    CHECK(strcmp(dspRefs.c_str(), expected.c_str())==0);

    // MPatA does not contain any dsp references
    status = generic_patlv2->GetPinReferences(0, dspRefs);
    CHECK(status == true);
    CHECK(dspRefs.empty() == true);


    status = generic_patlv->GetPinReferences(9, dspRefs);
    CHECK(status == true);
    CHECK(dspRefs.empty() == false);
    expected = "N N";
    CHECK(strcmp(dspRefs.c_str(), expected.c_str())==0);
    
    status = generic_patlv->GetPinReferences(10, dspRefs);
    CHECK(status == true);
    CHECK(dspRefs.empty() == false);
    expected = " N ";
    CHECK(strcmp(dspRefs.c_str(), expected.c_str())==0);
    
    status = generic_patlv->GetPinReferences(13, dspRefs);
    CHECK(status == true);
    CHECK(dspRefs.empty() == false);
    expected  = "HHN";
    CHECK(strcmp(dspRefs.c_str(), expected.c_str())==0);
    
    status = generic_patlv->GetPinReferences(14, dspRefs);
    CHECK(status == true);
    CHECK(dspRefs.empty() == false);
    expected = "HNN";
    CHECK(strcmp(dspRefs.c_str(), expected.c_str())==0);
    
    status = generic_patlv->GetPinReferences(15, dspRefs);
    CHECK(status == true);
    CHECK(dspRefs.empty() == false);
    expected = " NN";
    CHECK(strcmp(dspRefs.c_str(), expected.c_str())==0);
    
    // check the syncref acess methods

    std::string syncrefs;
    CHECK(syncrefs.empty() == true);
    
    status = generic_patlv->GetSyncRefs(0, syncrefs);
    CHECK(status == true);
    CHECK(syncrefs.empty() == false);
    expected = "   ";
    CHECK(strcmp(syncrefs.c_str(), expected.c_str())==0);

    // check pattern with no syncrefs
    status = generic_patlv2->GetSyncRefs(0, syncrefs);
    CHECK(status == true);
    CHECK(syncrefs.empty() == true);

    status = generic_patlv->GetSyncRefs(0, syncrefs);
    CHECK(status == true);
    CHECK(syncrefs.empty() == false);
    expected = "   ";
    CHECK(strcmp(syncrefs.c_str(), expected.c_str())==0);

    
    status = generic_patlv->GetSyncRefs(38, syncrefs);
    CHECK(status == true);
    CHECK(syncrefs.empty() == false);
    expected = "T  ";
    CHECK(strcmp(syncrefs.c_str(), expected.c_str())==0);

    status = generic_patlv->GetSyncRefs(39, syncrefs);
    CHECK(status == true);
    CHECK(syncrefs.empty() == false);
    expected = " T ";
    CHECK(strcmp(syncrefs.c_str(), expected.c_str())==0);

    status = generic_patlv->GetSyncRefs(40, syncrefs);
    CHECK(status == true);
    CHECK(syncrefs.empty() == false);
    expected = "  T";
    CHECK(strcmp(syncrefs.c_str(), expected.c_str())==0);

    status = generic_patlv->GetSyncRefs(41, syncrefs);
    CHECK(status == true);
    CHECK(syncrefs.empty() == false);
    expected = "T T";
    CHECK(strcmp(syncrefs.c_str(), expected.c_str())==0);

    status = generic_patlv->GetSyncRefs(42, syncrefs);
    CHECK(status == true);
    CHECK(syncrefs.empty() == false);
    expected = "TT ";
    CHECK(strcmp(syncrefs.c_str(), expected.c_str())==0);

    status = generic_patlv->GetSyncRefs(43, syncrefs);
    CHECK(status == true);
    CHECK(syncrefs.empty() == false);
    expected = " TT";
    CHECK(strcmp(syncrefs.c_str(), expected.c_str())==0);

    // test comment acess methods
    std::string comment;
    status = generic_patlv->GetComment(53, EV_COMMENT_BEFORE_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == true);

    status = generic_patlv->GetComment(53, EV_COMMENT_AT_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == true);
    
    status = generic_patlv->GetComment(53, EV_COMMENT_AFTER_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == true);

    
    status = generic_patlv->GetComment(0, EV_COMMENT_BEFORE_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == true);
    
    status = generic_patlv->GetComment(0, EV_COMMENT_AT_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == false);
    expected = "vector 0 comment";
    CHECK(strcmp(comment.c_str(), expected.c_str()) == 0);
    
    status = generic_patlv->GetComment(0, EV_COMMENT_AFTER_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == true);
    

    status = generic_patlv->GetComment(8, EV_COMMENT_BEFORE_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == true);

    status = generic_patlv->GetComment(8, EV_COMMENT_AT_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == false);
    expected = "vector 8";
    CHECK(strcmp(comment.c_str(), expected.c_str()) == 0);

    status = generic_patlv->GetComment(8, EV_COMMENT_AFTER_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == false);
    expected = " this is a comment befoe vector 9 ";
    CHECK(strcmp(comment.c_str(), expected.c_str()) == 0);

    std::string expected_comment;
    status = generic_patlv->GetComment(16, EV_COMMENT_BEFORE_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == true);

    status = generic_patlv->GetComment(16, EV_COMMENT_AT_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == false);
    expected_comment = "vector 16";
    CHECK(strcmp(comment.c_str(), expected_comment.c_str()) == 0);

    status = generic_patlv->GetComment(16, EV_COMMENT_AFTER_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == false);
    expected_comment.clear();
    expected_comment += " this is a comment 1 or 3  befoe vector 17 ";
    expected_comment += "\n";
    expected_comment += " this is a comment 2 or 3  befoe vector 17 ";
    expected_comment += "\n";
    expected_comment += " this is a comment 3 or 3  befoe vector 17 ";
    CHECK(strcmp(comment.c_str(), expected_comment.c_str()) == 0);


    status = generic_patlv->GetComment(25, EV_COMMENT_BEFORE_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == true);

    status = generic_patlv->GetComment(25, EV_COMMENT_AT_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == false);
    expected = "vector 25";
    CHECK(strcmp(comment.c_str(), expected.c_str()) == 0);

    status = generic_patlv->GetComment(25, EV_COMMENT_AFTER_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == false);
    expected_comment.clear();
    expected_comment += " This is line 1 of 4 for a 4 vector multiline comment";
    expected_comment += "\n";
    expected_comment += "  This is line 2 of 4 for a 4 vector multiline comment";
    expected_comment += "\n";
    expected_comment += "  This is line 3 of 4 for a 4 vector multiline comment";
    expected_comment += "\n";
    expected_comment += "  This is line 4 of 4 for a 4 vector multiline comment";
    CHECK(strcmp(comment.c_str(), expected_comment.c_str()) == 0);


    // check MicoInstruction access methods
				       
    std::string microinst;
    status = generic_patlv->GetMicroInstruction(0, microinst);
    CHECK(status == true);
    CHECK(microinst.empty() == true);

    status = generic_patlv->GetMicroInstruction(1, microinst);
    CHECK(status == true);
    CHECK(microinst.empty() == false);
    expected = "SELECT 1";
    CHECK(strcmp(microinst.c_str(), expected.c_str()) ==0);
    
    status = generic_patlv->GetMicroInstruction(2, microinst);
    CHECK(status == true);
    CHECK(microinst.empty() == false);
    expected = "RPT 224";
    CHECK(strcmp(microinst.c_str(), expected.c_str()) ==0);
    
    status = generic_patlv->GetMicroInstruction(14, microinst);
    CHECK(status == true);
    CHECK(microinst.empty() == false);
    expected = "RPT 100";
    CHECK(strcmp(microinst.c_str(), expected.c_str()) ==0);
    
    status = generic_patlv->GetMicroInstruction(18, microinst);
    CHECK(status == true);
    CHECK(microinst.empty() == false);
    expected = "LOOPA 10";
    CHECK(strcmp(microinst.c_str(), expected.c_str()) ==0);

    status = generic_patlv->GetMicroInstruction(40, microinst);
    CHECK(status == true);
    CHECK(microinst.empty() == true);


    // Test SubsetPinTranslateVector API, converts ascii vector strings from on signal header
    // to another without updating the pattern workspace.

    EVO_SignalHeader* pinlist_sh = (EVO_SignalHeader*) TR_FindSymbol ("__DFSEG____VPatA_PinList__sh", EV_SIGNAL_HEADER);
    CHECK(pinlist_sh != NULL);
    EV_HeaderId pinlist_shid = pinlist_sh->GetHeaderId();
    EVP_PinSupportData* pinSupport = generic_patlv->GetPinSupportData();
    CHECK(pinSupport != NULL);
    pinSupport->SetDefaultPinListDirty(true);
    status = pinSupport->ResyncPinListData(0);
    CHECK(status==true);
    const char* userName = pinlist_sh->GetUserName();
    CHECK(userName != NULL);
    CHECK(strcmp(userName, "PinList") == 0);

    EVO_SignalHeader* SubsetAllBids_sh = (EVO_SignalHeader*) TR_FindSymbol ("__DFSEG____VPatA_SubsetAllBids__sh", EV_SIGNAL_HEADER);
    CHECK(SubsetAllBids_sh != NULL);
    userName = SubsetAllBids_sh->GetUserName();
    CHECK(userName != NULL);
    CHECK(strcmp(userName, "SubsetAllBids") == 0);
    
    EV_HeaderId SubsetAllBids_shid = SubsetAllBids_sh->GetHeaderId();

    EVO_SignalHeader* SubsetAllIns_sh = (EVO_SignalHeader*) TR_FindSymbol ("__DFSEG____VPatA_SubsetAllIns__sh", EV_SIGNAL_HEADER);
    CHECK(SubsetAllIns_sh != NULL);
    EV_HeaderId SubsetAllIns_shid = SubsetAllIns_sh->GetHeaderId();
    userName = SubsetAllIns_sh->GetUserName();
    CHECK(userName != NULL);
    CHECK(strcmp(userName, "SubsetAllIns") == 0);

    EVO_SignalHeader* SubsetAllOuts_sh = (EVO_SignalHeader*) TR_FindSymbol ("__DFSEG____VPatA_SubsetAllOuts__sh", EV_SIGNAL_HEADER);
    CHECK(SubsetAllOuts_sh != NULL);
    EV_HeaderId SubsetAllOuts_shid = SubsetAllOuts_sh->GetHeaderId();
    userName = SubsetAllOuts_sh->GetUserName();
    CHECK(userName != NULL);
    CHECK(strcmp(userName, "SubsetAllOuts") == 0);

    EVO_SignalHeader* SubsetAllOutsB_sh = (EVO_SignalHeader*) TR_FindSymbol ("__DFSEG____VPatA_SubsetAllOutsB__sh", EV_SIGNAL_HEADER);
    CHECK(SubsetAllOutsB_sh != NULL);
    EV_HeaderId SubsetAllOutsB_shid = SubsetAllOutsB_sh->GetHeaderId();
    userName = SubsetAllOutsB_sh->GetUserName();
    CHECK(userName != NULL);
    CHECK(strcmp(userName, "SubsetAllOutsB") == 0);
    
    EVO_SignalHeader* PinListRev_sh = (EVO_SignalHeader*) TR_FindSymbol ("__DFSEG____VPatA_AllPinsRev__sh", EV_SIGNAL_HEADER);
    CHECK(PinListRev_sh != NULL);
    EV_HeaderId PinListRev_shid = PinListRev_sh->GetHeaderId();
    userName = PinListRev_sh->GetUserName();
    CHECK(userName != NULL);
    CHECK(strcmp(userName, "AllPinsRev") == 0);

    std::vector<std::vector<int> > orig_gcellid_usages1;
    GetCellidUsages(generic_patlv, orig_gcellid_usages1);

    std::vector<std::vector<int> > orig_gcellid_usages2;
    GetCellidUsages(generic_patlv, orig_gcellid_usages2);
    bool same_usage = CheckCellUsages(orig_gcellid_usages1, orig_gcellid_usages2);
    CHECK(same_usage == true);




    std::string NewVec;
    std::string OrigVec = "HLHHLHHH 10111111 HLHHHHHL 10111110";
    EV_HeaderId emptyHeader;
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, pinlist_shid, "TS01", emptyHeader, NewVec);
    CHECK(status == false);
    CHECK(NewVec.empty());


    status = generic_patlv->SubsetPinTranslateVector(OrigVec, emptyHeader, "TS01", SubsetAllOutsB_shid, NewVec);
    CHECK(status == false);
    CHECK(NewVec.empty());

    std::string ExpectedVecAllOuts = "HLHHLHHH";
    std::string ExpectedVecAllOutsB = "HHLHHH";
    std::string ExpectedVecAllIns = "10111111";
    std::string ExpectedVecAllBids = "HLHHHHHL 10111110";

    // translate PinList to SubsetAllIns
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, pinlist_shid, "TS01", SubsetAllIns_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVecAllIns.c_str()) == 0);

    // translate PinList to SubsetAllBids
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, pinlist_shid, "TS01", SubsetAllBids_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVecAllBids.c_str()) == 0);

    // translate PinList to SubsetAllOuts
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, pinlist_shid, "TS01", SubsetAllOuts_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVecAllOuts.c_str()) == 0);

    // translate PinList to SubsetAllOutsB
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, pinlist_shid, "TS01", SubsetAllOutsB_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVecAllOutsB.c_str()) == 0);

    //    std::string OrigVec =   "HLHHLHHH 10111111 HLHHHHHL 10111110";
    std::string ExepectedRevVec = "01111101LHHHHHLH11111101HHHLHHLH";
    // translate PinList to PinListRev
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, pinlist_shid, "TS01", PinListRev_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExepectedRevVec.c_str()) == 0);

    OrigVec = "HLHHHHHH";
    // translate SubsetAllOuts to PinList
    std::string ExpectedVec = "HLHHHHHH XXXXXXXX XXXXXXXX XXXXXXXX";
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, SubsetAllOuts_shid, "TS01", pinlist_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVec.c_str()) == 0);

    ExpectedVec = "XXXXXXXX XXXXXXXX";
    // translate SubsetAllOuts to SubsetAllBids
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, SubsetAllOuts_shid, "TS01", SubsetAllBids_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVec.c_str()) == 0);

    ExpectedVec = "XXXXXXXX";
    // translate SubsetAllOuts to SubsetAllIns
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, SubsetAllOuts_shid, "TS01", SubsetAllIns_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVec.c_str()) == 0);

    OrigVec = "HHLLHH";
    // translate SubsetAllOutsB to PinList
    ExpectedVec = "XXHHLLHH XXXXXXXX XXXXXXXX XXXXXXXX";
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, SubsetAllOutsB_shid, "TS01", pinlist_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVec.c_str()) == 0);


    OrigVec = "10111111";
    ExpectedVec =  "XXXXXXXX 10111111 XXXXXXXX XXXXXXXX";
    // translate SubsetAllIns to PinList
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, SubsetAllIns_shid, "TS01", pinlist_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVec.c_str()) == 0);

    ExpectedVec = "XXXXXXXX XXXXXXXX";
    // translate SubsetAllIns to SubsetAllBids
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, SubsetAllIns_shid, "TS01", SubsetAllBids_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVec.c_str()) == 0);

    ExpectedVec = "XXXXXXXX";
    // translate SubsetAllIns to SubsetAllOuts
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, SubsetAllIns_shid, "TS01", SubsetAllOuts_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVec.c_str()) == 0);

    ExpectedVec = "XXXXXX";
    // translate SubsetAllIns to SubsetAllOutsB
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, SubsetAllIns_shid, "TS01", SubsetAllOutsB_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVec.c_str()) == 0);

    OrigVec = "HLHHHHHL 10111110";
    ExpectedVec =  "XXXXXXXX XXXXXXXX HLHHHHHL 10111110";
    // translate SubsetAllBids to PinList
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, SubsetAllBids_shid, "TS01", pinlist_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVec.c_str()) == 0);

    ExpectedVec = "XXXXXXXX";
    // translate SubsetAllBids to SubsetAllIns
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, SubsetAllBids_shid, "TS01", SubsetAllIns_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVec.c_str()) == 0);

    ExpectedVec = "XXXXXXXX";
    // translate SubsetAllBids to SubsetAllOuts
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, SubsetAllBids_shid, "TS01", SubsetAllOuts_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVec.c_str()) == 0);

    // Get CellId usages after calling SubsetPinTranslateVector verify it was not changed.
    std::vector<std::vector<int> > orig_gcellid_usages3;
    GetCellidUsages(generic_patlv, orig_gcellid_usages3);
    same_usage = CheckCellUsages(orig_gcellid_usages1, orig_gcellid_usages3);
    CHECK(same_usage == true);

}

// This test will verify the LCellToCellId table reuses unused lcellids and saving
// an used cellid does not cause a pattern load crash.
TEST(TestUnusedLCellId)
    
{

    cout << "-------------------------------" << endl;
    cout << "Executing TestUnusedLCellId    " << endl;
    cout << "-------------------------------" << endl;

    UnitTestSetupObjects setup ("Test1__0", "ACMask", "DCMask", "FuncLevels", "VPSA");
    CHECK(setup.Valid());
    if (!setup.Valid()) return;

    DIGITAL.SetTimeout(10);
    PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;


//---------------------------------------------------------------------------------------------------------- 
    // force resolve of ScanPat which is contiguosly linked to ScanPat2 in ThScan. ThFunc
    // only contains ScanPat2 (non scan pattern) but it will also resolve ScanPat because
    // on the Contiguous hook up in ThScan. This was causing a problem with resolve for
    // ScanPat. This execute is to verify that this issue is fixed.
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);


    std::cout << std::endl << "TestSetMethods:" << std::endl;

    EVO_TIPattern *vpat = (EVO_TIPattern*) TR_FindSymbol ( "VPatA", EV_TI_PATTERN);
    CHECK(vpat != NULL);
    
    PatternLV* generic_patlv = vpat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);

    bool status = false;
    int pin = 9;
    
    const Int2dArray* ltogcellid = generic_patlv->GetLtoGCellIds();
    const IntArray& lcellid_to_cellid = (*ltogcellid)[pin];
    int num_cellids = lcellid_to_cellid.LargestDefined() + 1;
    int *lcellid_to_cellid_array = lcellid_to_cellid.GetArray();

    // check no unused cellids to start
    bool found_unsed = false;
    for (int lcellid = 0; lcellid < num_cellids && found_unsed == false; lcellid++) {
        if (lcellid_to_cellid_array[lcellid] < 0)
            found_unsed = true;
    }
    CHECK(found_unsed == false);

    std::string newVector;
    newVector = "XXXXXXXX 0c110011 LLHHLLHH XXXXXXXX";
    status = generic_patlv->SetVectorAliases(3, newVector);
    CHECK(status == true);
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);
    
    // put the original vector back
    newVector = "XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX";
    status = generic_patlv->SetVectorAliases(3, newVector);
    CHECK(status == true);

    // verify only 0 usage for the C alias on pin P008
    const Int2dArray* ltogcellid2 = generic_patlv->GetLtoGCellIds();
    const IntArray& lcellid_to_cellid2 = (*ltogcellid2)[pin];
    num_cellids = lcellid_to_cellid2.LargestDefined() + 1;
    lcellid_to_cellid_array = lcellid_to_cellid2.GetArray();
    
    found_unsed = false;
    for (int lcellid = 0; lcellid < num_cellids && found_unsed == false; lcellid++) {
        if (lcellid_to_cellid_array[lcellid] < 0)
            found_unsed = true;
    }
    CHECK(found_unsed == true);
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);

    // put it back and check for 0 usages in the lcellToCellid array
    newVector = "XXXXXXXX 0c110011 LLHHLLHH XXXXXXXX";
    status = generic_patlv->SetVectorAliases(3, newVector);
    CHECK(status == true);

    // verify only 0 usage for the C alias on pin P008
    const Int2dArray* ltogcellid3 = generic_patlv->GetLtoGCellIds();
    const IntArray& lcellid_to_cellid3 = (*ltogcellid2)[pin];
    num_cellids = lcellid_to_cellid3.LargestDefined() + 1;
    lcellid_to_cellid_array = lcellid_to_cellid3.GetArray();
    

    found_unsed = false;
    for (int lcellid = 0; lcellid < num_cellids && found_unsed == false; lcellid++) {
        if (lcellid_to_cellid_array[lcellid] < 0)
            found_unsed = true;
    }
    CHECK(found_unsed == false);

    // put the original vector back
    newVector = "XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX";
    status = generic_patlv->SetVectorAliases(3, newVector);
    CHECK(status == true);

}

TEST(TestValidateMethods)
{
    std::cout << std::endl << "TestValidateMethods:" << std::endl;

    EVO_TIPattern *vpat = (EVO_TIPattern*) TR_FindSymbol ( "VPatA", EV_TI_PATTERN);
    CHECK(vpat != NULL);
    
    PatternLV* generic_patlv = vpat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);

    // check ValidateLabel method

    bool status = false;
    std::string labelname;
    status = generic_patlv->ValidateLabel(labelname);
    CHECK(status == false);

    labelname = "Label2";
    status = generic_patlv->ValidateLabel(labelname);
    CHECK(status == true);

    labelname = "label2";
    status = generic_patlv->ValidateLabel(labelname);
    CHECK(status == false);

    labelname = "label";
    status = generic_patlv->ValidateLabel(labelname);
    CHECK(status == true);

    labelname = "label11";
    status = generic_patlv->ValidateLabel(labelname);
    CHECK(status == true);

    // Check ValidateVectorAliases method
    EV_HeaderId headerid;
    std::string vector_aliases;
    status = generic_patlv->ValidateVectorAliases(headerid, vector_aliases);
    CHECK(status == false);

    headerid = generic_patlv->GetSignalHeaderId(0);
    status = generic_patlv->ValidateVectorAliases(headerid, vector_aliases);
    CHECK(status == false);

    vector_aliases = "XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX";
    status = generic_patlv->ValidateVectorAliases(headerid, vector_aliases);
    CHECK(status == true);
    std::string expected;
    expected = "                                   ";
    CHECK(strcmp(vector_aliases.c_str(), expected.c_str()) == 0);
    
    vector_aliases = "XXWWXXXX XXXXXXXX XXXXXjXX XXXXjXXX";
    status = generic_patlv->ValidateVectorAliases(headerid, vector_aliases);
    CHECK(status == false);
    expected = "  WW                   j       j   ";
    CHECK(strcmp(vector_aliases.c_str(), expected.c_str()) == 0);

    headerid = generic_patlv->GetSignalHeaderId(26);
    vector_aliases = "00000010";
    status = generic_patlv->ValidateVectorAliases(headerid, vector_aliases);
    CHECK(status == true);
    expected = "        ";
    CHECK(strcmp(vector_aliases.c_str(), expected.c_str()) == 0);

    vector_aliases = "w000w01w";
    status = generic_patlv->ValidateVectorAliases(headerid, vector_aliases);
    CHECK(status == false);
    expected = "w   w  w"          ;
    CHECK(strcmp(vector_aliases.c_str(), expected.c_str()) == 0);

    headerid = generic_patlv->GetSignalHeaderId(32);
    vector_aliases = "LLLLLHLL 00000100";
    status = generic_patlv->ValidateVectorAliases(headerid, vector_aliases);
    CHECK(status == true);
    expected = "                 ";          ;
    CHECK(strcmp(vector_aliases.c_str(), expected.c_str()) == 0);

    vector_aliases = "jjLLjHLL j0000100";
    status = generic_patlv->ValidateVectorAliases(headerid, vector_aliases);
    CHECK(status == false);
    expected = "jj  j    j       ";
    CHECK(strcmp(vector_aliases.c_str(), expected.c_str()) == 0);


    // Bus direction check
    EVO_TIPattern *pat = (EVO_TIPattern*) TR_FindSymbol ( "Pat1_DR2288_Bus", EV_TI_PATTERN);
    CHECK_ABORT_FAIL(pat != NULL);

    PatternLV* generic_patlv2 = pat->GetGenericPatternLVI(0);
    CHECK_ABORT_FAIL(generic_patlv2 != NULL);

    // Original data, should pass
    headerid = generic_patlv2->GetSignalHeaderId(5);
    vector_aliases = "LHHHHHHHLHHHHHHH0111111101111111 LHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHL 0111111110111111110111111110111111110111111110111111110111111110";
    status = generic_patlv2->ValidateVectorAliases(headerid, vector_aliases);
    CHECK(status == true);
    expected =       "                                                                                                                                                                  ";
    CHECK_EQUAL(expected, vector_aliases);

    // Mixing mask and output, should pass
    vector_aliases = "LHHHHHHHXHHHHHHH0111111101111111 LHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHL 0111111110111111110111111110111111110111111110111111110111111110";
    status = generic_patlv2->ValidateVectorAliases(headerid, vector_aliases);
    CHECK(status == true);
    expected =       "                                                                                                                                                                  ";
    CHECK_EQUAL(expected, vector_aliases);

    // Mixing input and output, should fail
    vector_aliases = "LHHHHHHHLHHHHHHH01111111L1111111 LHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHL 0111111110111111110111111110111111110111111110111111110111111110";
    status = generic_patlv2->ValidateVectorAliases(headerid, vector_aliases);
    CHECK(status == false);
    expected =       "                01111111L1111111                                                                                                                                  ";
    CHECK_EQUAL(expected, vector_aliases);

    // Mixing input and mask, should fail
    vector_aliases = "LHHHHHHHLHHHHHHH01111111X1111111 LHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHL 0111111110111111110111111110111111110111111110111111110111111110";
    status = generic_patlv2->ValidateVectorAliases(headerid, vector_aliases);
    CHECK(status == false);
    expected =       "                01111111X1111111                                                                                                                                  ";
    CHECK_EQUAL(expected, vector_aliases);

    // Mixing input and output, should fail
    vector_aliases = "LHHHHHHH0HHHHHHH0111111101111111 LHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHL 0111111110111111110111111110111111110111111110111111110111111110";
    status = generic_patlv2->ValidateVectorAliases(headerid, vector_aliases);
    CHECK(status == false);
    expected =       "LHHHHHHH0HHHHHHH                                                                                                                                                  ";
    CHECK_EQUAL(expected, vector_aliases);
	
    // check ValidateMicroInstruction
    std::string microinst;
    status = generic_patlv->ValidateMicroInstruction(microinst);
    CHECK(status == true);

    microinst = "LoopA 20";
    status = generic_patlv->ValidateMicroInstruction(microinst);
    CHECK(status == true);

    microinst = "Loopt 30";
    status = generic_patlv->ValidateMicroInstruction(microinst);
    CHECK(status == false);
	  
    microinst = "rpt 1000";
    status = generic_patlv->ValidateMicroInstruction(microinst);
    CHECK(status == true);

    microinst = "CA--";
    status = generic_patlv->ValidateMicroInstruction(microinst);
    CHECK(status == true);

    microinst = "rpt 100, CA--";
    status = generic_patlv->ValidateMicroInstruction(microinst);
    CHECK(status == true);

    microinst = "rpt 100, stop";
    status = generic_patlv->ValidateMicroInstruction(microinst);
    CHECK(status == false);

}


TEST(TestSearchMethods)
{
    std::cout << std::endl << "TestSearchMethods:" << std::endl;

    EVO_TIPattern *vpat = (EVO_TIPattern*) TR_FindSymbol ( "VPatA", EV_TI_PATTERN);
    CHECK(vpat != NULL);
    
    PatternLV* generic_patlv = vpat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);


    std::string searchString ("label2");
    std::string replaceString;
    UTLPatReplaceMode replaceMode = UTLPatReplaceNone;
    int startField = UTLSearchPatLABEL;
    int searchField = UTLSearchPatAllFields;
    int startVec = 0;
    int numVecs = 100;
    int startIndex = 0;
    int endIndex = 400;
    bool caseSensitive = true;
    bool regExpression = false;
    int matchVec =0;
    int matchField = UTLSearchPatLAST;
    int matchIndex =0;
    int matchLength = 0;
    int numOccurrences = 0;

    //----------------------------------------------------------------------------------
    // search in all fields
    //----------------------------------------------------------------------------------


    // search for vector labels

    bool found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					  caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(true,found);
    CHECK_EQUAL(13,matchVec);
    CHECK_EQUAL(UTLSearchPatLABEL,matchField);
    CHECK_EQUAL(0,matchIndex);
    CHECK_EQUAL(6,matchLength);

    startVec =11;
    numVecs = 14;

    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(true,found);
    CHECK_EQUAL(13,matchVec);
    CHECK_EQUAL(UTLSearchPatLABEL,matchField);
    CHECK_EQUAL(0,matchIndex);
    CHECK_EQUAL(6,matchLength);
    

    startVec =0;
    numVecs = 12;

    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(false,found);

    startVec = 14;
    numVecs = 44;
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(false,found);

    // search for vector aliases
    startVec =0;
    numVecs = 44;
    searchString = std::string("11111011");
    
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(10,matchVec);
    CHECK_EQUAL(UTLSearchPatVECTOR,matchField);
    CHECK_EQUAL(9,matchIndex);
    CHECK_EQUAL(8,matchLength);


    searchString = std::string("LLLHLLLL");
    
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(24,matchVec);
    CHECK_EQUAL(UTLSearchPatVECTOR,matchField);
    CHECK_EQUAL(0,matchIndex);
    CHECK_EQUAL(8,matchLength);

    // search for wft ref
    searchString = std::string("WF2");
    caseSensitive = true;

    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(30,matchVec);
    CHECK_EQUAL(UTLSearchPatWFREF,matchField);
    CHECK_EQUAL(0,matchIndex);
    CHECK_EQUAL(3,matchLength);


    searchString = std::string("wft2");

    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(12,matchVec);
    CHECK_EQUAL(UTLSearchPatWFREF,matchField);
    CHECK_EQUAL(0,matchIndex);
    CHECK_EQUAL(4,matchLength);

    // search for comment

    searchString = std::string("vector 43");

    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);


    CHECK_EQUAL(true,found);
    CHECK_EQUAL(43,matchVec);
    CHECK_EQUAL(UTLSearchPatCOMMENT,matchField);
    CHECK_EQUAL(0,matchIndex);
    CHECK_EQUAL(9,matchLength);
    

    searchString = std::string("vector 23");

    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);


    CHECK_EQUAL(true,found);
    CHECK_EQUAL(23,matchVec);
    CHECK_EQUAL(UTLSearchPatCOMMENT,matchField);
    CHECK_EQUAL(0,matchIndex);
    CHECK_EQUAL(9,matchLength);
    

    searchString = std::string("vector 17");

    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);


    CHECK_EQUAL(true,found);
    CHECK_EQUAL(16,matchVec);
    CHECK_EQUAL(UTLSearchPatCOMMENT_AFTER,matchField);
    CHECK_EQUAL(33,matchIndex);
    CHECK_EQUAL(9,matchLength);
    
    // search for micro instruction

    searchString = std::string("loopa");
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(false,found);


    searchString = std::string("rpt 10");

    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(false,found);


    searchString = std::string("rpt");
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(false,found);


    caseSensitive = false;
    searchString = std::string("loopa");
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);


    CHECK_EQUAL(true,found);
    CHECK_EQUAL(18,matchVec);
    CHECK_EQUAL(UTLSearchPatMICRO,matchField);
    CHECK_EQUAL(0,matchIndex);
    CHECK_EQUAL(5,matchLength);
    

    searchString = std::string("rpt 10");

    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);


    CHECK_EQUAL(true,found);
    CHECK_EQUAL(14,matchVec);
    CHECK_EQUAL(UTLSearchPatMICRO,matchField);
    CHECK_EQUAL(0,matchIndex);
    CHECK_EQUAL(6,matchLength);

    searchString = std::string("rpt");
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);


    CHECK_EQUAL(true,found);
    CHECK_EQUAL(2,matchVec);
    CHECK_EQUAL(UTLSearchPatMICRO,matchField);
    CHECK_EQUAL(0,matchIndex);
    CHECK_EQUAL(3,matchLength);


    searchString = std::string(" N ");
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);


    CHECK_EQUAL(true,found);
    CHECK_EQUAL(10,matchVec);
    CHECK_EQUAL(UTLSearchPatDSP,matchField);
    CHECK_EQUAL(0,matchIndex);
    CHECK_EQUAL(3,matchLength);


    searchString = std::string("N N");
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);


    CHECK_EQUAL(true,found);
    CHECK_EQUAL(9,matchVec);
    CHECK_EQUAL(UTLSearchPatDSP,matchField);
    CHECK_EQUAL(0,matchIndex);
    CHECK_EQUAL(3,matchLength);


    searchString = std::string("T  ");
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);


    CHECK_EQUAL(true,found);
    CHECK_EQUAL(38,matchVec);
    CHECK_EQUAL(UTLSearchPatSYNC,matchField);
    CHECK_EQUAL(0,matchIndex);
    CHECK_EQUAL(3,matchLength);


    searchString = std::string("TT ");
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);


    CHECK_EQUAL(true,found);
    CHECK_EQUAL(42,matchVec);
    CHECK_EQUAL(UTLSearchPatSYNC,matchField);
    CHECK_EQUAL(0,matchIndex);
    CHECK_EQUAL(3,matchLength);


    //----------------------------------------------------------------------------------
    // search in label field only
    //----------------------------------------------------------------------------------

    startField = UTLSearchPatLABEL;
    searchField = UTLSearchPatLABEL;
    startVec =0;
    numVecs = 14;
    caseSensitive = true;

    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					  caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(false,found);

    searchString = std::string("vector");

    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					  caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(true,found);
    CHECK_EQUAL(0,matchVec);
    CHECK_EQUAL(UTLSearchPatLABEL,matchField);
    CHECK_EQUAL(6,matchIndex);
    CHECK_EQUAL(6,matchLength);


    searchString = std::string("label");

    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					  caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(0,matchVec);
    CHECK_EQUAL(UTLSearchPatLABEL,matchField);
    CHECK_EQUAL(13,matchIndex);
    CHECK_EQUAL(5,matchLength);


    searchString = std::string("LaBEl");
    caseSensitive = false;
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					  caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(true,found);
    CHECK_EQUAL(0,matchVec);
    CHECK_EQUAL(UTLSearchPatLABEL,matchField);
    CHECK_EQUAL(13,matchIndex);
    CHECK_EQUAL(5,matchLength);


    //----------------------------------------------------------------------------------
    // search in vector aliases
    //----------------------------------------------------------------------------------
    startField = UTLSearchPatVECTOR;
    searchField = UTLSearchPatVECTOR;
    caseSensitive = false;

    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					  caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(false,found);


    searchString = std::string("11111011");
    
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(10,matchVec);
    CHECK_EQUAL(UTLSearchPatVECTOR,matchField);
    CHECK_EQUAL(9,matchIndex);
    CHECK_EQUAL(8,matchLength);


    startVec =0;
    numVecs = 55;
    searchString = std::string("00000001");
    
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(28,matchVec);
    CHECK_EQUAL(UTLSearchPatVECTOR,matchField);
    CHECK_EQUAL(0,matchIndex);
    CHECK_EQUAL(8,matchLength);


    // search horizontal case sensitive
    caseSensitive = true;
    searchString = std::string("cCc");
    
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(47,matchVec);
    CHECK_EQUAL(UTLSearchPatVECTOR,matchField);
    CHECK_EQUAL(9,matchIndex);
    CHECK_EQUAL(3,matchLength);



    // search horizontal regular expression, case sensitive
    searchString = std::string("HLL.*LH");
    regExpression = true;
    caseSensitive = true;

    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(22,matchVec);
    CHECK_EQUAL(UTLSearchPatVECTOR,matchField);
    CHECK_EQUAL(1,matchIndex);
    CHECK_EQUAL(19,matchLength);

    searchString = std::string("L.*cCc.*10");
    
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(47,matchVec);
    CHECK_EQUAL(UTLSearchPatVECTOR,matchField);
    CHECK_EQUAL(4,matchIndex);
    CHECK_EQUAL(19,matchLength);


    
    // search horizontal regular expression, case insenstive
    searchString = std::string("HlL.*Lh");
    caseSensitive = false;

    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(22,matchVec);
    CHECK_EQUAL(UTLSearchPatVECTOR,matchField);
    CHECK_EQUAL(1,matchIndex);
    CHECK_EQUAL(19,matchLength);
    
    searchString = std::string("L.*ccc.*10");
    
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(44,matchVec);
    CHECK_EQUAL(UTLSearchPatVECTOR,matchField);
    CHECK_EQUAL(7,matchIndex);
    CHECK_EQUAL(19,matchLength);


    // case insensitive 
    caseSensitive = false;
    searchString = std::string("cCc");
    
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(44,matchVec);
    CHECK_EQUAL(UTLSearchPatVECTOR,matchField);
    CHECK_EQUAL(9,matchIndex);
    CHECK_EQUAL(3,matchLength);


    

    //----------------------------------------------------------------------------------
    // search in WaveformRef
    //----------------------------------------------------------------------------------
    startField = UTLSearchPatWFREF;
    searchField = UTLSearchPatWFREF;
    caseSensitive = false;
    regExpression = false;


    searchString = std::string("wf1");
    
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(26,matchVec);
    CHECK_EQUAL(UTLSearchPatWFREF,matchField);
    CHECK_EQUAL(0,matchIndex);
    CHECK_EQUAL(3,matchLength);


    searchString = std::string("WfT1");
    
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(6,matchVec);
    CHECK_EQUAL(UTLSearchPatWFREF,matchField);
    CHECK_EQUAL(0,matchIndex);
    CHECK_EQUAL(4,matchLength);



    //----------------------------------------------------------------------------------
    // search in Micro Instructions
    //----------------------------------------------------------------------------------
    startField = UTLSearchPatMICRO;
    searchField = UTLSearchPatMICRO;
    caseSensitive = false;

    caseSensitive = false;
    searchString = std::string("lOoPA");
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);


    CHECK_EQUAL(true,found);
    CHECK_EQUAL(18,matchVec);
    CHECK_EQUAL(UTLSearchPatMICRO,matchField);
    CHECK_EQUAL(0,matchIndex);
    CHECK_EQUAL(5,matchLength);
    

    searchString = std::string("EnDlOoPA");
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);


    CHECK_EQUAL(true,found);
    CHECK_EQUAL(23,matchVec);
    CHECK_EQUAL(UTLSearchPatMICRO,matchField);
    CHECK_EQUAL(0,matchIndex);
    CHECK_EQUAL(8,matchLength);
    



    //----------------------------------------------------------------------------------
    // search in comments
    //----------------------------------------------------------------------------------

    startField = UTLSearchPatCOMMENT;
    searchField = UTLSearchPatCOMMENT;
    caseSensitive = false;

    searchString = std::string("vector comment");
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);


    CHECK_EQUAL(true,found);
    CHECK_EQUAL(54,matchVec);
    CHECK_EQUAL(UTLSearchPatCOMMENT,matchField);
    CHECK_EQUAL(5,matchIndex);
    CHECK_EQUAL(14,matchLength);


    searchString = std::string("vector.*8");
    regExpression = true;
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);


    CHECK_EQUAL(true,found);
    CHECK_EQUAL(8,matchVec);
    CHECK_EQUAL(UTLSearchPatCOMMENT, matchField);
    CHECK_EQUAL(0,matchIndex);
    CHECK_EQUAL(8,matchLength);

    startVec =9;
    numVecs = 20;
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);


    CHECK_EQUAL(true,found);
    CHECK_EQUAL(18,matchVec);
    CHECK_EQUAL(UTLSearchPatCOMMENT, matchField);
    CHECK_EQUAL(0,matchIndex);
    CHECK_EQUAL(9,matchLength);


    startVec = 20;
    numVecs = 40;
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);


    CHECK_EQUAL(true,found);
    CHECK_EQUAL(28,matchVec);
    CHECK_EQUAL(UTLSearchPatCOMMENT, matchField);
    CHECK_EQUAL(0,matchIndex);
    CHECK_EQUAL(9,matchLength);



    //----------------------------------------------------------------------------------
    // Test Vertical search in vector data
    //----------------------------------------------------------------------------------
    
    startVec = 0;
    numVecs = 55;
    searchString = std::string("HHHX");
    regExpression = false;
    caseSensitive = true;
    found =  generic_patlv->SearchReplaceVert(searchString, replaceString, replaceMode, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchIndex, matchLength, numOccurrences);


    CHECK_EQUAL(true,found);
    CHECK_EQUAL(17,matchVec);
    CHECK_EQUAL(UTLSearchPatCOMMENT, matchField);
    CHECK_EQUAL(3,matchIndex);
    CHECK_EQUAL(4,matchLength);

    searchString = std::string("01XLHHH");
    found =  generic_patlv->SearchReplaceVert(searchString, replaceString, replaceMode, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchIndex, matchLength, numOccurrences);


    CHECK_EQUAL(true,found);
    CHECK_EQUAL(34,matchVec);
    CHECK_EQUAL(UTLSearchPatCOMMENT, matchField);
    CHECK_EQUAL(27,matchIndex);
    CHECK_EQUAL(7,matchLength);
 

    searchString = std::string("LLX11011");
    found =  generic_patlv->SearchReplaceVert(searchString, replaceString, replaceMode, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchIndex, matchLength, numOccurrences);


    CHECK_EQUAL(true,found);
    CHECK_EQUAL(34,matchVec);
    CHECK_EQUAL(UTLSearchPatCOMMENT, matchField);
    CHECK_EQUAL(20,matchIndex);
    CHECK_EQUAL(8,matchLength);

    // case sensitive vertical search
    searchString = std::string("11C11C");
    found =  generic_patlv->SearchReplaceVert(searchString, replaceString, replaceMode, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchIndex, matchLength, numOccurrences);


    CHECK_EQUAL(true,found);
    CHECK_EQUAL(42,matchVec);
    CHECK_EQUAL(10,matchIndex);
    CHECK_EQUAL(6,matchLength);


    // do search case insenstive
    searchString = std::string("llx11011");
    caseSensitive = false;
    found =  generic_patlv->SearchReplaceVert(searchString, replaceString, replaceMode, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchIndex, matchLength, numOccurrences);


    CHECK_EQUAL(true,found);
    CHECK_EQUAL(34,matchVec);
    CHECK_EQUAL(20,matchIndex);
    CHECK_EQUAL(8,matchLength);

    searchString = std::string("11C11C");
    found =  generic_patlv->SearchReplaceVert(searchString, replaceString, replaceMode, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchIndex, matchLength, numOccurrences);


    CHECK_EQUAL(true,found);
    CHECK_EQUAL(42,matchVec);
    CHECK_EQUAL(9,matchIndex);
    CHECK_EQUAL(6,matchLength);


    // do search case insenstive with regular expression
    
    searchString = std::string("lL.*Lh");
    caseSensitive = false;
    regExpression = true;
    found =  generic_patlv->SearchReplaceVert(searchString, replaceString, replaceMode, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchIndex, matchLength, numOccurrences);


    CHECK_EQUAL(true,found);
    CHECK_EQUAL(21,matchVec);
    CHECK_EQUAL(2,matchIndex);
    CHECK_EQUAL(30,matchLength);

}


TEST(TestReplaceMethods)
{
    std::cout << std::endl << "TestReplaceMethods:" << std::endl;

    EVO_TIPattern *vpat = (EVO_TIPattern*) TR_FindSymbol ( "VPatA", EV_TI_PATTERN);
    CHECK(vpat != NULL);
    
    PatternLV* generic_patlv = vpat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);


    std::string searchString ("label2");
    std::string replaceString;
    UTLPatReplaceMode replaceMode = UTLPatReplaceNone;
    int startField = UTLSearchPatLABEL;
    int searchField = UTLSearchPatAllFields;
    int startVec = 0;
    int numVecs = 100;
    int startIndex = 0;
    int endIndex = 400;
    bool caseSensitive = true;
    bool regExpression = false;
    int matchVec =0;
    int matchField = UTLSearchPatLAST;
    int matchIndex =0;
    int matchLength = 0;
    int numOccurrences = 0;
    bool status = false;

    //----------------------------------------------------------------------------------
    // replace in all fields
    //----------------------------------------------------------------------------------

    // replace vector with line at first occurrance
    searchString = std::string("vector");
    replaceString = std::string("line");
    replaceMode = UTLPatReplaceOne;

    bool found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					  caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(true,found);
    CHECK_EQUAL(0 ,matchVec);
    CHECK_EQUAL(UTLSearchPatLABEL,matchField);
    CHECK_EQUAL(6,matchIndex);
    CHECK_EQUAL(6,matchLength);
    CHECK_EQUAL(1, numOccurrences);

    // verify it changed
    std::string labelString;
    status = generic_patlv->GetLabel(0, labelString);
    CHECK_EQUAL(true,status);
    CHECK(strcmp(labelString.c_str(), "first_line_label") == 0);


    // put it back

    searchString = std::string("line");
    replaceString = std::string("vector");
    replaceMode = UTLPatReplaceOne;

    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(true,found);
    CHECK_EQUAL(0 ,matchVec);
    CHECK_EQUAL(UTLSearchPatLABEL,matchField);
    CHECK_EQUAL(6,matchIndex);
    CHECK_EQUAL(4,matchLength);
    CHECK_EQUAL(1, numOccurrences);

    // verify it changed
    status = generic_patlv->GetLabel(0, labelString);
    CHECK_EQUAL(true,status);
    CHECK(strcmp(labelString.c_str(), "first_vector_label") == 0);

    // replace all occurances of vector with line

    searchString = std::string("vector");
    replaceString = std::string("line");
    replaceMode = UTLPatReplaceAll;

    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					  caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(true,found);
    CHECK_EQUAL(64, numOccurrences);

    // verify it changed
    status = generic_patlv->GetLabel(0, labelString);
    CHECK_EQUAL(true,status);
    CHECK(strcmp(labelString.c_str(), "first_line_label") == 0);

    std::string commentString;
    status = generic_patlv->GetComment(30, EV_COMMENT_AT_VECTOR, commentString);
    CHECK_EQUAL(true,status);
    CHECK(strcmp(commentString.c_str(), "line 30") == 0);

    status = generic_patlv->GetComment(54, EV_COMMENT_AT_VECTOR, commentString);
    CHECK_EQUAL(true,status);
    CHECK(strcmp(commentString.c_str(), "Last line comment") == 0);

    status = generic_patlv->GetComment(54, EV_COMMENT_AFTER_VECTOR, commentString);
    CHECK_EQUAL(true,status);
    CHECK(strcmp(commentString.c_str(), " comment after the last line ") == 0);


    // put it back
    searchString = std::string("line");
    replaceString = std::string("vector");
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(true,found);
    CHECK_EQUAL(72, numOccurrences);

    // verify it changed
    status = generic_patlv->GetLabel(0, labelString);
    CHECK_EQUAL(true,status);
    CHECK(strcmp(labelString.c_str(), "first_vector_label") == 0);

    status = generic_patlv->GetComment(30, EV_COMMENT_AT_VECTOR, commentString);
    CHECK_EQUAL(true,status);
    CHECK(strcmp(commentString.c_str(), "vector 30") == 0);

    status = generic_patlv->GetComment(54, EV_COMMENT_AT_VECTOR, commentString);
    CHECK_EQUAL(true,status);
    CHECK(strcmp(commentString.c_str(), "Last vector comment") == 0);

    status = generic_patlv->GetComment(54, EV_COMMENT_AFTER_VECTOR, commentString);
    CHECK_EQUAL(true,status);
    CHECK(strcmp(commentString.c_str(), " comment after the last vector ") == 0);

    //----------------------------------------------------------------------------------
    // Test Horizontal replace in vector data
    //----------------------------------------------------------------------------------

    // Horizontal vector data replace, case sensitive
    searchString =  std::string("11011111");
    replaceString = std::string("00110000");
    replaceMode = UTLPatReplaceAll;
    caseSensitive = true;
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(true,found);
    CHECK_EQUAL(8, numOccurrences);

    // verify all the locations changed
    std::string vectorData;
    status = generic_patlv->GetVectorAliases(7, vectorData);
    CHECK(status == true);

    CHECK(strcmp(vectorData.c_str(), "HHLHHHHH 00110000 HHLHHHHH 00110000") == 0);

    status = generic_patlv->GetVectorAliases(17, vectorData);
    CHECK(status == true);

    CHECK(strcmp(vectorData.c_str(), "HHLHHHHH 00110000 HHLHHHHH 00110000") == 0);
    
    status = generic_patlv->GetVectorAliases(39, vectorData);
    CHECK(status == true);

    CHECK(strcmp(vectorData.c_str(), "HHLHHHHH 00110000 00110000 HHLHHHHH") == 0);

    status = generic_patlv->GetVectorAliases(49, vectorData);
    CHECK(status == true);

    CHECK(strcmp(vectorData.c_str(), "HHLHHHHH 00110000 00110000 HHLHHHHH") == 0);


    // put the changes back
    searchString =  std::string("00110000");
    replaceString = std::string("11011111");
    replaceMode = UTLPatReplaceAll;
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(true,found);
    CHECK_EQUAL(8, numOccurrences);

    // verify all the locations changed
    status = generic_patlv->GetVectorAliases(7, vectorData);
    CHECK(status == true);

    CHECK(strcmp(vectorData.c_str(), "HHLHHHHH 11011111 HHLHHHHH 11011111") == 0);

    status = generic_patlv->GetVectorAliases(17, vectorData);
    CHECK(status == true);

    CHECK(strcmp(vectorData.c_str(), "HHLHHHHH 11011111 HHLHHHHH 11011111") == 0);
    
    status = generic_patlv->GetVectorAliases(39, vectorData);
    CHECK(status == true);

    CHECK(strcmp(vectorData.c_str(), "HHLHHHHH 11011111 11011111 HHLHHHHH") == 0);

    status = generic_patlv->GetVectorAliases(49, vectorData);
    CHECK(status == true);

    CHECK(strcmp(vectorData.c_str(), "HHLHHHHH 11011111 11011111 HHLHHHHH") == 0);

    // case sensitive data
    searchString =  std::string("CCC1");
    replaceString = std::string("ccc0");
    replaceMode = UTLPatReplaceAll;
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(true,found);
    CHECK_EQUAL(1, numOccurrences);

    // verify all the locations changed
    status = generic_patlv->GetVectorAliases(44, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHHL ccc01110 11111110 HHHHHHHL") == 0);

    // put the changes back
    searchString =  std::string("ccc0");
    replaceString = std::string("CCC1");
    replaceMode = UTLPatReplaceAll;
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(true,found);
    CHECK_EQUAL(1, numOccurrences);

    // verify all the locations changed
    status = generic_patlv->GetVectorAliases(44, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHHL CCC11110 11111110 HHHHHHHL") == 0);


    //----------------------------------------------------------------------------------
    // Test Horizontal replace one, case insenstive in vector data
    //----------------------------------------------------------------------------------

    searchString = std::string("hlhhhhhh");
    replaceString = std::string("LHLLLLLL");
    replaceMode = UTLPatReplaceOne;
    startVec = 10;
    numVecs = 50;
    startIndex = 0;
    caseSensitive = false;
       

    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(true,found);
    CHECK_EQUAL(1, numOccurrences);

    


    // verify the vectors have changed.
    status = generic_patlv->GetVectorAliases(18, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LHLLLLLL 10111111 HLHHHHHH 10111111") == 0);


    // put back the change

    searchString = std::string("lhllllll");
    replaceString = std::string("HLHHHHHH");

    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(true,found);
    CHECK_EQUAL(1, numOccurrences);


    // verify the vectors have changed back.

    status = generic_patlv->GetVectorAliases(18, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HLHHHHHH 10111111 HLHHHHHH 10111111") == 0);


    //----------------------------------------------------------------------------------
    // Test Horizontal replace all, case insenstive in vector data
    //----------------------------------------------------------------------------------

    searchString = std::string("lhhhhhhh");
    replaceString = std::string("HLLLLLLL");
    replaceMode = UTLPatReplaceAll;

    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(true,found);
    CHECK_EQUAL(8, numOccurrences);

    // verify the vectors have changed.

    status = generic_patlv->GetVectorAliases(5 , vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HLLLLLLL 01111111 HLLLLLLL 01111111") == 0);
    status = generic_patlv->GetVectorAliases(19, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HLLLLLLL 01111111 HLLLLLLL 01111111") == 0);
    status = generic_patlv->GetVectorAliases(37, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HLLLLLLL 01111111 01111111 HLLLLLLL") == 0);
    status = generic_patlv->GetVectorAliases(51, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HLLLLLLL 01111111 01111111 HLLLLLLL") == 0);


    // put back the change

    searchString = std::string("hlllllll");
    replaceString = std::string("LHHHHHHH");
    replaceMode = UTLPatReplaceAll;

    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(12, numOccurrences);

    status = generic_patlv->GetVectorAliases(5 , vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LHHHHHHH 01111111 LHHHHHHH 01111111") == 0);
    status = generic_patlv->GetVectorAliases(19, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LHHHHHHH 01111111 LHHHHHHH 01111111") == 0);
    status = generic_patlv->GetVectorAliases(21, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LHHHHHHH 10000000 LHHHHHHH 10000000") == 0);
    status = generic_patlv->GetVectorAliases(35, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LHHHHHHH 10000000 LHHHHHHH 10000000") == 0);
    status = generic_patlv->GetVectorAliases(37, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LHHHHHHH 01111111 01111111 LHHHHHHH") == 0);
    status = generic_patlv->GetVectorAliases(51, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LHHHHHHH 01111111 01111111 LHHHHHHH") == 0);

    status = generic_patlv->SetVectorAliases(21, "HLLLLLLL 10000000 HLLLLLLL 10000000");
    CHECK_EQUAL(true,status);
    status = generic_patlv->SetVectorAliases(35, "HLLLLLLL 10000000 HLLLLLLL 10000000");
    CHECK_EQUAL(true,status);


    // horizontal replace all, case insenstive

    caseSensitive = false;
    searchString =  std::string("CCC1");
    replaceString = std::string("ccc0");
    replaceMode = UTLPatReplaceAll;
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(true,found);
    CHECK_EQUAL(2, numOccurrences);

    // verify all the locations changed
    status = generic_patlv->GetVectorAliases(44, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHHL ccc01110 11111110 HHHHHHHL") == 0);

    status = generic_patlv->GetVectorAliases(47, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHLHHH ccc00111 11110111 HHHHLHHH") == 0);

    // put the changes back
    searchString =  std::string("ccc0");
    replaceString = std::string("CCC1");
    replaceMode = UTLPatReplaceAll;
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(true,found);
    CHECK_EQUAL(2, numOccurrences);

    // verify all the locations changed
    status = generic_patlv->GetVectorAliases(44, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHHL CCC11110 11111110 HHHHHHHL") == 0);
    status = generic_patlv->SetVectorAliases(47, "HHHHLHHH cCc10111 11110111 HHHHLHHH");
    CHECK(status == true);


    // regular expression replace  (not supported)
    searchString =  std::string(".*ccc0");
    replaceString = std::string("CCC1");
    regExpression = true;
    replaceMode = UTLPatReplaceOne;
    found =  generic_patlv->SearchReplaceHorz(searchString, replaceString, replaceMode, startField, searchField, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchField,  matchIndex, matchLength, numOccurrences);
    CHECK_EQUAL(false,found);


    //----------------------------------------------------------------------------------
    // Test Vertical replace in vector data
    //----------------------------------------------------------------------------------

    searchString = std::string("011111111");
    replaceString = std::string("100000000");
    replaceMode = UTLPatReplaceAll;
    regExpression = false;

    found =  generic_patlv->SearchReplaceVert(searchString, replaceString, replaceMode, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(9, numOccurrences);

    // verify all the locations changed


    status = generic_patlv->GetVectorAliases(5, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LHHHHHHH 11111111 LHHHHHHH 11111111") == 0);
    status = generic_patlv->GetVectorAliases(6, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HLHHHHHH 01111111 HLHHHHHH 01111111") == 0);
    status = generic_patlv->GetVectorAliases(7, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHLHHHHH 00111111 HHLHHHHH 00111111") == 0);
    status = generic_patlv->GetVectorAliases(8, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHLHHHH 00001111 HHHLHHHH 00001111") == 0);
    status = generic_patlv->GetVectorAliases(9, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHLHHH 00010111 HHHHLHHH 00010111") == 0);
    status = generic_patlv->GetVectorAliases(10, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHLHH 00011011 HHHHHLHH 00011011") == 0);
    status = generic_patlv->GetVectorAliases(11, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHLH 00011101 HHHHHHLH 00011101") == 0);
    status = generic_patlv->GetVectorAliases(12, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHHL 00011110 HHHHHHHL 00011110") == 0);
    status = generic_patlv->GetVectorAliases(13, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHLH 00011101 HHHHHHLH 00011101") == 0);
    status = generic_patlv->GetVectorAliases(14, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHLHH 10011011 HHHHHLHH 10011011") == 0);
    status = generic_patlv->GetVectorAliases(15, vectorData);
    CHECK(status == true);


    CHECK(strcmp(vectorData.c_str(), "HHHHLHHH 11010111 HHHHLHHH 11010111") == 0);
    status = generic_patlv->GetVectorAliases(37, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LHHHHHHH 01111111 11111111 LHHHHHHH") == 0);
    status = generic_patlv->GetVectorAliases(38, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HLHHHHHH 10111111 01111111 HLHHHHHH") == 0);
    status = generic_patlv->GetVectorAliases(39, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHLHHHHH 11011111 00111111 HHLHHHHH") == 0);
    status = generic_patlv->GetVectorAliases(40, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHLHHHH 11101111 00001111 HHHLHHHH") == 0);
    status = generic_patlv->GetVectorAliases(41, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHLHHH 11110111 00010111 HHHHLHHH") == 0);
    status = generic_patlv->GetVectorAliases(42, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHLHH 11111011 00011011 HHHHHLHH") == 0);
    status = generic_patlv->GetVectorAliases(43, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHLH 11111101 00011101 HHHHHHLH") == 0);
    status = generic_patlv->GetVectorAliases(44, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHHL CCC11110 00011110 HHHHHHHL") == 0);
    status = generic_patlv->GetVectorAliases(45, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHLH 11111101 00011101 HHHHHHLH") == 0);
    status = generic_patlv->GetVectorAliases(46, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHLHH 11111011 10011011 HHHHHLHH") == 0);
    status = generic_patlv->GetVectorAliases(47, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHLHHH cCc10111 11010111 HHHHLHHH") == 0);


    // put back the changes

    searchString = std::string("100000000");
    replaceString = std::string("011111111");
    replaceMode = UTLPatReplaceAll;

    found =  generic_patlv->SearchReplaceVert(searchString, replaceString, replaceMode, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(9, numOccurrences);

    // verify all the locations changed back

    status = generic_patlv->GetVectorAliases(5, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LHHHHHHH 01111111 LHHHHHHH 01111111") == 0);
    status = generic_patlv->GetVectorAliases(6, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HLHHHHHH 10111111 HLHHHHHH 10111111") == 0);
    status = generic_patlv->GetVectorAliases(7, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHLHHHHH 11011111 HHLHHHHH 11011111") == 0);
    status = generic_patlv->GetVectorAliases(8, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHLHHHH 11101111 HHHLHHHH 11101111") == 0);
    status = generic_patlv->GetVectorAliases(9, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHLHHH 11110111 HHHHLHHH 11110111") == 0);
    status = generic_patlv->GetVectorAliases(10, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHLHH 11111011 HHHHHLHH 11111011") == 0);
    status = generic_patlv->GetVectorAliases(11, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHLH 11111101 HHHHHHLH 11111101") == 0);
    status = generic_patlv->GetVectorAliases(12, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHHL 11111110 HHHHHHHL 11111110") == 0);
    status = generic_patlv->GetVectorAliases(13, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHLH 11111101 HHHHHHLH 11111101") == 0);
    status = generic_patlv->GetVectorAliases(14, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHLHH 11111011 HHHHHLHH 11111011") == 0);
    status = generic_patlv->GetVectorAliases(15, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHLHHH 11110111 HHHHLHHH 11110111") == 0);


    status = generic_patlv->GetVectorAliases(37, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LHHHHHHH 01111111 01111111 LHHHHHHH") == 0);
    status = generic_patlv->GetVectorAliases(38, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HLHHHHHH 10111111 10111111 HLHHHHHH") == 0);
    status = generic_patlv->GetVectorAliases(39, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHLHHHHH 11011111 11011111 HHLHHHHH") == 0);
    status = generic_patlv->GetVectorAliases(40, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHLHHHH 11101111 11101111 HHHLHHHH") == 0);
    status = generic_patlv->GetVectorAliases(41, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHLHHH 11110111 11110111 HHHHLHHH") == 0);
    status = generic_patlv->GetVectorAliases(42, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHLHH 11111011 11111011 HHHHHLHH") == 0);
    status = generic_patlv->GetVectorAliases(43, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHLH 11111101 11111101 HHHHHHLH") == 0);
    status = generic_patlv->GetVectorAliases(44, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHHL CCC11110 11111110 HHHHHHHL") == 0);
    status = generic_patlv->GetVectorAliases(45, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHLH 11111101 11111101 HHHHHHLH") == 0);
    status = generic_patlv->GetVectorAliases(46, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHLHH 11111011 11111011 HHHHHLHH") == 0);
    status = generic_patlv->GetVectorAliases(47, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHLHHH cCc10111 11110111 HHHHLHHH") == 0);

    // Check the replace blocking boudary (1024 vectors read in at a time for vertical replace)

    EVO_TIPattern *vpat2 = (EVO_TIPattern*) TR_FindSymbol ( "VPatVertReplaceTest", EV_TI_PATTERN);
    CHECK(vpat != NULL);
    
    PatternLV* generic_patlv2 = vpat2->GetGenericPatternLVI(0);
    CHECK(generic_patlv2 != NULL);

    searchString = std::string("LLLHHLLL");
    replaceString = std::string("HHHLLHHH");
    numVecs = 5000;

    replaceMode = UTLPatReplaceAll;

    found =  generic_patlv2->SearchReplaceVert(searchString, replaceString, replaceMode, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(22, numOccurrences);

    // verify all the locations changed

    status = generic_patlv2->GetVectorAliases(1015, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHLHHH 11110111 11110111 HHHHLHHH") == 0);
    status = generic_patlv2->GetVectorAliases(1016, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHLHHHH 11101111 11101111 HHHLHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(1017, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHHH 11011111 11011111 HHLHHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(1018, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHHH 10111111 10111111 HLHHHHLH") == 0);
    status = generic_patlv2->GetVectorAliases(1019, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LHHHHHHH 01111111 01111111 LHHHHHLH") == 0);
    status = generic_patlv2->GetVectorAliases(1020, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LLHHHXXX XXXXXXXX XXXXXXXX XXXXXXHX") == 0);
    status = generic_patlv2->GetVectorAliases(1021, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HLLHHHHL 11111110 11111110 HHHHHHHL") == 0);
    status = generic_patlv2->GetVectorAliases(1022, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHLLHHHH 11111101 11111101 HHHHHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(1023, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHLLHHH 11111011 11111011 HHHHHLHH") == 0);
    status = generic_patlv2->GetVectorAliases(1024, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHLLHH 11110111 11110111 HHHHLHHH") == 0);
    status = generic_patlv2->GetVectorAliases(1025, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHLLH 11101111 11101111 HHHLHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(1026, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHLL 11011111 11011111 HHHHHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(1027, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HLHHHHHL 10111111 10111111 LHHHHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(1028, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LHHHHHHH 01111111 01111111 LLHHHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(1029, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "XXXXXXHH XXXXXXXX XXXXXXXX HLLXXXXX") == 0);
    status = generic_patlv2->GetVectorAliases(1030, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHHH 11111110 11111110 HHLHHHHL") == 0);
    status = generic_patlv2->GetVectorAliases(1031, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHLH 11111101 11111101 HHHHHHLH") == 0);
    status = generic_patlv2->GetVectorAliases(1032, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHLHH 11111011 11111011 HHHHHLHH") == 0);
    status = generic_patlv2->GetVectorAliases(1033, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHLHHH 11110111 11110111 HHHLLHHH") == 0);

    status = generic_patlv2->GetVectorAliases(2040, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHLHHHH 11101111 11101111 HHHLHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(2041, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHHH 11011111 11011111 HHLHHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(2042, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHHH 10111111 10111111 HLHHHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(2043, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LHHHHHHH 01111111 01111111 LHHHHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(2044, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LLHHHXXX XXXXXXXX XXXXXXXX XXXXXXXX") == 0);
    status = generic_patlv2->GetVectorAliases(2045, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HLLHHHHL 11111110 11111110 HHHHHHHL") == 0);
    status = generic_patlv2->GetVectorAliases(2046, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHLLHHHH 11111101 11111101 HHHHHHLH") == 0);
    status = generic_patlv2->GetVectorAliases(2047, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHLLHHH 11111011 11111011 HHHHHLHH") == 0);
    status = generic_patlv2->GetVectorAliases(2048, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHLLHH 11110111 11110111 HHHHLHHH") == 0);
    status = generic_patlv2->GetVectorAliases(2049, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHLLH 11101111 11101111 HHHLHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(2050, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHLL 11011111 11011111 HHLHHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(2051, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HLHHHHHL 10111111 10111111 LHHHHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(2052, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LHHHHHHH 01111111 01111111 LLHHHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(2053, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "XXXXXXHH XXXXXXXX XXXXXXXX HLXXXXXX") == 0);
    status = generic_patlv2->GetVectorAliases(2054, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHHH 11111110 11111110 HHHHHHHL") == 0);
    status = generic_patlv2->GetVectorAliases(2055, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHLH 11111101 11111101 HHHHHHLH") == 0);
    status = generic_patlv2->GetVectorAliases(2056, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHLHH 11111011 11111011 HHHHHLHH") == 0);

    // put the changes back
    searchString = std::string("HHHLLHHH");
    replaceString = std::string("LLLHHLLL");
    replaceMode = UTLPatReplaceAll;

    found =  generic_patlv2->SearchReplaceVert(searchString, replaceString, replaceMode, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(22, numOccurrences);


    // verify all locations are what they used to be

    status = generic_patlv2->GetVectorAliases(1015, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHLHHH 11110111 11110111 HHHHLHLH") == 0);
    status = generic_patlv2->GetVectorAliases(1016, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LHHLHHHH 11101111 11101111 HHHLHHLH") == 0);
    status = generic_patlv2->GetVectorAliases(1017, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LLHHHHHH 11011111 11011111 HHLHHHLH") == 0);
    status = generic_patlv2->GetVectorAliases(1018, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LLLHHHHH 10111111 10111111 HLHHHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(1019, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HLLLHHHH 01111111 01111111 LHHHHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(1020, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHLLLXXX XXXXXXXX XXXXXXXX XXXXXXLX") == 0);
    status = generic_patlv2->GetVectorAliases(1021, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LHHLLLHL 11111110 11111110 HHHHHHLL") == 0);
    status = generic_patlv2->GetVectorAliases(1022, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LLHHLLLH 11111101 11111101 HHHHHHLH") == 0);
    status = generic_patlv2->GetVectorAliases(1023, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LLLHHLLL 11111011 11111011 HHHHHLHH") == 0);
    status = generic_patlv2->GetVectorAliases(1024, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HLLLHHLL 11110111 11110111 LHHHLHHH") == 0);
    status = generic_patlv2->GetVectorAliases(1025, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHLLLHHL 11101111 11101111 LLHLHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(1026, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHLLLHH 11011111 11011111 LLLHHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(1027, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HLHHLLLH 10111111 10111111 HLLHHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(1028, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LHHHHLLL 01111111 01111111 HHLHHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(1029, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "XXXXXXLL XXXXXXXX XXXXXXXX LHHXXXXX") == 0);
    status = generic_patlv2->GetVectorAliases(1030, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHHL 11111110 11111110 LLHHHHHL") == 0);
    status = generic_patlv2->GetVectorAliases(1031, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHLH 11111101 11111101 LLLHHHLH") == 0);
    status = generic_patlv2->GetVectorAliases(1032, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHLHH 11111011 11111011 HLLHHLHH") == 0);
    status = generic_patlv2->GetVectorAliases(1033, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHLHHH 11110111 11110111 HHLLLHHH") == 0);

    status = generic_patlv2->GetVectorAliases(2040, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LHHLHHHH 11101111 11101111 HHHLHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(2041, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LLHHHHHH 11011111 11011111 HHLHHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(2042, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LLLHHHHH 10111111 10111111 HLHHHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(2043, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HLLLHHHH 01111111 01111111 LHHHHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(2044, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHLLLXXX XXXXXXXX XXXXXXXX XXXXXXXX") == 0);
    status = generic_patlv2->GetVectorAliases(2045, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LHHLLLHL 11111110 11111110 HHHHHHHL") == 0);
    status = generic_patlv2->GetVectorAliases(2046, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LLHHLLLH 11111101 11111101 HHHHHHLH") == 0);
    status = generic_patlv2->GetVectorAliases(2047, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LLLHHLLL 11111011 11111011 HHHHHLHH") == 0);
    status = generic_patlv2->GetVectorAliases(2048, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HLLLHHLL 11110111 11110111 LHHHLHHH") == 0);
    status = generic_patlv2->GetVectorAliases(2049, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHLLLHHL 11101111 11101111 LLHLHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(2050, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHLLLHH 11011111 11011111 LLLHHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(2051, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HLHHLLLH 10111111 10111111 HLHHHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(2052, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "LHHHHLLL 01111111 01111111 HHHHHHHH") == 0);
    status = generic_patlv2->GetVectorAliases(2053, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "XXXXXXLL XXXXXXXX XXXXXXXX LHXXXXXX") == 0);
    status = generic_patlv2->GetVectorAliases(2054, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHHL 11111110 11111110 LLHHHHHL") == 0);
    status = generic_patlv2->GetVectorAliases(2055, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHLH 11111101 11111101 LLHHHHLH") == 0);
    status = generic_patlv2->GetVectorAliases(2056, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHLHH 11111011 11111011 HLHHHLHH") == 0);


    // case sensitive, vertical replace
    searchString = std::string("1C11c");
    replaceString = std::string("0c11C");
    caseSensitive = true;
    numVecs = 5000;

    replaceMode = UTLPatReplaceAll;

    found =  generic_patlv->SearchReplaceVert(searchString, replaceString, replaceMode, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(2, numOccurrences);

    // verify all the locations changed

    status = generic_patlv->GetVectorAliases(43, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHLH 01011101 11111101 HHHHHHLH") == 0);

    status = generic_patlv->GetVectorAliases(44, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHHL cCc11110 11111110 HHHHHHHL") == 0);

    status = generic_patlv->GetVectorAliases(45, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHLH 11111101 11111101 HHHHHHLH") == 0);

    status = generic_patlv->GetVectorAliases(46, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHLHH 11111011 11111011 HHHHHLHH") == 0);

    status = generic_patlv->GetVectorAliases(47, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHLHHH CCC10111 11110111 HHHHLHHH") == 0);
    // put the changes back

    searchString = std::string("0c11C");
    replaceString = std::string("1C11c");
    caseSensitive = true;
    numVecs = 5000;

    replaceMode = UTLPatReplaceAll;

    found =  generic_patlv->SearchReplaceVert(searchString, replaceString, replaceMode, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(2, numOccurrences);

    // verify the vectors have changed back
    status = generic_patlv->GetVectorAliases(43, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHLH 11111101 11111101 HHHHHHLH") == 0);

    status = generic_patlv->GetVectorAliases(44, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHHL CCC11110 11111110 HHHHHHHL") == 0);

    status = generic_patlv->GetVectorAliases(45, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHLH 11111101 11111101 HHHHHHLH") == 0);

    status = generic_patlv->GetVectorAliases(46, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHLHH 11111011 11111011 HHHHHLHH") == 0);

    status = generic_patlv->GetVectorAliases(47, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHLHHH cCc10111 11110111 HHHHLHHH") == 0);


    // case insensitive, vertical replace
    searchString = std::string("1C11c");
    replaceString = std::string("0c11C");
    caseSensitive = false;
    numVecs = 5000;

    replaceMode = UTLPatReplaceAll;

    found =  generic_patlv->SearchReplaceVert(searchString, replaceString, replaceMode, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(3, numOccurrences);

    // verify all the locations changed

    status = generic_patlv->GetVectorAliases(43, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHLH 00011101 11111101 HHHHHHLH") == 0);

    status = generic_patlv->GetVectorAliases(44, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHHL ccc11110 11111110 HHHHHHHL") == 0);

    status = generic_patlv->GetVectorAliases(45, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHLH 11111101 11111101 HHHHHHLH") == 0);

    status = generic_patlv->GetVectorAliases(46, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHLHH 11111011 11111011 HHHHHLHH") == 0);

    status = generic_patlv->GetVectorAliases(47, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHLHHH CCC10111 11110111 HHHHLHHH") == 0);

    // put the changes back

    searchString = std::string("0c11C");
    replaceString = std::string("1C11c");
    caseSensitive = true;
    numVecs = 5000;

    replaceMode = UTLPatReplaceAll;

    found =  generic_patlv->SearchReplaceVert(searchString, replaceString, replaceMode, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(true,found);
    CHECK_EQUAL(3, numOccurrences);

    // verify the vectors have changed back
    status = generic_patlv->GetVectorAliases(43, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHLH 11111101 11111101 HHHHHHLH") == 0);

    status = generic_patlv->GetVectorAliases(44, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHHL CCC11110 11111110 HHHHHHHL") == 0);

    status = generic_patlv->GetVectorAliases(45, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHHLH 11111101 11111101 HHHHHHLH") == 0);

    status = generic_patlv->GetVectorAliases(46, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHHLHH 11111011 11111011 HHHHHLHH") == 0);

    status = generic_patlv->GetVectorAliases(47, vectorData);
    CHECK(status == true);
    CHECK(strcmp(vectorData.c_str(), "HHHHLHHH ccc10111 11110111 HHHHLHHH") == 0);

    status = generic_patlv->SetVectorAliases(47, "HHHHLHHH cCc10111 11110111 HHHHLHHH");
    CHECK(status == true);

    // regular expression replace, not supported
    searchString =  std::string("1.*ccc0");
    replaceString = std::string("CCC1");
    regExpression = true;
    replaceMode = UTLPatReplaceOne;

    found =  generic_patlv->SearchReplaceVert(searchString, replaceString, replaceMode, startVec, numVecs,  startIndex, endIndex,
					      caseSensitive, regExpression, matchVec, matchIndex, matchLength, numOccurrences);

    CHECK_EQUAL(false,found);


}

TEST(TestScanPatternAccess1)

{

    UnitTestSetupObjects setup ("Test1__0", "ACMask", "DCMask", "FuncLevels", "VPSA");
    CHECK(setup.Valid());
    if (!setup.Valid()) return;

    DIGITAL.SetTimeout(10);
    PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;

    resultsM = DIGITAL.TestPattern(StringS("VScanPatA"), false, TM_PASS);

    std::cout << std::endl << "TestScanPatternAccess1:" << std::endl;

    // test scan pattern with chain length ending on mod 0 boundary

    EVO_TIPattern *scan_pat = (EVO_TIPattern*) TR_FindSymbol ( "VScanPatA", EV_TI_PATTERN);
    CHECK(scan_pat != NULL);
    
    PatternLV* generic_patlv = scan_pat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);

    // Check CellTransitions
    std::vector<std::vector<std::vector<int> > > expected_cell_trans;
    bool status = GetExpectedCellTransitions(generic_patlv, expected_cell_trans);
    //    DumpCellTransitions("ExpectedTrans", expected_cell_trans);
    CHECK(status == true);
    
    std::vector<std::vector<std::vector<int> > > pat_cell_trans;
    status = GetPatObjCellTransitions(generic_patlv, pat_cell_trans);
    //    DumpCellTransitions("PatObjTrans", pat_cell_trans);
    CHECK(status == true);
    generic_patlv->RemoveCellTransitions();
    

    status = CheckPatObjCellTransitions(expected_cell_trans, pat_cell_trans);
    CHECK(status == true);
    



    EV_HeaderId headerid;

    headerid = generic_patlv->GetSignalHeaderId(17);
    CHECK(headerid.Valid() == true);

    EVO_SignalHeader* sh = headerid.GetHeader();
    CHECK(sh != NULL);

    int scan_len = sh->GetMaxScanChainLength();
    CHECK(scan_len == 64);

    int num_signals = sh->GetNumSignals();
    CHECK(num_signals == 4);

    std::string vector_aliases;

    vector_aliases = "LHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLH;0101010101010101010101010101010101010101010101010101010101010101;LLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHH;0011001100110011001100110011001100110011001100110011001100110011;";
                     
    status = generic_patlv->ValidateVectorAliases(headerid, vector_aliases);
    CHECK(status == true);

    std::string expected;
    expected = "                                                                ;                                                                ;                                                                ;                                                                ;";
    CHECK(strcmp(vector_aliases.c_str(), expected.c_str()) == 0);


    // test GetVectorAliases for scan vectors.
    std::string ExpectedVectorData;
    std::string vectorData;


    ExpectedVectorData = "LHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLH;0101010101010101010101010101010101010101010101010101010101010101;LLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHH;0011001100110011001100110011001100110011001100110011001100110011;";
    std::string defaultBackgroundVector("XXXXXXXX 11000011 XXXXXXXX 11000011");
    std::string backgroundVec1("XXXXXXXX 10101010 XXXXXXXX 01010101");
    std::string backgroundVec2("XXXXXXXX 01010101 XXXXXXXX 10101010");
    std::string backgroundVec;
    const char* backgroundId = NULL;

    int maskLocations[] = {0,1, 9, 10};
    std::vector<int> maskLocs;
    maskLocs.assign(maskLocations, maskLocations+4);
    // mask out the scan pins from the background vector
    MaskVecStr(maskLocs, defaultBackgroundVector);
    MaskVecStr(maskLocs, backgroundVec1);
    MaskVecStr(maskLocs, backgroundVec2);
    

    status = generic_patlv->GetVectorAliasesDoNotCleanupVectorData(17, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), ExpectedVectorData.c_str()) == 0);

    // check the background vecotr id
    backgroundId = generic_patlv->GetVectorBackgroundId(17);
    // default background vector id is NULL;
    CHECK(backgroundId == NULL);
    

    // check the background vector contents
    backgroundVec.clear();
    status = generic_patlv->GetDecompiledVectorAliases(backgroundVec);
    CHECK(status == true);
    CHECK(backgroundVec.empty() == false);
    MaskVecStr(maskLocs, backgroundVec);
    CHECK(strcmp(backgroundVec.c_str(), defaultBackgroundVector.c_str()) == 0);
    generic_patlv->CleanupVectorData();


    ExpectedVectorData = "LLLLLLLHLLHLLLHHLHLLLHLHLHHLLHHHHLLLHLLHHLHLHLHHHHLLHHLHHHHLHHHH;0000000100100011010001010110011110001001101010111100110111101111;LLLHLLHLLHLLHLLLHLLLLHLLLLHLLLLHHHHLHHLHHLHHLHHHLHHHHLHHHHLHHHHL;0001001001001000100001000010000111101101101101110111101111011110;";
    
    status = generic_patlv->GetVectorAliasesDoNotCleanupVectorData(35, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), ExpectedVectorData.c_str()) == 0);

    // verify the contents of the backgroud vector for this vector.
    backgroundVec.clear();
    status = generic_patlv->GetDecompiledVectorAliases(backgroundVec);
    CHECK(status == true);
    CHECK(backgroundVec.empty() == false);
    MaskVecStr(maskLocs, backgroundVec);
    CHECK(strcmp(backgroundVec.c_str(), defaultBackgroundVector.c_str()) == 0);
    generic_patlv->CleanupVectorData();

    backgroundId = generic_patlv->GetVectorBackgroundId(35);
    // default background vector id is NULL;
    CHECK(backgroundId == NULL);


    ExpectedVectorData = "LLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLLLHHHHHHHLLLLLLLLHH;0011000111000011110000011111000000111111000000011111110000000011;LLLLLLLHHHHHHHHLLLLLHLLLHHHLHHHHLLLLLLLLHHHHHHHHHLHLHLHLLLLLHHHH;0000000111111110000010001110111100000000111111111010101000001111;";
    
    status = generic_patlv->GetVectorAliasesDoNotCleanupVectorData(53, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), ExpectedVectorData.c_str()) == 0);

    // verify the contents of the backgroud vector for this vector.
    backgroundVec.clear();
    status = generic_patlv->GetDecompiledVectorAliases(backgroundVec);
    CHECK(status == true);
    CHECK(backgroundVec.empty() == false);
    MaskVecStr(maskLocs, backgroundVec);
    CHECK(strcmp(backgroundVec.c_str(), backgroundVec1.c_str()) == 0);
    generic_patlv->CleanupVectorData();

    backgroundId = generic_patlv->GetVectorBackgroundId(53);
    // default background vector id is NULL;
    CHECK(backgroundId != NULL);
    CHECK(strcmp(backgroundId, "ScanBackground1") == 0);
	  

    // Test SetVectorAliases for a Scan Vector
	  
    std::string NewVectorData;
    NewVectorData = "LHHLLLLHLLHLLLHHLHLLLHLHLHHLLHHHHLLLHLLHHLHLHLHHHHLLHHLHHHHLHHHH;0000000100100011010001010110011110001001101010111100110111101111;LLLHLLHLLHLLHLLLHLLLLHLLLLHLLLLHHHHLHHLHHLHHLHHHLHHHHLHHHHLHHHHL;0001001001001000100001000010000111101101101101110111101111011110;";
    status = generic_patlv->SetVectorAliases(35, NewVectorData);
    CHECK(status == true);
    resultsM = DIGITAL.TestPattern(StringS("VScanPatA"), false, TM_PASS);
    
    vectorData.clear();
    status = generic_patlv->GetVectorAliasesDoNotCleanupVectorData(35, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), NewVectorData.c_str()) == 0);
    
    // verify the contents of the backgroud vector for this vector.
    backgroundVec.clear();
    status = generic_patlv->GetDecompiledVectorAliases(backgroundVec);
    CHECK(status == true);
    CHECK(backgroundVec.empty() == false);
    MaskVecStr(maskLocs, backgroundVec);
    CHECK(strcmp(backgroundVec.c_str(), defaultBackgroundVector.c_str()) == 0);
    generic_patlv->CleanupVectorData();
    
    backgroundId = generic_patlv->GetVectorBackgroundId(35);
    // default background vector id is NULL;
    CHECK(backgroundId == NULL);
    
    
    // Change the default background vector and verify all the vectors that used the default background
    // have had their background contents modified.
    std::string newDefaultBackground("LHLLHHLL 01001100 HHHLLLHH 11100011");
    status = generic_patlv->SetDefaultBackgroundVectorAliases(newDefaultBackground);
    CHECK(status == true);

    // Check Vector 35 it uses the Default Background vector
    // verify scan content has not changed.
    ExpectedVectorData = "LHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLH;0101010101010101010101010101010101010101010101010101010101010101;LLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHH;0011001100110011001100110011001100110011001100110011001100110011;";
    vectorData.clear();
    status = generic_patlv->GetVectorAliasesDoNotCleanupVectorData(17, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), ExpectedVectorData.c_str()) == 0);

    // check the background vecotr id
    backgroundId = generic_patlv->GetVectorBackgroundId(17);
    // default background vector id is NULL;
    CHECK(backgroundId == NULL);
    

    // check the background vector contents 
    backgroundVec.clear();
    status = generic_patlv->GetDecompiledVectorAliases(backgroundVec);
    CHECK(status == true);
    CHECK(backgroundVec.empty() == false);
    MaskVecStr(maskLocs, newDefaultBackground);
    MaskVecStr(maskLocs, backgroundVec);
    CHECK(strcmp(backgroundVec.c_str(), newDefaultBackground.c_str()) == 0);
    generic_patlv->CleanupVectorData();

    // Check Vector 35 it uses the Default Background vector
    // verify scan content has not changed.

    vectorData.clear();
    status = generic_patlv->GetVectorAliasesDoNotCleanupVectorData(35, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), NewVectorData.c_str()) == 0);
    
    // verify the contents of the backgroud vector for this vector.
    backgroundVec.clear();
    status = generic_patlv->GetDecompiledVectorAliases(backgroundVec);
    CHECK(status == true);
    CHECK(backgroundVec.empty() == false);
    MaskVecStr(maskLocs, backgroundVec);
    CHECK(strcmp(backgroundVec.c_str(), newDefaultBackground.c_str()) == 0);
    generic_patlv->CleanupVectorData();
    
    backgroundId = generic_patlv->GetVectorBackgroundId(35);
    // default background vector id is NULL;
    CHECK(backgroundId == NULL);


    // Check Vector 78 it uses the Default Background vector
    // verify scan content has not changed.

    ExpectedVectorData = "LLLLLLLHLLHLLLHHLHLLLHLHLHHLLHHHHLLLHLLHHLHLHLHHHHLLHHLHHHHLHHHH;0000000100100011010001010110011110001001101010111100110111101111;LLLHLLHLLHLLHLLLHLLLLHLLLLHLLLLHHHHLHHLHHLHHLHHHLHHHHLHHHHLHHHHL;0001001001001000100001000010000111101101101101110111101111011110;";
    vectorData.clear();
    status = generic_patlv->GetVectorAliasesDoNotCleanupVectorData(78, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), ExpectedVectorData.c_str()) == 0);

    // check the background vecotr id
    backgroundId = generic_patlv->GetVectorBackgroundId(78);
    // default background vector id is NULL;
    CHECK(backgroundId == NULL);
    

    // check the background vector contents
    backgroundVec.clear();
    status = generic_patlv->GetDecompiledVectorAliases(backgroundVec);
    CHECK(status == true);
    CHECK(backgroundVec.empty() == false);
    MaskVecStr(maskLocs, backgroundVec);
    CHECK(strcmp(backgroundVec.c_str(), newDefaultBackground.c_str()) == 0);
    generic_patlv->CleanupVectorData();


    // Test Changing the conets of a Named Background vector and verify that all the scan vector in
    // the pattern that used that background vector are modified.

    std::string newDefaultBackground1("LHLLHHLL 01001100 HHHLLLHH 11100011");
    EVP_ScanSupportData* scan_support = generic_patlv->AllocateScanSupportData();
    CHECK(scan_support != NULL);

    int back_index = scan_support->GetBackgroundStrIndex("ScanBackground1");
    CHECK(back_index >= 0);
    status = generic_patlv->SetBackgroundVectorAliases(back_index, newDefaultBackground1);

    // Check Vector 53 it uses the ScanBackground1 vector
    // verify scan content has not changed.
    
    ExpectedVectorData = "LLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLLLHHHHHHHLLLLLLLLHH;0011000111000011110000011111000000111111000000011111110000000011;LLLLLLLHHHHHHHHLLLLLHLLLHHHLHHHHLLLLLLLLHHHHHHHHHLHLHLHLLLLLHHHH;0000000111111110000010001110111100000000111111111010101000001111;";
    vectorData.clear();
    status = generic_patlv->GetVectorAliasesDoNotCleanupVectorData(53, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), ExpectedVectorData.c_str()) == 0);
    
    // check the background vecotr id
    backgroundId = generic_patlv->GetVectorBackgroundId(53);
    // default background vector id is NULL;
    CHECK(backgroundId != NULL);
    CHECK(strcmp(backgroundId, "ScanBackground1")==0);

    // check the background vector contents
    backgroundVec.clear();
    status = generic_patlv->GetDecompiledVectorAliases(backgroundVec);
    CHECK(status == true);
    CHECK(backgroundVec.empty() == false);
    MaskVecStr(maskLocs, newDefaultBackground1);
    MaskVecStr(maskLocs, backgroundVec);
    CHECK(strcmp(backgroundVec.c_str(), newDefaultBackground1.c_str()) == 0);
    generic_patlv->CleanupVectorData();


    // Check Vector 92 it uses the ScanBackground1 vector
    // verify scan content has not changed.
    
    ExpectedVectorData = "LLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLLLHHHHHHHLLLLLLLLHH;0011000111000011110000011111000000111111000000011111110000000011;LLLLLLLHHHHHHHHLLLLLHLLLHHHLHHHHLLLLLLLLHHHHHHHHHLHLHLHLLLLLHHHH;0000000111111110000010001110111100000000111111111010101000001111;";
    vectorData.clear();
    status = generic_patlv->GetVectorAliasesDoNotCleanupVectorData(92, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), ExpectedVectorData.c_str()) == 0);
    
    // check the background vecotr id
    backgroundId = generic_patlv->GetVectorBackgroundId(92);
    // default background vector id is NULL;
    CHECK(backgroundId != NULL);
    CHECK(strcmp(backgroundId, "ScanBackground1")==0);

    // check the background vector contents
    backgroundVec.clear();
    status = generic_patlv->GetDecompiledVectorAliases(backgroundVec);
    CHECK(status == true);
    CHECK(backgroundVec.empty() == false);
    MaskVecStr(maskLocs, backgroundVec);
    CHECK(strcmp(backgroundVec.c_str(), newDefaultBackground1.c_str()) == 0);
    generic_patlv->CleanupVectorData();
    
    // Check Vector 71 it uses the ScanBackground2 vector,  verify scan content has not changed and bacground has not changed.

    ExpectedVectorData = "LHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLH;0101010101010101010101010101010101010101010101010101010101010101;LLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHH;0011001100110011001100110011001100110011001100110011001100110011;";
    vectorData.clear();
    status = generic_patlv->GetVectorAliasesDoNotCleanupVectorData(71, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), ExpectedVectorData.c_str()) == 0);
    
    // check the background vecotr id
    backgroundId = generic_patlv->GetVectorBackgroundId(71);
    // default background vector id is NULL;
    CHECK(backgroundId != NULL);
    CHECK(strcmp(backgroundId, "ScanBackground2")==0);

    // check the background vector contents
    backgroundVec.clear();
    status = generic_patlv->GetDecompiledVectorAliases(backgroundVec);
    CHECK(status == true);
    CHECK(backgroundVec.empty() == false);
    MaskVecStr(maskLocs, backgroundVec);
    CHECK(strcmp(backgroundVec.c_str(), backgroundVec2.c_str()) == 0);
    generic_patlv->CleanupVectorData();

    //--------------------------

    // Check GetPinAlias method on PatternLV.
    
    char alias = '\0';

    EV_Pgid p000_pgid = EV_Pgid::NameToPin("P000");
    int pgid = (int)p000_pgid ;
    // check Parallel vectors
    alias = generic_patlv->GetPinAlias(0, pgid, -1);
    CHECK(alias == 'X');

    EV_Pgid p001_pgid = EV_Pgid::NameToPin("P001");
    pgid = (int)p001_pgid ;
    alias = generic_patlv->GetPinAlias(0, pgid, -1);
    CHECK(alias == 'X');

    alias = generic_patlv->GetPinAlias(21, pgid, -1);
    CHECK(alias == 'H');
    
    EV_Pgid p002_pgid = EV_Pgid::NameToPin("P002");
    pgid = (int)p002_pgid ;
    alias = generic_patlv->GetPinAlias(21, pgid, -1);
    CHECK(alias == 'L');

    EV_Pgid p008_pgid = EV_Pgid::NameToPin("P008");
    pgid = (int)p008_pgid ;
    alias = generic_patlv->GetPinAlias(19, pgid, -1);
    CHECK(alias == '0');

    EV_Pgid p009_pgid = EV_Pgid::NameToPin("P009");
    pgid = (int)p009_pgid ;
    alias = generic_patlv->GetPinAlias(19, pgid, -1);
    CHECK(alias == '1');

    // Check scan vectors

    alias = generic_patlv->GetPinAlias(17, pgid, 15);
    CHECK(alias == '1');

    alias = generic_patlv->GetPinAlias(17, pgid, 0);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(17, pgid, 1);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(17, pgid, 2);
    CHECK(alias == '1');

    alias = generic_patlv->GetPinAlias(17, pgid, 62);
    CHECK(alias == '1');

    alias = generic_patlv->GetPinAlias(17, pgid, 63);
    CHECK(alias == '1');

    pgid = (int)p001_pgid ;
    alias = generic_patlv->GetPinAlias(17, pgid, 0);
    CHECK(alias == 'L');

    alias = generic_patlv->GetPinAlias(17, pgid, 7);
    CHECK(alias == 'H');

    alias = generic_patlv->GetPinAlias(17, pgid, 63);
    CHECK(alias == 'H');

    // check vector 53

    pgid = (int)p009_pgid ;
    alias = generic_patlv->GetPinAlias(53, pgid, 15);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(53, pgid, 0);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(53, pgid, 1);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(53, pgid, 2);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(53, pgid, 62);
    CHECK(alias == '1');

    alias = generic_patlv->GetPinAlias(53, pgid, 63);
    CHECK(alias == '1');

    pgid = (int)p001_pgid ;
    alias = generic_patlv->GetPinAlias(53, pgid, 0);
    CHECK(alias == 'L');

    alias = generic_patlv->GetPinAlias(53, pgid, 7);
    CHECK(alias == 'H');

    alias = generic_patlv->GetPinAlias(53, pgid, 63);
    CHECK(alias == 'H');



    //---------------------    



    std::string origVector = "HHLHHHHH 11011111 HHLHHHHH 11011111";
    status = generic_patlv->GetVectorAliases(3, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), origVector.c_str()) == 0);

    // insert 2 vector, verify they are blank, the remove the 2 vectors
    int istatus = generic_patlv->InsertVector(3,2);
    CHECK(istatus == 0);

    int offset = 0;
    std::string patVector;
    std::string patMicro;
    std::string patWFT;
    for (offset = 0; offset < 2; offset++) {
	patVector.clear();
	status = generic_patlv->GetVectorAliases(3+offset, patVector);
	CHECK(status == true);
	CHECK(patVector[0] == ' ');

	patMicro.clear();
	status = generic_patlv->GetMicroInstruction(3+offset, patMicro);
	CHECK(status == true);
	CHECK(patMicro.empty() == true);
    }

   ExpectedVectorData = "LHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLH;0101010101010101010101010101010101010101010101010101010101010101;LLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHH;0011001100110011001100110011001100110011001100110011001100110011;";
   
   // moved 2 vector down because of the insert
   status = generic_patlv->GetVectorAliases(19, vectorData);
   CHECK(strcmp(vectorData.c_str(), ExpectedVectorData.c_str()) == 0);

   // delete the empty vectors
   istatus = generic_patlv->DeleteVector(3, 2);

    status = generic_patlv->GetVectorAliases(3, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), origVector.c_str()) == 0);

   // moved back to 17 vector down because of the delete
   status = generic_patlv->GetVectorAliases(17, vectorData);
   CHECK(strcmp(vectorData.c_str(), ExpectedVectorData.c_str()) == 0);


   istatus = generic_patlv->DeleteVector(2, 10);
   CHECK(istatus == 0);
   resultsM = DIGITAL.TestPattern(StringS("VScanPatA"), false, TM_PASS);

   ExpectedVectorData = "LHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLH;0101010101010101010101010101010101010101010101010101010101010101;LLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHH;0011001100110011001100110011001100110011001100110011001100110011;";
   
   status = generic_patlv->GetVectorAliases(7, vectorData);
   CHECK(strcmp(vectorData.c_str(), ExpectedVectorData.c_str()) == 0);


    // Test SubsetPinTranslateVector API, converts ascii vector strings from on signal header
    // to another without updating the pattern workspace.

    EVO_SignalHeader* pinlist_sh = (EVO_SignalHeader*) TR_FindSymbol ("__DFSEG____VScanPatA_PinList__sh", EV_SIGNAL_HEADER);
    CHECK(pinlist_sh != NULL);
    EV_HeaderId pinlist_shid = pinlist_sh->GetHeaderId();

    EVO_SignalHeader* SubPins1_sh = (EVO_SignalHeader*) TR_FindSymbol ("__DFSEG____VScanPatA_SubPins1__sh", EV_SIGNAL_HEADER);
    CHECK(SubPins1_sh != NULL);
    EV_HeaderId SubPins1_shid = SubPins1_sh->GetHeaderId();

    EVO_SignalHeader* SubPins2_sh = (EVO_SignalHeader*) TR_FindSymbol ("__DFSEG____VScanPatA_SubPins2__sh", EV_SIGNAL_HEADER);
    CHECK(SubPins2_sh != NULL);
    EV_HeaderId SubPins2_shid = SubPins2_sh->GetHeaderId();

    EVO_SignalHeader* ScanPair1_sh = (EVO_SignalHeader*) TR_FindSymbol ("__DFSEG____VScanPatA_ScanPair1__sh", EV_SIGNAL_HEADER);
    CHECK(ScanPair1_sh != NULL);
    EV_HeaderId ScanPair1_shid = ScanPair1_sh->GetHeaderId();

    std::string NewVec;
    std::string OrigVec = "HLHHLHHH 10111111 HLHHHHHL 10111110";
    std::string ExpectedVecSubPins1 = "HLHHHHHL10111110";
    std::string ExpectedVecSubPins2 = "HLHHLHHH10111111";

    // invalid, convert to scan data.
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, pinlist_shid, "TS01", ScanPair1_shid, NewVec);
    CHECK(status == false);

    // translate PinList to SubPins1
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, pinlist_shid, "TS01", SubPins1_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVecSubPins1.c_str()) == 0);

    // translate PinList to SubPins2
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, pinlist_shid, "TS01", SubPins2_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVecSubPins2.c_str()) == 0);


    OrigVec = "HLHHLLHH 10110011";
    // translate SubPins1 to PinList
    std::string ExpectedVec = "XXXXXXXX 00001111 HLHHLLHH 10110011";
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, SubPins1_shid, "TS01", pinlist_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVec.c_str()) == 0);

    // translate SubPins1 to PinList
    ExpectedVec = "HLHHLLHH 10110011 XXXXXXXX 11110000";
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, SubPins2_shid, "TS01", pinlist_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVec.c_str()) == 0);




}


TEST(TestScanPatternAccess2)

{

    UnitTestSetupObjects setup ("Test1__0", "ACMask", "DCMask", "FuncLevels", "VPSA");
    CHECK(setup.Valid());
    if (!setup.Valid()) return;

    DIGITAL.SetTimeout(10);
    PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;

    resultsM = DIGITAL.TestPattern(StringS("VScanPatA1"), false, TM_PASS);

    std::cout << std::endl << "TestScanPatternAccess2:" << std::endl;

    // test scan pattern with chain length ending on mod 3 boundary

    EVO_TIPattern *scan_pat = (EVO_TIPattern*) TR_FindSymbol ( "VScanPatA1", EV_TI_PATTERN);
    CHECK(scan_pat != NULL);
    
    PatternLV* generic_patlv = scan_pat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);

    EV_HeaderId headerid;

    headerid = generic_patlv->GetSignalHeaderId(17);
    CHECK(headerid.Valid() == true);

    EVO_SignalHeader* sh = headerid.GetHeader();
    CHECK(sh != NULL);

    int scan_len = sh->GetMaxScanChainLength();
    CHECK(scan_len == 63);

    int num_signals = sh->GetNumSignals();
    CHECK(num_signals == 4);

    std::string vector_aliases;

    vector_aliases = "LHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHL;010101010101010101010101010101010101010101010101010101010101010;LLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLH;001100110011001100110011001100110011001100110011001100110011001;";
                     
    bool status = generic_patlv->ValidateVectorAliases(headerid, vector_aliases);
    CHECK(status == true);

    std::string expected;
    expected = "                                                               ;                                                               ;                                                               ;                                                               ;";                     
    CHECK(strcmp(vector_aliases.c_str(), expected.c_str()) == 0);


    // test GetVectorAliases for scan vectors.
    std::string ExpectedVectorData;
    std::string vectorData;


    ExpectedVectorData = "LHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHL;010101010101010101010101010101010101010101010101010101010101010;LLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLH;001100110011001100110011001100110011001100110011001100110011001;";
    

    status = generic_patlv->GetVectorAliases(17, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), ExpectedVectorData.c_str()) == 0);

    ExpectedVectorData = "LLLLLLLHLLHLLLHHLHLLLHLHLHHLLHHHHLLLHLLHHLHLHLHHHHLLHHLHHHHLHHH;000000010010001101000101011001111000100110101011110011011110111;LLLHLLHLLHLLHLLLHLLLLHLLLLHLLLLHHHHLHHLHHLHHLHHHLHHHHLHHHHLHHHH;000100100100100010000100001000011110110110110111011110111101111;";
    
    status = generic_patlv->GetVectorAliases(35, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), ExpectedVectorData.c_str()) == 0);


    ExpectedVectorData = "LLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLLLHHHHHHHLLLLLLLLH;001100011100001111000001111100000011111100000001111111000000001;LLLLLLLHHHHHHHHLLLLLHLLLHHHLHHHHLLLLLLLLHHHHHHHHHLHLHLHLLLLLHHH;000000011111111000001000111011110000000011111111101010100000111;";
    
    status = generic_patlv->GetVectorAliases(53, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), ExpectedVectorData.c_str()) == 0);

    std::string NewVectorData;
    NewVectorData = "LHHLLLLHLLHLLLHHLHLLLHLHLHHLLHHHHLLLHLLHHLHLHLHHHHLLHHLHHHHLHHH;000000010010001101000101011001111000100110101011110011011110111;LLLHLLHLLHLLHLLLHLLLLHLLLLHLLLLHHHHLHHLHHLHHLHHHLHHHHLHHHHLHHHH;000100100100100010000100001000011110110110110111011110111101111;";
    status = generic_patlv->SetVectorAliases(35, NewVectorData);
    CHECK(status == true);
    resultsM = DIGITAL.TestPattern(StringS("VScanPatA1"), false, TM_PASS);
    
    vectorData.clear();
    status = generic_patlv->GetVectorAliases(35, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), NewVectorData.c_str()) == 0);

    //--------------------------

    // Check GetPinAlias method on PatternLV.
    
    char alias = '\0';

    EV_Pgid p000_pgid = EV_Pgid::NameToPin("P000");
    int pgid = (int)p000_pgid ;
    // check Parallel vectors
    alias = generic_patlv->GetPinAlias(0, pgid, -1);
    CHECK(alias == 'X');

    EV_Pgid p001_pgid = EV_Pgid::NameToPin("P001");
    pgid = (int)p001_pgid ;
    alias = generic_patlv->GetPinAlias(0, pgid, -1);
    CHECK(alias == 'X');

    alias = generic_patlv->GetPinAlias(21, pgid, -1);
    CHECK(alias == 'H');
    
    EV_Pgid p002_pgid = EV_Pgid::NameToPin("P002");
    pgid = (int)p002_pgid ;
    alias = generic_patlv->GetPinAlias(21, pgid, -1);
    CHECK(alias == 'L');

    EV_Pgid p008_pgid = EV_Pgid::NameToPin("P008");
    pgid = (int)p008_pgid ;
    alias = generic_patlv->GetPinAlias(19, pgid, -1);
    CHECK(alias == '0');

    EV_Pgid p009_pgid = EV_Pgid::NameToPin("P009");
    pgid = (int)p009_pgid ;
    alias = generic_patlv->GetPinAlias(19, pgid, -1);
    CHECK(alias == '1');

    // Check scan vectors

    alias = generic_patlv->GetPinAlias(17, pgid, 15);
    CHECK(alias == '1');

    alias = generic_patlv->GetPinAlias(17, pgid, 0);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(17, pgid, 1);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(17, pgid, 2);
    CHECK(alias == '1');

    alias = generic_patlv->GetPinAlias(17, pgid, 62);
    CHECK(alias == '1');

    alias = generic_patlv->GetPinAlias(17, pgid, 63);
    CHECK(alias == '\0');

    pgid = (int)p001_pgid ;
    alias = generic_patlv->GetPinAlias(17, pgid, 0);
    CHECK(alias == 'L');

    alias = generic_patlv->GetPinAlias(17, pgid, 7);
    CHECK(alias == 'H');

    alias = generic_patlv->GetPinAlias(17, pgid, 63);
    CHECK(alias == '\0');

    // check vector 53

    pgid = (int)p009_pgid ;
    alias = generic_patlv->GetPinAlias(53, pgid, 15);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(53, pgid, 0);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(53, pgid, 1);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(53, pgid, 2);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(53, pgid, 62);
    CHECK(alias == '1');

    alias = generic_patlv->GetPinAlias(53, pgid, 63);
    CHECK(alias == '\0');

    pgid = (int)p001_pgid ;
    alias = generic_patlv->GetPinAlias(53, pgid, 0);
    CHECK(alias == 'L');

    alias = generic_patlv->GetPinAlias(53, pgid, 7);
    CHECK(alias == 'H');

    alias = generic_patlv->GetPinAlias(53, pgid, 63);
    CHECK(alias == '\0');



    //---------------------    

}



TEST(TestScanPatternAccess3)

{

    UnitTestSetupObjects setup ("Test1__0", "ACMask", "DCMask", "FuncLevels", "VPSA");
    CHECK(setup.Valid());
    if (!setup.Valid()) return;

    DIGITAL.SetTimeout(10);
    PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;

    resultsM = DIGITAL.TestPattern(StringS("VScanPatA2"), false, TM_PASS);

    std::cout << std::endl << "TestScanPatternAccess3:" << std::endl;

    // test scan pattern with chain length ending on mod 2 boundary

    EVO_TIPattern *scan_pat = (EVO_TIPattern*) TR_FindSymbol ( "VScanPatA2", EV_TI_PATTERN);
    CHECK(scan_pat != NULL);
    
    PatternLV* generic_patlv = scan_pat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);

    EV_HeaderId headerid;

    headerid = generic_patlv->GetSignalHeaderId(17);
    CHECK(headerid.Valid() == true);

    EVO_SignalHeader* sh = headerid.GetHeader();
    CHECK(sh != NULL);

    int scan_len = sh->GetMaxScanChainLength();
    CHECK(scan_len == 62);

    int num_signals = sh->GetNumSignals();
    CHECK(num_signals == 4);

    std::string vector_aliases;

    vector_aliases = "LHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLH;01010101010101010101010101010101010101010101010101010101010101;LLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLL;00110011001100110011001100110011001100110011001100110011001100;";
                     
    bool status = generic_patlv->ValidateVectorAliases(headerid, vector_aliases);
    CHECK(status == true);

    std::string expected;
    expected = "                                                              ;                                                              ;                                                              ;                                                              ;";
    CHECK(strcmp(vector_aliases.c_str(), expected.c_str()) == 0);


    // test GetVectorAliases for scan vectors.
    std::string ExpectedVectorData;
    std::string vectorData;


    ExpectedVectorData = "LHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLH;01010101010101010101010101010101010101010101010101010101010101;LLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLL;00110011001100110011001100110011001100110011001100110011001100;";
    

    status = generic_patlv->GetVectorAliases(17, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), ExpectedVectorData.c_str()) == 0);

    ExpectedVectorData = "LLLLLLLHLLHLLLHHLHLLLHLHLHHLLHHHHLLLHLLHHLHLHLHHHHLLHHLHHHHLHH;00000001001000110100010101100111100010011010101111001101111011;LLLHLLHLLHLLHLLLHLLLLHLLLLHLLLLHHHHLHHLHHLHHLHHHLHHHHLHHHHLHHH;00010010010010001000010000100001111011011011011101111011110111;";
    
    status = generic_patlv->GetVectorAliases(35, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), ExpectedVectorData.c_str()) == 0);


    ExpectedVectorData = "LLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLLLHHHHHHHLLLLLLLL;00110001110000111100000111110000001111110000000111111100000000;LLLLLLLHHHHHHHHLLLLLHLLLHHHLHHHHLLLLLLLLHHHHHHHHHLHLHLHLLLLLHH;00000001111111100000100011101111000000001111111110101010000011;";
    
    status = generic_patlv->GetVectorAliases(53, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), ExpectedVectorData.c_str()) == 0);

    std::string NewVectorData;
    NewVectorData = "LHHLLLLHLLHLLLHHLHLLLHLHLHHLLHHHHLLLHLLHHLHLHLHHHHLLHHLHHHHLHH;00000001001000110100010101100111100010011010101111001101111011;LLLHLLHLLHLLHLLLHLLLLHLLLLHLLLLHHHHLHHLHHLHHLHHHLHHHHLHHHHLHHH;00010010010010001000010000100001111011011011011101111011110111;";
    status = generic_patlv->SetVectorAliases(35, NewVectorData);
    CHECK(status == true);
    resultsM = DIGITAL.TestPattern(StringS("VScanPatA2"), false, TM_PASS);
    
    vectorData.clear();
    status = generic_patlv->GetVectorAliases(35, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), NewVectorData.c_str()) == 0);

}

TEST(TestScanPatternAccess4)

{

    UnitTestSetupObjects setup ("Test1__0", "ACMask", "DCMask", "FuncLevels", "VPSA");
    CHECK(setup.Valid());
    if (!setup.Valid()) return;

    DIGITAL.SetTimeout(10);
    PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;

    resultsM = DIGITAL.TestPattern(StringS("VScanPatA3"), false, TM_PASS);

    std::cout << std::endl << "TestScanPatternAccess4:" << std::endl;

    // test scan pattern with chain lenght ending on mod 1 boundary

    EVO_TIPattern *scan_pat = (EVO_TIPattern*) TR_FindSymbol ( "VScanPatA3", EV_TI_PATTERN);
    CHECK(scan_pat != NULL);
    
    PatternLV* generic_patlv = scan_pat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);

    EV_HeaderId headerid;

    headerid = generic_patlv->GetSignalHeaderId(17);
    CHECK(headerid.Valid() == true);

    EVO_SignalHeader* sh = headerid.GetHeader();
    CHECK(sh != NULL);

    int scan_len = sh->GetMaxScanChainLength();
    CHECK(scan_len == 61);

    int num_signals = sh->GetNumSignals();
    CHECK(num_signals == 4);

    std::string vector_aliases;

    vector_aliases = "LHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHL;0101010101010101010101010101010101010101010101010101010101010;LLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHL;0011001100110011001100110011001100110011001100110011001100110;";
                     
    bool status = generic_patlv->ValidateVectorAliases(headerid, vector_aliases);
    CHECK(status == true);

    std::string expected;
    expected = "                                                             ;                                                             ;                                                             ;                                                             ;";
    CHECK(strcmp(vector_aliases.c_str(), expected.c_str()) == 0);


    // test GetVectorAliases for scan vectors.
    std::string ExpectedVectorData;
    std::string vectorData;


    ExpectedVectorData = "LHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHL;0101010101010101010101010101010101010101010101010101010101010;LLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHLLHHL;0011001100110011001100110011001100110011001100110011001100110;";
    

    status = generic_patlv->GetVectorAliases(17, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), ExpectedVectorData.c_str()) == 0);

    ExpectedVectorData = "LLLLLLLHLLHLLLHHLHLLLHLHLHHLLHHHHLLLHLLHHLHLHLHHHHLLHHLHHHHLH;0000000100100011010001010110011110001001101010111100110111101;LLLHLLHLLHLLHLLLHLLLLHLLLLHLLLLHHHHLHHLHHLHHLHHHLHHHHLHHHHLHH;0001001001001000100001000010000111101101101101110111101111011;";
    
    status = generic_patlv->GetVectorAliases(35, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), ExpectedVectorData.c_str()) == 0);


    ExpectedVectorData = "LLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLLLHHHHHHHLLLLLLL;0011000111000011110000011111000000111111000000011111110000000;LLLLLLLHHHHHHHHLLLLLHLLLHHHLHHHHLLLLLLLLHHHHHHHHHLHLHLHLLLLLH;0000000111111110000010001110111100000000111111111010101000001;";
    
    status = generic_patlv->GetVectorAliases(53, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), ExpectedVectorData.c_str()) == 0);

    std::string NewVectorData;
    NewVectorData = "LHHLLLLHLLHLLLHHLHLLLHLHLHHLLHHHHLLLHLLHHLHLHLHHHHLLHHLHHHHLH;0000000100100011010001010110011110001001101010111100110111101;LLLHLLHLLHLLHLLLHLLLLHLLLLHLLLLHHHHLHHLHHLHHLHHHLHHHHLHHHHLHH;0001001001001000100001000010000111101101101101110111101111011;";
    status = generic_patlv->SetVectorAliases(35, NewVectorData);
    CHECK(status == true);
    resultsM = DIGITAL.TestPattern(StringS("VScanPatA3"), false, TM_PASS);
     
    vectorData.clear();
    status = generic_patlv->GetVectorAliases(35, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), NewVectorData.c_str()) == 0);

    std::string patMicro;
    std::string newMicro;
    status = generic_patlv->GetMicroInstruction(0, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == true);
    newMicro  = "RPT 6000";
    status = generic_patlv->SetMicroInstruction(0, newMicro);
    CHECK(status == true);
    resultsM = DIGITAL.TestPattern(StringS("VScanPatA3"), false, TM_PASS);

    status = generic_patlv->GetMicroInstruction(0, patMicro);
    CHECK(status == true);
    CHECK(strcmp(newMicro.c_str(), patMicro.c_str()) ==0);


    //--------------------------

    // Check GetPinAlias method on PatternLV.
    
    char alias = '\0';

    EV_Pgid p000_pgid = EV_Pgid::NameToPin("P000");
    int pgid = (int)p000_pgid ;
    // check Parallel vectors
    alias = generic_patlv->GetPinAlias(0, pgid, -1);
    CHECK(alias == 'X');

    EV_Pgid p001_pgid = EV_Pgid::NameToPin("P001");
    pgid = (int)p001_pgid ;
    alias = generic_patlv->GetPinAlias(0, pgid, -1);
    CHECK(alias == 'X');

    alias = generic_patlv->GetPinAlias(21, pgid, -1);
    CHECK(alias == 'H');
    
    EV_Pgid p002_pgid = EV_Pgid::NameToPin("P002");
    pgid = (int)p002_pgid ;
    alias = generic_patlv->GetPinAlias(21, pgid, -1);
    CHECK(alias == 'L');

    EV_Pgid p008_pgid = EV_Pgid::NameToPin("P008");
    pgid = (int)p008_pgid ;
    alias = generic_patlv->GetPinAlias(19, pgid, -1);
    CHECK(alias == '0');

    EV_Pgid p009_pgid = EV_Pgid::NameToPin("P009");
    pgid = (int)p009_pgid ;
    alias = generic_patlv->GetPinAlias(19, pgid, -1);
    CHECK(alias == '1');

    // Check scan vectors

    alias = generic_patlv->GetPinAlias(17, pgid, 15);
    CHECK(alias == '1');

    alias = generic_patlv->GetPinAlias(17, pgid, 0);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(17, pgid, 1);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(17, pgid, 2);
    CHECK(alias == '1');

    alias = generic_patlv->GetPinAlias(17, pgid, 60);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(17, pgid, 62);
    CHECK(alias == '\0');


    pgid = (int)p001_pgid ;
    alias = generic_patlv->GetPinAlias(17, pgid, 0);
    CHECK(alias == 'L');

    alias = generic_patlv->GetPinAlias(17, pgid, 7);
    CHECK(alias == 'H');

    alias = generic_patlv->GetPinAlias(17, pgid, 60);
    CHECK(alias == 'L');

    // check vector 53

    pgid = (int)p009_pgid ;
    alias = generic_patlv->GetPinAlias(9149, pgid, 15);
    CHECK(alias == '1');

    alias = generic_patlv->GetPinAlias(9149, pgid, 0);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(9149, pgid, 1);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(9149, pgid, 2);
    CHECK(alias == '1');

    alias = generic_patlv->GetPinAlias(9149, pgid, 6);
    CHECK(alias == '1');

    alias = generic_patlv->GetPinAlias(9149, pgid, 7);
    CHECK(alias == '1');

    alias = generic_patlv->GetPinAlias(9149, pgid, 47);
    CHECK(alias == '1');

    alias = generic_patlv->GetPinAlias(9149, pgid, 48);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(9149, pgid, 49);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(9149, pgid, 50);
    CHECK(alias == '1');


    alias = generic_patlv->GetPinAlias(9149, pgid, 58);
    CHECK(alias == '1');

    alias = generic_patlv->GetPinAlias(9149, pgid, 59);
    CHECK(alias == '1');

    alias = generic_patlv->GetPinAlias(9149, pgid, 60);
    CHECK(alias == '0');

    pgid = (int)p001_pgid ;
    alias = generic_patlv->GetPinAlias(9149, pgid, 0);
    CHECK(alias == 'L');

    alias = generic_patlv->GetPinAlias(9149, pgid, 7);
    CHECK(alias == 'H');

    alias = generic_patlv->GetPinAlias(9149, pgid, 60);
    CHECK(alias == 'L');



    //---------------------    



}


TEST(TestGetAliasPin)

{

    std::cout << std::endl << "TestGetPinAlias:" << std::endl;

    // test scan pattern with chain lenght ending on mod 1 boundary

    EVO_TIPattern *scan_pat = (EVO_TIPattern*) TR_FindSymbol ( "VScanPatA_BigChain", EV_TI_PATTERN);
    CHECK(scan_pat != NULL);
    
    PatternLV* generic_patlv = scan_pat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);


    // Check GetPinAlias method on PatternLV.
    
    char alias = '\0';

    EV_Pgid p000_pgid = EV_Pgid::NameToPin("P000");
    int pgid = (int)p000_pgid ;
    // check Parallel vectors
    alias = generic_patlv->GetPinAlias(0, pgid, -1);
    CHECK(alias == 'X');

    EV_Pgid p001_pgid = EV_Pgid::NameToPin("P001");
    pgid = (int)p001_pgid ;
    alias = generic_patlv->GetPinAlias(0, pgid, -1);
    CHECK(alias == 'X');

    alias = generic_patlv->GetPinAlias(21, pgid, -1);
    CHECK(alias == 'H');
    
    EV_Pgid p008_pgid = EV_Pgid::NameToPin("P008");
    pgid = (int)p008_pgid ;
    alias = generic_patlv->GetPinAlias(19, pgid, -1);
    CHECK(alias == '0');

    // Check scan vectors

    alias = generic_patlv->GetPinAlias(17, pgid, 15);
    CHECK(alias == '1');

    alias = generic_patlv->GetPinAlias(17, pgid, 0);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(17, pgid, 1);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(17, pgid, 2);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(17, pgid, 2048);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(17, pgid, 2049);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(17, pgid, 2050);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(17, pgid, 2051);
    CHECK(alias == '1');

    alias = generic_patlv->GetPinAlias(17, pgid, 2052);
    CHECK(alias == '1');

    alias = generic_patlv->GetPinAlias(17, pgid, 2053);
    CHECK(alias == '1');

    alias = generic_patlv->GetPinAlias(17, pgid, 2054);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(17, pgid, 37888);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(17, pgid, 37889);
    CHECK(alias == '1');

    alias = generic_patlv->GetPinAlias(17, pgid, 37890);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(17, pgid, 37891);
    CHECK(alias == '1');

    alias = generic_patlv->GetPinAlias(17, pgid, 37892);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(17, pgid, 37893);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(17, pgid, 37894);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(17, pgid, 37895);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(17, pgid, 37896);
    CHECK(alias == '0');

    alias = generic_patlv->GetPinAlias(17, pgid, 37897);
    CHECK(alias == '0');

    pgid = (int)p000_pgid ;
    alias = generic_patlv->GetPinAlias(35, pgid, 0);
    CHECK(alias == 'L');

    alias = generic_patlv->GetPinAlias(35, pgid, 7);
    CHECK(alias == 'H');

    alias = generic_patlv->GetPinAlias(35, pgid, 38912);
    CHECK(alias == 'L');

    alias = generic_patlv->GetPinAlias(35, pgid, 38913);
    CHECK(alias == 'L');

    alias = generic_patlv->GetPinAlias(35, pgid, 38914);
    CHECK(alias == 'L');

    alias = generic_patlv->GetPinAlias(35, pgid, 38915);
    CHECK(alias == 'H');

    alias = generic_patlv->GetPinAlias(35, pgid, 38916);
    CHECK(alias == 'H');

    alias = generic_patlv->GetPinAlias(35, pgid, 38917);
    CHECK(alias == 'H');

    alias = generic_patlv->GetPinAlias(35, pgid, 38918);
    CHECK(alias == 'L');


    alias = generic_patlv->GetPinAlias(35, pgid, 39932);
    CHECK(alias == 'L');

    alias = generic_patlv->GetPinAlias(35, pgid, 39933);
    CHECK(alias == 'H');

    alias = generic_patlv->GetPinAlias(35, pgid, 39934);
    CHECK(alias == 'L');


}


TEST(TestSetMethods)
{

    UnitTestSetupObjects setup ("Test1__0", "ACMask", "DCMask", "FuncLevels", "VPSA");
    CHECK(setup.Valid());
    if (!setup.Valid()) return;

    DIGITAL.SetTimeout(10);
    PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;


//---------------------------------------------------------------------------------------------------------- 
    cout << "-------------------------------" << endl;
    cout << "  Performing TestPattern(VPatA)" << endl;
    cout << "-------------------------------" << endl;
    
    // force resolve of ScanPat which is contiguosly linked to ScanPat2 in ThScan. ThFunc
    // only contains ScanPat2 (non scan pattern) but it will also resolve ScanPat because
    // on the Contiguous hook up in ThScan. This was causing a problem with resolve for
    // ScanPat. This execute is to verify that this issue is fixed.
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);


    std::cout << std::endl << "TestSetMethods:" << std::endl;

    EVO_TIPattern *vpat = (EVO_TIPattern*) TR_FindSymbol ( "VPatA", EV_TI_PATTERN);
    CHECK(vpat != NULL);
    
    PatternLV* generic_patlv = vpat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);
    // prevent translation because of SUT environment (phyiscal drivers are not present);
    //    generic_patlv->SetTranslationState(LV_TranslationNeeded);

    bool status = false;
    // check SetLabel method
    
    std::string labelName;
    status = generic_patlv->SetLabel(4, labelName);
    CHECK(status == true);

    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);

    // --------------------------------------------------------------------
    // Test Label Methods
    // --------------------------------------------------------------------

    // add new valid label
    labelName = "newLabel";
    status = generic_patlv->SetLabel(4, labelName);
    CHECK(status == true);
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);


    std::string wsLabel;
    status = generic_patlv->GetLabel(4, wsLabel);
    CHECK(status == true);
    CHECK(wsLabel.empty() == false);
    CHECK(strcmp(labelName.c_str(), wsLabel.c_str()) == 0);

    // remove existing label
    labelName.clear();
    status = generic_patlv->SetLabel(13, labelName);
    CHECK(status == true);
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);

    status = generic_patlv->GetLabel(13, wsLabel);
    CHECK(status == true);
    CHECK(wsLabel.empty() == true);

    labelName = "label2";
    status = generic_patlv->SetLabel(14, labelName);
    CHECK(status == true);

    status = generic_patlv->GetLabel(14, wsLabel);
    CHECK(status == true);
    CHECK(wsLabel.empty() == false);
    CHECK(strcmp(labelName.c_str(), wsLabel.c_str()) == 0);


    // move label1 from vector 7 to vector 8
    labelName = "label1";
    status = generic_patlv->SetLabel(8, labelName);
    CHECK(status == true);
    
    // verify the label was moved.

    status = generic_patlv->GetLabel(7, wsLabel);
    CHECK(status == true);
    CHECK(wsLabel.empty() == true);

    status = generic_patlv->GetLabel(8, wsLabel);
    CHECK(status == true);
    CHECK(wsLabel.empty() == false);
    CHECK(strcmp(labelName.c_str(), wsLabel.c_str()) == 0);

    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);
       
    // --------------------------------------------------------------------
    // check SetVectorAliases method
    // --------------------------------------------------------------------

    std::string newVector;
    std::string origVector;
    std::string origWFT;
    origVector = "XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX";
    origWFT = "TS01";
    std::string patVector;
    std::string patWFT;
    status = generic_patlv->GetVectorAliases(3, patVector);
    CHECK(status == true);
    CHECK(patVector.empty() == false);
    CHECK(strcmp(origVector.c_str(), patVector.c_str()) == 0);
    status = generic_patlv->GetWFRef(3, patWFT);
    CHECK(status == true);
    CHECK(patWFT.empty() == false);
    CHECK(strcmp(origWFT.c_str(), patWFT.c_str()) == 0);

    std::vector<std::vector<int> > orig_gcellid_usages1;
    GetCellidUsages(generic_patlv, orig_gcellid_usages1);

    int old_gwid = GetGWid(generic_patlv, 3);

    newVector = "XXXXXXXX C0110011 LLHHLLHH XXXXXXXX";
    status = generic_patlv->SetVectorAliases(3, newVector);
    CHECK(status == true);
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);

    // verify usages changed
    std::vector<std::vector<int> > orig_gcellid_usages2;
    GetCellidUsages(generic_patlv, orig_gcellid_usages2);
    bool same_usage = CheckCellUsages(orig_gcellid_usages1, orig_gcellid_usages2);
    CHECK(same_usage == false);

    // we changed the gwid by using an alias from a different alias group (C)
    // make sure the vectorId contains a new GWid.
    int new_gwid = GetGWid(generic_patlv, 3);
    CHECK(old_gwid != new_gwid);

    status = generic_patlv->GetVectorAliases(3, patVector);
    CHECK(status == true);
    CHECK(strcmp(origVector.c_str(), patVector.c_str()) != 0);
    CHECK(strcmp(newVector.c_str(), patVector.c_str()) == 0);

    // verify the wftref did not change
    status = generic_patlv->GetWFRef(3, patWFT);
    CHECK(status == true);
    CHECK(patWFT.empty() == false);
    CHECK(strcmp(origWFT.c_str(), patWFT.c_str()) == 0);
    

    // Test the Revert method
    bool revert_status  = vpat->RevertPattern();
    CHECK(revert_status == true);

    // verify usages changed
    std::vector<std::vector<int> > orig_gcellid_usages3;
    GetCellidUsages(generic_patlv, orig_gcellid_usages3);
    same_usage = CheckCellUsages(orig_gcellid_usages1, orig_gcellid_usages3);
    CHECK(same_usage == true);

    status = generic_patlv->GetVectorAliases(3, patVector);
    CHECK(status == true);
    CHECK(strcmp(origVector.c_str(), patVector.c_str()) == 0);

    // put the label on vector 14 back it is used later
    labelName = "label2";
    status = generic_patlv->SetLabel(14, labelName);
    CHECK(status == true);

    // continue testing Set methods
    

    origVector = "LLLLHLLL 00001000";
    origWFT = "WF2";
    status = generic_patlv->GetVectorAliases(31, patVector);
    CHECK(status == true);
    CHECK(patVector.empty() == false);
    CHECK(strcmp(origVector.c_str(), patVector.c_str()) == 0);
    status = generic_patlv->GetWFRef(31, patWFT);
    CHECK(status == true);
    CHECK(patWFT.empty() == false);
    CHECK(strcmp(origWFT.c_str(), patWFT.c_str()) == 0);

    newVector = "HHLLLLHH 11110000";
    status = generic_patlv->SetVectorAliases(31, newVector);
    CHECK(status == true);
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);

    status = generic_patlv->GetVectorAliases(31, patVector);
    CHECK(status == true);
    CHECK(strcmp(origVector.c_str(), patVector.c_str()) != 0);
    CHECK(strcmp(newVector.c_str(), patVector.c_str()) == 0);

    // verify the wftref did not change
    status = generic_patlv->GetWFRef(31, patWFT);
    CHECK(status == true);
    CHECK(patWFT.empty() == false);
    CHECK(strcmp(origWFT.c_str(), patWFT.c_str()) == 0);

    
    // --------------------------------------------------------------------
    // test Set methods for WFT References
    // --------------------------------------------------------------------
    std::string newWFT;

    origWFT = "TS01";
    status = generic_patlv->GetWFRef(21, patWFT);
    CHECK(status == true);
    CHECK(patWFT.empty() == false);
    CHECK(strcmp(origWFT.c_str(), patWFT.c_str()) == 0);
    //    newWFT = "NewWFT";
    newWFT = "wft1";
    status = generic_patlv->SetWFTRef(21, newWFT);
    CHECK(status == true);
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);


    status = generic_patlv->GetWFRef(21, patWFT);
    CHECK(status == true);
    CHECK(patWFT.empty() == false);
    CHECK(strcmp(origWFT.c_str(), patWFT.c_str()) != 0);
    CHECK(strcmp(newWFT.c_str(), patWFT.c_str()) == 0);
    origVector = "HLLLLLLL 10000000 HLLLLLLL 10000000";
    status = generic_patlv->GetVectorAliases(21, patVector);
    CHECK(status == true);
    CHECK(strcmp(origVector.c_str(), patVector.c_str()) == 0);



    origWFT = "WF2";
    status = generic_patlv->GetWFRef(32, patWFT);
    CHECK(status == true);
    CHECK(patWFT.empty() == false);
    CHECK(strcmp(origWFT.c_str(), patWFT.c_str()) == 0);
    newWFT = "wft2";
    //    newWFT = "NewWF2";
    status = generic_patlv->SetWFTRef(32, newWFT);
    CHECK(status == true);
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);

    status = generic_patlv->GetWFRef(32, patWFT);
    CHECK(status == true);
    CHECK(patWFT.empty() == false);
    CHECK(strcmp(origWFT.c_str(), patWFT.c_str()) != 0);
    CHECK(strcmp(newWFT.c_str(), patWFT.c_str()) == 0);
    origVector = "LLLHLLLL 00010000";;
    status = generic_patlv->GetVectorAliases(32, patVector);
    CHECK(status == true);
    CHECK(strcmp(origVector.c_str(), patVector.c_str()) == 0);

    // set the default WFTRef
    generic_patlv->SetDefaultWaveformRef("TS4");
    newWFT = "";
    // setting a empty wftref will cause the default wftref to be set
    status = generic_patlv->SetWFTRef(34, newWFT);
    CHECK(status == true);
    status = generic_patlv->GetWFRef(34, patWFT);
    CHECK(status == true);
    CHECK(patWFT.empty() == false);
    CHECK(strcmp("TS4", patWFT.c_str()) == 0);
    

    // --------------------------------------------------------------------
    //  Test PinReference methods
    // --------------------------------------------------------------------

    std::string origDSP;
    std::string newDSP;
    std::string patDSP;
    std::string origMicro;
    std::string patMicro;
    std::string newMicro;

    origDSP  = "   ";
    status = generic_patlv->GetPinReferences(7, patDSP);
    CHECK(status == true);
    CHECK(patDSP.empty() == false);
    CHECK(strcmp(origDSP.c_str(), patDSP.c_str())==0);
    newDSP = " SS";
    
    status = generic_patlv->SetPinReferences(7, newDSP);
    CHECK(status == true);

    // this will cause translation errors for GX because it does not support
    // the Start instruction.
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);

    status = generic_patlv->GetPinReferences(7, patDSP);
    CHECK(status == true);
    CHECK(patDSP.empty() == false);
    CHECK(strcmp(newDSP.c_str(), patDSP.c_str())==0);
    
    status = generic_patlv->GetMicroInstruction(13, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == true);

    // put the RegSendRef and CaptureRef instructions back to blanks, Start is
    // not supported on GX
    newDSP = "   ";
    status = generic_patlv->SetPinReferences(7, newDSP);
    CHECK(status == true);
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);

    status = generic_patlv->GetPinReferences(7, patDSP);
    CHECK(status == true);
    CHECK(patDSP.empty() == false);
    CHECK(strcmp(newDSP.c_str(), patDSP.c_str())==0);


    origDSP  = "HHN";
    status = generic_patlv->GetPinReferences(13, patDSP);
    CHECK(status == true);
    CHECK(patDSP.empty() == false);
    CHECK(strcmp(origDSP.c_str(), patDSP.c_str())==0);
    newDSP = "H H";
    
    status = generic_patlv->SetPinReferences(13, newDSP);
    CHECK(status == true);
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);

    status = generic_patlv->GetPinReferences(13, patDSP);
    CHECK(status == true);
    CHECK(patDSP.empty() == false);
    CHECK(strcmp(newDSP.c_str(), patDSP.c_str())==0);
    
    status = generic_patlv->GetMicroInstruction(13, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == true);

    origDSP  = "HNN";
    status = generic_patlv->GetPinReferences(14, patDSP);
    CHECK(status == true);
    CHECK(patDSP.empty() == false);
    CHECK(strcmp(origDSP.c_str(), patDSP.c_str())==0);
    newDSP = "NNH";
    origMicro = "RPT 100";
    status = generic_patlv->GetMicroInstruction(14, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == false);
    CHECK(strcmp(origMicro.c_str(), patMicro.c_str()) == 0);
    
    status = generic_patlv->SetPinReferences(14, newDSP);
    CHECK(status == true);
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);

    status = generic_patlv->GetPinReferences(14, patDSP);
    CHECK(status == true);
    CHECK(patDSP.empty() == false);
    CHECK(strcmp(newDSP.c_str(), patDSP.c_str())==0);

    status = generic_patlv->GetMicroInstruction(14, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == false);
    CHECK(strcmp(origMicro.c_str(), patMicro.c_str()) == 0);

    //
    // PinReference type names
    // Make sure all 3 refs have the correct initial types
    CHECK_EQUAL (3, generic_patlv->GetNumPinReferences());
    const char* typeName0 = generic_patlv->GetPinReferenceTypeName(0);
    CHECK (!strcmp ("DSPSend", typeName0));
    const char* typeName1 = generic_patlv->GetPinReferenceTypeName(1);
    CHECK (!strcmp ("RegSend", typeName1));
    const char* typeName2 = generic_patlv->GetPinReferenceTypeName(2);
    CHECK (!strcmp ("Capture", typeName2));
    // clear the type on one by setting it to empty string
    CHECK (generic_patlv->SetPinReferenceTypeName(1, "") == 0);
    const char *typeName3 = generic_patlv->GetPinReferenceTypeName(1);
    CHECK (!strcmp ("DSPSend", generic_patlv->GetPinReferenceTypeName(1)));
    // restore the original type
    CHECK (generic_patlv->SetPinReferenceTypeName(1, "RegSend") == 0);
    CHECK (!strcmp ("RegSend", generic_patlv->GetPinReferenceTypeName(1)));
    // clear the type on one using NULL
    CHECK (generic_patlv->SetPinReferenceTypeName(1, NULL) == 0);
    CHECK (!strcmp ("DSPSend", generic_patlv->GetPinReferenceTypeName(1)));
    // restore the original type
    CHECK (generic_patlv->SetPinReferenceTypeName(1, "RegSend") == 0);
    CHECK (!strcmp ("RegSend", generic_patlv->GetPinReferenceTypeName(1)));
    // Try an illegal type
    CHECK (generic_patlv->SetPinReferenceTypeName(1, "DSPFred") == -1);
    CHECK (!strcmp ("RegSend", generic_patlv->GetPinReferenceTypeName(1)));
    
    status = generic_patlv->GetMicroInstruction(14, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == false);
    CHECK(strcmp(origMicro.c_str(), patMicro.c_str()) == 0);

    // --------------------------------------------------------------------
    // check Syncref methods
    // --------------------------------------------------------------------

    std::string syncrefPat;
    std::string syncrefOrig;
    std::string syncrefNew;
    status = generic_patlv->GetSyncRefs(39, syncrefPat);
    CHECK(status == true);
    CHECK(syncrefPat.empty() == false);
    syncrefOrig = " T ";
    CHECK(strcmp(syncrefPat.c_str(), syncrefOrig.c_str())==0);
    syncrefNew = "T T";
    status = generic_patlv->SetSyncRefs(39, syncrefNew);
    CHECK(status == true);
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);

    status = generic_patlv->GetSyncRefs(39, syncrefPat);
    CHECK(status == true);
    CHECK(syncrefPat.empty() == false);
    CHECK(strcmp(syncrefPat.c_str(), syncrefNew.c_str())==0);
    status = generic_patlv->GetMicroInstruction(39, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == true);

    syncrefOrig = "  T";
    status = generic_patlv->GetSyncRefs(40, syncrefPat);
    CHECK(status == true);
    CHECK(syncrefPat.empty() == false);
    CHECK(strcmp(syncrefPat.c_str(), syncrefOrig.c_str())==0);
    syncrefNew = "   ";
    status = generic_patlv->SetSyncRefs(40, syncrefNew);
    CHECK(status == true);
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);

    status = generic_patlv->GetSyncRefs(40, syncrefPat);
    CHECK(status == true);
    CHECK(syncrefPat.empty() == false);
    CHECK(strcmp(syncrefPat.c_str(), syncrefNew.c_str())==0);
    status = generic_patlv->GetMicroInstruction(40, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == true);

    syncrefOrig = "TT ";
    status = generic_patlv->GetSyncRefs(42, syncrefPat);
    CHECK(status == true);
    CHECK(syncrefPat.empty() == false);
    CHECK(strcmp(syncrefPat.c_str(), syncrefOrig.c_str())==0);
    syncrefNew.clear();
    status = generic_patlv->SetSyncRefs(42, syncrefNew);
    CHECK(status == true);
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);

    status = generic_patlv->GetSyncRefs(42, syncrefPat);
    CHECK(status == true);
    CHECK(syncrefPat.empty() == false);
    syncrefNew = "   ";
    CHECK(strcmp(syncrefPat.c_str(), syncrefNew.c_str())==0);
    status = generic_patlv->GetMicroInstruction(42, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == true);


    // --------------------------------------------------------------------
    // verify the set comment.methods
    // --------------------------------------------------------------------
    
    std::string expected;
    std::string comment;
    status = generic_patlv->GetComment(0, EV_COMMENT_AT_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == false);
    expected = "vector 0 comment";
    CHECK(strcmp(comment.c_str(), expected.c_str()) == 0);
    
    status = generic_patlv->GetComment(0, EV_COMMENT_AFTER_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == true);

    status = generic_patlv->GetComment(0, EV_COMMENT_BEFORE_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == true);

    std::string new_before_comment = "This is a new comment before vector 0";
    status = generic_patlv->SetComment(0, EV_COMMENT_BEFORE_VECTOR, new_before_comment);
    CHECK(status == true);

    status = generic_patlv->GetComment(0, EV_COMMENT_AT_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == false);
    expected = "vector 0 comment";
    CHECK(strcmp(comment.c_str(), expected.c_str()) == 0);
    
    status = generic_patlv->GetComment(0, EV_COMMENT_AFTER_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == true);

    status = generic_patlv->GetComment(0, EV_COMMENT_BEFORE_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == false);
    CHECK(strcmp(comment.c_str(), new_before_comment.c_str()) == 0);

    std::string new_at_comment;
    new_at_comment = "Vector 0";
    status = generic_patlv->SetComment(0, EV_COMMENT_AT_VECTOR, new_at_comment);
    CHECK(status == true);

    status = generic_patlv->GetComment(0, EV_COMMENT_AT_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == false);
    expected = "vector 0 comment";
    CHECK(strcmp(comment.c_str(), new_at_comment.c_str()) == 0);
    
    status = generic_patlv->GetComment(0, EV_COMMENT_AFTER_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == true);

    status = generic_patlv->GetComment(0, EV_COMMENT_BEFORE_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == false);
    CHECK(strcmp(comment.c_str(), new_before_comment.c_str()) == 0);


    status = generic_patlv->GetComment(16, EV_COMMENT_BEFORE_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == true);

    status = generic_patlv->GetComment(16, EV_COMMENT_AT_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == false);
    expected = "vector 16";
    CHECK(strcmp(comment.c_str(), expected.c_str()) == 0);

    status = generic_patlv->GetComment(16, EV_COMMENT_AFTER_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == false);
    expected.clear();
    expected += " this is a comment 1 or 3  befoe vector 17 ";
    expected += "\n";
    expected += " this is a comment 2 or 3  befoe vector 17 ";
    expected += "\n";
    expected += " this is a comment 3 or 3  befoe vector 17 ";
    CHECK(strcmp(comment.c_str(), expected.c_str()) == 0);

    std::string new_after_comment;
    new_after_comment += " this is a comment 1 or 2  after vector 16 ";
    new_after_comment += "\n";
    new_after_comment += " this is a comment 2 or 2  after vector 16 ";
    status = generic_patlv->SetComment(16, EV_COMMENT_AFTER_VECTOR, new_after_comment);
    CHECK(status == true);

    status = generic_patlv->GetComment(16, EV_COMMENT_BEFORE_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == true);

    status = generic_patlv->GetComment(16, EV_COMMENT_AT_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == false);
    expected = "vector 16";
    CHECK(strcmp(comment.c_str(), expected.c_str()) == 0);

    status = generic_patlv->GetComment(16, EV_COMMENT_AFTER_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == false);
    CHECK(strcmp(comment.c_str(), new_after_comment.c_str()) == 0);

    new_at_comment.clear();
    status = generic_patlv->GetComment(16, EV_COMMENT_AT_VECTOR, new_at_comment);
    CHECK(status == true);
    status = generic_patlv->GetComment(16, EV_COMMENT_BEFORE_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == true);

    status = generic_patlv->GetComment(16, EV_COMMENT_AT_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == false);
    CHECK(strcmp(comment.c_str(), new_at_comment.c_str()) == 0);

    status = generic_patlv->GetComment(16, EV_COMMENT_AFTER_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == false);
    CHECK(strcmp(comment.c_str(), new_after_comment.c_str()) == 0);


    // --------------------------------------------------------------------
    // Verify set micro-instructions method
    // --------------------------------------------------------------------

    origMicro.clear();
    status = generic_patlv->GetMicroInstruction(0, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == true);
    newMicro  = "FAIL_ON";
    status = generic_patlv->SetMicroInstruction(0, newMicro);
    CHECK(status == true);
    status = generic_patlv->CheckGenericLoops();
    CHECK(status == true);

    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);

    status = generic_patlv->GetMicroInstruction(0, patMicro);
    CHECK(status == true);
    CHECK(strcmp(newMicro.c_str(), patMicro.c_str()) ==0);

    status = generic_patlv->GetMicroInstruction(13, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == true);
    origDSP = "H H";
    status = generic_patlv->GetPinReferences(13, patDSP);
    CHECK(status == true);
    CHECK(patDSP.empty() == false);
    CHECK(strcmp(origDSP.c_str(), patDSP.c_str())==0);
    newMicro = "RPT 222";
    status = generic_patlv->SetMicroInstruction(13, newMicro);
    CHECK(status == true);
    status = generic_patlv->CheckGenericLoops();
    CHECK(status == true);
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);

    status = generic_patlv->GetMicroInstruction(13, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == false);
    CHECK(strcmp(newMicro.c_str(), patMicro.c_str()) ==0);
    status = generic_patlv->GetPinReferences(13, patDSP);
    CHECK(status == true);
    CHECK(patDSP.empty() == false);
    CHECK(strcmp(origDSP.c_str(), patDSP.c_str())==0);


    origMicro = "RPT 100";
    status = generic_patlv->GetMicroInstruction(14, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == false);
    CHECK(strcmp(origMicro.c_str(), patMicro.c_str()) ==0);
    origDSP = "NNH";
    status = generic_patlv->GetPinReferences(14, patDSP);
    CHECK(status == true);
    CHECK(patDSP.empty() == false);
    CHECK(strcmp(origDSP.c_str(), patDSP.c_str())==0);
    newMicro.clear();
    status = generic_patlv->SetMicroInstruction(14, newMicro);
    CHECK(status == true);
    status = generic_patlv->CheckGenericLoops();
    CHECK(status == true);
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);

    newMicro = "EndLoopB";
    status = generic_patlv->SetMicroInstruction(23, newMicro);
    CHECK(status == true);
    // loop mismatch LoopA 10, EndLoopB
    status = generic_patlv->CheckGenericLoops();
    CHECK(status == false);

    //
    newMicro = "NOP";
    status = generic_patlv->SetMicroInstruction(23, newMicro);
    CHECK(status == true);
    // missing endloop for LoopA 10 instruction
    status = generic_patlv->CheckGenericLoops();
    CHECK(status == false);

    //
    newMicro = "NOP";
    status = generic_patlv->SetMicroInstruction(18, newMicro);
    CHECK(status == true);
    newMicro = "EndLoopB";
    status = generic_patlv->SetMicroInstruction(23, newMicro);
    CHECK(status == true);
    // missing Loop for EndLoopB instruction
    status = generic_patlv->CheckGenericLoops();
    CHECK(status == false);



    newMicro = "LoopB 30";
    status = generic_patlv->SetMicroInstruction(18, newMicro);
    CHECK(status == true);
    status = generic_patlv->CheckGenericLoops();
    CHECK(status == true);
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);


    newMicro = "LoopB 30";
    status = generic_patlv->SetMicroInstruction(21, newMicro);
    CHECK(status == true);
    // invalid nested loops
    status = generic_patlv->CheckGenericLoops();
    CHECK(status == false);


    newMicro = "NOP";
    status = generic_patlv->SetMicroInstruction(21, newMicro);
    CHECK(status == true);
    status = generic_patlv->CheckGenericLoops();
    CHECK(status == true);
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);


    status = generic_patlv->GetMicroInstruction(14, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == true);
    status = generic_patlv->GetPinReferences(14, patDSP);
    CHECK(status == true);
    CHECK(patDSP.empty() == false);
    CHECK(strcmp(origDSP.c_str(), patDSP.c_str())==0);

    //-----------------------------------------------------------------
    // test insert vector
    //-----------------------------------------------------------------


    origVector = "HHLLLLHH 11110000";
    origWFT = "WF2";
    status = generic_patlv->GetVectorAliases(31, patVector);
    CHECK(status == true);
    CHECK(patVector.empty() == false);
    CHECK(strcmp(origVector.c_str(), patVector.c_str()) == 0);
    status = generic_patlv->GetWFRef(31, patWFT);
    CHECK(status == true);
    CHECK(patWFT.empty() == false);
    CHECK(strcmp(origWFT.c_str(), patWFT.c_str()) == 0);

    labelName = "label2";
    status = generic_patlv->GetLabel(14, wsLabel);
    CHECK(status == true);
    CHECK(wsLabel.empty() == false);
    CHECK(strcmp(labelName.c_str(), wsLabel.c_str()) == 0);

    syncrefNew = "T T";
    status = generic_patlv->GetSyncRefs(39, syncrefPat);
    CHECK(status == true);
    CHECK(syncrefPat.empty() == false);
    CHECK(strcmp(syncrefPat.c_str(), syncrefNew.c_str())==0);
    status = generic_patlv->GetMicroInstruction(39, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == true);

    int istatus = generic_patlv->InsertVector(10,10);
    CHECK(istatus == 0);

    int offset = 0;
    for (offset = 0; offset < 10; offset++) {
	patVector.clear();
	status = generic_patlv->GetVectorAliases(10+offset, patVector);
	CHECK(status == true);
	CHECK(patVector[0] == ' ');

	patMicro.clear();
	status = generic_patlv->GetMicroInstruction(10+offset, patMicro);
	CHECK(status == true);
	CHECK(patMicro.empty() == true);

    }
    
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);

    int num_vecs = generic_patlv->GetPatternSize();
    CHECK(num_vecs == 65);

    patMicro.clear();
    status = generic_patlv->GetMicroInstruction(24, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == true);
    patDSP.clear();
    status = generic_patlv->GetPinReferences(24, patDSP);
    CHECK(status == true);
    CHECK(patDSP.empty() == false);
    CHECK(strcmp(origDSP.c_str(), patDSP.c_str())==0);

    // verify comement moved down 10 vectors
    status = generic_patlv->GetComment(26, EV_COMMENT_AFTER_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == false);
    CHECK(strcmp(comment.c_str(), new_after_comment.c_str()) == 0);

    // label has moved down 10 vectors because of the InsertVector
    status = generic_patlv->GetLabel(24, wsLabel);
    CHECK(status == true);
    CHECK(wsLabel.empty() == false);
    CHECK(strcmp(labelName.c_str(), wsLabel.c_str()) == 0);

    // check syncRef after insert
    status = generic_patlv->GetSyncRefs(49, syncrefPat);
    CHECK(status == true);
    CHECK(syncrefPat.empty() == false);
    CHECK(strcmp(syncrefPat.c_str(), syncrefNew.c_str())==0);
    status = generic_patlv->GetMicroInstruction(49, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == true);


    status = generic_patlv->GetVectorAliases(41, patVector);
    CHECK(status == true);
    CHECK(patVector.empty() == false);
    CHECK(strcmp(origVector.c_str(), patVector.c_str()) == 0);
    status = generic_patlv->GetWFRef(41, patWFT);
    CHECK(status == true);
    CHECK(patWFT.empty() == false);
    CHECK(strcmp(origWFT.c_str(), patWFT.c_str()) == 0);

    origMicro = "LOOPB 30";
    patMicro.clear();
    status = generic_patlv->GetMicroInstruction(28, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == false);
    CHECK(strcmp(origMicro.c_str(), patMicro.c_str()) ==0);


    origVector = "00000100";
    status = generic_patlv->GetVectorAliases(36, patVector);
    CHECK(status == true);
    CHECK(strcmp(origVector.c_str(), patVector.c_str()) == 0);
    
    origVector = "HHLLLLHH 11110000";
    patVector.clear();
    status = generic_patlv->GetVectorAliases(41, patVector);
    CHECK(status == true);
    CHECK(strcmp(origVector.c_str(), patVector.c_str()) == 0);

    origDSP = "H H";
    patDSP.clear();
    status = generic_patlv->GetPinReferences(23, patDSP);
    CHECK(status == true);
    CHECK(patDSP.empty() == false);
    CHECK(strcmp(origDSP.c_str(), patDSP.c_str())==0);
    
    newMicro = "RPT 222";
    patMicro.clear();
    status = generic_patlv->GetMicroInstruction(23, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == false);
    CHECK(strcmp(newMicro.c_str(), patMicro.c_str()) ==0);


    newVector = "XXXXXXXX 00110011 XXXXXXXX LLHHLLHH";
    for (offset = 0; offset < 10; offset++) {
	status = generic_patlv->SetVectorAliases(10+offset, newVector);
	CHECK(status == true);
	resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);

	patVector.clear();
	status = generic_patlv->GetVectorAliases(10+offset, patVector);
	CHECK(status == true);
	CHECK(strcmp(newVector.c_str(), patVector.c_str()) == 0);
    }    

    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);


    //-------------------------------------------------------------
    // test delete vector
    //-------------------------------------------------------------

    istatus = generic_patlv->DeleteVector(15, 5);
    CHECK(istatus == 0);
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);

    num_vecs = generic_patlv->GetPatternSize();
    CHECK(num_vecs == 60);

    // label has moved up 5 vectors because of the DeleteVector
    status = generic_patlv->GetLabel(19, wsLabel);
    CHECK(status == true);
    CHECK(wsLabel.empty() == false);
    CHECK(strcmp(labelName.c_str(), wsLabel.c_str()) == 0);


    // check syncref after delete (moved up 5 vectors).
    status = generic_patlv->GetSyncRefs(44, syncrefPat);
    CHECK(status == true);
    CHECK(syncrefPat.empty() == false);
    CHECK(strcmp(syncrefPat.c_str(), syncrefNew.c_str())==0);
    status = generic_patlv->GetMicroInstruction(44, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == true);

    // verify comement moved up 5 vectors
    status = generic_patlv->GetComment(21, EV_COMMENT_AFTER_VECTOR, comment);
    CHECK(status == true);
    CHECK(comment.empty() == false);
    CHECK(strcmp(comment.c_str(), new_after_comment.c_str()) == 0);

    status = generic_patlv->GetMicroInstruction(19, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == true);
    patDSP.clear();
    origDSP = "NNH";
    status = generic_patlv->GetPinReferences(19, patDSP);
    CHECK(status == true);
    CHECK(patDSP.empty() == false);
    CHECK(strcmp(origDSP.c_str(), patDSP.c_str())==0);

    status = generic_patlv->GetVectorAliases(36, patVector);
    CHECK(status == true);
    CHECK(patVector.empty() == false);
    CHECK(strcmp(origVector.c_str(), patVector.c_str()) == 0);
    status = generic_patlv->GetWFRef(36, patWFT);
    CHECK(status == true);
    CHECK(patWFT.empty() == false);
    CHECK(strcmp(origWFT.c_str(), patWFT.c_str()) == 0);

    origVector = "00000100";
    status = generic_patlv->GetVectorAliases(31, patVector);
    CHECK(status == true);
    CHECK(strcmp(origVector.c_str(), patVector.c_str()) == 0);
    
    origVector = "LLLHLLLL 00010000";;
    patVector.clear();
    status = generic_patlv->GetVectorAliases(37, patVector);
    CHECK(status == true);
    CHECK(strcmp(origVector.c_str(), patVector.c_str()) == 0);

    origMicro = "LOOPB 30";
    patMicro.clear();
    status = generic_patlv->GetMicroInstruction(23, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == false);
    CHECK(strcmp(origMicro.c_str(), patMicro.c_str()) ==0);

    origDSP = "H H";
    patDSP.clear();
    status = generic_patlv->GetPinReferences(18, patDSP);
    CHECK(status == true);
    CHECK(patDSP.empty() == false);
    CHECK(strcmp(origDSP.c_str(), patDSP.c_str())==0);
    
    newMicro = "RPT 222";
    patMicro.clear();
    status = generic_patlv->GetMicroInstruction(18, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == false);
    CHECK(strcmp(newMicro.c_str(), patMicro.c_str()) ==0);


    newVector = "XXXXXXXX 00110011 XXXXXXXX LLHHLLHH";
    for (offset = 0; offset < 5; offset++) {
	patVector.clear();
	status = generic_patlv->GetVectorAliases(10+offset, patVector);
	CHECK(status == true);
	CHECK(strcmp(newVector.c_str(), patVector.c_str()) == 0);
    }    

    int insDelOffset = 5;

    // --------------------------------------------------------------------
    // Test SetDefaultVector method
    // --------------------------------------------------------------------

    int maskInLocations[] = {9,10,11,12,13,14,15,16};
    int maskOutLocations[] = {0,1, 2, 3, 4, 5, 6, 7};
    int maskBidirLocations[] = {18,19,20,21,22,23,24,25,27,28,29,30,31,32,33,34};

    std::vector<int> maskInLocs;
    std::vector<int> maskOutLocs;
    std::vector<int> maskBidirLocs;
    maskInLocs.assign(maskInLocations, maskInLocations+8);
    maskOutLocs.assign(maskOutLocations, maskOutLocations+8);
    maskBidirLocs.assign(maskBidirLocations, maskBidirLocations+16);
    std::string vectorData;
    std::string defaultVecPat;


    std::string defVectorString;
    std::string defaultVector("XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX");
    status = generic_patlv->GetDefaultVectorAliases(defVectorString);
    CHECK(status == true);
    CHECK(defVectorString.empty() == false);
    CHECK(strcmp(defVectorString.c_str(), defaultVector.c_str()) == 0);



    std::string NewdefaultVector("LLHHLLLL 00110000 LHLHLHLH 01010101");
    status = generic_patlv->SetDefaultVectorAliases(NewdefaultVector);
    CHECK(status == true);

    status = generic_patlv->GetDefaultVectorAliases(defVectorString);
    CHECK(status == true);
    CHECK(defVectorString.empty() == false);
    CHECK(strcmp(defVectorString.c_str(), NewdefaultVector.c_str()) == 0);
 

    // check to make sure the default vector is process for all vectors that
    // use subset pins. Check the vectors that use SubsetAllIns
    MaskVecStr( maskInLocs, NewdefaultVector);

    // Check SubsetAllIns
    status = generic_patlv->GetVectorAliasesDoNotCleanupVectorData(26+insDelOffset, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    expected = "00000100";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);

    // check the default vector contents
    defaultVecPat.clear();
    status = generic_patlv->GetDecompiledVectorAliases(defaultVecPat);
    CHECK(status == true);
    CHECK(defaultVecPat.empty() == false);
    MaskVecStr(maskInLocs, defaultVecPat);
    CHECK(strcmp(defaultVecPat.c_str(), NewdefaultVector.c_str()) == 0);
    generic_patlv->CleanupVectorData();


    status = generic_patlv->GetVectorAliasesDoNotCleanupVectorData(27+insDelOffset, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    expected = "00000010";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);

    // check the default vector contents
    defaultVecPat.clear();
    status = generic_patlv->GetDecompiledVectorAliases(defaultVecPat);
    CHECK(status == true);
    CHECK(defaultVecPat.empty() == false);
    MaskVecStr(maskInLocs, defaultVecPat);
    CHECK(strcmp(defaultVecPat.c_str(), NewdefaultVector.c_str()) == 0);
    generic_patlv->CleanupVectorData();

    status = generic_patlv->GetVectorAliasesDoNotCleanupVectorData(28+insDelOffset, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    expected = "00000001";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);

    // check the default vector contents
    defaultVecPat.clear();
    status = generic_patlv->GetDecompiledVectorAliases(defaultVecPat);
    CHECK(status == true);
    CHECK(defaultVecPat.empty() == false);
    MaskVecStr(maskInLocs, defaultVecPat);
    CHECK(strcmp(defaultVecPat.c_str(), NewdefaultVector.c_str()) == 0);
    generic_patlv->CleanupVectorData();

    status = generic_patlv->GetVectorAliasesDoNotCleanupVectorData(29+insDelOffset, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    expected = "00000010";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);

    // check the default vector contents
    defaultVecPat.clear();
    status = generic_patlv->GetDecompiledVectorAliases(defaultVecPat);
    CHECK(status == true);
    CHECK(defaultVecPat.empty() == false);
    MaskVecStr(maskInLocs, defaultVecPat);
    CHECK(strcmp(defaultVecPat.c_str(), NewdefaultVector.c_str()) == 0);
    generic_patlv->CleanupVectorData();


    // check to make sure the default vector is process for all vectors that
    // use subset pins. Check the vectors that use SubsetAllBidirs


    // Check SubsetAllBidirs
    NewdefaultVector = "LLHHLLLL 00110000 LHLHLHLH 01010101";
    MaskVecStr( maskBidirLocs, NewdefaultVector);

    status = generic_patlv->GetVectorAliasesDoNotCleanupVectorData(30+insDelOffset, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    expected = "LLLLLHLL 00000100";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);


    // check the default vector contents
    defaultVecPat.clear();
    status = generic_patlv->GetDecompiledVectorAliases(defaultVecPat);
    CHECK(status == true);
    CHECK(defaultVecPat.empty() == false);
    MaskVecStr(maskBidirLocs, defaultVecPat);
    CHECK(strcmp(defaultVecPat.c_str(), NewdefaultVector.c_str()) == 0);
    generic_patlv->CleanupVectorData();

    status = generic_patlv->GetVectorAliasesDoNotCleanupVectorData(31+insDelOffset, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    expected = "HHLLLLHH 11110000";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);


    // check the default vector contents
    defaultVecPat.clear();
    status = generic_patlv->GetDecompiledVectorAliases(defaultVecPat);
    CHECK(status == true);
    CHECK(defaultVecPat.empty() == false);
    MaskVecStr(maskBidirLocs, defaultVecPat);
    CHECK(strcmp(defaultVecPat.c_str(), NewdefaultVector.c_str()) == 0);
    generic_patlv->CleanupVectorData();


    status = generic_patlv->GetVectorAliasesDoNotCleanupVectorData(32+insDelOffset, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    expected = "LLLHLLLL 00010000";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);


    // check the default vector contents
    defaultVecPat.clear();
    status = generic_patlv->GetDecompiledVectorAliases(defaultVecPat);
    CHECK(status == true);
    CHECK(defaultVecPat.empty() == false);
    MaskVecStr(maskBidirLocs, defaultVecPat);
    CHECK(strcmp(defaultVecPat.c_str(), NewdefaultVector.c_str()) == 0);
    generic_patlv->CleanupVectorData();

    status = generic_patlv->GetVectorAliasesDoNotCleanupVectorData(33+insDelOffset, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    expected = "LLHLLLLL 00100000";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);


    // check the default vector contents
    defaultVecPat.clear();
    status = generic_patlv->GetDecompiledVectorAliases(defaultVecPat);
    CHECK(status == true);
    CHECK(defaultVecPat.empty() == false);
    MaskVecStr(maskBidirLocs, defaultVecPat);
    CHECK(strcmp(defaultVecPat.c_str(), NewdefaultVector.c_str()) == 0);
    generic_patlv->CleanupVectorData();


    // check to make sure the default vector is process for all vectors that
    // use subset pins. Check the vectors that use SubsetAllOut

    NewdefaultVector = "LLHHLLLL 00110000 LHLHLHLH 01010101";
    MaskVecStr( maskOutLocs, NewdefaultVector);

    status = generic_patlv->GetVectorAliasesDoNotCleanupVectorData(25+insDelOffset, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    expected = "LLLLHLLL";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);


    // check the default vector contents
    defaultVecPat.clear();
    status = generic_patlv->GetDecompiledVectorAliases(defaultVecPat);
    CHECK(status == true);
    CHECK(defaultVecPat.empty() == false);
    MaskVecStr(maskOutLocs, defaultVecPat);
    CHECK(strcmp(defaultVecPat.c_str(), NewdefaultVector.c_str()) == 0);
    generic_patlv->CleanupVectorData();

    // put the original default vector back
    status = generic_patlv->SetDefaultVectorAliases(defaultVector);
    CHECK(status == true);


   // Test SetSignalHeaderId method

    EVO_SignalHeader* pinlist_sh = (EVO_SignalHeader*) TR_FindSymbol ("__DFSEG____VPatA_PinList__sh", EV_SIGNAL_HEADER);
    CHECK(pinlist_sh != NULL);
    EV_HeaderId pinlist_shid = pinlist_sh->GetHeaderId();

    EVO_SignalHeader* SubsetAllBids_sh = (EVO_SignalHeader*) TR_FindSymbol ("__DFSEG____VPatA_SubsetAllBids__sh", EV_SIGNAL_HEADER);
    CHECK(SubsetAllBids_sh != NULL);
    EV_HeaderId SubsetAllBids_shid = SubsetAllBids_sh->GetHeaderId();

    EVO_SignalHeader* SubsetAllIns_sh = (EVO_SignalHeader*) TR_FindSymbol ("__DFSEG____VPatA_SubsetAllIns__sh", EV_SIGNAL_HEADER);
    CHECK(SubsetAllIns_sh != NULL);
    EV_HeaderId SubsetAllIns_shid = SubsetAllIns_sh->GetHeaderId();

    EVO_SignalHeader* SubsetAllOuts_sh = (EVO_SignalHeader*) TR_FindSymbol ("__DFSEG____VPatA_SubsetAllOuts__sh", EV_SIGNAL_HEADER);
    CHECK(SubsetAllOuts_sh != NULL);
    EV_HeaderId SubsetAllOuts_shid = SubsetAllOuts_sh->GetHeaderId();

    EVO_SignalHeader* SubsetAllOutsB_sh = (EVO_SignalHeader*) TR_FindSymbol ("__DFSEG____VPatA_SubsetAllOutsB__sh", EV_SIGNAL_HEADER);
    CHECK(SubsetAllOutsB_sh != NULL);
    EV_HeaderId SubsetAllOutsB_shid = SubsetAllOutsB_sh->GetHeaderId();
    
    EVO_SignalHeader* PinListRev_sh = (EVO_SignalHeader*) TR_FindSymbol ("__DFSEG____VPatA_AllPinsRev__sh", EV_SIGNAL_HEADER);
    CHECK(PinListRev_sh != NULL);
    EV_HeaderId PinListRev_shid = PinListRev_sh->GetHeaderId();

    // get original vector

    std::string expectedVec = "HHLHHHHH 11011111 HHLHHHHH 11011111";
    patVector.clear();
    status = generic_patlv->GetVectorAliases(7, patVector);
    CHECK(status == true);
    CHECK(strcmp(expectedVec.c_str(), patVector.c_str()) == 0);

    EV_HeaderId headerid = generic_patlv->GetSignalHeaderId(7);
    CHECK(headerid.Valid() == true);
    CHECK(headerid == pinlist_shid);

    // change header to SubsetAllBids
    status = generic_patlv->SetSignalHeaderId(7, SubsetAllBids_shid);
    CHECK(status == true);
    headerid = generic_patlv->GetSignalHeaderId(7);
    CHECK(headerid.Valid() == true);
    CHECK(headerid == SubsetAllBids_shid);

    expectedVec = "HHLHHHHH 11011111";
    patVector.clear();
    status = generic_patlv->GetVectorAliases(7, patVector);
    CHECK(status == true);
    CHECK(strcmp(expectedVec.c_str(), patVector.c_str()) == 0);

    // change header back to PinList
    status = generic_patlv->SetSignalHeaderId(7, pinlist_shid);
    CHECK(status == true);
    headerid = generic_patlv->GetSignalHeaderId(7);
    CHECK(headerid.Valid() == true);
    CHECK(headerid == pinlist_shid);

    expectedVec = "XXXXXXXX XXXXXXXX HHLHHHHH 11011111";
    patVector.clear();
    status = generic_patlv->GetVectorAliases(7, patVector);
    CHECK(status == true);
    CHECK(strcmp(expectedVec.c_str(), patVector.c_str()) == 0);


    expectedVec = "LHHHHHHH 01111111 LHHHHHHH 01111111";
    patVector.clear();
    status = generic_patlv->GetVectorAliases(5, patVector);
    CHECK(status == true);
    CHECK(strcmp(expectedVec.c_str(), patVector.c_str()) == 0);

    headerid = generic_patlv->GetSignalHeaderId(5);
    CHECK(headerid.Valid() == true);
    CHECK(headerid == pinlist_shid);

    // change header to SubsetAllOuts
    status = generic_patlv->SetSignalHeaderId(5, SubsetAllOuts_shid);
    CHECK(status == true);
    headerid = generic_patlv->GetSignalHeaderId(5);
    CHECK(headerid.Valid() == true);
    CHECK(headerid == SubsetAllOuts_shid);

    expectedVec = "LHHHHHHH";
    patVector.clear();
    status = generic_patlv->GetVectorAliases(5, patVector);
    CHECK(status == true);
    CHECK(strcmp(expectedVec.c_str(), patVector.c_str()) == 0);


    // change header to SubsetAllOutsB
    status = generic_patlv->SetSignalHeaderId(5, SubsetAllOutsB_shid);
    CHECK(status == true);
    headerid = generic_patlv->GetSignalHeaderId(5);
    CHECK(headerid.Valid() == true);
    CHECK(headerid == SubsetAllOutsB_shid);

    expectedVec = "HHHHHH";
    patVector.clear();
    status = generic_patlv->GetVectorAliases(5, patVector);
    CHECK(status == true);
    CHECK(strcmp(expectedVec.c_str(), patVector.c_str()) == 0);

    // change header back to AllOuts
    status = generic_patlv->SetSignalHeaderId(5, SubsetAllOuts_shid);
    CHECK(status == true);
    headerid = generic_patlv->GetSignalHeaderId(5);
    CHECK(headerid.Valid() == true);
    CHECK(headerid == SubsetAllOuts_shid);

    expectedVec = "XXHHHHHH";
    patVector.clear();
    status = generic_patlv->GetVectorAliases(5, patVector);
    CHECK(status == true);
    CHECK(strcmp(expectedVec.c_str(), patVector.c_str()) == 0);

    // change header to SubsetAllns, because the previous header had no overlapping
    // pins we will get the DefaultVector alias for the AllIns pins.
    status = generic_patlv->SetSignalHeaderId(5, SubsetAllIns_shid);
    CHECK(status == true);
    headerid = generic_patlv->GetSignalHeaderId(5);
    CHECK(headerid.Valid() == true);
    CHECK(headerid == SubsetAllIns_shid);

    expectedVec = "XXXXXXXX";
    patVector.clear();
    status = generic_patlv->GetVectorAliases(5, patVector);
    CHECK(status == true);
    CHECK(strcmp(expectedVec.c_str(), patVector.c_str()) == 0);


    // change header back to  SubsetAllOuts, because the previous header had no overlapping
    // pins we will get the DefaultVector alias for the AllOuts pins.
    status = generic_patlv->SetSignalHeaderId(5, SubsetAllOuts_shid);
    CHECK(status == true);
    headerid = generic_patlv->GetSignalHeaderId(5);
    CHECK(headerid.Valid() == true);
    CHECK(headerid == SubsetAllOuts_shid);

    expectedVec = "XXXXXXXX";
    patVector.clear();
    status = generic_patlv->GetVectorAliases(5, patVector);
    CHECK(status == true);
    CHECK(strcmp(expectedVec.c_str(), patVector.c_str()) == 0);

    // Test Adding a syncRef to the pattern

    int numSyncRefs = generic_patlv->GetNumTriggerRefs();
    generic_patlv->SetTriggerRefName(numSyncRefs, "Sync4");

    numSyncRefs = generic_patlv->GetNumTriggerRefs();
    CHECK(numSyncRefs == 4);

}







static const char* expected_mpatA_bus_vectors[] = {
                "XXXXXXXX X00000000 X0000",
                "HHHHHHHH 011111111 L7FFF",
                "LLLLLLLL 000000000 L0000",
                "XXXXXXXX X00000000 X0000",
                "XXXXXXXX X00000000 X0000",
                "LHHHHHHH 001111111 07F7F",
                "HLHHHHHH 010111111 0BFBF",
                "HHLHHHHH 011011111 0DFDF",
                "HHHLHHHH 011101111 0EFEF",
                "HHHHLHHH 011110111 0F7F7",
                "HHHHHLHH 011111011 0FBFB",
                "HHHHHHLH 011111101 0FDFD",
                "HHHHHHHL 011111110 0FEFE",
                "HHHHHHLH 011111101 0FDFD",
                "HHHHHLHH 011111011 0FBFB",
                "HHHHLHHH 011110111 0F7F7",
                "HHHLHHHH 011101111 0EFEF",
                "HHLHHHHH 011011111 0DFDF",
                "HLHHHHHH 010111111 0BFBF",
                "LHHHHHHH 001111111 07F7F",
                "XXXXXXXX X00000000 X0000",
                "HLLLLLLL 010000000 L8080",
                "LHLLLLLL 001000000 L4040",
                "LLHLLLLL 000100000 L2020",
                "LLLHLLLL 000010000 L1010",
                "LLLLHLLL 000001000 L0808",
                "LLLLLHLL 000000100 L0404",
                "LLLLLLHL 000000010 L0202",
                "LLLLLLLH 000000001 L0101",
                "LLLLLLHL 000000010 L0202",
                "LLLLLHLL 000000100 L0404",
                "LLLLHLLL 000001000 L0808",
                "LLLHLLLL 000010000 L1010",
                "LLHLLLLL 000100000 L2020",
                "LHLLLLLL 001000000 L4040",
                "HLLLLLLL 010000000 L8080",
                "XXXXXXXX X00000000 X0000",
                "LHHHHHHH 001111111 07F7F",
                "HLHHHHHH 010111111 0BFBF",
                "HHLHHHHH 011011111 0DFDF",
                "HHHLHHHH 011101111 0EFEF",
                "HHHHLHHH 011110111 0F7F7",
                "HHHHHLHH 011111011 0FBFB",
                "HHHHHHLH 011111101 0FDFD",
                "HHHHHHHL 011111110 0FEFE",
                "HHHHHHLH 011111101 0FDFD",
                "HHHHHLHH 011111011 0FBFB",
                "HHHHLHHH 011110111 0F7F7",
                "HHHLHHHH 011101111 0EFEF",
                "HHLHHHHH 011011111 0DFDF",
                "HLHHHHHH 010111111 0BFBF",
                "LHHHHHHH 001111111 07F7F",
                "XXXXXXXX X00000000 X0000",
                "HLLLLLLL 010000000 L8080",
                "LHLLLLLL 001000000 L4040",
                "LLHLLLLL 000100000 L2020",
                "LLLHLLLL 000010000 L1010",
                "LLLLHLLL 000001000 L0808",
                "LLLLLHLL 000000100 L0404",
                "LLLLLLHL 000000010 L0202",
                "LLLLLLLH 000000001 L0101",
                "LLLLLLHL 000000010 L0202",
                "LLLLLHLL 000000100 L0404",
                "LLLLHLLL 000001000 L0808",
                "LLLHLLLL 000010000 L1010",
                "LLHLLLLL 000100000 L2020",
                "LHLLLLLL 001000000 L4040",
                "HLLLLLLL 010000000 L8080",
                "XXXXXXXX X00000000 X0000"
};

static const char* updated_mpatA_bus_vectors[] = {
                "XXXXXXXX X00000000 X0000",
                "HHHHHHHH 011111111 L7FFF",
                "LLLLLLLL 000000000 L0000",
                "XXXXXXXX X00000000 X0000",
                "XXXXXXXX X00000000 X0000",
                "LHHHHHHH 001111111 07F7F",
                "HLHHHHHH 010111111 0BFBF",
                "HHLHHHHH 011011111 0DFDF",
                "LLLHLLLL 000010000 01010", // Updated
                "HHHHLHHH 011110111 0F7F7",
                "HHHHHLHH 011111011 0FBFB",
                "HHHHHHLH 011111101 0FDFD",
                "HHHHHHHL 011111110 0FEFE",
                "HHHHHHLH 011111101 0FDFD",
                "HHHHHLHH 011111011 0FBFB",
                "HHHHLHHH 011110111 0F7F7",
                "LLLHLLLL 000010000 01010", // Updated
                "HHLHHHHH 011011111 0DFDF",
                "HLHHHHHH 010111111 0BFBF",
                "LHHHHHHH 001111111 07F7F",
                "XXXXXXXX X00000000 X0000",
                "HLLLLLLL 010000000 L8080",
                "LHLLLLLL 001000000 L4040",
                "LLHLLLLL 000100000 L2020",
                "HHHLHHHH 011101111 LEFEF", // Updated
                "LLLLHLLL 000001000 L0808",
                "LLLLLHLL 000000100 L0404",
                "LLLLLLHL 000000010 L0202",
                "LLLLLLLH 000000001 L0101",
                "LLLLLLHL 000000010 L0202",
                "LLLLLHLL 000000100 L0404",
                "LLLLHLLL 000001000 L0808",
                "HHHLHHHH 011101111 LEFEF", // Updated
                "LLHLLLLL 000100000 L2020",
                "LHLLLLLL 001000000 L4040",
                "HLLLLLLL 010000000 L8080",
                "XXXXXXXX X00000000 X0000",
                "LHHHHHHH 001111111 07F7F",
                "HLHHHHHH 010111111 0BFBF",
                "HHLHHHHH 011011111 0DFDF",
                "LLLHLLLL 000010000 01010", // Updated
                "HHHHLHHH 011110111 0F7F7",
                "HHHHHLHH 011111011 0FBFB",
                "HHHHHHLH 011111101 0FDFD",
                "HHHHHHHL 011111110 0FEFE",
                "HHHHHHLH 011111101 0FDFD",
                "HHHHHLHH 011111011 0FBFB",
                "HHHHLHHH 011110111 0F7F7",
                "LLLHLLLL 000010000 01010", // Updated
                "HHLHHHHH 011011111 0DFDF",
                "HLHHHHHH 010111111 0BFBF",
                "LHHHHHHH 001111111 07F7F",
                "XXXXXXXX X00000000 X0000",
                "HLLLLLLL 010000000 L8080",
                "LHLLLLLL 001000000 L4040",
                "LLHLLLLL 000100000 L2020",
                "HHHLHHHH 011101111 LEFEF", // Updated
                "LLLLHLLL 000001000 L0808",
                "LLLLLHLL 000000100 L0404",
                "LLLLLLHL 000000010 L0202",
                "LLLLLLLH 000000001 L0101",
                "LLLLLLHL 000000010 L0202",
                "LLLLLHLL 000000100 L0404",
                "LLLLHLLL 000001000 L0808",
                "HHHLHHHH 011101111 LEFEF", // Updated
                "LLHLLLLL 000100000 L2020",
                "LHLLLLLL 001000000 L4040",
                "HLLLLLLL 010000000 L8080",
                "XXXXXXXX X00000000 X0000"
};

static const char* expected_mpatA_bus_gcell_aliases[][3] = {
                { "XXXXXXXX", "XXXXXXXX", "XXXXXXXXXXXXXXXX" },
                { "HHHHHHHH", "11111111", "LHHHHHHHHHHHHHHH" },
                { "LLLLLLLL", "00000000", "LLLLLLLLLLLLLLLL" },
                { "XXXXXXXX", "XXXXXXXX", "XXXXXXXXXXXXXXXX" },
                { "XXXXXXXX", "XXXXXXXX", "XXXXXXXXXXXXXXXX" },
                { "LHHHHHHH", "01111111", "0111111101111111" },
                { "HLHHHHHH", "10111111", "1011111110111111" },
                { "HHLHHHHH", "11011111", "1101111111011111" },
                { "HHHLHHHH", "11101111", "1110111111101111" },
                { "HHHHLHHH", "11110111", "1111011111110111" },
                { "HHHHHLHH", "11111011", "1111101111111011" },
                { "HHHHHHLH", "11111101", "1111110111111101" },
                { "HHHHHHHL", "11111110", "1111111011111110" },
                { "HHHHHHLH", "11111101", "1111110111111101" },
                { "HHHHHLHH", "11111011", "1111101111111011" },
                { "HHHHLHHH", "11110111", "1111011111110111" },
                { "HHHLHHHH", "11101111", "1110111111101111" },
                { "HHLHHHHH", "11011111", "1101111111011111" },
                { "HLHHHHHH", "10111111", "1011111110111111" },
                { "LHHHHHHH", "01111111", "0111111101111111" },
                { "XXXXXXXX", "XXXXXXXX", "XXXXXXXXXXXXXXXX" },
                { "HLLLLLLL", "10000000", "HLLLLLLLHLLLLLLL" },
                { "LHLLLLLL", "01000000", "LHLLLLLLLHLLLLLL" },
                { "LLHLLLLL", "00100000", "LLHLLLLLLLHLLLLL" },
                { "LLLHLLLL", "00010000", "LLLHLLLLLLLHLLLL" },
                { "LLLLHLLL", "00001000", "LLLLHLLLLLLLHLLL" },
                { "LLLLLHLL", "00000100", "LLLLLHLLLLLLLHLL" },
                { "LLLLLLHL", "00000010", "LLLLLLHLLLLLLLHL" },
                { "LLLLLLLH", "00000001", "LLLLLLLHLLLLLLLH" },
                { "LLLLLLHL", "00000010", "LLLLLLHLLLLLLLHL" },
                { "LLLLLHLL", "00000100", "LLLLLHLLLLLLLHLL" },
                { "LLLLHLLL", "00001000", "LLLLHLLLLLLLHLLL" },
                { "LLLHLLLL", "00010000", "LLLHLLLLLLLHLLLL" },
                { "LLHLLLLL", "00100000", "LLHLLLLLLLHLLLLL" },
                { "LHLLLLLL", "01000000", "LHLLLLLLLHLLLLLL" },
                { "HLLLLLLL", "10000000", "HLLLLLLLHLLLLLLL" },
                { "XXXXXXXX", "XXXXXXXX", "XXXXXXXXXXXXXXXX" },
                { "LHHHHHHH", "01111111", "0111111101111111" },
                { "HLHHHHHH", "10111111", "1011111110111111" },
                { "HHLHHHHH", "11011111", "1101111111011111" },
                { "HHHLHHHH", "11101111", "1110111111101111" },
                { "HHHHLHHH", "11110111", "1111011111110111" },
                { "HHHHHLHH", "11111011", "1111101111111011" },
                { "HHHHHHLH", "11111101", "1111110111111101" },
                { "HHHHHHHL", "11111110", "1111111011111110" },
                { "HHHHHHLH", "11111101", "1111110111111101" },
                { "HHHHHLHH", "11111011", "1111101111111011" },
                { "HHHHLHHH", "11110111", "1111011111110111" },
                { "HHHLHHHH", "11101111", "1110111111101111" },
                { "HHLHHHHH", "11011111", "1101111111011111" },
                { "HLHHHHHH", "10111111", "1011111110111111" },
                { "LHHHHHHH", "01111111", "0111111101111111" },
                { "XXXXXXXX", "XXXXXXXX", "XXXXXXXXXXXXXXXX" },
                { "HLLLLLLL", "10000000", "HLLLLLLLHLLLLLLL" },
                { "LHLLLLLL", "01000000", "LHLLLLLLLHLLLLLL" },
                { "LLHLLLLL", "00100000", "LLHLLLLLLLHLLLLL" },
                { "LLLHLLLL", "00010000", "LLLHLLLLLLLHLLLL" },
                { "LLLLHLLL", "00001000", "LLLLHLLLLLLLHLLL" },
                { "LLLLLHLL", "00000100", "LLLLLHLLLLLLLHLL" },
                { "LLLLLLHL", "00000010", "LLLLLLHLLLLLLLHL" },
                { "LLLLLLLH", "00000001", "LLLLLLLHLLLLLLLH" },
                { "LLLLLLHL", "00000010", "LLLLLLHLLLLLLLHL" },
                { "LLLLLHLL", "00000100", "LLLLLHLLLLLLLHLL" },
                { "LLLLHLLL", "00001000", "LLLLHLLLLLLLHLLL" },
                { "LLLHLLLL", "00010000", "LLLHLLLLLLLHLLLL" },
                { "LLHLLLLL", "00100000", "LLHLLLLLLLHLLLLL" },
                { "LHLLLLLL", "01000000", "LHLLLLLLLHLLLLLL" },
                { "HLLLLLLL", "10000000", "HLLLLLLLHLLLLLLL" },
                { "XXXXXXXX", "XXXXXXXX", "XXXXXXXXXXXXXXXX" }
};

static const char* updated_mpatA_bus_gcell_aliases[][3] = {
                { "XXXXXXXX", "XXXXXXXX", "XXXXXXXXXXXXXXXX" },
                { "HHHHHHHH", "11111111", "LHHHHHHHHHHHHHHH" },
                { "LLLLLLLL", "00000000", "LLLLLLLLLLLLLLLL" },
                { "XXXXXXXX", "XXXXXXXX", "XXXXXXXXXXXXXXXX" },
                { "XXXXXXXX", "XXXXXXXX", "XXXXXXXXXXXXXXXX" },
                { "LHHHHHHH", "01111111", "0111111101111111" },
                { "HLHHHHHH", "10111111", "1011111110111111" },
                { "HHLHHHHH", "11011111", "1101111111011111" },
                { "LLLHLLLL", "00010000", "0001000000010000" }, // Updated
                { "HHHHLHHH", "11110111", "1111011111110111" },
                { "HHHHHLHH", "11111011", "1111101111111011" },
                { "HHHHHHLH", "11111101", "1111110111111101" },
                { "HHHHHHHL", "11111110", "1111111011111110" },
                { "HHHHHHLH", "11111101", "1111110111111101" },
                { "HHHHHLHH", "11111011", "1111101111111011" },
                { "HHHHLHHH", "11110111", "1111011111110111" },
                { "LLLHLLLL", "00010000", "0001000000010000" }, // Updated
                { "HHLHHHHH", "11011111", "1101111111011111" },
                { "HLHHHHHH", "10111111", "1011111110111111" },
                { "LHHHHHHH", "01111111", "0111111101111111" },
                { "XXXXXXXX", "XXXXXXXX", "XXXXXXXXXXXXXXXX" },
                { "HLLLLLLL", "10000000", "HLLLLLLLHLLLLLLL" },
                { "LHLLLLLL", "01000000", "LHLLLLLLLHLLLLLL" },
                { "LLHLLLLL", "00100000", "LLHLLLLLLLHLLLLL" },
                { "HHHLHHHH", "11101111", "HHHLHHHHHHHLHHHH" }, // Updated
                { "LLLLHLLL", "00001000", "LLLLHLLLLLLLHLLL" },
                { "LLLLLHLL", "00000100", "LLLLLHLLLLLLLHLL" },
                { "LLLLLLHL", "00000010", "LLLLLLHLLLLLLLHL" },
                { "LLLLLLLH", "00000001", "LLLLLLLHLLLLLLLH" },
                { "LLLLLLHL", "00000010", "LLLLLLHLLLLLLLHL" },
                { "LLLLLHLL", "00000100", "LLLLLHLLLLLLLHLL" },
                { "LLLLHLLL", "00001000", "LLLLHLLLLLLLHLLL" },
                { "HHHLHHHH", "11101111", "HHHLHHHHHHHLHHHH" }, // Updated
                { "LLHLLLLL", "00100000", "LLHLLLLLLLHLLLLL" },
                { "LHLLLLLL", "01000000", "LHLLLLLLLHLLLLLL" },
                { "HLLLLLLL", "10000000", "HLLLLLLLHLLLLLLL" },
                { "XXXXXXXX", "XXXXXXXX", "XXXXXXXXXXXXXXXX" },
                { "LHHHHHHH", "01111111", "0111111101111111" },
                { "HLHHHHHH", "10111111", "1011111110111111" },
                { "HHLHHHHH", "11011111", "1101111111011111" },
                { "LLLHLLLL", "00010000", "0001000000010000" }, // Updated
                { "HHHHLHHH", "11110111", "1111011111110111" },
                { "HHHHHLHH", "11111011", "1111101111111011" },
                { "HHHHHHLH", "11111101", "1111110111111101" },
                { "HHHHHHHL", "11111110", "1111111011111110" },
                { "HHHHHHLH", "11111101", "1111110111111101" },
                { "HHHHHLHH", "11111011", "1111101111111011" },
                { "HHHHLHHH", "11110111", "1111011111110111" },
                { "LLLHLLLL", "00010000", "0001000000010000" }, // Updated
                { "HHLHHHHH", "11011111", "1101111111011111" },
                { "HLHHHHHH", "10111111", "1011111110111111" },
                { "LHHHHHHH", "01111111", "0111111101111111" },
                { "XXXXXXXX", "XXXXXXXX", "XXXXXXXXXXXXXXXX" },
                { "HLLLLLLL", "10000000", "HLLLLLLLHLLLLLLL" },
                { "LHLLLLLL", "01000000", "LHLLLLLLLHLLLLLL" },
                { "LLHLLLLL", "00100000", "LLHLLLLLLLHLLLLL" },
                { "HHHLHHHH", "11101111", "HHHLHHHHHHHLHHHH" }, // Updated
                { "LLLLHLLL", "00001000", "LLLLHLLLLLLLHLLL" },
                { "LLLLLHLL", "00000100", "LLLLLHLLLLLLLHLL" },
                { "LLLLLLHL", "00000010", "LLLLLLHLLLLLLLHL" },
                { "LLLLLLLH", "00000001", "LLLLLLLHLLLLLLLH" },
                { "LLLLLLHL", "00000010", "LLLLLLHLLLLLLLHL" },
                { "LLLLLHLL", "00000100", "LLLLLHLLLLLLLHLL" },
                { "LLLLHLLL", "00001000", "LLLLHLLLLLLLHLLL" },
                { "HHHLHHHH", "11101111", "HHHLHHHHHHHLHHHH" }, // Updated
                { "LLHLLLLL", "00100000", "LLHLLLLLLLHLLLLL" },
                { "LHLLLLLL", "01000000", "LHLLLLLLLHLLLLLL" },
                { "HLLLLLLL", "10000000", "HLLLLLLLHLLLLLLL" },
                { "XXXXXXXX", "XXXXXXXX", "XXXXXXXXXXXXXXXX" }
};


TEST(TestBusPatternAccess1Bit)
{
    std::cout << std::endl << "TestBusPatternAccess1Bit:" << std::endl;

    EVO_TIPattern *mpat = (EVO_TIPattern*) TR_FindSymbol ( "MPatA_Bus", EV_TI_PATTERN);
    CHECK(mpat != NULL);
    PatternLV* generic_patlv = mpat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);
    // prevent translation because of SUT environment (phyiscal drivers are not present);
    //    generic_patlv->SetTranslationState(LV_TranslationNeeded);

    EV_HeaderId headerid;
    EVO_SignalHeader* sh = NULL;

    headerid = generic_patlv->GetSignalHeaderId(0);
    CHECK(headerid.Valid() == true);
    sh = headerid.GetHeader();
    CHECK(sh != NULL);
    int num_signals = sh->GetNumSignals();
    CHECK_EQUAL(3, num_signals);

    int status = 0;
    std::string vectorData;
    const char* expected = NULL;

    const int num_vectors = 69;
    const int skip_offset = 8;

    //
    // Check all vectors before updating vectors
    //

    for (int loc = 0; loc < num_vectors; loc++)
    {
        status = generic_patlv->GetVectorAliases(loc, vectorData);
        CHECK(status == true);
        CHECK(vectorData.empty() == false);
        expected = expected_mpatA_bus_vectors[loc];
        CHECK_EQUAL(expected, vectorData.c_str());
    }

    // Check ValidateVectorAliases for bus vectors
    
    std::string vector_aliases;
    std::string expected_valid;
    vector_aliases = "LHHHHHHH 001111111 07F7F";
    status = generic_patlv->ValidateVectorAliases(headerid, vector_aliases);
    CHECK(status == true);
    expected_valid =       "                        ";
    CHECK(strcmp(vector_aliases.c_str(), expected_valid.c_str()) == 0);

    vector_aliases = "LHHHHHHH 001A11B11 07F7F";
    status = generic_patlv->ValidateVectorAliases(headerid, vector_aliases);
    CHECK(status == false);
    expected_valid = "            A  B        ";
    CHECK(strcmp(vector_aliases.c_str(), expected_valid.c_str()) == 0);

    vector_aliases = "LHHHHHHH 001111111 0XF7F";
    status = generic_patlv->ValidateVectorAliases(headerid, vector_aliases);
    CHECK(status == false);
    expected_valid = "                    X   ";
    CHECK(strcmp(vector_aliases.c_str(), expected_valid.c_str()) == 0);


    vector_aliases = "LHGHHHHH 0G11111G1 07FGG";
    status = generic_patlv->ValidateVectorAliases(headerid, vector_aliases);
    CHECK(status == false);
    expected_valid = "  G       G     G     GG";
    CHECK(strcmp(vector_aliases.c_str(), expected_valid.c_str()) == 0);

    //
    // Check all GCells before updating vectors
    //

    for (int loc = 0; loc < num_vectors; loc++)
    {
        for (int rec_idx = 0; rec_idx < num_signals; rec_idx++)
        {
            BaseSignalHeaderRec* rec = sh->GetSignalHeaderRec(rec_idx);

            if (rec->GetType() == EV_SIGNAL_HEADER_BUS_REC)
            {
                SignalHeaderBusRec* bus_rec = static_cast<SignalHeaderBusRec*>(rec);
                EV_Pgid bus_pgid = bus_rec->GetPgid();
                int num_pins_in_bus = 0;
                int* bus_pin_list = bus_pgid.GetPinList(num_pins_in_bus);
                const char* expected_alias_str = expected_mpatA_bus_gcell_aliases[loc][rec_idx];

                for (int bus_pin_idx = 0; bus_pin_idx < num_pins_in_bus; bus_pin_idx++)
                {
                    int pin = bus_pin_list[bus_pin_idx];
                    EVP_GCellID gcellId = static_cast<EVP_GCellID>(generic_patlv->GetGCellID(pin, loc));
                    char alias = gcellId.GetAlias(pin);
                    CHECK_EQUAL(expected_alias_str[bus_pin_idx], alias);
                }
            }
            else {
                CHECK_EQUAL(EV_SIGNAL_HEADER_BUS_REC, rec->GetType());
            }
        }
    }

    //
    //  Update some vectors
    //
    for (int loc = skip_offset; loc < num_vectors; loc += skip_offset)
    {
        vectorData = updated_mpatA_bus_vectors[loc];
        status = generic_patlv->SetVectorAliases(loc, vectorData);
        CHECK(status == true);
    }

    //
    // Check the updated vectors
    //

    for (int loc = 0; loc < num_vectors; loc++)
    {
        status = generic_patlv->GetVectorAliases(loc, vectorData);
        CHECK(status == true);
        CHECK(vectorData.empty() == false);
        expected = updated_mpatA_bus_vectors[loc];
        CHECK_EQUAL(expected, vectorData.c_str());
    }

    //
    // Check the updated GCells
    //

    for (int loc = 0; loc < num_vectors; loc++)
    {
        for (int rec_idx = 0; rec_idx < num_signals; rec_idx++)
        {
            BaseSignalHeaderRec* rec = sh->GetSignalHeaderRec(rec_idx);

            if (rec->GetType() == EV_SIGNAL_HEADER_BUS_REC)
            {
                SignalHeaderBusRec* bus_rec = static_cast<SignalHeaderBusRec*>(rec);
                EV_Pgid bus_pgid = bus_rec->GetPgid();
                int num_pins_in_bus = 0;
                int* bus_pin_list = bus_pgid.GetPinList(num_pins_in_bus);
                const char* expected_alias_str = updated_mpatA_bus_gcell_aliases[loc][rec_idx];

                for (int bus_pin_idx = 0; bus_pin_idx < num_pins_in_bus; bus_pin_idx++)
                {
                    int pin = bus_pin_list[bus_pin_idx];
                    EVP_GCellID gcellId = static_cast<EVP_GCellID>(generic_patlv->GetGCellID(pin, loc));
                    char alias = gcellId.GetAlias(pin);
                    CHECK_EQUAL(expected_alias_str[bus_pin_idx], alias);
                }
            }
            else {
                CHECK_EQUAL(EV_SIGNAL_HEADER_BUS_REC, rec->GetType());
            }
        }
    }


    // Test SubsetPinTranslateVector API, converts ascii vector strings from on signal header
    // to another without updating the pattern workspace.

    EVO_SignalHeader* pinlist_sh = (EVO_SignalHeader*) TR_FindSymbol ("__DFSEG____MPatA_Bus_PinList__sh", EV_SIGNAL_HEADER);
    CHECK(pinlist_sh != NULL);
    EV_HeaderId pinlist_shid = pinlist_sh->GetHeaderId();

    EVO_SignalHeader* SubPins1_sh = (EVO_SignalHeader*) TR_FindSymbol ("__DFSEG____MPatA_Bus_SubPins1__sh", EV_SIGNAL_HEADER);
    CHECK(SubPins1_sh != NULL);
    EV_HeaderId SubPins1_shid = SubPins1_sh->GetHeaderId();

    EVO_SignalHeader* SubPins2_sh = (EVO_SignalHeader*) TR_FindSymbol ("__DFSEG____MPatA_Bus_SubPins2__sh", EV_SIGNAL_HEADER);
    CHECK(SubPins2_sh != NULL);
    EV_HeaderId SubPins2_shid = SubPins2_sh->GetHeaderId();

    EVO_SignalHeader* SubPins3_sh = (EVO_SignalHeader*) TR_FindSymbol ("__DFSEG____MPatA_Bus_SubPins3__sh", EV_SIGNAL_HEADER);
    CHECK(SubPins3_sh != NULL);
    EV_HeaderId SubPins3_shid = SubPins3_sh->GetHeaderId();
    

    std::string NewVec;
    std::string OrigVec = "LHHHHHHH 001111111 07F7F";
    std::string ExpectedVecSubPins1 = "07F7F";
    std::string ExpectedVecSubPins2 = "LHHHHHHH 001111111";
    std::string ExpectedVecSubPins3 = "001111111";


    // translate PinList to SubPins1
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, pinlist_shid, "TS01", SubPins1_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVecSubPins1.c_str()) == 0);

    // translate PinList to SubPins2
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, pinlist_shid, "TS01", SubPins2_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVecSubPins2.c_str()) == 0);

    // translate PinList to SubPins3
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, pinlist_shid, "TS01", SubPins3_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVecSubPins3.c_str()) == 0);

    std::string ExpectedVec ="XXXXXXXX X00000000 07F7F";
    OrigVec = "07F7F";

    // translate SubPins1 to PinList
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, SubPins1_shid, "TS01", pinlist_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVec.c_str()) == 0);
    
    // Test ForceRadixTo1 methods and GetDataForPin methods used by PatternDebug tool
    sh->ForceBusRadixTo1();
    
    //  { "HLHHHHHH", "10111111", "1011111110111111" },
    ExpectedVec = "HLHHHHHH101111111011111110111111";
    int maxVector = sh->GetMaxVectorSize();
    string src_vec (maxVector, '\0');
    char* src_wave = NULL;
    status = generic_patlv->GetVectorData(6, const_cast<char*>(src_vec.c_str()), maxVector,
				      (const char**)&src_wave, headerid, NULL, FALSE, FALSE, true);
    CHECK(status == 0);
    CHECK(strcmp(src_vec.c_str(), ExpectedVec.c_str())==0);
    vectorData = src_vec;

    //  { "HLHHHHHH", "10111111", "1011111110111111" },
    //                                  ^
    // find the location to modify the P021 

    EV_Pgid pinPgid = EV_Pgid::NameToPin("P021");
    int pin = (int)pinPgid;
    int data_index = -1;
    const char* pinAlias = generic_patlv->GetDataForPin (pin,  vectorData.c_str(), data_index,  headerid, 0);
    CHECK(pinAlias[0] == '1');
    CHECK(data_index = 21);

    // modify the pin data for the target pin.
    vectorData[21] = '0';
    status = generic_patlv->SetVectorAliases(6, vectorData);
    CHECK(status == true);

    // verify the change was done 
    //  { "HLHHHHHH", "10111111", "1011101110111111" },
    ExpectedVec = "HLHHHHHH101111111011101110111111";
    status = generic_patlv->GetVectorData(6, const_cast<char*>(src_vec.c_str()), maxVector,
				      (const char**)&src_wave, headerid, NULL, FALSE, FALSE, true);
    CHECK(status == 0);
    CHECK(strcmp(src_vec.c_str(), ExpectedVec.c_str())==0);

    // Test ForceRadixTo1 methods and GetDataForPin methods used by PatternDebug tool
    sh->RestoreBusRadix();

    // Read the changed vector back with radix restored.
    status = generic_patlv->GetVectorAliases(6, vectorData);
    CHECK(status == true);
    ExpectedVec = "HLHHHHHH 010111111 0BBBF";
    CHECK(strcmp(vectorData.c_str(), ExpectedVec.c_str())==0);

}


static const char* expected_vpatA_bus_2bit_vectors[] = {
                "MMMMMMMM M0000000000000000 M00000000",
                "77777777 20101010101010101 615555555",
                "66666666 20000000000000000 600000000",
                "MMMMMMMM M0000000000000000 M00000000",
                "MMMMMMMM M0000000000000000 M00000000",
                "67777777 20001010101010101 215551555",
                "76777777 20100010101010101 245554555",
                "77677777 20101000101010101 251555155",
                "77767777 20101010001010101 254555455",
                "77776777 20101010100010101 255155515",
                "77777677 20101010101000101 255455545",
                "77777767 20101010101010001 255515551",
                "77777776 20101010101010100 255545554",
                "77777767 20101010101010001 255515551",
                "77777677 20101010101000101 255455545",
                "77776777 20101010100010101 255155515",
                "77767777 20101010001010101 254555455",
                "77677777 20101000101010101 251555155",
                "76777777 20100010101010101 245554555",
                "67777777 20001010101010101 215551555",
                "MMMMMMMM M0000000000000000 M00000000",
                "76666666 20100000000000000 640004000",
                "67666666 20001000000000000 610001000",
                "66766666 20000010000000000 604000400",
                "66676666 20000000100000000 601000100",
                "66667666 20000000001000000 600400040",
                "66666766 20000000000010000 600100010",
                "66666676 20000000000000100 600040004",
                "66666667 20000000000000001 600010001",
                "66666676 20000000000000100 600040004",
                "66666766 20000000000010000 600100010",
                "66667666 20000000001000000 600400040",
                "66676666 20000000100000000 601000100",
                "66766666 20000010000000000 604000400",
                "67666666 20001000000000000 610001000",
                "76666666 20100000000000000 640004000",
                "MMMMMMMM M0000000000000000 M00000000",
                "67777777 20001010101010101 215551555",
                "76777777 20100010101010101 245554555",
                "77677777 20101000101010101 251555155",
                "77767777 20101010001010101 254555455",
                "77776777 20101010100010101 255155515",
                "77777677 20101010101000101 255455545",
                "77777767 20101010101010001 255515551",
                "77777776 20101010101010100 255545554",
                "77777767 20101010101010001 255515551",
                "77777677 20101010101000101 255455545",
                "77776777 20101010100010101 255155515",
                "77767777 20101010001010101 254555455",
                "77677777 20101000101010101 251555155",
                "76777777 20100010101010101 245554555",
                "67777777 20001010101010101 215551555",
                "MMMMMMMM M0000000000000000 M00000000",
                "MMMMMMMM M0000000000000000 M00000000",
                "76666666 20100000000000000 640004000",
                "67666666 20001000000000000 610001000",
                "66766666 20000010000000000 604000400",
                "66676666 20000000100000000 601000100",
                "66667666 20000000001000000 600400040",
                "66666766 20000000000010000 600100010",
                "66666676 20000000000000100 600040004",
                "66666667 20000000000000001 600010001",
                "66666676 20000000000000100 600040004",
                "66666766 20000000000010000 600100010",
                "66667666 20000000001000000 600400040",
                "66676666 20000000100000000 601000100",
                "66766666 20000010000000000 604000400",
                "67666666 20001000000000000 610001000",
                "76666666 20100000000000000 640004000",
                "MMMMMMMM M0000000000000000 M00000000"
};

static const char* updated_vpatA_bus_2bit_vectors[] = {
                "MMMMMMMM M0000000000000000 M00000000",
                "77777777 20101010101010101 615555555",
                "66666666 20000000000000000 600000000",
                "MMMMMMMM M0000000000000000 M00000000",
                "MMMMMMMM M0000000000000000 M00000000",
                "67777777 20001010101010101 215551555",
                "76777777 20100010101010101 245554555",
                "77677777 20101000101010101 251555155",
                "99989999 21111111011111111 2FEFFFEFF", // Updated
                "77776777 20101010100010101 255155515",
                "77777677 20101010101000101 255455545",
                "77777767 20101010101010001 255515551",
                "77777776 20101010101010100 255545554",
                "77777767 20101010101010001 255515551",
                "77777677 20101010101000101 255455545",
                "77776777 20101010100010101 255155515",
                "99989999 21111111011111111 2FEFFFEFF", // Updated
                "77677777 20101000101010101 251555155",
                "76777777 20100010101010101 245554555",
                "67777777 20001010101010101 215551555",
                "MMMMMMMM M0000000000000000 M00000000",
                "76666666 20100000000000000 640004000",
                "67666666 20001000000000000 610001000",
                "66766666 20000010000000000 604000400",
                "88898888 21010101110101010 6ABAAABAA", // Updated
                "66667666 20000000001000000 600400040",
                "66666766 20000000000010000 600100010",
                "66666676 20000000000000100 600040004",
                "66666667 20000000000000001 600010001",
                "66666676 20000000000000100 600040004",
                "66666766 20000000000010000 600100010",
                "66667666 20000000001000000 600400040",
                "88898888 21010101110101010 6ABAAABAA", // Updated
                "66766666 20000010000000000 604000400",
                "67666666 20001000000000000 610001000",
                "76666666 20100000000000000 640004000",
                "MMMMMMMM M0000000000000000 M00000000",
                "67777777 20001010101010101 215551555",
                "76777777 20100010101010101 245554555",
                "77677777 20101000101010101 251555155",
                "99989999 21111111011111111 2FEFFFEFF", // Updated
                "77776777 20101010100010101 255155515",
                "77777677 20101010101000101 255455545",
                "77777767 20101010101010001 255515551",
                "77777776 20101010101010100 255545554",
                "77777767 20101010101010001 255515551",
                "77777677 20101010101000101 255455545",
                "77776777 20101010100010101 255155515",
                "99989999 21111111011111111 2FEFFFEFF", // Updated
                "77677777 20101000101010101 251555155",
                "76777777 20100010101010101 245554555",
                "67777777 20001010101010101 215551555",
                "MMMMMMMM M0000000000000000 M00000000",
                "MMMMMMMM M0000000000000000 M00000000",
                "76666666 20100000000000000 640004000",
                "67666666 20001000000000000 610001000",
                "88988888 21010111010101010 6AEAAAEAA", // Updated
                "66676666 20000000100000000 601000100",
                "66667666 20000000001000000 600400040",
                "66666766 20000000000010000 600100010",
                "66666676 20000000000000100 600040004",
                "66666667 20000000000000001 600010001",
                "66666676 20000000000000100 600040004",
                "66666766 20000000000010000 600100010",
                "88889888 21010101011101010 6AAEAAAEA", // Updated
                "66676666 20000000100000000 601000100",
                "66766666 20000010000000000 604000400",
                "67666666 20001000000000000 610001000",
                "76666666 20100000000000000 640004000",
                "MMMMMMMM M0000000000000000 M00000000"
};

const char* expected_vpatA_bus_2Bit_gcell_aliases[][3] = {
                { "MMMMMMMM", "MMMMMMMM", "MMMMMMMMMMMMMMMM" },
                { "77777777", "33333333", "6777777777777777" },
                { "66666666", "22222222", "6666666666666666" },
                { "MMMMMMMM", "MMMMMMMM", "MMMMMMMMMMMMMMMM" },
                { "MMMMMMMM", "MMMMMMMM", "MMMMMMMMMMMMMMMM" },
                { "67777777", "23333333", "2333333323333333" },
                { "76777777", "32333333", "3233333332333333" },
                { "77677777", "33233333", "3323333333233333" },
                { "77767777", "33323333", "3332333333323333" },
                { "77776777", "33332333", "3333233333332333" },
                { "77777677", "33333233", "3333323333333233" },
                { "77777767", "33333323", "3333332333333323" },
                { "77777776", "33333332", "3333333233333332" },
                { "77777767", "33333323", "3333332333333323" },
                { "77777677", "33333233", "3333323333333233" },
                { "77776777", "33332333", "3333233333332333" },
                { "77767777", "33323333", "3332333333323333" },
                { "77677777", "33233333", "3323333333233333" },
                { "76777777", "32333333", "3233333332333333" },
                { "67777777", "23333333", "2333333323333333" },
                { "MMMMMMMM", "MMMMMMMM", "MMMMMMMMMMMMMMMM" },
                { "76666666", "32222222", "7666666676666666" },
                { "67666666", "23222222", "6766666667666666" },
                { "66766666", "22322222", "6676666666766666" },
                { "66676666", "22232222", "6667666666676666" },
                { "66667666", "22223222", "6666766666667666" },
                { "66666766", "22222322", "6666676666666766" },
                { "66666676", "22222232", "6666667666666676" },
                { "66666667", "22222223", "6666666766666667" },
                { "66666676", "22222232", "6666667666666676" },
                { "66666766", "22222322", "6666676666666766" },
                { "66667666", "22223222", "6666766666667666" },
                { "66676666", "22232222", "6667666666676666" },
                { "66766666", "22322222", "6676666666766666" },
                { "67666666", "23222222", "6766666667666666" },
                { "76666666", "32222222", "7666666676666666" },
                { "MMMMMMMM", "MMMMMMMM", "MMMMMMMMMMMMMMMM" },
                { "67777777", "23333333", "2333333323333333" },
                { "76777777", "32333333", "3233333332333333" },
                { "77677777", "33233333", "3323333333233333" },
                { "77767777", "33323333", "3332333333323333" },
                { "77776777", "33332333", "3333233333332333" },
                { "77777677", "33333233", "3333323333333233" },
                { "77777767", "33333323", "3333332333333323" },
                { "77777776", "33333332", "3333333233333332" },
                { "77777767", "33333323", "3333332333333323" },
                { "77777677", "33333233", "3333323333333233" },
                { "77776777", "33332333", "3333233333332333" },
                { "77767777", "33323333", "3332333333323333" },
                { "77677777", "33233333", "3323333333233333" },
                { "76777777", "32333333", "3233333332333333" },
                { "67777777", "23333333", "2333333323333333" },
                { "MMMMMMMM", "MMMMMMMM", "MMMMMMMMMMMMMMMM" },
                { "MMMMMMMM", "MMMMMMMM", "MMMMMMMMMMMMMMMM" },
                { "76666666", "32222222", "7666666676666666" },
                { "67666666", "23222222", "6766666667666666" },
                { "66766666", "22322222", "6676666666766666" },
                { "66676666", "22232222", "6667666666676666" },
                { "66667666", "22223222", "6666766666667666" },
                { "66666766", "22222322", "6666676666666766" },
                { "66666676", "22222232", "6666667666666676" },
                { "66666667", "22222223", "6666666766666667" },
                { "66666676", "22222232", "6666667666666676" },
                { "66666766", "22222322", "6666676666666766" },
                { "66667666", "22223222", "6666766666667666" },
                { "66676666", "22232222", "6667666666676666" },
                { "66766666", "22322222", "6676666666766666" },
                { "67666666", "23222222", "6766666667666666" },
                { "76666666", "32222222", "7666666676666666" }
};

const char* updated_vpatA_bus_2bit_gcell_aliases[][3] = {
                { "MMMMMMMM", "MMMMMMMM", "MMMMMMMMMMMMMMMM" },
                { "77777777", "33333333", "6777777777777777" },
                { "66666666", "22222222", "6666666666666666" },
                { "MMMMMMMM", "MMMMMMMM", "MMMMMMMMMMMMMMMM" },
                { "MMMMMMMM", "MMMMMMMM", "MMMMMMMMMMMMMMMM" },
                { "67777777", "23333333", "2333333323333333" },
                { "76777777", "32333333", "3233333332333333" },
                { "77677777", "33233333", "3323333333233333" },
                { "99989999", "55545555", "5554555555545555" }, // Updated
                { "77776777", "33332333", "3333233333332333" },
                { "77777677", "33333233", "3333323333333233" },
                { "77777767", "33333323", "3333332333333323" },
                { "77777776", "33333332", "3333333233333332" },
                { "77777767", "33333323", "3333332333333323" },
                { "77777677", "33333233", "3333323333333233" },
                { "77776777", "33332333", "3333233333332333" },
                { "99989999", "55545555", "5554555555545555" }, // Updated
                { "77677777", "33233333", "3323333333233333" },
                { "76777777", "32333333", "3233333332333333" },
                { "67777777", "23333333", "2333333323333333" },
                { "MMMMMMMM", "MMMMMMMM", "MMMMMMMMMMMMMMMM" },
                { "76666666", "32222222", "7666666676666666" },
                { "67666666", "23222222", "6766666667666666" },
                { "66766666", "22322222", "6676666666766666" },
                { "88898888", "44454444", "8889888888898888" }, // Updated
                { "66667666", "22223222", "6666766666667666" },
                { "66666766", "22222322", "6666676666666766" },
                { "66666676", "22222232", "6666667666666676" },
                { "66666667", "22222223", "6666666766666667" },
                { "66666676", "22222232", "6666667666666676" },
                { "66666766", "22222322", "6666676666666766" },
                { "66667666", "22223222", "6666766666667666" },
                { "88898888", "44454444", "8889888888898888" }, // Updated
                { "66766666", "22322222", "6676666666766666" },
                { "67666666", "23222222", "6766666667666666" },
                { "76666666", "32222222", "7666666676666666" },
                { "MMMMMMMM", "MMMMMMMM", "MMMMMMMMMMMMMMMM" },
                { "67777777", "23333333", "2333333323333333" },
                { "76777777", "32333333", "3233333332333333" },
                { "77677777", "33233333", "3323333333233333" },
                { "99989999", "55545555", "5554555555545555" }, // Updated
                { "77776777", "33332333", "3333233333332333" },
                { "77777677", "33333233", "3333323333333233" },
                { "77777767", "33333323", "3333332333333323" },
                { "77777776", "33333332", "3333333233333332" },
                { "77777767", "33333323", "3333332333333323" },
                { "77777677", "33333233", "3333323333333233" },
                { "77776777", "33332333", "3333233333332333" },
                { "99989999", "55545555", "5554555555545555" }, // Updated
                { "77677777", "33233333", "3323333333233333" },
                { "76777777", "32333333", "3233333332333333" },
                { "67777777", "23333333", "2333333323333333" },
                { "MMMMMMMM", "MMMMMMMM", "MMMMMMMMMMMMMMMM" },
                { "MMMMMMMM", "MMMMMMMM", "MMMMMMMMMMMMMMMM" },
                { "76666666", "32222222", "7666666676666666" },
                { "67666666", "23222222", "6766666667666666" },
                { "88988888", "44544444", "8898888888988888" }, // Updated
                { "66676666", "22232222", "6667666666676666" },
                { "66667666", "22223222", "6666766666667666" },
                { "66666766", "22222322", "6666676666666766" },
                { "66666676", "22222232", "6666667666666676" },
                { "66666667", "22222223", "6666666766666667" },
                { "66666676", "22222232", "6666667666666676" },
                { "66666766", "22222322", "6666676666666766" },
                { "88889888", "44445444", "8888988888889888" }, // Updated
                { "66676666", "22232222", "6667666666676666" },
                { "66766666", "22322222", "6676666666766666" },
                { "67666666", "23222222", "6766666667666666" },
                { "76666666", "32222222", "7666666676666666" }
};


TEST(TestBusPatternAccess2Bit)
{
    std::cout << std::endl << "TestBusPatternAccess2Bit:" << std::endl;

    EVO_TIPattern *vpat = (EVO_TIPattern*) TR_FindSymbol ( "VPatA_Bus_2Bit", EV_TI_PATTERN);
    CHECK(vpat != NULL);
    PatternLV* generic_patlv = vpat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);
    // prevent translation because of SUT environment (phyiscal drivers are not present);
    //    generic_patlv->SetTranslationState(LV_TranslationNeeded);

    EV_HeaderId headerid;
    EVO_SignalHeader* sh = NULL;

    headerid = generic_patlv->GetSignalHeaderId(0);
    CHECK(headerid.Valid() == true);
    sh = headerid.GetHeader();
    CHECK(sh != NULL);
    int num_signals = sh->GetNumSignals();
    CHECK_EQUAL(3, num_signals);

    int status = 0;
    std::string vectorData;
    const char* expected = NULL;

    const int num_vectors = 69;
    const int skip_offset = 8;
    //
    // Check all vectors before updating vectors
    //

    for (int loc = 0; loc < num_vectors; loc++)
    {
        status = generic_patlv->GetVectorAliases(loc, vectorData);
        CHECK(status == true);
        CHECK(vectorData.empty() == false);
        expected = expected_vpatA_bus_2bit_vectors[loc];
        CHECK_EQUAL(expected, vectorData.c_str());
    }

    //
    // Check all GCells before updating vectors
    //

    for (int loc = 0; loc < num_vectors; loc++)
    {
        for (int rec_idx = 0; rec_idx < num_signals; rec_idx++)
        {
            BaseSignalHeaderRec* rec = sh->GetSignalHeaderRec(rec_idx);

            if (rec->GetType() == EV_SIGNAL_HEADER_BUS_REC)
            {
                SignalHeaderBusRec* bus_rec = static_cast<SignalHeaderBusRec*>(rec);
                EV_Pgid bus_pgid = bus_rec->GetPgid();
                int num_pins_in_bus = 0;
                int* bus_pin_list = bus_pgid.GetPinList(num_pins_in_bus);
                const char* expected_alias_str = expected_vpatA_bus_2Bit_gcell_aliases[loc][rec_idx];

                for (int bus_pin_idx = 0; bus_pin_idx < num_pins_in_bus; bus_pin_idx++)
                {
                    int pin = bus_pin_list[bus_pin_idx];
                    EVP_GCellID gcellId = static_cast<EVP_GCellID>(generic_patlv->GetGCellID(pin, loc));
                    char alias = gcellId.GetAlias(pin);
                    CHECK_EQUAL(expected_alias_str[bus_pin_idx], alias);
                }
            }
            else {
                CHECK_EQUAL(EV_SIGNAL_HEADER_BUS_REC, rec->GetType());
            }
        }
    }

    //
    //  Update some vectors
    //
    for (int loc = skip_offset; loc < num_vectors; loc += skip_offset)
    {
        vectorData = updated_vpatA_bus_2bit_vectors[loc];
        status = generic_patlv->SetVectorAliases(loc, vectorData);
        CHECK(status == true);
    }

    //
    // Check the updated vectors
    //

    for (int loc = 0; loc < num_vectors; loc++)
    {
        status = generic_patlv->GetVectorAliases(loc, vectorData);
        CHECK(status == true);
        CHECK(vectorData.empty() == false);
        expected = updated_vpatA_bus_2bit_vectors[loc];
        CHECK_EQUAL(expected, vectorData.c_str());
    }

    //
    // Check the updated GCells

    for (int loc = 0; loc < num_vectors; loc++)
    {
        for (int rec_idx = 0; rec_idx < num_signals; rec_idx++)
        {
            BaseSignalHeaderRec* rec = sh->GetSignalHeaderRec(rec_idx);

            if (rec->GetType() == EV_SIGNAL_HEADER_BUS_REC)
            {
                SignalHeaderBusRec* bus_rec = static_cast<SignalHeaderBusRec*>(rec);
                EV_Pgid bus_pgid = bus_rec->GetPgid();
                int num_pins_in_bus = 0;
                int* bus_pin_list = bus_pgid.GetPinList(num_pins_in_bus);
                const char* expected_alias_str = updated_vpatA_bus_2bit_gcell_aliases[loc][rec_idx];

                for (int bus_pin_idx = 0; bus_pin_idx < num_pins_in_bus; bus_pin_idx++)
                {
                    int pin = bus_pin_list[bus_pin_idx];
                    EVP_GCellID gcellId = static_cast<EVP_GCellID>(generic_patlv->GetGCellID(pin, loc));
                    char alias = gcellId.GetAlias(pin);
                    CHECK_EQUAL(expected_alias_str[bus_pin_idx], alias);
                }
            }
            else {
                CHECK_EQUAL(EV_SIGNAL_HEADER_BUS_REC, rec->GetType());
            }
        }
    }



    // Test SubsetPinTranslateVector API, converts ascii vector strings from on signal header
  // to another without updating the pattern workspace.

    EVO_SignalHeader* pinlist_sh = (EVO_SignalHeader*) TR_FindSymbol ("__DFSEG____VPatA_Bus_2Bit_PinList__sh", EV_SIGNAL_HEADER);
    CHECK(pinlist_sh != NULL);
    EV_HeaderId pinlist_shid = pinlist_sh->GetHeaderId();

    EVO_SignalHeader* SubPins1_sh = (EVO_SignalHeader*) TR_FindSymbol ("__DFSEG____VPatA_Bus_2Bit_SubsetAllBids__sh", EV_SIGNAL_HEADER);
    CHECK(SubPins1_sh != NULL);
    EV_HeaderId SubPins1_shid = SubPins1_sh->GetHeaderId();

    EVO_SignalHeader* SubPins2_sh = (EVO_SignalHeader*) TR_FindSymbol ("__DFSEG____VPatA_Bus_2Bit_SubsetAllIns__sh", EV_SIGNAL_HEADER);
    CHECK(SubPins2_sh != NULL);
    EV_HeaderId SubPins2_shid = SubPins2_sh->GetHeaderId();

    std::string NewVec;
    std::string OrigVec = "77677777 20101000101010101 251555155";
    std::string ExpectedVecSubPins1 = "251555155";
    std::string ExpectedVecSubPins2 = "20101000101010101";


    // translate PinList to SubPins1
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, pinlist_shid, "TS01", SubPins1_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVecSubPins1.c_str()) == 0);

    // translate PinList to SubPins2
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, pinlist_shid, "TS01", SubPins2_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVecSubPins2.c_str()) == 0);

    std::string ExpectedVec ="MMMMMMMM M0000000000000000 255155515";
    OrigVec = "255155515";

    // translate SubPins1 to PinList
    status = generic_patlv->SubsetPinTranslateVector(OrigVec, SubPins1_shid, "TS01", pinlist_shid, NewVec);
    CHECK(status == true);
    CHECK(NewVec.empty() == false);
    CHECK(strcmp(NewVec.c_str(), ExpectedVec.c_str()) == 0);


}

// ---------------------------------------------------------------------------

TEST(TestDataRatioPatternAccessMethod1)
{
    std::cout << std::endl << "TestDataRatioPatternAccessMethod1:" << std::endl;

    EVO_TIPattern *pat1_dr2211 = (EVO_TIPattern*)TR_FindSymbol("Pat1_DR2211", EV_TI_PATTERN);
    CHECK(pat1_dr2211 != NULL);
    PatternLV* generic_patlv = pat1_dr2211->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);

    bool opened_ws = false;
    WSVectorDataStorage* ws_ptr = generic_patlv->GetWSPtr(opened_ws, false);
    CHECK(opened_ws == false); // Workspace is not opened
    CHECK(ws_ptr == NULL);


    // Check CellTransitions
    std::vector<std::vector<std::vector<int> > > expected_cell_trans;
    bool status = GetExpectedCellTransitions(generic_patlv, expected_cell_trans);
    // DumpCellTransitions("ExpectedTrans Pat1_DR2211 ", expected_cell_trans);
    CHECK(status == true);
    
    std::vector<std::vector<std::vector<int> > > pat_cell_trans;
    status = GetPatObjCellTransitions(generic_patlv, pat_cell_trans);
    // DumpCellTransitions("PatObjTrans Pat1_DR2211", pat_cell_trans);
    CHECK(status == true);
    generic_patlv->RemoveCellTransitions();
    

    status = CheckPatObjCellTransitions(expected_cell_trans, pat_cell_trans);
    CHECK(status == true);
    


    // prevent translation because of SUT environment (phyiscal drivers are not present);
    //    generic_patlv->SetTranslationState(LV_TranslationNeeded);

    // Check VectorData access methods
    std::string vectorData;

    status = generic_patlv->GetVectorAliases(5, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    std::string expected;
    expected = "LHHHHHHHLHHHHHHH 0111111101111111 LHHHHHHH 01111111";  // = "LHHHHHHHLHHHHHHH0111111101111111LHHHHHHH01111111";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);

    status = generic_patlv->GetVectorAliases(21, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    expected = "HLLLLLLLHLLLLLLL 1000000010000000 HLLLLLLL 10000000"; // = "HLLLLLLLHLLLLLLL1000000010000000HLLLLLLL10000000";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);

    status = generic_patlv->GetVectorAliases(28, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    expected = "LLLLLLLHLLLLLLLH 0000000100000001 LLLLLLLH 00000001"; // = "LLLLLLLHLLLLLLLH0000000100000001LLLLLLLH00000001";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);

    status = generic_patlv->GetVectorAliases(32, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    expected = "LLLHLLLLLLLHLLLL 0001000000010000 LLLHLLLL 00010000"; // = "LLLHLLLLLLLHLLLL0001000000010000LLLHLLLL00010000";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);

    status = generic_patlv->GetVectorAliases(80, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    expected = "XXXXXXXXXXXXXXXX 0000100000001000 00001000 XXXXXXXX"; //  = "XXXXXXXXXXXXXXXX000010000000100000001000XXXXXXXX";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);

    std::string newVector = "LLLHHLHHLHLHHLHL 0001101101011010 HLHLLHLH 10100101"; //  = "LLLHHLHHLHLHHLHL0001101101011010HLHLLHLH10100101";
    status = generic_patlv->SetVectorAliases(80, newVector);
    CHECK(status == true);
    status = generic_patlv->GetVectorAliases(80, vectorData);
    CHECK(status == true);
    CHECK(strcmp(newVector.c_str(), vectorData.c_str()) == 0);

    // Check Workspace
    opened_ws = false;
    ws_ptr = generic_patlv->GetWSPtr(opened_ws, false);
    CHECK(opened_ws == false); // Since previous GetVectorAliases() would have already opened it
    CHECK(ws_ptr != NULL);

    // Check DataRatio Workspace
    WSVectorDataStorage* ws_ptr_x1 = generic_patlv->GetDataRatioWSPtr(1);
    CHECK(ws_ptr_x1 != NULL);
    CHECK(ws_ptr_x1 == ws_ptr); // X1 is the default workspace
    CHECK(ws_ptr_x1->GetDataRatio() == 1);
    CHECK(ws_ptr_x1->GetNumPins() == 32);
    CHECK(ws_ptr_x1->GetNumVectors() == 90);
    WSVectorDataStorage* ws_ptr_x2 = generic_patlv->GetDataRatioWSPtr(2);
    CHECK(ws_ptr_x2 != NULL);
    CHECK(ws_ptr_x2 != ws_ptr_x1); // X2 is different than X1 workspace
    CHECK(ws_ptr_x2->GetDataRatio() == 2);
    CHECK(ws_ptr_x2->GetNumPins() == 16);
    CHECK(ws_ptr_x2->GetNumVectors() == 90*2);
}

// ---------------------------------------------------------------------------

TEST(TestDataRatioPatternAccessMethod2)
{
    std::cout << std::endl << "TestDataRatioPatternAccessMethod2:" << std::endl;

    EVO_TIPattern *pat1_dr2288 = (EVO_TIPattern*)TR_FindSymbol("Pat1_DR2288", EV_TI_PATTERN);
    CHECK(pat1_dr2288 != NULL);
    PatternLV* generic_patlv = pat1_dr2288->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);
    // prevent translation because of SUT environment (phyiscal drivers are not present);
    //    generic_patlv->SetTranslationState(LV_TranslationNeeded);

    // Check CellTransitions
    std::vector<std::vector<std::vector<int> > > expected_cell_trans;
    bool status = GetExpectedCellTransitions(generic_patlv, expected_cell_trans);
    //    DumpCellTransitions("ExpectedTrans Pat1_DR2288", expected_cell_trans);
    CHECK(status == true);
    
    std::vector<std::vector<std::vector<int> > > pat_cell_trans;
    status = GetPatObjCellTransitions(generic_patlv, pat_cell_trans);
    // DumpCellTransitions("PatObjTrans Pat1_DR2288", pat_cell_trans);
    CHECK(status == true);
    generic_patlv->RemoveCellTransitions();
    

    status = CheckPatObjCellTransitions(expected_cell_trans, pat_cell_trans);
    CHECK(status == true);
    
    // check contains of wftidArray
    int domainId = pat1_dr2288->GetDomainId(0);
    EV_WFTidReqArray* wftreqArray = pat1_dr2288->GetGenericWFTReqArray();
    CHECK(wftreqArray != NULL);

    EV_WFTidArray merged_arrayDR2(BASE_SHARED_SHMINFO,1,0);
    int num_wftids = wftreqArray->GetWFTidArray(merged_arrayDR2, domainId, 2, pat1_dr2288);
    CHECK(num_wftids == 3);
    EV_WFTid wftid = merged_arrayDR2[0];
    int dataRatio = wftid.GetDataRatio();
    CHECK(dataRatio == 2);
    
    EV_WFTidArray merged_arrayDR8(BASE_SHARED_SHMINFO,1,0);
    num_wftids = wftreqArray->GetWFTidArray(merged_arrayDR8, domainId, 8, pat1_dr2288);
    CHECK(num_wftids == 3);
    EV_WFTid wftid2 = merged_arrayDR8[0];
    dataRatio = wftid2.GetDataRatio();
    CHECK(dataRatio == 8);


    EV_WFTidArray merged_arrayAll(BASE_SHARED_SHMINFO,1,0);
    num_wftids = wftreqArray->GetWFTidArray(merged_arrayAll, domainId, 0, pat1_dr2288);
    CHECK_EQUAL(num_wftids, 6);
    EV_WFTid wftid3 = merged_arrayAll[0];
    dataRatio = wftid3.GetDataRatio();
    CHECK(dataRatio == 2);
    EV_WFTid wftid4 = merged_arrayAll[1];
    dataRatio = wftid4.GetDataRatio();
    CHECK(dataRatio == 8);


    // Check VectorData access methods
    std::string vectorData;

    status = generic_patlv->GetVectorAliases(5, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    std::string expected;
    expected = "LHHHHHHHLHHHHHHH 0111111101111111 LHHHHHHH HLHHHHHH HHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL 01111111 10111111 11011111 11101111 11110111 11111011 11111101 11111110"; //  = "LHHHHHHHLHHHHHHH0111111101111111LHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHL0111111110111111110111111110111111110111111110111111110111111110";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);

    status = generic_patlv->GetVectorAliases(22, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    expected = "LHLL 00000001 00000010"; 
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);
    EV_HeaderId shid = generic_patlv->GetHeaderId(22);
    const char* subsetPinsName = shid.GetHeader()->GetUserName();
    CHECK(strcmp(subsetPinsName, "SubPins1") == 0);

    // verify the default vector data was compiled correctly, Pins P006 and P007 contains DataRatio 2 pins with different
    // aliases on the first and second element of the DataRatio, verify these pins have the correct data.
    std::string NewVec;
    EV_HeaderId defShid = generic_patlv->GetDefaultHeaderId();
    
    status = generic_patlv->SubsetPinTranslateVector(vectorData, shid, "TS02_DR2288", defShid, NewVec);
    CHECK(status == true);
    expected = "XXLHLLXXXXXXHLLH XXXXXXXXXXXX1001 XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX 00000001 00000010";
    CHECK(strcmp(NewVec.c_str(), expected.c_str()) == 0);

    status = generic_patlv->GetVectorAliases(32, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    expected = "LLLHLLLLLLLHLLLL 0001000000010000 LLLHLLLL LLHLLLLL LHLLLLLL HLLLLLLL XXXXXXXX 01111111 10111111 11011111 00010000 00100000 01000000 10000000 XXXXXXXX LHHHHHHH HLHHHHHH HHLHHHHH"; // = "LLLHLLLLLLLHLLLL0001000000010000LLLHLLLLLLHLLLLLLHLLLLLLHLLLLLLLXXXXXXXX01111111101111111101111100010000001000000100000010000000XXXXXXXXLHHHHHHHHLHHHHHHHHLHHHHH";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);

    status = generic_patlv->GetVectorAliases(80, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    expected = "XXXXXXXXXXXXXXXX 0000100000001000 00001000 00010000 00100000 01000000 10000000 XXXXXXXX HHHHHHHH LLLLLLLL XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX 11111111 00000000"; //  = "XXXXXXXXXXXXXXXX00001000000010000000100000010000001000000100000010000000XXXXXXXXHHHHHHHHLLLLLLLLXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX1111111100000000";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);

    std::string newVector = "HHLLHLHLLLLHLHHH 1100101000010111 HHHHHHHH LLLLLLLL HHLLHHLL HLHLHLHL LLLLHHHH HHHHLLLL LHLHLLHH LLLLHHHH 11111111 00000000 11001100 10101010 00001111 11110000 01010011 00001111"; //  = "HHLLHLHLLLLHLHHH1100101000010111HHHHHHHHLLLLLLLLHHLLHHLLHLHLHLHLLLLLHHHHHHHHLLLLLHLHLLHHLLLLHHHH1111111100000000110011001010101000001111111100000101001100001111";
    status = generic_patlv->SetVectorAliases(80, newVector);
    CHECK(status == true);
    status = generic_patlv->GetVectorAliases(80, vectorData);
    CHECK(status == true);
    CHECK(strcmp(newVector.c_str(), vectorData.c_str()) == 0);

    // Check Workspace
    bool opened_ws = false;
    WSVectorDataStorage* ws_ptr = generic_patlv->GetWSPtr(opened_ws, false);
    CHECK(opened_ws == false); // Since previous GetVectorAliases() would have already opened it
    CHECK(ws_ptr != NULL);

    // Check DataRatio Workspace
    WSVectorDataStorage* ws_ptr_x1 = generic_patlv->GetDataRatioWSPtr(1);
    CHECK(ws_ptr_x1 != NULL);
    CHECK(ws_ptr_x1 == ws_ptr); // X1 is the default workspace
    CHECK(ws_ptr_x1->GetDataRatio() == 1);
    CHECK(ws_ptr_x1->GetNumPins() == 0);
    CHECK(ws_ptr_x1->GetNumVectors() == 90);
    WSVectorDataStorage* ws_ptr_x2 = generic_patlv->GetDataRatioWSPtr(2);
    CHECK(ws_ptr_x2 != NULL);
    CHECK(ws_ptr_x2 != ws_ptr_x1); // X2 is different than X1 workspace
    CHECK(ws_ptr_x2->GetDataRatio() == 2);
    CHECK(ws_ptr_x2->GetNumPins() == 16);
    CHECK(ws_ptr_x2->GetNumVectors() == 90*2);
    WSVectorDataStorage* ws_ptr_x8 = generic_patlv->GetDataRatioWSPtr(8);
    CHECK(ws_ptr_x8 != NULL);
    CHECK(ws_ptr_x8 != ws_ptr_x1); // X8 is different than X1 workspace
    CHECK(ws_ptr_x8 != ws_ptr_x2); // X8 is different than X2 workspace
    CHECK(ws_ptr_x8->GetDataRatio() == 8);
    CHECK(ws_ptr_x8->GetNumPins() == 32);
    CHECK(ws_ptr_x8->GetNumVectors() == 90*8);

    // Check the GetDataForPin method with a DR8 pattern


    // Test ForceRadixTo1 methods and GetDataForPin methods used by PatternDebug tool
    EV_HeaderId headerid;
    EVO_SignalHeader* sh = NULL;

    headerid = generic_patlv->GetSignalHeaderId(0);
    CHECK(headerid.Valid() == true);
    sh = headerid.GetHeader();
    CHECK(sh != NULL);
    

    //    expected = "LHHHHHHHLHHHHHHH 0111111101111111 LHHHHHHH HLHHHHHH HHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL 01111111 10111111 11011111 11101111 11110111 11111011 11111101 11111110"; //  = "LHHHHHHHLHHHHHHH0111111101111111LHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHL0111111110111111110111111110111111110111111110111111110111111110";
    expected = "LHHHHHHHLHHHHHHH0111111101111111LHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHL0111111110111111110111111110111111110111111110111111110111111110"; 
    int maxVector = sh->GetMaxVectorSize();
    string src_vec (maxVector, '\0');
    char* src_wave = NULL;
    status = generic_patlv->GetVectorData(5, const_cast<char*>(src_vec.c_str()), maxVector,
				      (const char**)&src_wave, headerid, NULL, FALSE, FALSE, true);
    CHECK(status == 0);
    CHECK(strcmp(src_vec.c_str(), expected.c_str())==0);
    vectorData = src_vec;

    // find the location to modify the P029 
    EV_Pgid pinPgid = EV_Pgid::NameToPin("P029");
    int pin = (int)pinPgid;
    int data_index = -1;
    const char* pinAlias = generic_patlv->GetDataForPin (pin,  vectorData.c_str(), data_index,  headerid, 3);
    CHECK(pinAlias[0] == 'H');
    CHECK(data_index = 51);

    // modify the pin data for the target pin.
    vectorData[51] = 'L';
    status = generic_patlv->SetVectorAliases(5, vectorData);
    CHECK(status == true);

    // verify the change was done 
    expected = "LHHHHHHHLHHHHHHH0111111101111111LHHHHHHHHLHHHHHHHHLLHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHL0111111110111111110111111110111111110111111110111111110111111110"; 
    status = generic_patlv->GetVectorData(5, const_cast<char*>(src_vec.c_str()), maxVector,
				      (const char**)&src_wave, headerid, NULL, FALSE, FALSE, true);
    CHECK(status == 0);
    CHECK(strcmp(src_vec.c_str(), expected.c_str())==0);

    // Read the changed vector back with separators.
    status = generic_patlv->GetVectorAliases(5, vectorData);
    CHECK(status == true);

    expected = "LHHHHHHHLHHHHHHH 0111111101111111 LHHHHHHH HLHHHHHH HHLLHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL 01111111 10111111 11011111 11101111 11110111 11111011 11111101 11111110"; //  = "LHHHHHHHLHHHHHHH0111111101111111LHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHLHHHHHHHHL0111111110111111110111111110111111110111111110111111110111111110";
    CHECK(strcmp(vectorData.c_str(), expected.c_str())==0);


}

TEST(TestMPDataRatioBus)
{
    std::cout << std::endl << "TestMPDataRatioBus:" << std::endl;

    EVO_TIPattern *pat0 = (EVO_TIPattern*)TR_FindSymbol("Pat0", EV_TI_PATTERN);
    CHECK(pat0 != NULL);
    PatternLV* generic_patlv = pat0->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);
    // prevent translation because of SUT environment (phyiscal drivers are not present);
    //    generic_patlv->SetTranslationState(LV_TranslationNeeded);



    // Check VectorData access methods
    std::string vectorData;

    int status = generic_patlv->GetVectorAliases(1, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    std::string expected;
    expected = "000000010000000100000001000000010000000100000001000000010000000100000001 01010101 LLLLLLLHLLLLLLLHLLLLLLLHLLLLLLLHLLLLLLLHLLLLLLLHLLLLLLLHLLLLLLLHLLLLLLLH LHLHLHLH 000000010000000100000001000000010000000100000001100000010100000100100001 01010101 LLLLLLLHLLLLLLLHLLLLLLLHLLLLLLLHLLLLLLLHLLLLLLLHHLLLLLLHLHLLLLLHLLHLLLLH LHLHLHLH 000000000000000000000000000000000000000000000000 LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL 000100010000100100000101 01010101 LLLHLLLHLLLLHLLHLLLLLHLH LHLHLHLH 01010101 LHLHLHLH"; 
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);

    status = generic_patlv->GetVectorAliases(7, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    expected = "000000000000000000000001000000100000010000001000000100000010000001000000 01010101 XLLLLLLLXLLLLLLLXLLLLLLHXLLLLLHLXLLLLHLLXLLLHLLLXLLHLLLLXLHLLLLLXHLLLLLL XHLHLHLH 000000000000000000000000000000000000000000000000000000000000000000000000 01010101 XLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLL XHLHLHLH 000000000000000000000000000000000000000000000000 XLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLL 000000000000000000000000 01010101 XLLLLLLLXLLLLLLLXLLLLLLL XHLHLHLH 01010101 XHLHLHLH";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);

    status = generic_patlv->GetVectorAliases(10, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    expected = "000000000000000000000000000000000000000000000000000000000000000000000000 01010101 LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL LHLHLHLH 000000000000000000000000000000000000000000000000000000000000000000000000 01010101 LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL LHLHLHLH 000000000000000000000000000000000000000000000000 LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL 000000000000000000000000 01010101 LLLLLLLLLLLLLLLLLLLLLLLL LHLHLHLH 01010101 LHLHLHLH";
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);

    std::string newVector = "000000000000000000000000100000000100000000100000000100000000000000000000 01010101 LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL LHLHLHLH 000000000000000000000000000000000000000000000000000000000000000000000000 01010101 LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL LHLHLHLH 000000000000000000000000000000000000000000000000 LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL 000000000000000000000000 01010101 LLLLLLLLLLLLLLLLLLLLLLLL LHLHLHLH 01010101 LHLHLHLH";
    status = generic_patlv->SetVectorAliases(10, newVector);
    CHECK(status == true);
    status = generic_patlv->GetVectorAliases(10, vectorData);
    CHECK(status == true);
    CHECK(strcmp(newVector.c_str(), vectorData.c_str()) == 0);

    // Check the GetDataForPin method with a DR8 bus pattern 

    EV_HeaderId headerid;
    EVO_SignalHeader* sh = NULL;

    headerid = generic_patlv->GetSignalHeaderId(0);
    CHECK(headerid.Valid() == true);
    sh = headerid.GetHeader();
    CHECK(sh != NULL);
    

    expected = "00000000000000000000000100000010000001000000100000010000001000000100000001010101XLLLLLLLXLLLLLLLXLLLLLLHXLLLLLHLXLLLLHLLXLLLHLLLXLLHLLLLXLHLLLLLXHLLLLLLXHLHLHLH00000000000000000000000000000000000000000000000000000000000000000000000001010101XLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXHLHLHLH000000000000000000000000000000000000000000000000XLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLL00000000000000000000000001010101XLLLLLLLXLLLLLLLXLLLLLLLXHLHLHLH01010101XHLHLHLH";
    int maxVector = sh->GetMaxVectorSize();
    string src_vec (maxVector, '\0');
    char* src_wave = NULL;
    status = generic_patlv->GetVectorData(7, const_cast<char*>(src_vec.c_str()), maxVector,
				      (const char**)&src_wave, headerid, NULL, FALSE, FALSE, true);
    CHECK(status == 0);
    CHECK(strcmp(src_vec.c_str(), expected.c_str())==0);
    vectorData = src_vec;

    // find the location to modify the P2D5
    EV_Pgid pinPgid = EV_Pgid::NameToPin("P2D5");
    int pin = (int)pinPgid;
    int data_index = -1;
    const char* pinAlias = generic_patlv->GetDataForPin (pin,  vectorData.c_str(), data_index,  headerid, 5);
    CHECK(pinAlias != NULL);
    CHECK(data_index = 205);

    // modify the pin data for the target pin.
    vectorData[205] = '1';
    status = generic_patlv->SetVectorAliases(7, vectorData);
    CHECK(status == true);

    // verify the change was done 
    expected = "00000000000000000000000100000010000001000000100000010000001000000100000001010101XLLLLLLLXLLLLLLLXLLLLLLHXLLLLLHLXLLLLHLLXLLLHLLLXLLHLLLLXLHLLLLLXHLLLLLLXHLHLHLH00000000000000000000000000000000000000000000010000000000000000000000000001010101XLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXHLHLHLH000000000000000000000000000000000000000000000000XLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLL00000000000000000000000001010101XLLLLLLLXLLLLLLLXLLLLLLLXHLHLHLH01010101XHLHLHLH";
    status = generic_patlv->GetVectorData(7, const_cast<char*>(src_vec.c_str()), maxVector,
				      (const char**)&src_wave, headerid, NULL, FALSE, FALSE, true);
    CHECK(status == 0);
    CHECK(strcmp(src_vec.c_str(), expected.c_str())==0);

    // Read the changed vector back with separators.
    status = generic_patlv->GetVectorAliases(7, vectorData);
    CHECK(status == true);

    //            P0D0     P0D1     P0D2     P0D3     P0D4     P0D5     P0D6     P0D7     P0D8              P1D0     P1D1     P1D2     P1D3     P1D4     P1D5     P1D6     P1D7     P1D8              P2D0     P2D1     P2D2     P2D3     P2D4     P2D5     P2D6     P2D7     P2D8 
    expected = "000000000000000000000001000000100000010000001000000100000010000001000000 01010101 XLLLLLLLXLLLLLLLXLLLLLLHXLLLLLHLXLLLLHLLXLLLHLLLXLLHLLLLXLHLLLLLXHLLLLLL XHLHLHLH 000000000000000000000000000000000000000000000100000000000000000000000000 01010101 XLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLL XHLHLHLH 000000000000000000000000000000000000000000000000 XLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLLXLLLLLLL 000000000000000000000000 01010101 XLLLLLLLXLLLLLLLXLLLLLLL XHLHLHLH 01010101 XHLHLHLH";
    CHECK(strcmp(vectorData.c_str(), expected.c_str())==0);

}


// ---------------------------------------------------------------------------

struct domainData_t {
    const char* domainName;
    int   domainRatio;
};

struct domainGroup_t {
    const char* domainGroupName;
    int periodRatio;
    int numDomains;
    domainData_t domainDefs[4];
};

domainGroup_t domainGroups[] = {
    {"Tight_Grp1", 5, 4, { {"D_50M", 8}, {"D_80M",  5}, {"D_100M", 4},  {"D_200M", 2}} },
    {"Tight_Grp2", 1, 1, { {"D_30M", 1}}}
};



struct commentData_t {
    int num_comments;
    EV_VectorCommentType comment_type;
    const char*  comment;
};

struct labelData_t {
    const char* label;
    bool  global;
    int offset[5];
    int count[5];
};

struct vectorData_t {
    labelData_t  labels;
    commentData_t comments;
    int num_signals;
    const char* vec_data;
    const char* wftref;
    const char* microinst;
    const char* dsp_inst;
    const char* sync_inst;
};

struct domainTestData_t {
    int domain_group_index;
    int domain_index;
    int vec_offset;
    vectorData_t expected_data;
    vectorData_t new_data;
};

domainTestData_t multiDomainTest[] = {

  //    { 0, 0, {"LabelA", {1, EV_COMMENT_AT_VECTOR, "D_50M frame 1"}, 4, "XXXX", "TS01", NULL, NULL, NULL},  {NULL, {0, EV_COMMENT_AT_VECTOR, NULL}, 0, NULL, NULL, NULL, NULL, NULL}}

    {0, 0, 0,  { {"LabelA", false, {0, -1, -1, -1, -1}, {1, -1, -1, -1, -1}},  {1, EV_COMMENT_AT_VECTOR, "D_50M frame 1"},   4, "XXXX", "TS01", NULL, NULL, NULL}  },
    {0, 0, 1,  { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {0, EV_COMMENT_AT_VECTOR, NULL},              4, "HHHH", "TS01", NULL, NULL, NULL}  },
    {0, 0, 2,  { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {0, EV_COMMENT_AT_VECTOR, NULL},              4, "LLLL", "TS01", "RPT 3", NULL, NULL}},
    {0, 0, 3,  { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {1, EV_COMMENT_AT_VECTOR, "D_50M frame 2"},   4, "LHHH", "TS01", NULL, NULL, NULL}  },
    {0, 0, 4,  { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {1, EV_COMMENT_AT_VECTOR, NULL},              4, "HLHH", "TS01", NULL, NULL, NULL}  },
    {0, 0, 5,  { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {1, EV_COMMENT_AT_VECTOR, NULL},              4, "HHLH", "TS01", NULL, NULL, NULL}  },
    {0, 0, 6,  { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {1, EV_COMMENT_AT_VECTOR, NULL},              4, "HHHL", "TS01", NULL, NULL, NULL}  },
    {0, 0, 7,  { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {1, EV_COMMENT_AT_VECTOR, NULL},              4, "HHHH", "TS01", NULL, NULL, NULL}  },
    {0, 0, 8,  { {"LabelA2", false, {8, -1, -1, -1, -1}, {15, -1, -1, -1, -1}}, {1, EV_COMMENT_AT_VECTOR, "D_50M frame 3"},   4, "HHHH", "TS02", "RPT 5", NULL, NULL}},
    {0, 0, 9,  { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {1, EV_COMMENT_AT_VECTOR, "D_50M frame 4"},   4, "HHHH", "TS02", NULL, NULL, NULL}  },
    {0, 0, 10, { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},     {1, EV_COMMENT_AT_VECTOR, NULL},              4, "HHHL", "TS02", NULL, NULL, NULL}  },
    {0, 0, 11, { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},     {1, EV_COMMENT_AT_VECTOR, NULL},              4, "HHLH", "TS02", NULL, NULL, NULL}  },
    {0, 0, 12, { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},     {1, EV_COMMENT_AT_VECTOR, NULL},              4, "HLHH", "TS02", NULL, NULL, NULL}  },
    {0, 0, 13, { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},     {1, EV_COMMENT_AT_VECTOR, NULL},              4, "LHHH", "TS02", NULL, NULL, NULL}  },
    {0, 0, 14, { {"GlobalL1", true, {14, 31, 26, 80, -1}, {21, 33, 41, 81, -1}},  {1, EV_COMMENT_AT_VECTOR, "D_50M frame 5"},   4, "XXXX", "TS01", NULL, NULL, NULL}  },
    {0, 0, 19, { {"labelG", false, {19, 15, 6, -1, -1}, {26, 17, 21, -1, -1}},  {1, EV_COMMENT_AT_VECTOR, "D_50M frame 6"},   4, "LLLL", "TS03", NULL, NULL, NULL}  },
    {0, 0, 24, { {"GlobalL2", true, {24, 47, 46, 120, -1}, {31, 49, 61, 121, -1}},  {1, EV_COMMENT_AT_VECTOR, "D_50M frame 7"},   4, "LLLL", "TS01", NULL, NULL, NULL}  },
    {0, 0, 28, { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},     {1, EV_COMMENT_AT_VECTOR, NULL},              4, "HLLL", "TS01", NULL, NULL, NULL}  },
    {0, 1, 0,  { {"labelB", false, {-1, 0, -1, -1, -1}, {-1, 1, -1, -1, -1}},  {1, EV_COMMENT_AT_VECTOR, "D_80M frame 1"},  12, "XXXXXXXX XXXX", "TS01", NULL, NULL, NULL}  },
    {0, 1, 1,  { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {1, EV_COMMENT_AT_VECTOR, NULL},             12, "10000000 LLLL", "TS01", "RPT 2", NULL, NULL}  },
    {0, 1, 2,  { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {1, EV_COMMENT_AT_VECTOR, NULL},             12, "00100000 LLLL", "TS01", NULL, NULL, NULL}  },
    {0, 1, 3,  { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {1, EV_COMMENT_AT_VECTOR, NULL},             12, "00010000 LLLL", "TS01", NULL, NULL, NULL}  },
    {0, 1, 4,  { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {1, EV_COMMENT_AT_VECTOR, NULL},             12, "00001000 HLLL", "TS01", NULL, NULL, NULL}  },
    {0, 1, 5,  { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {1, EV_COMMENT_AT_VECTOR, NULL},             12, "00000100 LHLL", "TS01", NULL, NULL, NULL}  },
    {0, 1, 6,  { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {1, EV_COMMENT_AT_VECTOR, NULL},             12, "00000010 LLHL", "TS01", NULL, NULL, NULL}  },
    {0, 1, 7,  { {"labelB2", false, {-1, 7, -1, -1, -1}, {-1, 9, -1, -1, -1}}, {1, EV_COMMENT_AT_VECTOR, "D_80M frame 2"},  12, "00000001 LLLH", "TS01", NULL, NULL, NULL}  },
    {0, 1, 8,  { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {1, EV_COMMENT_AT_VECTOR, NULL},             12, "00000010 LLHL", "TS01", NULL, NULL, NULL}  },
    {0, 1, 15, { {"labelG", false, {19, 15, 6, -1, -1}, {26, 17, 21, -1, -1}}, {1, EV_COMMENT_AT_VECTOR, "D_80M frame 3"},  12, "01111111 HHHH", "TS02", NULL, NULL, NULL}  },
    {0, 1, 16, { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},     {1, EV_COMMENT_AT_VECTOR, NULL},             12, "10111111 HHHH", "TS02", NULL, NULL, NULL}  },
    {0, 1, 31, { {"GlobalL1", true, {14, 31, 26, 80, -1}, {21, 33, 41, 81, -1}}, {1, EV_COMMENT_AT_VECTOR, "D_80M frame 5"},  12, "00000000 LLLL", "TS01", NULL, NULL, NULL}  },
    {0, 1, 47, { {"GlobalL2", true, {24, 47, 46, 120, -1}, {31, 49, 61, 121, -1}}, {1, EV_COMMENT_AT_VECTOR, "D_80M frame 7"},  12, "10111111 HHHH", "TS01", NULL, NULL, NULL}  },
    {0, 2, 0,  { {"LabelC", false, {-1, -1, 0, -1, -1}, {-1, -1, 1, -1, -1}},  {1, EV_COMMENT_AT_VECTOR, "D_100M frame 1"},  6, "LLLLLL", "TS01", NULL, NULL, NULL}  },
    {0, 2, 4,  { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {1, EV_COMMENT_AT_VECTOR, NULL},              6, "LLLHLL", "TS01", NULL, NULL, NULL}  },
    {0, 2, 5,  { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {1, EV_COMMENT_AT_VECTOR, "end frame 1, start D_100M frame 2 @ count 5" },  6, "LLHLLL", "TS01", "RPT 15", NULL, NULL}  },
    {0, 2, 6,  { {"labelG", false, {19, 15, 6, -1, -1}, {26, 17, 21, -1, -1}},  {1, EV_COMMENT_AT_VECTOR, "D_100M frame 3"},  6, "111011", "TS02", NULL, NULL, NULL}  },
    {0, 2, 14, { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},     {1, EV_COMMENT_AT_VECTOR, NULL},              6, "000100", "TS02", NULL, NULL, NULL}  },
    {0, 2, 16, { {"LabelC2", false, {-1, -1, 16, -1, -1}, {-1, -1, 31, -1, -1}},  {1, EV_COMMENT_AT_VECTOR, "D_100M frame 4"}, 6, "000001", "TS02", NULL, NULL, NULL}  },
    {0, 2, 23, { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {1, EV_COMMENT_AT_VECTOR, NULL},              6, "001000", "TS02", NULL, NULL, NULL}  },
    {0, 2, 26, { {"GlobalL1", true, {14, 31, 26, 80, -1}, {21, 33, 41, 81, -1}},  {1, EV_COMMENT_AT_VECTOR, "D_100M frame 5"}, 6, "XXXXXX", "TS01", NULL, NULL, NULL}  },
    {0, 2, 36, { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {1, EV_COMMENT_AT_VECTOR, "D_100M frame 6"},  6, "111011", "TS03", NULL, NULL, NULL}  },
    {0, 2, 46, { {"GlobalL2", true, {24, 47, 46, 120, -1}, {31, 49, 61, 121, -1}},  {1, EV_COMMENT_AT_VECTOR, "D_100M frame 7"}, 6, "000001", "TS01", NULL, NULL, NULL}  },
    {0, 2, 55, { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {1, EV_COMMENT_AT_VECTOR, NULL},              6, "100000", "TS01", NULL, NULL, NULL}  },
    {0, 3, 0,  { {"LabelD", false, {-1, -1, -1, 0, -1}, {-1, -1, -1, 1, -1}},  {1, EV_COMMENT_AT_VECTOR, "D_200M frame 1"},   8, "XXXXXXXX", "TS01", NULL, NULL, NULL}  },
    {0, 3, 5,  { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {1, EV_COMMENT_AT_VECTOR, NULL},                8, "01111111", "TS01", NULL, NULL, NULL}  },
    {0, 3, 9,  { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {1, EV_COMMENT_AT_VECTOR, NULL},               8, "11110111", "TS01", NULL, NULL, NULL}  },
    {0, 3, 20, { {"LabelD2", false, {-1, -1, -1, 20, -1}, {-1, -1, -1, 21, -1}},{1, EV_COMMENT_AT_VECTOR, "D_200M frame 2"},   8, "XXXXXXXX", "TS01", NULL, NULL, NULL}  },
    {0, 3, 39, { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {1, EV_COMMENT_AT_VECTOR, NULL},              8, "HHLHHHHH", "TS01", NULL, NULL, NULL}  },
    {0, 3, 59, { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {1, EV_COMMENT_AT_VECTOR, NULL},              8, "LLLLLHLL", "TS02", NULL, NULL, NULL}  },
    {0, 3, 60, { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      {1, EV_COMMENT_AT_VECTOR, "D_200M frame 4"},  8, "LLLLLLHL", "TS02", NULL, NULL, NULL}  },
    {0, 3, 80, { {"GlobalL1", true, {14, 31, 26, 80, -1}, {21, 33, 41, 81, -1}},{1, EV_COMMENT_AT_VECTOR, "D_200M frame 5"},   8, "XXXXXXXX", "TS01", NULL, NULL, NULL}  },
    {0, 3, 120,{ {"GlobalL2", true, {24, 47, 46, 120, -1}, {31, 49, 61, 121, -1}},{1, EV_COMMENT_AT_VECTOR, "D_200M frame 7"},  8, "HHHHHHLH", "TS01", NULL, NULL, NULL}  },
    {1, 4, 0,  { {"LabelE", true, {-1, -1, -1, -1, 0}, {-1, -1, -1, -1, 1}},   {1, EV_COMMENT_AT_VECTOR, "frame 1"},   2, "XX", "WTS01", NULL, NULL, NULL}  },
    {1, 4, 1,  { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},       {1, EV_COMMENT_AT_VECTOR, "frame 2"},   2, "HH", "TS021", NULL, NULL, NULL}  },
    {1, 4, 2,  { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},       {1, EV_COMMENT_AT_VECTOR, "frame 3"},   2, "LL", "WTS01", NULL, NULL, NULL}  },
    {1, 4, 3,  { {NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},       {1, EV_COMMENT_AT_VECTOR, "frame 4"},   2, "XX", "WTS01", NULL, NULL, NULL}  },
};  




TEST(TestMTDAccessMethod)
{

    std::cout << std::endl << "TestMTDAccessMethod:" << std::endl;
 
    EVO_TIPattern *vpat = (EVO_TIPattern*) TR_FindSymbol ( "VPatA_MTD", EV_TI_PATTERN);
    CHECK(vpat != NULL);

    int num_domains = vpat->GetNumDomains();
    CHECK(num_domains = 5);

    int num_domain_groups = vpat->GetNumDomainGroups();
    CHECK(num_domain_groups = 2);
    for (int domain_group_index = 0; domain_group_index < num_domain_groups; domain_group_index++) {
	const char* domain_group_name = vpat->GetDomainGroupName(domain_group_index);
	CHECK(domain_group_name != NULL);
	CHECK(strcmp(domain_group_name, domainGroups[domain_group_index].domainGroupName) == 0);
	
	int period_ratio = vpat->GetPeriodRatio(domain_group_index);
	CHECK(period_ratio == domainGroups[domain_group_index].periodRatio);
	int num_group_domains = vpat->GetNumDomainGroupDomains(domain_group_index);
	CHECK(num_group_domains == domainGroups[domain_group_index].numDomains);
	for (int domain_index = 0; domain_index < num_group_domains; domain_index++) {
	    int domain_ratio = vpat->GetDomainGroupDomainRatio(domain_group_index, domain_index);
	    CHECK(domain_ratio == domainGroups[domain_group_index].domainDefs[domain_index].domainRatio);
	    const char* domain_name = vpat->GetDomainGroupDomainName(domain_group_index, domain_index);
	    CHECK(domain_name != NULL);
	    CHECK(strcmp(domain_name, domainGroups[domain_group_index].domainDefs[domain_index].domainName) == 0);
	}
    }

    const char* glabel_name = NULL;
    int num_global_labels = vpat->GetNumGlobalLabels();
    CHECK(num_global_labels == 2);
    glabel_name = vpat->GetGlobalLabelName(0);
    CHECK(glabel_name != NULL);
    CHECK(strcmp(glabel_name, "GlobalL1") == 0);

    glabel_name = vpat->GetGlobalLabelName(1);
    CHECK(glabel_name != NULL);
    CHECK(strcmp(glabel_name, "GlobalL2") == 0);

    // Check Is GlobalLabelMethod
    bool global_label = false;
    global_label = vpat->IsGlobalLabel(NULL);
    CHECK(global_label == false);

    global_label = vpat->IsGlobalLabel("");
    CHECK(global_label == false);

    global_label = vpat->IsGlobalLabel("LabelA", 0);
    CHECK(global_label == false);

    global_label = vpat->IsGlobalLabel("VPatA_MTD.LabelA");
    CHECK(global_label == false);

    global_label = vpat->IsGlobalLabel("VPatA_MTD.GlobalL1");
    CHECK(global_label == true);

    global_label = vpat->IsGlobalLabel("VPatA_MTD.GlobalL1", 1);
    CHECK(global_label == false);

    global_label = vpat->IsGlobalLabel("GlobalL1");
    CHECK(global_label == true);

    global_label = vpat->IsGlobalLabel("GlobalL1", "Tight_Grp1");
    CHECK(global_label == true);

    global_label = vpat->IsGlobalLabel("VPatA_MTD.GlobalL2");
    CHECK(global_label == true);

    global_label = vpat->IsGlobalLabel("GlobalL2");
    CHECK(global_label == true);

    global_label = vpat->IsGlobalLabel("labelG");
    CHECK(global_label == false);

    global_label = vpat->IsGlobalLabel("LabelE", 0);
    CHECK(global_label == false);

    global_label = vpat->IsGlobalLabel("LabelE", "Tight_Grp1");
    CHECK(global_label == false);


    global_label = vpat->IsGlobalLabel("LabelE", 1);
    CHECK(global_label == true);

    global_label = vpat->IsGlobalLabel("LabelE", "Tight_Grp2");
    CHECK(global_label == true);


 for(int test_rec_index = 0; test_rec_index < EV_DIM(multiDomainTest); test_rec_index++) {
     PatternLV* generic_patlv = vpat->GetGenericPatternLVI(multiDomainTest[test_rec_index].domain_index);
     CHECK(generic_patlv != NULL);

     const char* expected_label = multiDomainTest[test_rec_index].expected_data.labels.label;
     global_label = vpat->IsGlobalLabel(expected_label, multiDomainTest[test_rec_index].domain_group_index);
     CHECK(global_label == multiDomainTest[test_rec_index].expected_data.labels.global);
     std::string label_name;
     bool status = generic_patlv->GetLabel(multiDomainTest[test_rec_index].vec_offset, label_name);
     CHECK(status == true);
     if (expected_label == NULL) {
	 CHECK(label_name.empty() == true);
     }
     else {
	 CHECK(label_name.empty() == false);
	 CHECK(strcmp(label_name.c_str(), expected_label) == 0);

	 // check the location for this label in all the domains
	 const char* patname = generic_patlv->GetName();
	 label_name.insert(0, std::string("."));
	 label_name.insert(0, std::string(patname));
	 
	 // create a Expresison and get the labelid for the expression, then create a
	 // UTLPatLabelSupport object and ask for the label location
	 Expr label_expr(label_name.c_str());
	 EV_Plid label_plid = label_expr.GetPlid();
	 CHECK(label_plid.Valid());
	 
	 UTLPatLabelSupport patLabel((int)label_plid);
	 CHECK(patLabel.Valid());

	 for (int dindex = 0; dindex < num_domains; dindex++) {
	     int domain_id = vpat->GetDomainId(dindex);
	     UTLDigitalSlice slice(domain_id, 1);
	     int label_loc = patLabel.GetStartVector(slice);
	     CHECK(label_loc == multiDomainTest[test_rec_index].expected_data.labels.offset[dindex]);
	     int end_count = patLabel.GetEndCount(slice);
	     if (multiDomainTest[test_rec_index].expected_data.labels.count[dindex] > 0) {
		 CHECK(end_count == (multiDomainTest[test_rec_index].expected_data.labels.count[dindex]+1));
		 //		 printf("testing count for label %s, end_count = %d, expected %d\n", label_name.c_str(), end_count,  (multiDomainTest[test_rec_index].expected_data.labels.count[dindex]+1));
	     }
	 }
     }

     // Check SignalHeader access method
     EV_HeaderId headerid;
     EVO_SignalHeader* sh = NULL;
     CHECK(headerid.Valid() == false);
     
     headerid = generic_patlv->GetSignalHeaderId(multiDomainTest[test_rec_index].vec_offset);
     CHECK(headerid.Valid() == true);
     sh = headerid.GetHeader();
     CHECK(sh != NULL);
     CHECK(sh->GetNumSignals() == multiDomainTest[test_rec_index].expected_data.num_signals);
     
    // test VectorData access methods
    std::string vectorData;

    status = generic_patlv->GetVectorAliases(multiDomainTest[test_rec_index].vec_offset, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    std::string expected(multiDomainTest[test_rec_index].expected_data.vec_data);
    CHECK(strcmp(vectorData.c_str(), expected.c_str()) == 0);

    //  Check WFTRef access method
    std::string wftrefname;

    status = generic_patlv->GetWFRef(multiDomainTest[test_rec_index].vec_offset, wftrefname);
    CHECK(status == true);
    CHECK(wftrefname.empty() == false);
    expected = multiDomainTest[test_rec_index].expected_data.wftref;
    CHECK(strcmp(wftrefname.c_str(), expected.c_str()) == 0);

    std::string microinst;
    status = generic_patlv->GetMicroInstruction(multiDomainTest[test_rec_index].vec_offset, microinst);
    CHECK(status == true);
    if ( multiDomainTest[test_rec_index].expected_data.microinst == NULL) {
	CHECK(microinst.empty() == true);
    }
    else {
	CHECK(microinst.empty() == false);
	expected =  multiDomainTest[test_rec_index].expected_data.microinst;
	CHECK(strcmp(microinst.c_str(), expected.c_str()) ==0);
    }

    // test DSPRef access methods
    std::string dspRefs;
    status = generic_patlv->GetPinReferences(multiDomainTest[test_rec_index].vec_offset, dspRefs);
    CHECK(status == true);
    if ( multiDomainTest[test_rec_index].expected_data.dsp_inst == NULL) {
	CHECK(dspRefs.empty() == true);
    }
    else {
	CHECK(dspRefs.empty() == false);
	expected =  multiDomainTest[test_rec_index].expected_data.dsp_inst;
	CHECK(strcmp(dspRefs.c_str(), expected.c_str())==0);
    }

    std::string syncrefs;
    status = generic_patlv->GetSyncRefs(multiDomainTest[test_rec_index].vec_offset, syncrefs);
    CHECK(status == true);
    if (multiDomainTest[test_rec_index].expected_data.sync_inst == NULL) {
	CHECK(syncrefs.empty() == true);
    }
    else {
	CHECK(syncrefs.empty() == false);
	expected = multiDomainTest[test_rec_index].expected_data.sync_inst;
	CHECK(strcmp(syncrefs.c_str(), expected.c_str())==0);
    }
 }

}

struct valid_label_rec_t {
    int domain_index;
    const char* label;
    bool valid;
};

valid_label_rec_t valid_labels[] = {
    {0, "LabelA", false},
    {0, "LabelA2", false},
    {0, "labelA", true},
    {0, "labelA2", true},
    {1, "labelB", false},
    {1, "labelB2", false},
    {1, "LabelB", true},
    {1, "LabelB2", true},
    {2, "LabelC", false},
    {2, "LabelC2", false},
    {2, "Labelc", true},
    {2, "Labelc2", true},
    {3, "LabelD", false},
    {3, "LabelD2", false},
    {3, "Label3", true},
    {3, "Label2", true},
    {4, "LabelE", false},
    {4, "LabelA", true},

};

struct valid_vector_t {
    int domain_index;
    int vector_offset;
    bool valid;
    const char* test_vec;
    const char* expected_vec;
};

valid_vector_t valid_vecs[] = {
    {0, 0, true,  "XXXX", "    "},
    {0, 0, true,  "LLHH", "    "},
    {0, 0, true,  "XXLL", "    "},
    {0, 0, false, "LLeX", "  e "},
    {0, 0, false, "rrXX", "rr  "},
    {0, 0, true,  "0101", "    "},
    {0, 0, false, "LajH", " aj "},
    {1, 0, true,  "00001000 HLLL", "             "},
    {1, 0, true,  "0XX01000 HLLL", "             "},
    {1, 0, true,  "00001000 XXLL", "             "},
    {1, 0, false, "00RR1000 wXLL", "         w   "},
    {1, 0, false, "00kk0000 XXLL", "  kk         "},
    {1, 0, true,  "HHHHHHHH LLLL", "             "},
    {1, 0, false, "00001000 zzLL", "         zz  "},
    {1, 0, false, "00001000 LLPP", "           PP"},
    {2, 0, true,  "001000",  "      "},
    {2, 0, true,  "XXXXXX",  "      "},
    {2, 0, false,  "LLllhh", "  llhh"},
    {2, 0, false,  "0zz000", " zz   "},
    {2, 0, false,  "0010i0", "    i "},
    {3, 0, true,  "00100000",  "        "},
    {3, 0, true,  "001000HH",  "        "},
    {3, 0, false, "r01000HH",  "r       "},
    {3, 0, false, "00hh00HH",  "  hh    "},
    {3, 0, false,  "00100nnH",  "     nn "},
    
};


TEST(TestMTDValidateMethods)
{
    std::cout << std::endl << "TestMTDValidateMethod:" << std::endl;
    EVO_TIPattern *vpat = (EVO_TIPattern*) TR_FindSymbol ( "VPatA_MTD", EV_TI_PATTERN);
    CHECK(vpat != NULL);
    
    int test_rec_index = 0;
    for(test_rec_index = 0; test_rec_index < EV_DIM(valid_labels); test_rec_index++) {
	PatternLV* generic_patlv = vpat->GetGenericPatternLVI(valid_labels[test_rec_index].domain_index);
	CHECK(generic_patlv != NULL);

	// check ValidateLabel method
	
	bool status = false;
	std::string labelname = valid_labels[test_rec_index].label;
	status = generic_patlv->ValidateLabel(labelname);
	CHECK(status == valid_labels[test_rec_index].valid);
    }


    for(test_rec_index = 0; test_rec_index < EV_DIM(valid_vecs); test_rec_index++) {
	PatternLV* generic_patlv = vpat->GetGenericPatternLVI(valid_vecs[test_rec_index].domain_index);
	CHECK(generic_patlv != NULL);

	// check ValidateLabel method
	EV_HeaderId headerid;
	headerid = generic_patlv->GetSignalHeaderId(valid_vecs[test_rec_index].vector_offset);

	std::string vector_aliases = valid_vecs[test_rec_index].test_vec;
	bool status = generic_patlv->ValidateVectorAliases(headerid, vector_aliases);
	CHECK(status == valid_vecs[test_rec_index].valid);
	
	std::string expected = valid_vecs[test_rec_index].expected_vec;
	CHECK(strcmp(vector_aliases.c_str(), expected.c_str()) == 0);
    }


    int num_domains = vpat->GetNumDomains();
    CHECK(num_domains == 5);


    for (int domain_index = 0; domain_index < num_domains; domain_index++) {
	PatternLV* generic_patlv = vpat->GetGenericPatternLVI(domain_index);
	CHECK(generic_patlv != NULL);

	// check ValidateMicroInstruction
	std::string microinst;
	bool status = generic_patlv->ValidateMicroInstruction(microinst);
	CHECK(status == true);
	
	microinst = "LoopA 20";
	status = generic_patlv->ValidateMicroInstruction(microinst);
	CHECK(status == true);
	
	microinst = "Loopt 30";
	status = generic_patlv->ValidateMicroInstruction(microinst);
	CHECK(status == false);
	
	microinst = "rpt 1000";
	status = generic_patlv->ValidateMicroInstruction(microinst);
	CHECK(status == true);
	
	microinst = "CA--";
	status = generic_patlv->ValidateMicroInstruction(microinst);
	CHECK(status == true);
	
	microinst = "rpt 100, CA--";
	status = generic_patlv->ValidateMicroInstruction(microinst);
	CHECK(status == true);
	
	microinst = "rpt 100, stop";
	status = generic_patlv->ValidateMicroInstruction(microinst);
	CHECK(status == false);
    }
}



struct inc_pat_rec_t {
    int domain_group_index;
    int domain_index;
    int vector_offset;
    labelData_t orig_label;
    int         change_label;
    labelData_t new_label;
    const char* orig_aliases;
    int         change_aliases;
    const char* new_aliases;
    const char* orig_wftref;
    int         change_wftref;
    const char* new_wftref;
    const char* orig_micro;
    int         change_micro;
    const char* new_micro;
    bool status;
};


inc_pat_rec_t inc_pat_recs[] = {
    // Pattern label edits
    {0, 0, 3, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},       1, { "LABEL_NEW", false, {3, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, NULL, 0, NULL, NULL, 0, NULL, NULL, 0, NULL, true},
    {0, 0, 2, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},       1, {  NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},       NULL, 0, NULL, NULL, 0, NULL, "RPT 3", 0, NULL, true},
    {0, 0, 2, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},       1, { "LabelA", false, {2, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},    NULL, 0, NULL, NULL, 0, NULL, "RPT 3", 0, NULL, true},
    {0, 0, 2, { "LabelA", false, {2, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},       1, { "LabelA2", false, {2, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},   NULL, 0, NULL, NULL,  0, NULL,"RPT 3", 0, NULL, true},
    {0, 0, 2, { "LabelA2", false, {2, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},       1, { "LabelA3", false, {2, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},   NULL, 0, NULL, NULL, 0, NULL, "RPT 3", 0, NULL, true},
    {0, 1, 2, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},       1, { "labelB", false, {-1, 2, -1, -1, -1}, {-1, -1, -1, -1, -1}},    NULL, 0, NULL, NULL, 0, NULL, NULL, 0, NULL, true},
    {0, 1, 7, { "labelB2", false, {-1, 7, -1, -1, -1}, {-1, -1, -1, -1, -1}},  1, { "LabelB2", false, {-1, 7, -1, -1, -1}, {-1, -1, -1, -1, -1}},   NULL, 0, NULL, NULL, 0, NULL, NULL, 0, NULL, true},
    {0, 1, 2, { "labelB", false, {-1, 2, -1, -1, -1}, {-1, -1, -1, -1, -1}},       1, { "LabelA3", false, {2, 2, -1, -1, -1}, {-1, -1, -1, -1, -1}},   NULL, 0, NULL, NULL, 0, NULL, NULL, 0, NULL, true},
    {0, 1, 2, { "LabelA3", false, {2, 2, -1, -1, -1}, {-1, -1, -1, -1, -1}},  1,    {  NULL, false, {2, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},       NULL, 0, NULL, NULL, 0, NULL, NULL, 0, NULL, true},
    {0, 1, 47, { "GlobalL2", true,  {24, 47, 46, 120, -1}, {-1, -1, -1, -1, -1}}, 1, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},       NULL, 0, NULL, NULL, 0, NULL, NULL, 0, NULL, true},
    {0, 0, 24, { "GlobalL2", false, {24, -1, 46, 120, -1}, {-1, -1, -1, -1, -1}}, 0, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},       NULL, 0, NULL, NULL, 0, NULL, NULL, 0, NULL, true},
    {0, 1, 47, { NULL, false, {24, -1, 46, 120, -1}, {-1, -1, -1, -1, -1}}, 1,        { "GlobalL2", true, {24, 47, 46, 120, -1}, {-1, -1, -1, -1, -1}},    NULL, 0, NULL, NULL, 0, NULL, NULL, 0, NULL, true},
    {0, 2, 16,{  "LabelC2", false, {-1, -1, 16, -1, -1}, {-1, -1, -1, -1, -1}}, 1, { "LabelC", false, {-1, -1, 16, -1, -1}, {-1, -1, -1, -1, -1}},    NULL, 0, NULL, NULL, 0, NULL, NULL, 0, NULL, true},
    {0, 2, 0, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},   1, {  NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},       NULL, 0, NULL, NULL, 0, NULL, NULL, 0, NULL, true},
    {0, 2, 36,{ NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      1, { "LabelC2", false, {-1, -1, 36, -1, -1}, {-1, -1, -1, -1, -1}},   NULL, 0, NULL, NULL, 0, NULL, NULL, 0, NULL, true},
    {0, 2, 16,{ "LabelC", false, {-1, -1, 16, -1, -1}, {-1, -1, -1, -1, -1}}, 1, { "LabelC", false, {-1, -1, 16, -1, -1}, {-1, -1, -1, -1, -1}},    NULL, 0, NULL, NULL, 0, NULL, NULL, 0, NULL, true},
    {0, 2, 36,{ "LabelC2", false, {-1, -1, 36, -1, -1}, {-1, -1, -1, -1, -1}},      1, { "LabelC2", false, {-1, -1, 36, -1, -1}, {-1, -1, -1, -1, -1}},   NULL, 0, NULL, NULL, 0, NULL, NULL, 0, NULL, true},
    {0, 3, 0, { "LabelD", false, {-1, -1, -1, 0, -1}, {-1, -1, -1, -1, -1}},   1, { "LabelD", false, {-1, -1, -1, 0, -1}, {-1, -1, -1, -1, -1}},    NULL, 0, NULL, NULL, 0, NULL, NULL, 0, NULL, true},
    {0, 3, 40,{  NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},      1, { "LabelD3", false, {-1, -1, -1, 40, -1}, {-1, -1, -1, -1, -1}},   NULL, 0, NULL, NULL, 0, NULL, NULL, 0, NULL, true},
    {1, 4, 0, { "LabelE", true, {-1, -1, -1, -1, 0}, {-1, -1, -1, -1, -1}},   1, { "LabelNewE", true, {-1, -1, -1, -1, 0}, {-1, -1, -1, -1, -1}}, NULL, 0, NULL, NULL, 0, NULL, NULL, 0, NULL, true},
    {1, 4, 1, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},       1, { "LabelE", true, {-1, -1, -1, -1, 1}, {-1, -1, -1, -1, -1}},    NULL, 0, NULL, NULL, 0, NULL, NULL, 0, NULL, true},
    {1, 4, 2, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},       1, { "LabelE1", true, {-1, -1, -1, -1, 2}, {-1, -1, -1, -1, -1}},   NULL, 0, NULL, NULL, 0, NULL, NULL, 0, NULL, true},
    {1, 4, 3, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},       1, { "LabelE2", true, {-1, -1, -1, -1, 3}, {-1, -1, -1, -1, -1}},   NULL, 0, NULL, NULL, 0, NULL, NULL, 0, NULL, true},

    // Pattern vector alias edits
    {0, 0, 4,  { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,       { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "HLHH", 1, "0100", NULL, 0, NULL, NULL, 0, NULL, true},
    {0, 0, 6,  { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,       { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "HHHL", 1, "1110", NULL, 0, NULL, NULL, 0, NULL, true},
    {0, 0, 7,  { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,       { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "HHHH", 1, "0000", NULL, 0, NULL, NULL, 0, NULL, true},
    {0, 1, 15, { "labelG", false, {19, 15, 6, -1, -1}, {-1, -1, -1, -1, -1}}, 0,   { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "01111111 HHHH", 1, "11111111 HHHH",  "TS02", 0, NULL, NULL, 0, NULL, true},
    {0, 1, 16, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,       { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "10111111 HHHH", 1, "00000000 HHHH",  "TS02", 0, NULL, NULL, 0, NULL, true},
    {0, 1, 31, { "GlobalL1", true, {14, 31, 26, 80, -1}, {-1, -1, -1, -1, -1}}, 0, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "00000000 LLLL", 1, "11110000 HHHH",  "TS01", 0, NULL, NULL, 0, NULL, true},
    {0, 2, 16, { "LabelC", false, {-1, -1, 16, -1, -1}, {-1, -1, -1, -1, -1}}, 1,   { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "000001", 1, "100001",  "TS02", 0, NULL, NULL, 0, NULL, true},
    {0, 2, 36, { "LabelC2", false, {-1, -1, 36, -1, -1}, {-1, -1, -1, -1, -1}}, 0,  { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "111011", 1, "111100",  "TS03", 0, NULL, NULL, 0, NULL, true},
    {0, 2, 37, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,       { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "110111", 1, "001100",  "TS03", 0, NULL, NULL, 0, NULL, true},
    {0, 3, 130,{ NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,       { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "HLLLLLLL", 1, "10111111",  "TS01", 0, NULL, NULL, 0, NULL, true},
    {0, 3, 131,{ NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,       { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "LHLLLLLL", 1, "11011111",  "TS01", 0, NULL, NULL, 0, NULL, true},
    {0, 3, 132,{ NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,       { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "LLHLLLLL", 1, "11101111",  "TS01", 0, NULL, NULL, 0, NULL, true},
    {0, 3, 133,{ NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,       { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "LLLHLLLL", 1, "11110111",  "TS01", 0, NULL, NULL, 0, NULL, true},
    {1, 4, 1,  { "LabelE", true, {-1, -1, -1, -1,  1}, {-1, -1, -1, -1, -1}}, 0,   { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "HH", 1, "HL", "TS021", 0, NULL, NULL, 0, NULL, true},
    {1, 4, 2,  { "LabelE1", true, {-1, -1, -1, -1, 2}, {-1, -1, -1, -1, -1}}, 0,  { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "LL", 1, "XX", "WTS01", 0, NULL, NULL, 0, NULL, true},
    {1, 4, 3,  { "LabelE2", true, {-1, -1, -1, -1, 3}, {-1, -1, -1, -1, -1}}, 0,  { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "XX", 1, "LH", "WTS01", 0, NULL, NULL, 0, NULL, true},

    // Pattern WFTRef edits
    {0, 0, 4,   { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,         { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "0100", 0, NULL, "TS01", 1, "TS02", NULL, 0, NULL, true},
    {0, 0, 6,   { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,         { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "1110", 0, NULL, "TS01", 1, "TS03", NULL, 0, NULL, true},
    {0, 0, 7,   { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,         { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "0000", 0, NULL, "TS01", 1, "TS04", NULL, 0, NULL, true},
    {0, 0, 2,   { "LabelA3", false, {2, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},    1, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "LLLL", 0, NULL, "TS01", 1, "TS02", "RPT 3", 1, NULL, true},
    {0, 0, 3,   { "LABEL_NEW", false, {3, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},  0, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "LHHH", 0, NULL, "TS01", 1, "TS03", NULL, 0, NULL, true},
    {0, 0, 7,   { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},        0,  { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "0000", 0, NULL, "TS04", 1, "TS04", NULL, 0, NULL, true},
    {0, 1, 15,  { "labelG", false, {19, 15,  6, -1, -1}, {-1, -1, -1, -1, -1}}, 0,     { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "11111111 HHHH", 0, NULL,  "TS02", 1, "TS01", NULL, 0, NULL, true},
    {0, 1, 16,  { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,         { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "00000000 HHHH", 0, NULL,  "TS02", 1, "TS02", NULL, 0, NULL, true},
    {0, 1, 31,  { "GlobalL1", true, {14, 31, 26, 80, -1}, {-1, -1, -1, -1, -1}}, 0,   { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "11110000 HHHH", 0, NULL,  "TS01", 1, "TS03", NULL, 0, NULL, true},
    {0, 2, 36,  { "LabelC2", false, {-1, -1, 36, -1, -1}, {-1, -1, -1, -1, -1}}, 0,    { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "111100", 0, NULL,  "TS03", 1, "TS02", NULL, 0, NULL, true},
    {0, 2, 37,  { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,         { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "001100", 0, NULL,  "TS03", 1, "TS02", NULL, 0, NULL, true},
    {0, 3, 130, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,         { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "10111111", 0, NULL,  "TS01", 1, "TS02", NULL, 0, NULL, true},
    {0, 3, 131, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,         { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "11011111", 0, NULL,  "TS01", 1, "TS02", NULL, 0, NULL, true},
    {0, 3, 132, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,         { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "11101111", 0, NULL,  "TS01", 1, "TS02", NULL, 0, NULL, true},
    {0, 3, 133, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,         { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "11110111", 0, NULL,  "TS01", 1, "TS02", NULL, 0, NULL, true},
    {1, 4, 3,   { "LabelE2", true, {-1, -1, -1, -1, 3}, {-1, -1, -1, -1, -1}}, 0,    { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "LH", 0, NULL, "WTS01", 1, "WTS02", NULL, 0, NULL, true},

    // put back the WFTRef changes
    {0, 0, 4,   { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,         { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "0100",          0, NULL, "TS02",  1, "TS01", NULL, 0, NULL, true},
    {0, 0, 6,   { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,         { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "1110",          0, NULL, "TS03",  1, "TS01", NULL, 0, NULL, true},
    {0, 0, 7,   { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,         { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "0000",          0, NULL, "TS04",  1, "TS01", NULL, 0, NULL, true},
    {0, 0, 2,   { NULL, false, {2, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},    0,       { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "LLLL",          0, NULL, "TS02",  1, "TS01", NULL, 0, NULL, true},
    {0, 0, 3,   { "LABEL_NEW", false, {3, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}},  0,  { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "LHHH",          0, NULL, "TS03",  1, "TS01", NULL, 0, NULL, true},
    {0, 1, 15,  { "labelG", false, {19, 15,  6, -1, -1}, {-1, -1, -1, -1, -1}}, 0,     { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "11111111 HHHH", 0, NULL,  "TS01", 1, "TS02", NULL, 0, NULL, true},
    {0, 1, 31,  { "GlobalL1", true, {14, 31, 26, 80, -1}, {-1, -1, -1, -1, -1}}, 0,    { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "11110000 HHHH", 0, NULL,  "TS03", 1, "TS01", NULL, 0, NULL, true},
    {0, 2, 36,  { "LabelC2", false, {-1, -1, 36, -1, -1}, {-1, -1, -1, -1, -1}}, 0,    { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "111100",        0, NULL,  "TS02", 1, "TS03", NULL, 0, NULL, true},
    {0, 2, 37,  { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,         { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "001100",        0, NULL,  "TS02", 1, "TS03", NULL, 0, NULL, true},
    {0, 3, 130, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,         { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "10111111",      0, NULL,  "TS02", 1, "TS01", NULL, 0, NULL, true},
    {0, 3, 131, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,         { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "11011111",      0, NULL,  "TS02", 1, "TS01", NULL, 0, NULL, true},
    {0, 3, 132, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,         { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "11101111",      0, NULL,  "TS02", 1, "TS01", NULL, 0, NULL, true},
    {0, 3, 133, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,         { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "11110111",      0, NULL,  "TS02", 1, "TS01", NULL, 0, NULL, true},
    {1, 4, 3,   { "LabelE2", true, {-1, -1, -1, -1, 3}, {-1, -1, -1, -1, -1}}, 0,      { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "LH",            0, NULL, "WTS02", 1, "WTS01", NULL, 0, NULL, true},

    // Pattern Micro-instr edits

    {0, 0, 9,   { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,       { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "HHHH",           0, NULL, "TS02", 0, NULL,  NULL, 1, "RPT 10", true},
    {0, 0, 2,   { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,       { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "LLLL",           0, NULL, "TS01", 0, NULL, NULL, 1, "RPT 4", true},
    {0, 0, 2,   { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,       { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "LLLL",           0, NULL, "TS01", 0, NULL, "RPT 4", 1, NULL, true},
    {0, 1, 15,  { "labelG", false, {19, 15,  6, -1, -1}, {-1, -1, -1, -1, -1}}, 0,   { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "11111111 HHHH", 0, NULL, "TS02", 0, NULL, NULL, 0, "RPT 2", true},
    {0, 1, 16,  { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,       { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "00000000 HHHH", 0, NULL, "TS02", 0, NULL, NULL, 0, "RPT 4", true},
    {0, 1, 31,  { "GlobalL1", true, {14, 31, 26, 80, -1}, {-1, -1, -1, -1, -1}}, 0, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "11110000 HHHH", 0, NULL, "TS01", 0, NULL, NULL, 0, "FAIL_OFF", true},
    {0, 2, 36,  { "LabelC2", false, {-1, -1, 36, -1, -1}, {-1, -1, -1, -1, -1}}, 0,  { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "111100",        0, NULL, "TS03", 0, NULL, NULL, 0, "RPT 4", true},
    {0, 2, 37,  { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,       { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "001100",        0, NULL, "TS03", 0, NULL, NULL, 0, "FAIL_ON" , true},
    {0, 3, 130, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,       { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "10111111",     0, NULL, "TS01", 0, NULL, NULL, 0, "RPT 5", true},
    {0, 3, 131, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,       { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "11011111",     0, NULL, "TS01", 0, NULL, NULL,  0, "STOP_IDLE", true},
    {0, 3, 132, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,       { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "11101111",     0, NULL, "TS01", 0, NULL, NULL, 0, "JMP .", true},
    {0, 3, 133, { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,       { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "11110111",     0, NULL, "TS01", 0, NULL, NULL, 0, "TC_ON", true},
    {1, 4, 3,   { "LabelE2", true, {-1, -1, -1, -1, 3}, {-1, -1, -1, -1, -1}}, 0,    { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "LH",           0, NULL, "WTS01", 0, NULL, NULL, 0,"JMP extlab", true},

    // put the micro-instructions back

    {0, 0, 9,   { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,       { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "HHHH",           0, NULL, "TS02", 0, NULL, "RPT 10", 1, NULL, true},
    {0, 0, 2,   { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, 0,       { NULL, false, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}}, "LLLL",           0, NULL, "TS01", 0, NULL, NULL, 1, "RPT 3", true},

    
};


TEST(TestMTDSetMethods)
{
    std::cout << std::endl << "TestMTDSetupMethods:" << std::endl;

    
    EVO_TIPattern *vpat = (EVO_TIPattern*) TR_FindSymbol ( "VPatA_MTD", EV_TI_PATTERN);
    CHECK(vpat != NULL);
    int num_domains = vpat->GetNumDomains();

    int test_rec_index = 0;
    for(test_rec_index = 0; test_rec_index < EV_DIM(inc_pat_recs); test_rec_index++) {
	PatternLV* generic_patlv = vpat->GetGenericPatternLVI(inc_pat_recs[test_rec_index].domain_index);
	CHECK(generic_patlv != NULL);
	
	
	bool status = false;
	// check get the original label
	std::string orig_label;
	status = generic_patlv->GetLabel(inc_pat_recs[test_rec_index].vector_offset, orig_label);
	CHECK(status == true);
	if (inc_pat_recs[test_rec_index].orig_label.label != NULL) {
	    CHECK(orig_label.empty() == false);
	    CHECK(strcmp(inc_pat_recs[test_rec_index].orig_label.label, orig_label.c_str()) == 0);

	    // check the location for this label in all the domains
	    const char* patname = generic_patlv->GetName();
	    orig_label.insert(0, std::string("."));
	    orig_label.insert(0, std::string(patname));
	 
	    // create a Expresison and get the labelid for the expression, then create a
	    // UTLPatLabelSupport object and ask for the label location
	    Expr label_expr(orig_label.c_str());
	    EV_Plid label_plid = label_expr.GetPlid();
	    CHECK(label_plid.Valid());
	    
	    UTLPatLabelSupport patLabel((int)label_plid);
	    CHECK(patLabel.Valid());
	    CHECK(vpat->IsGlobalLabel(inc_pat_recs[test_rec_index].orig_label.label, inc_pat_recs[test_rec_index].domain_group_index) == inc_pat_recs[test_rec_index].orig_label.global);
	    if (inc_pat_recs[test_rec_index].domain_group_index == 0)
		CHECK(patLabel.IsGlobalLabel() == inc_pat_recs[test_rec_index].orig_label.global);

	    
	    for (int dindex = 0; dindex < num_domains; dindex++) {
		int domain_id = vpat->GetDomainId(dindex);
		UTLDigitalSlice slice(domain_id, 1);
		int label_loc = patLabel.GetStartVector(slice);
		CHECK(label_loc == inc_pat_recs[test_rec_index].orig_label.offset[dindex]);
	    }
	    
	}
	else {
	    CHECK(orig_label.empty() == true);
	}

	if (inc_pat_recs[test_rec_index].change_label) {
	    std::string new_label;
	    if (inc_pat_recs[test_rec_index].new_label.label) 
		new_label = inc_pat_recs[test_rec_index].new_label.label;
	    status = generic_patlv->SetLabel(inc_pat_recs[test_rec_index].vector_offset, new_label);
	    CHECK(status == inc_pat_recs[test_rec_index].status);
	    
	    if (status == true) {
		std::string expected_label;
		status = generic_patlv->GetLabel(inc_pat_recs[test_rec_index].vector_offset, expected_label);
		if (inc_pat_recs[test_rec_index].new_label.label != NULL) {
		    CHECK(expected_label.empty() == false);
		    CHECK(strcmp(inc_pat_recs[test_rec_index].new_label.label, expected_label.c_str()) == 0);

		    // check the location for this label in all the domains
		    const char* patname = generic_patlv->GetName();
		    expected_label.insert(0, std::string("."));
		    expected_label.insert(0, std::string(patname));
		    
		    // create a Expresison and get the labelid for the expression, then create a
		    // UTLPatLabelSupport object and ask for the label location
		    Expr label_expr(expected_label.c_str());
		    EV_Plid label_plid = label_expr.GetPlid();
		    CHECK(label_plid.Valid());
		    
		    UTLPatLabelSupport patLabel((int)label_plid);
		    CHECK(patLabel.Valid());
		    CHECK(vpat->IsGlobalLabel(inc_pat_recs[test_rec_index].new_label.label, inc_pat_recs[test_rec_index].domain_group_index) == inc_pat_recs[test_rec_index].new_label.global);
		    if (inc_pat_recs[test_rec_index].domain_group_index == 0)
			CHECK(patLabel.IsGlobalLabel() == inc_pat_recs[test_rec_index].new_label.global);

		    for (int dindex = 0; dindex < num_domains; dindex++) {
			int domain_id = vpat->GetDomainId(dindex);
			UTLDigitalSlice slice(domain_id, 1);
 			int label_loc = patLabel.GetStartVector(slice);
			CHECK(label_loc == inc_pat_recs[test_rec_index].new_label.offset[dindex]);
		    }
		}
		else {
		    CHECK(expected_label.empty() == true);
		}
	    }
	}


	// get the original vector data
	std::string patVector;
	if (inc_pat_recs[test_rec_index].orig_aliases != NULL) {
	    status = generic_patlv->GetVectorAliases(inc_pat_recs[test_rec_index].vector_offset, patVector);
	    CHECK(status == true);
	    CHECK(patVector.empty() == false);
	    CHECK(strcmp(inc_pat_recs[test_rec_index].orig_aliases, patVector.c_str()) == 0);

	    
	}

	if (inc_pat_recs[test_rec_index].change_aliases) {
	    std::string vecAliases = inc_pat_recs[test_rec_index].new_aliases;
	    status = generic_patlv->SetVectorAliases(inc_pat_recs[test_rec_index].vector_offset, vecAliases);
	    CHECK(status == true);
	    status = generic_patlv->GetVectorAliases(inc_pat_recs[test_rec_index].vector_offset, patVector);
	    CHECK(status == true);
	    CHECK(patVector.empty() == false);
	    CHECK(strcmp(inc_pat_recs[test_rec_index].new_aliases, patVector.c_str()) == 0);
	}


	std::string patWFT;
	if (inc_pat_recs[test_rec_index].orig_wftref != NULL) {
	    status = generic_patlv->GetWFRef(inc_pat_recs[test_rec_index].vector_offset, patWFT);
	    CHECK(status == true);
	    CHECK(patWFT.empty() == false);
	    CHECK(strcmp(inc_pat_recs[test_rec_index].orig_wftref, patWFT.c_str()) == 0);

	}


	if (inc_pat_recs[test_rec_index].change_wftref) {
	    std::string vecWFT = inc_pat_recs[test_rec_index].new_wftref;
	    status = generic_patlv->SetWFTRef(inc_pat_recs[test_rec_index].vector_offset, vecWFT);
	    CHECK(status == true);
	    status = generic_patlv->GetWFRef(inc_pat_recs[test_rec_index].vector_offset, patWFT);
	    CHECK(status == true);
	    CHECK(patVector.empty() == false);
	    CHECK(strcmp(inc_pat_recs[test_rec_index].new_wftref, patWFT.c_str()) == 0);
	    if (inc_pat_recs[test_rec_index].orig_aliases != NULL) {
		status = generic_patlv->GetVectorAliases(inc_pat_recs[test_rec_index].vector_offset, patVector);
		CHECK(status == true);
		CHECK(patVector.empty() == false);
		CHECK(strcmp(inc_pat_recs[test_rec_index].orig_aliases, patVector.c_str()) == 0);
	    }
	}


	std::string patMicro;
	status = generic_patlv->GetMicroInstruction(inc_pat_recs[test_rec_index].vector_offset, patMicro);
	CHECK(status == true);
	if (inc_pat_recs[test_rec_index].orig_micro != NULL) {
	    CHECK(patMicro.empty() == false);
	    CHECK(strcmp(inc_pat_recs[test_rec_index].orig_micro, patMicro.c_str()) == 0);
	}
	else {
	    CHECK(patMicro.empty() == true);
	}

	std::string vecMicro;
	if (inc_pat_recs[test_rec_index].change_micro) {
	    if (inc_pat_recs[test_rec_index].new_micro != NULL)
		vecMicro = inc_pat_recs[test_rec_index].new_micro;
	    status = generic_patlv->SetMicroInstruction(inc_pat_recs[test_rec_index].vector_offset, vecMicro);
	    CHECK(status == true);
	    status = generic_patlv->GetMicroInstruction(inc_pat_recs[test_rec_index].vector_offset, patMicro);
	    CHECK(status == true);
	    if (inc_pat_recs[test_rec_index].new_micro != NULL) {
		CHECK(strcmp(inc_pat_recs[test_rec_index].new_micro, patMicro.c_str()) ==0);
		CHECK(patMicro.empty() == false);
	    }
	    else {
		CHECK(patMicro.empty() == true);
	    }
	}
    }
}

TEST(TestSyncRefId)
{
    std::cout << std::endl << "TestSyncRefId:" << std::endl;
    
    EVO_TIPattern *spat1 = (EVO_TIPattern*) TR_FindSymbol ( "MTDSyncPat1", EV_TI_PATTERN);
    CHECK(spat1 != NULL);
    int num_domains1 = spat1->GetNumDomains();
    CHECK(num_domains1 = 4);
    int p1_d50id = spat1->GetDomainId(0);
    int p1_d80id = spat1->GetDomainId(1);
    int p1_d100id = spat1->GetDomainId(2);
    int p1_d200id = spat1->GetDomainId(3);
    int tipatid1 = spat1->GetTIPatternID();
    UTLPatternSupport patSub1(tipatid1);
    
    EVO_TIPattern *spat2 = (EVO_TIPattern*) TR_FindSymbol ( "MTDSyncPat2", EV_TI_PATTERN);
    CHECK(spat2 != NULL);
    int num_domains2 = spat2->GetNumDomains();
    CHECK(num_domains2 = 4);
    int p2_d50id = spat2->GetDomainId(0);
    int p2_d80id = spat2->GetDomainId(1);
    int p2_d100id = spat2->GetDomainId(2);
    int p2_d200id = spat2->GetDomainId(3);
    int tipatid2 = spat2->GetTIPatternID();
    UTLPatternSupport patSub2(tipatid2);

    EVO_TIPattern *spat3 = (EVO_TIPattern*) TR_FindSymbol ( "MTDSyncPat3", EV_TI_PATTERN);
    CHECK(spat3 != NULL);
    int num_domains3 = spat3->GetNumDomains();
    CHECK(num_domains3 = 4);
    int p3_d50id = spat3->GetDomainId(0);
    int p3_d80id = spat3->GetDomainId(1);
    int p3_d100id = spat3->GetDomainId(2);
    int p3_d200id = spat3->GetDomainId(3);
    int tipatid3 = spat3->GetTIPatternID();
    UTLPatternSupport patSub3(tipatid3);

    CHECK(p1_d50id != p2_d50id);
    CHECK(p1_d80id != p3_d80id);
    CHECK(p2_d100id != p3_d100id);
    CHECK(p1_d200id != p2_d200id);

    TriggerRefId sr1d80("Sync1D80");
    TriggerRefId sr2d200("Sync2D200");

    // verify domainids are correct per pattern for the syncrefids
    int domainid = patSub1.GetSyncRefDomainId((int)sr1d80);
    CHECK(domainid == p1_d80id);
    domainid = patSub2.GetSyncRefDomainId((int)sr1d80);
    CHECK(domainid == p2_d80id);
    domainid = patSub3.GetSyncRefDomainId((int)sr1d80);
    CHECK(domainid == p3_d80id);
    
    domainid = patSub1.GetSyncRefDomainId((int)sr2d200);
    CHECK(domainid == p1_d200id);
    domainid = patSub2.GetSyncRefDomainId((int)sr2d200);
    CHECK(domainid == p2_d200id);
    domainid = patSub3.GetSyncRefDomainId((int)sr2d200);
    CHECK(domainid == p3_d200id);

    // now fix the bad syncref decleration in the MTDSyncPat1 by removing the Sync1D80 from
    // the D_200M domain.

    PatternLV* d200_patlv1 = spat1->GetGenericPatternLV(p1_d200id);
    CHECK(d200_patlv1 != NULL);

    
    {
	UnitTestSetupObjects setup ("MTDTestSync1__0", "ACMask", "DCMask", "FuncLevels", "VPSA_MTD_SYNC1");
	DIGITAL.SetTimeout(10);
	PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	TMResultM resultsM;
	
//---------------------------------------------------------------------------------------------------------- 
	cout << "  Performing TestPattern(MTDSyncPat1)" << endl;
	
	resultsM = DIGITAL.TestPattern(StringS("MTDSyncPat1"), false, TM_PASS);
	
	cout << "  Deleting SyncRef Sync1D80 from D200 Domain" << endl;
	int status = d200_patlv1->DeleteTriggerRef (2);
	CHECK(status == 0);
	cout << "  Performing TestPattern(MTDSyncPat1)" << endl;
	resultsM = DIGITAL.TestPattern(StringS("MTDSyncPat1"), false, TM_PASS);
    }
	
    // now fix the bad syncref decleration in the MTDSyncPat3 by changing the Sync1D50 to Sync1D80 in
    // the D_80M domain.

    {
	UnitTestSetupObjects setup ("MTDTestSync3__0", "ACMask", "DCMask", "FuncLevels", "VPSA_MTD_SYNC3");
	DIGITAL.SetTimeout(10);
	PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	TMResultM resultsM;
	
	PatternLV* d80_patlv3 = spat3->GetGenericPatternLV(p3_d80id);
	CHECK(d80_patlv3 != NULL);
	
	cout << "  Changing name of Sync1D50 to Sync1D80 in  D80 Domain of MTDSyncPat3" << endl;
	int status = d80_patlv3->SetTriggerRefName(0, "Sync1D80");
	CHECK(status == 0);
	cout << "  Performing TestPattern(MTDSyncPat3)" << endl;
	resultsM = DIGITAL.TestPattern(StringS("MTDSyncPat3"), false, TM_PASS);
	
	// now force an error add a bad trigger ref to MTDSyncPat3 in the D_80M domain (Sync2D200) exits
	// in domain D200.
	cout << "  Adding Sync2D200 to D80 domain of MTDSyncPat3, this is an error" << endl;
	d80_patlv3->AddTriggerRef("Sync2D200");
	cout << "  Performing TestPattern(MTDSyncPat3)" << endl;
	resultsM = DIGITAL.TestPattern(StringS("MTDSyncPat3"), false, TM_PASS);
    }

}

TEST(AliasMapAccess)
{
    std::cout << std::endl << "Test AliasMapAccess" << std::endl;

    EVO_TIPattern *vpat = (EVO_TIPattern*) TR_FindSymbol ( "VPatA", EV_TI_PATTERN);
    CHECK(vpat != NULL);
    PatternLV* generic_patlv = vpat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);
    // prevent translation because of SUT environment (phyiscal drivers are not present);
    generic_patlv->SetTranslationState(LV_TranslationNeeded);
    //
    // Since this pattern has vectors the alias maps are not editable, CHECK the pattern tool
    // APIs (the ones with Incremental in the name)
    const char *defaultAliasMapName = generic_patlv->GetDefaultAliasMapName();
    CHECK_EQUAL (0, strcmp (defaultAliasMapName, "LTXC_DigMap"));
    CHECK_EQUAL (generic_patlv->HeaderFieldsEditable(), false);
    generic_patlv->SetDefaultAliasMapNameIncremental("LTXC_MSDMap"); // will produce error
    generic_patlv->InsertPinAliasMapRecIncremental(0); // will produce error
    generic_patlv->SetPinAliasMapNameIncremental(0, "LTXC_MSDMap"); // will produce error
    generic_patlv->SetPinAliasMapPinsIncremental(0, "AllIns"); // will produce error
    generic_patlv->DeletePinAliasMapRecIncremental(0); // will produce error
    defaultAliasMapName = generic_patlv->GetDefaultAliasMapName();
    CHECK_EQUAL (0, strcmp (defaultAliasMapName, "LTXC_DigMap"));
    //
    // The APIs without Incremental in the name are meant for the system and do not
    // contain the CHECK for editable
    generic_patlv->SetDefaultAliasMapName("LTXC_MSDMap"); // should work
    defaultAliasMapName = generic_patlv->GetDefaultAliasMapName();
    CHECK_EQUAL (0, strcmp (defaultAliasMapName, "LTXC_MSDMap"));

    CHECK_EQUAL (0, generic_patlv->GetNumPinAliasMapRecords());
    generic_patlv->SetPinAliasMapName(0, "LTXC_DigMap");
    const char *pinAliasMapName = generic_patlv->GetPinAliasMapName(0);
    CHECK_EQUAL (0, strcmp("LTXC_DigMap", pinAliasMapName));
    generic_patlv->SetPinAliasMapPins(0, "AllIns");
    const char *pinAliasMapPins = generic_patlv->GetPinAliasMapPins(0);
    CHECK_EQUAL (0, strcmp("AllIns", pinAliasMapPins));
    //
    // Now lets create a new pattern in a new namespace. The header fields should be
    // editable so we can use the Incremental APIs without error.
    EVO_PatSetup* newPatSetup = new (BASE_SHMINFO) EVO_PatSetup("myNewPatSetup", "myNewNamespace");
    newPatSetup->SetDefaultSourcePath(".");
    newPatSetup->SetDefaultBinaryPath(".");
    newPatSetup->CreatePattern (0, "myNewPattern", "Logic", "AllPins", "LTXC_DigMap", "D96");
    EVO_TIPattern *vpat2 = (EVO_TIPattern*) TR_FindSymbol ( "myNewPattern", EV_TI_PATTERN);
    CHECK(vpat2 != NULL);
    PatternLV* generic_patlv2 = vpat2->GetGenericPatternLVI(0);
    CHECK(generic_patlv2 != NULL);

    generic_patlv2->SetTranslationState(LV_TranslationNeeded);

    defaultAliasMapName = generic_patlv2->GetDefaultAliasMapName();
    CHECK_EQUAL (0, strcmp (defaultAliasMapName, "LTXC_DigMap"));
    CHECK_EQUAL (generic_patlv2->HeaderFieldsEditable(), true);
    generic_patlv2->SetDefaultAliasMapNameIncremental("LTXC_MSDMap");
    defaultAliasMapName = generic_patlv2->GetDefaultAliasMapName();
    CHECK_EQUAL (0, strcmp (defaultAliasMapName, "LTXC_MSDMap"));

    CHECK_EQUAL (0, generic_patlv2->GetNumPinAliasMapRecords());
    generic_patlv2->InsertPinAliasMapRecIncremental(0);
    generic_patlv2->SetPinAliasMapNameIncremental(0, "LTXC_MSDMap");
    pinAliasMapName = generic_patlv2->GetPinAliasMapName(0);
    CHECK_EQUAL (0, strcmp("LTXC_MSDMap", pinAliasMapName));
    CHECK_EQUAL (1, generic_patlv2->GetNumPinAliasMapRecords());

    generic_patlv2->SetPinAliasMapPinsIncremental(0, "AllIns");
    pinAliasMapPins = generic_patlv2->GetPinAliasMapPins(0);
    CHECK_EQUAL (0, strcmp("AllIns", pinAliasMapPins));

    generic_patlv2->DeletePinAliasMapRecIncremental(0);
    CHECK_EQUAL (0, generic_patlv2->GetNumPinAliasMapRecords());
}



TEST(SubsetPinsEdit)
{

    std::cout << std::endl << "Test SubsetPinsEdit:" << std::endl;

    UnitTestSetupObjects setup ("Test1__0", "ACMask", "DCMask", "FuncLevels", "SubsetPinsPS");
    CHECK(setup.Valid());
    if (!setup.Valid()) return;

    EVO_TIPattern *vpat = (EVO_TIPattern*) TR_FindSymbol ( "SubsetPinsEdit", EV_TI_PATTERN);
    CHECK(vpat != NULL);
    PatternLV* generic_patlv = vpat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);

    EV_Cpgid cpgid = generic_patlv->GetCpgid();
    EV_SegmentLookup* segLookup = generic_patlv->GetSegmentLookupI();
    CHECK(segLookup != NULL);
    int segLookupSizeOrig = segLookup->GetSize();


    // prevent translation because of SUT environment (phyiscal drivers are not present);
    generic_patlv->SetTranslationState(LV_TranslationNeeded);
    DIGITAL.SetTimeout(10);
    PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;
    resultsM = DIGITAL.TestPattern(StringS("SubsetPinsEdit"), false, TM_PASS);

    // read original gcellid usages from PatRefReqTable
    std::vector<std::vector<int> > orig_gcellid_usages;
    GetCellidUsages(generic_patlv, orig_gcellid_usages);

    // modify the vectors 0-3, change c/C to 1 (removes all usages of c/C on pin P15 (pgid 15)


    std::string newVector;
    newVector = "c1011111";
    bool status = generic_patlv->SetVectorAliases(0, newVector);
    CHECK(status == true);

    newVector = "C0111111";
    status = generic_patlv->SetVectorAliases(1, newVector);
    CHECK(status == true);

    newVector = "11011111";
    status = generic_patlv->SetVectorAliases(2, newVector);
    CHECK(status == true);

    newVector = "C1101111";
    status = generic_patlv->SetVectorAliases(3, newVector);
    CHECK(status == true);

    resultsM = DIGITAL.TestPattern(StringS("SubsetPinsEdit"), false, TM_PASS);

    std::vector<std::vector<int> > exp_gcellid_usages;
    exp_gcellid_usages = orig_gcellid_usages;
    // modifiy new_gcellid_usages according to expected changes  usage on P015 (pgid 15)
    EV_Pgid p15_pgid = EV_Pgid::NameToPin("P016");
    int pgidv = (int)p15_pgid;
    std::vector<int>& pinCellUsages = exp_gcellid_usages[pgidv];
    EVP_GCellID gcell1(1,cpgid);
    int gcellV = gcell1.GetIdIndex();
    pinCellUsages[gcellV] = 0;  // cellid for c

    EVP_GCellID gcell2(2,cpgid);
    gcellV = gcell2.GetIdIndex();
    pinCellUsages[gcellV] = 0;  // cellid for c

    EVP_GCellID gcell3(3,cpgid);
    gcellV = gcell3.GetIdIndex();
    pinCellUsages[gcellV] += 4;  // cellid for 1, 4 new usages

    // read current gcellid usages from PatRefReqTable
    std::vector<std::vector<int> > new_gcellid_usages;
    GetCellidUsages(generic_patlv, new_gcellid_usages);

    bool same_usage = CheckCellUsages(exp_gcellid_usages, new_gcellid_usages);
    CHECK_EQUAL(true, same_usage);

    // verify the segment lookup size has not changed
    int segLookupSizeEdit = segLookup->GetSize();
    CHECK_EQUAL(segLookupSizeOrig, segLookupSizeEdit);
}


TEST(SubsetPinsEdit2)
{

    std::cout << std::endl << "Test SubsetPinsEdit2:" << std::endl;

    UnitTestSetupObjects setup ("Test1__0", "ACMask", "DCMask", "FuncLevels", "SubsetPinsPS");
    CHECK(setup.Valid());
    if (!setup.Valid()) return;

    EVO_TIPattern *vpat = (EVO_TIPattern*) TR_FindSymbol ( "SubsetPinsEdit2", EV_TI_PATTERN);
    CHECK(vpat != NULL);
    PatternLV* generic_patlv = vpat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);

    EV_Cpgid cpgid = generic_patlv->GetCpgid();
    EV_SegmentLookup* segLookup = generic_patlv->GetSegmentLookupI();
    CHECK(segLookup != NULL);
    int segLookupSizeOrig = segLookup->GetSize();


    // prevent translation because of SUT environment (phyiscal drivers are not present);
    generic_patlv->SetTranslationState(LV_TranslationNeeded);
    DIGITAL.SetTimeout(10);
    PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;
    resultsM = DIGITAL.TestPattern(StringS("SubsetPinsEdit2"), false, TM_PASS);

    // read original gcellid usages from PatRefReqTable
    std::vector<std::vector<int> > orig_gcellid_usages;
    GetCellidUsages(generic_patlv, orig_gcellid_usages);

    // modify the vectors 0-3, change c/C to 1 (removes all usages of c/C on pin P15 (pgid 15)


    std::string newVector;
    newVector = "c101 1111";
    bool status = generic_patlv->SetVectorAliases(0, newVector);
    CHECK(status == true);

    newVector = "C011 1111";
    status = generic_patlv->SetVectorAliases(1, newVector);
    CHECK(status == true);

    newVector = "1101 1111";
    status = generic_patlv->SetVectorAliases(2, newVector);
    CHECK(status == true);

    newVector = "C110 1111";
    status = generic_patlv->SetVectorAliases(3, newVector);
    CHECK(status == true);

    // remove the H form vector number 9 on pin P031
    newVector = "00000001 LLLLLLLL";
    status = generic_patlv->SetVectorAliases(9, newVector);
    CHECK(status == true);

    // add X on vector number 10 on pin P031
    newVector = "00000010 LLLLLLH1";
    status = generic_patlv->SetVectorAliases(10, newVector);
    CHECK(status == true);

    // add X on vector number 11 on pin P031
    newVector = "00000100 LLLLLHL1";
    status = generic_patlv->SetVectorAliases(11, newVector);
    CHECK(status == true);


    resultsM = DIGITAL.TestPattern(StringS("SubsetPinsEdit2"), false, TM_PASS);

    std::string vectorData;
    status = generic_patlv->GetVectorAliases(0, vectorData);
    CHECK(status == true);
    newVector = "c101 1111";
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), newVector.c_str()) == 0);

    newVector = "C011 1111";
    status = generic_patlv->GetVectorAliases(1, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), newVector.c_str()) == 0);

    newVector = "1101 1111";
    status = generic_patlv->GetVectorAliases(2, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), newVector.c_str()) == 0);

    newVector = "C110 1111";
    status = generic_patlv->GetVectorAliases(3, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), newVector.c_str()) == 0);


    newVector = "00000001 LLLLLLLL";
    status = generic_patlv->GetVectorAliases(9, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), newVector.c_str()) == 0);

    newVector = "00000010 LLLLLLH1";
    status = generic_patlv->GetVectorAliases(10, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), newVector.c_str()) == 0);

    newVector = "00000100 LLLLLHL1";
    status = generic_patlv->GetVectorAliases(11, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), newVector.c_str()) == 0);


    std::vector<std::vector<int> > exp_gcellid_usages;
    exp_gcellid_usages = orig_gcellid_usages;

    // modifiy new_gcellid_usages according to expected changes  usage on P016 (pgid 15)
    EV_Pgid p15_pgid = EV_Pgid::NameToPin("P016");
    int pgidv = (int)p15_pgid;
    std::vector<int>& pinCellUsages = exp_gcellid_usages[pgidv];
    EVP_GCellID gcell1(1,cpgid);
    int gcellV = gcell1.GetIdIndex();
    pinCellUsages[gcellV] = 0;  // cellid for c

    EVP_GCellID gcell2(2,cpgid);
    gcellV = gcell2.GetIdIndex();
    pinCellUsages[gcellV] = 0;  // cellid for c

    EVP_GCellID gcell3(3,cpgid);
    gcellV = gcell3.GetIdIndex();
    pinCellUsages[gcellV] += 4;  // cellid for 1, 4 new usages


    // modifiy new_gcellid_usages according to expected changes  usage on P032 (pgid 31)
    EV_Pgid p31_pgid = EV_Pgid::NameToPin("P031");
    pgidv = (int)p31_pgid;
    std::vector<int>& pinCellUsages2 = exp_gcellid_usages[pgidv];

    // update usage count for H
    EVP_GCellID gcell1p2(2,cpgid);   // cellid 2 is H
    gcellV = gcell1p2.GetIdIndex();
    pinCellUsages2[gcellV] = 0;  // cellid for H

    // update usage count for L
    EVP_GCellID gcell3p2(1,cpgid);
    gcellV = gcell3p2.GetIdIndex();
    pinCellUsages2[gcellV] -= 1;  // cellid for L

    // update usage count for 1
    EVP_GCellID gcell2p2(3,cpgid);
    gcellV = gcell2p2.GetIdIndex();
    pinCellUsages2.resize(gcellV+1);
    pinCellUsages2[gcellV] += 2;  // cellid for 1

    // read current gcellid usages from PatRefReqTable
    std::vector<std::vector<int> > new_gcellid_usages;
    GetCellidUsages(generic_patlv, new_gcellid_usages);

    bool same_usage = CheckCellUsages(exp_gcellid_usages, new_gcellid_usages);
    CHECK_EQUAL(true, same_usage);

    // verify the segment lookup size has not changed
    int segLookupSizeEdit = segLookup->GetSize();
    CHECK_EQUAL(segLookupSizeOrig, segLookupSizeEdit);


    // put the pattern back to the original contents

    newVector = "c101111c";
    status = generic_patlv->SetVectorAliases(0, newVector);
    CHECK(status == true);

    newVector = "C011111C";
    status = generic_patlv->SetVectorAliases(1, newVector);
    CHECK(status == true);

    newVector = "1101111C";
    status = generic_patlv->SetVectorAliases(2, newVector);
    CHECK(status == true);

    newVector = "C110111C";
    status = generic_patlv->SetVectorAliases(3, newVector);
    CHECK(status == true);

    // remove the H form vector number 9 on pin P031
    newVector = "00000001 LLLLLLLH";
    status = generic_patlv->SetVectorAliases(9, newVector);
    CHECK(status == true);

    // add X on vector number 10 on pin P031
    newVector = "00000010 LLLLLLHL";
    status = generic_patlv->SetVectorAliases(10, newVector);
    CHECK(status == true);

    // add X on vector number 11 on pin P031
    newVector = "00000100 LLLLLHLL";
    status = generic_patlv->SetVectorAliases(11, newVector);
    CHECK(status == true);

    resultsM = DIGITAL.TestPattern(StringS("SubsetPinsEdit2"), false, TM_PASS);

    // save the pattern uno file and make sure it is the same as original pattern

    // save the changes to the pattern
    auto fileptr = FileAPI::OFileStream("Saved_SubsetPinsPat.uno");
    CHECK_ABORT_FAIL(fileptr != nullptr);

    // Save the pattern file
    const char *unisonString(ObjectProcess::getUnisonString());
    *fileptr << unisonString;
    vpat->SavePattern(fileptr, 0);

    // diff the original pattern and the saved pattern
    
    std::string diffCmd;

    // remove the syntax revision from the compare
    diffCmd.clear();
    diffCmd += "grep -v Unison:SyntaxRevision SubsetPinsEdit2.uno > tmpf1";
    status = (system(diffCmd.c_str()) == 0);
    diffCmd.clear();
    diffCmd += "grep -v Unison:SyntaxRevision Saved_SubsetPinsPat.uno > tmpf2";
    status = (system(diffCmd.c_str()) == 0);


    diffCmd += "diff -q tmp1 tmp2";
    status = (system(diffCmd.c_str()) == 0);
    CHECK(status == true);

    remove("Saved_SubsetPinsPat.uno");
    remove("tmpf1");
    remove("tmpf2");


}


/*
TEST(AliasMapError)
{
    OpVar config = OpVar::Find("FailPatSwitch");
std::cout << "FailPatSwitch = " << config.GetContent() << endl;
    if (config.Valid()) {
        config.SetContent(StringS("2"));
std::cout << "FailPatSwitch = " << config.GetContent() << endl;
//        UnitTestSetupObjects utso ("MPSA_Err");
        EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol("MPSA_Err", EV_PAT_SETUP);
        if (setup != NULL) {
            setup -> CheckAndBindPatterns(1);
        }
    }
}
*/

class EVP_TestTransObj {
public:
    EVP_TestTransObj() {}
    ~EVP_TestTransObj() {}
    void RemapPattern(EVO_PatSetup* patSetup, int row);
   
private:

};

int getSyncRefs(PatternLV& generic_patlv, int verbose){
    std::map<int, std::vector<std::pair<int,int> > > sync_ref_usages;
    generic_patlv.GetSyncRefUsages(sync_ref_usages);
    int syncRefs = 0;
    
    std::map<int, std::vector<std::pair<int,int> > >::iterator itr_map(sync_ref_usages.begin()), etr_map(sync_ref_usages.end());
    for( ; itr_map != etr_map; ++itr_map) {
        int syncref_id(itr_map->first);
        if (verbose)
            std::cout << "syncRef ID: " << syncref_id << std::endl;
        std::vector<std::pair<int,int> > usage_vec(itr_map->second);
        std::vector<std::pair<int,int> >::iterator itr_vec(usage_vec.begin()), etr_vec(usage_vec.end());
        for( ; itr_vec != etr_vec; ++itr_vec) {
            int vector_offset(itr_vec->first);
            if (verbose)
                std::cout << "offset: " << vector_offset << std::endl;
            ++syncRefs;
        }
    }
    if (verbose)
        std::cout << "syncRefs: " << syncRefs << std::endl;
    return syncRefs;
}

void EVP_TestTransObj::RemapPattern(EVO_PatSetup* patSetup, int row)
{
    IMPORT_UT_CONTEXT();
        
    std::string pmapName = patSetup->GetNamespace();
    pmapName += "__pm";
    EVO_PatternMap *pmap = (EVO_PatternMap*) TR_FindSymbol (pmapName.c_str(), EV_PATTERN_MAP);
    CHECK(pmap != NULL);
    pmap->RequestRemap(0);
}

TEST(TestSyncRefDirty)
{
    cout << endl
         << "-------------------------------" << endl
         << "  Performing TestSyncRefDirty  " << endl
         << "-------------------------------" << endl;
    
    EVO_PatSetup* patsetup = (EVO_PatSetup*)TR_FindSymbol("DigPatSetup");
    CHECK(patsetup != NULL);
    //    patsetup->CheckAndBindPatterns(true);


    UnitTestSetupObjects setup ("Test1__0", "ACMask", "DCMask", "FuncLevels", "DigPatSetup");
    CHECK(setup.Valid());
    if (!setup.Valid()) return;
    DIGITAL.SetTimeout(10);
    PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;


    EVP_TestTransObj testObj;

//---------------------------------------------------------------------------------------------------------- 

    // Translate should pass
    resultsM = DIGITAL.TestPattern(StringS("SyncRef_Pat"), false, TM_PASS);

    EVO_TIPattern *vpat = (EVO_TIPattern*) TR_FindSymbol ( "SyncRef_Pat", EV_TI_PATTERN);
    CHECK(vpat != NULL);
    
    PatternLV* generic_patlv = vpat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);

    int syncRefs = 9;

    // Translate should pass
    resultsM = DIGITAL.TestPattern(StringS("SyncRef_Pat"), false, TM_PASS);

    //check the syncref usages before and changes are made
    CHECK(getSyncRefs(*generic_patlv, 0) == syncRefs);
    
    //add sync ref
    //this should cause the dirty bit to be set
    generic_patlv->SetSyncRefs(7,"T  ");
    generic_patlv->SetSyncRefs(6,"T  ");
    generic_patlv->SetSyncRefs(5,"T  ");
    
    //check the syncref usages after adding triggers to the pattern
    CHECK(getSyncRefs(*generic_patlv, 0) == (syncRefs + 3));
    
    // save the changes to the pattern
    auto fileptr = FileAPI::OFileStream("Saved_SyncRef_Pat.uno");
    CHECK_ABORT_FAIL(fileptr != nullptr);

    // Save the pattern file
    const char *unisonString(ObjectProcess::getUnisonString());
    *fileptr << unisonString;
    vpat->SavePattern(fileptr, 0);

    // force the mapping of the pattern to happen again, reread the upf file, the upf file should
    // now have GX translation count 2, D96 translation count 1
    testObj.RemapPattern(patsetup, 0);

    EVO_PatSetup::CheckAndBindPatterns(true);
    
    //find the pattern
    EVO_TIPattern *vpat2 = (EVO_TIPattern*) TR_FindSymbol ( "SyncRef_Pat", EV_TI_PATTERN);
    CHECK(vpat2 != NULL);
    
    //get the generic symbol
    generic_patlv = vpat2->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);

    // Translate should pass
    std::cout << std::endl << "Test pattern after modify" << std::endl;
    resultsM = DIGITAL.TestPattern(StringS("SyncRef_Pat"), false, TM_PASS);
    
    //check the syncrefusages
    CHECK(getSyncRefs(*generic_patlv, 0) == (syncRefs + 3));
    
    //reset syncrefs
    generic_patlv->SetSyncRefs(7,"   ");
    generic_patlv->SetSyncRefs(6,"   ");
    generic_patlv->SetSyncRefs(5,"   ");
    
    // save the changes to the pattern
    fileptr = FileAPI::OFileStream("Saved_SyncRef_Pat.uno");
    CHECK_ABORT_FAIL(fileptr != nullptr);

    // Save the pattern file
    const char *unisonString2(ObjectProcess::getUnisonString());
    *fileptr << unisonString;
    vpat2->SavePattern(fileptr, 0);

    remove("Saved_SyncRef_Pat.uno");
}


TEST(TestScanPatSave)
{
    cout << endl
         << "-------------------------------" << endl
         << "  Performing TestScanPatSave   " << endl
         << "-------------------------------" << endl;
    
    EVO_PatSetup* patsetup = (EVO_PatSetup*)TR_FindSymbol("VPSA");
    CHECK(patsetup != NULL);
    //    patsetup->CheckAndBindPatterns(true);


    UnitTestSetupObjects setup ("Test1__0", "ACMask", "DCMask", "FuncLevels", "VPSA");
    CHECK(setup.Valid());
    if (!setup.Valid()) return;

    DIGITAL.SetTimeout(10);
    PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;

    resultsM = DIGITAL.TestPattern(StringS("VScanPatSaveIssue"), false, TM_PASS);


    // test scan pattern with chain length ending on mod 0 boundary

    EVO_TIPattern *scan_pat = (EVO_TIPattern*) TR_FindSymbol ( "VScanPatSaveIssue", EV_TI_PATTERN);
    CHECK(scan_pat != NULL);
    
    PatternLV* generic_patlv = scan_pat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);



    EVP_TestTransObj testObj;

    std::string origVector = "HHLHHHHH 11011111 HHLHHHHH 11011111";
    std::string vectorData;
    bool status = generic_patlv->GetVectorAliases(3, vectorData);
    CHECK(status == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(vectorData.c_str(), origVector.c_str()) == 0);

    // modify an alias to make the pattern dirty
    std::string newVector = "LHLHHHHH 11011111 HHLHHHHH 11011111";
    status = generic_patlv->SetVectorAliases(3, newVector);
    CHECK(status == true);
    

//---------------------------------------------------------------------------------------------------------- 



    
    // save the changes to the pattern
    auto fileptr = FileAPI::OFileStream("Saved_VScanPatSaveIssues.uno");
    CHECK_ABORT_FAIL(fileptr != nullptr);

    // Save the pattern file
    const char *unisonString(ObjectProcess::getUnisonString());
    *fileptr << unisonString;
    scan_pat->SavePattern(fileptr, 0);


    // change the vetor back and save the changes
    status = generic_patlv->SetVectorAliases(3, vectorData);
    CHECK(status == true);

    // save the changes to the pattern
    auto fileptr2 = FileAPI::OFileStream("Mod_VScanPatSaveIssues.uno");
    CHECK_ABORT_FAIL(fileptr2 != nullptr);

    // Save the pattern file
    *fileptr2 << unisonString;
    scan_pat->SavePattern(fileptr2, 0);

    // compare mod file to the original file
     
    std::string diffCmd;

    // remove the syntax revision from the compare
    diffCmd.clear();
    diffCmd += "grep -v Unison:SyntaxRevision Mod_VScanPatSaveIssues.uno > tmp1";
    status = (system(diffCmd.c_str()) == 0);
    diffCmd.clear();
    diffCmd += "grep -v Unison:SyntaxRevision VScanPatSaveIssue.uno.orig > tmp2";
    status = (system(diffCmd.c_str()) == 0);


    diffCmd += "diff -q tmp1 tmp2";
    status = (system(diffCmd.c_str()) == 0);
    CHECK(status == true);

    remove("Saved_VScanPatSaveIssues.uno");
    remove("Mod_VScanPatSaveIssues.uno");
    remove("tmp1");
    remove("tmp2");
}

TEST(IncSyncRef)
{

    cout << endl
         << "-------------------------------" << endl
         << "  Performing IncSyncRef        " << endl
         << "-------------------------------" << endl;

    UnitTestSetupObjects setup ("Test2__0", "ACMask", "DCMask", "FuncLevels", "SubsetPinsPS", "SimpleSync");

    PinML  vi_pin("VDD");
    StringS pattern_name("SubsetPinsEdit");

    Pattern pat(pattern_name);
    if (pat.Valid()) {
        bool found = false;
        int idx = 0;
        for (int i = 0; i < pat.GetNumberOfSyncRefs(); ++i) {
            StringS ref = pat.GetSyncRefName(i);
            if (ref == "MySync") {
                found = true;
                idx = i;
                break;
            }
        }

        CHECK_EQUAL(found, false);
        if (!found) {
            pat.AddSyncRefName("MySync");
        }
        
        pat.SetSyncRefInstruction(0,idx,"T");

        // This call would give an error with the SyncRef not existing before the fix for SPR190979
        DIGITAL.ConnectSyncRefs(pattern_name);
        VI.ConnectMeasureTrigger(vi_pin,VI_TRIGGER_START,"MySync");
        
        VI.StartMeasure(vi_pin,VI_MEASURE_I,VI_MEASURE_AVERAGE,100_mA,100,10_us);
        TMResultM result = DIGITAL.TestPattern(pattern_name);
        VI.Wait(vi_pin);
        
        FloatM1D samples;
        VI.ReadMeasureAverage(vi_pin, samples, 75_mA);
    }
}

TEST(DefSubsetPins_SyncRef) // this test block is for spr 192230
{

    cout << endl
         << "----------------------------------" << endl
         << "  Performing DefSubsetPins_SyncRef" << endl
         << "----------------------------------" << endl;

    const PinML vi_pin("VDD");
    const std::vector<StringS> syncRefs = {"Sync1", "Sync2"};
    const std::vector<StringS> triggers = {"  ", "T ", " T", "TT"};
    const StringS pattern_name("DefSubsetPins_SyncRef_Pat");
    Pattern pat(pattern_name);
    if (pat.Valid()) {
        EVO_TIPattern *vpat = (EVO_TIPattern*)TR_FindSymbol("DefSubsetPins_SyncRef_Pat", EV_TI_PATTERN);
        CHECK(vpat != NULL);

        PatternLV* generic_patlv = vpat->GetGenericPatternLVI(0);
        CHECK(generic_patlv != NULL);

        const int numbSyncRefs = 4;
        // getSyncRefs(*generic_patlv, 0) will return 0, because the SyncRefs not existing before the fix for SPR192230
        CHECK(getSyncRefs(*generic_patlv, 0) == numbSyncRefs);

        // pat.GetNumberOfSyncRefs() will return 0 before the fix for SPR192230
        for (int i = 0; i < pat.GetNumberOfSyncRefs(); ++i) {
            CHECK_EQUAL(pat.GetSyncRefName(i), syncRefs[i]);
        }

        // all of pat.GetSyncRefInstructions() will return "  "(two spaces) before the fix for SPR192230
        for (int i = 0; i < pat.GetNumberOfVectors(); ++i) {
            CHECK_EQUAL(pat.GetSyncRefInstructions(i), triggers[i]);
        }
    }
}