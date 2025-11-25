// ***************************************************************************** 
// File:     XSPatternLoaderTestLIB.cpp
// Header:   
// Created:  6/12/2015 Gary Tellgren
// ***************************************************************************** 

#define TPA 1   // required to pick up definition of evReg
#include <RegHandler.hxx>
#undef TPA
#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif

#include "rtts_stubs.h"
#include "dev/UTLDigitalSupport.h"
#include "XS_MicroInstObj.h"
#include "XS_WFCompiler.h"
#include "XS_TimesetLookup.h"
#include "TIPattern.hxx"
#include "WFTData.hxx"
#include "utility_macros.h"
#include "unit_test/LtxUtso.h"
#include "digital/global_xs_digital/xs_digital.h"
#include "XS_DSPSend.h"
#include "EVP_IdLookup.hxx"


using namespace std;
using namespace XS;
using namespace UTL;
using namespace XSPatWS;



enum checkType_t {
    CheckAllVecs,
    CheckRandomSampleVecs,   // vecs at block boundaries + random locations
    CheckSpecificVecs,
};

enum patType_t {
    PAT_CPM,
    PAT_DPM,
    PAT_BOTH,
    PAT_KAP,
};

struct PatternLoadInfoStruct {
    char PatName[256];
    patType_t patType;
    bool ExpectedResult;
    checkType_t patCheckType;
    int SamplesPerBlock;
    int numSpecifcVecs;
    int vecsToCheck[40];
    
};


enum XSEditOp {
    EditInsertVec,
    EditDeleteVec,
    EditVector,
    EditDeleteLabels,
    EditAddLabel,
    EditSavePattern,
    EditRemapPattern,
    EditNone,
};


struct PatEditOperation {
    XSEditOp     Operation;
    int          vecOffset;
    int          numVecs;
    const char*  vectorAliases;
    const char*   microInstr;
    const char*  wftRef;
    patType_t    modPatType;
    bool         expectPass;
    bool         Translate;
    int          incCount;
};

struct PatEditStruct {
    PatternLoadInfoStruct patData;
    unsigned              startCount;
    int                   numEdits;
    PatEditOperation      PatOperation[60];
};




PatEditStruct PatternLoaderX1Pats[] = {
    { { "DpmX1Simple", PAT_DPM, true, CheckAllVecs, -1}, 503747, 1,
      { EditNone, 0, 1, NULL, NULL,  NULL, PAT_DPM, true, true},
    },
    { { "DpmX1Multi" , PAT_DPM, true, CheckAllVecs, -1}, 96, 1, 
      { EditNone, 0, 1, NULL, NULL,  NULL, PAT_DPM, true, true},
    },
    { { "DpmX1Fail"  , PAT_DPM, false, CheckAllVecs, -1}, 24, 1,
      { EditNone, 0, 1, NULL, NULL,  NULL, PAT_DPM, false, true},
    },
    { { "Dpm8192VecsX1"  , PAT_DPM, true, CheckAllVecs, -1}, 8192, 1,
      { EditNone, 0, 1, NULL, NULL,  NULL, PAT_DPM, true, true},
    },
    { { "DpmX1HWComp", PAT_DPM, true, CheckRandomSampleVecs, 100}, 9087, 1,
      { EditNone, 0, 1, NULL, NULL,  NULL, PAT_DPM, true, true},
    },
        { { "CpmX1Simple", PAT_CPM, true, CheckAllVecs, -1}, 10755932, 1,
    //    { { "CpmX1Simple", PAT_CPM, true, CheckAllVecs, -1}, 10100576, 1,
      { EditNone, 0, 1, NULL, NULL,  NULL, PAT_CPM, true, true},
    },
    { { "CpmDpmX1", PAT_BOTH,  true, CheckAllVecs, -1}, 6434, 1,
      { EditNone, 0, 1, NULL, NULL,  NULL, PAT_BOTH, true, true},
    }
    /*
    { "DpmX1_1M"   , Pat_DPM, true, CheckRandomSampleVecs, 100},
    { "DpmX1_2M"   , Pat_DPM, true, CheckRandomSampleVecs, 200},
    { "DpmX1_4M"   , Pat_DPM, true, CheckRandomSampleVecs, 400},
    { "DpmX1_8M"   , Pat_DPM, true, CheckRandomSampleVecs, 800},
    */
};
const unsigned int NumX1Pats = sizeof(PatternLoaderX1Pats) / sizeof(PatEditStruct);


PatEditStruct PatternLoaderX1OnePinPats[] = {
    { { "CpmX1OnePin", PAT_CPM, true, CheckAllVecs, -1}, 587, 1,
      { EditNone, 0, 1, NULL, NULL,  NULL, PAT_CPM, true, true},
    }
};
const unsigned int NumX1OnePinPats = sizeof(PatternLoaderX1OnePinPats) / sizeof(PatEditStruct);



PatEditStruct PatternLoaderX2Pats[] = {
    { { "DpmX2Simple", PAT_DPM, true, CheckAllVecs, -1}, 656/2, 1,
      { EditNone, 0, 1, NULL, NULL,  NULL, PAT_DPM, true, true},
    },
    { { "DpmX2Multi" , PAT_DPM, true, CheckAllVecs, -1}, 96/2, 1,
      { EditNone, 0, 1, NULL, NULL,  NULL, PAT_DPM, true, true},
    },
    { { "DpmX2Fail"  , PAT_DPM, false, CheckAllVecs, -1}, 458/2, 1,
      { EditNone, 0, 1, NULL, NULL,  NULL, PAT_DPM, false, true},
    },
    { { "CpmX2Simple", PAT_CPM,  true, CheckAllVecs, -1}, 3044/2, 1,
      { EditNone, 0, 1, NULL, NULL,  NULL, PAT_CPM, true, true},
    },
    { { "CpmDpmX2",    PAT_BOTH, true, CheckAllVecs, -1}, 1980, 1, 
      { EditNone, 0, 1, NULL, NULL,  NULL, PAT_BOTH, true, true},
    }
    /*
    { "DpmX1_1M"   , Pat_DPM, true, CheckRandomSampleVecs, 100},
    { "DpmX1_2M"   , Pat_DPM, true, CheckRandomSampleVecs, 200},
    { "DpmX1_4M"   , Pat_DPM, true, CheckRandomSampleVecs, 400},
    { "DpmX1_8M"   , Pat_DPM, true, CheckRandomSampleVecs, 800},
    */
};
const unsigned int NumX2Pats = sizeof(PatternLoaderX2Pats) / sizeof(PatEditStruct);

PatEditStruct PatternLoaderX2OnePinPats[] = {
    {{ "CpmX2OnePin",  PAT_CPM, true, CheckAllVecs, -1}, 3044/2, 1,
      { EditNone, 0, 1, NULL, NULL,  NULL, PAT_CPM, true, true},
    }
};
const unsigned int NumX2OnePinPats = sizeof(PatternLoaderX2OnePinPats) / sizeof(PatEditStruct);


PatEditStruct PatternLoaderX1DspSendPats[] = {
    { { "ParallelDspSendX1", PAT_CPM, true, CheckAllVecs, -1}, 507, 1,
      { EditNone, 0, 1, NULL, NULL,  NULL, PAT_CPM, true, true},
    }
};

PatEditStruct PatternLoaderX2DspSendPats[] = {
    { { "ParallelDspSendX2", PAT_CPM, true, CheckAllVecs, -1}, 315, 1,
      { EditNone, 0, 1, NULL, NULL,  NULL, PAT_CPM, true, true},
    }
};

PatEditStruct PatternLoaderX1RegSendPats[] = {
    { { "ParallelRegSendX1", PAT_CPM, true, CheckAllVecs, -1}, 152, 1,
      { EditNone, 0, 1, NULL, NULL,  NULL, PAT_CPM, true, true},
    },
};

PatEditStruct PatternLoaderX2RegSendPats[] = {
    { { "ParallelRegSendX2", PAT_CPM, true, CheckAllVecs, -1}, 56, 1,
      { EditNone, 0, 1, NULL, NULL,  NULL, PAT_CPM, true, true},
    },
};






PatternLoadInfoStruct PatternLoaderX1IncrementalEditPats[] = {
    { "CpmX1Ovl6", PAT_CPM, true, CheckAllVecs, -1}
};
const unsigned int NumX1IncrementalEditPats = sizeof(PatternLoaderX1IncrementalEditPats) / sizeof(PatternLoadInfoStruct);


//  X1 CPM overlay tests. To do the CPM overlay test patterns of the following CPM sizes will be created
//  and used in various combinations in a bursts:
//
//  800, 1444, 1223, 555, 223, 21, 755, 124
//
//  CpmOvPat1 - 754
//  CpmOvPat2 - 1396
//  CpmOvPat3 - 1223
//  CpmOvPat4 - 555
//  CpmOvPat5 - 223
//  CpmOvPat6 - 21
//  CpmOvPat7 - 355
//  CpmOvPat8 - 124
//
//  these patterns will be overlayed into CPM using 3 different bursts
//
//     CpmOvlTh1(3928)   CpmOvlTh2(3951)   CpmOvlTh3 (3741)
//    +----------------+-----------------+-----------------+
//    |                |                 |CpmOvPat6(21)    |
//    |                |                 +-----------------|
//    | CpmOvPat1(754) |                 |                 |
//    |                |                 |CpmOvPat5(223)   |
//    |                | CpmOvPat3(1223  +-----------------|
//    +----------------|                 |                 |
//    |                |                 |                 |
//    |                |                 |CpmOvPat3 - 1223 |
//    |                |                 |                 |
//    |                +-----------------|                 |
//    |                | CpmOvPat5(223)  |                 |
//    | CpmOvPat2(1396)|                 |                 |
//    |                +-----------------|                 |
//    |                |                 |-----------------|
//    |                | CpmOvPat1(754)  |                 |
//    |                |                 | CpmOvPat1(754)  |
//    |                |                 |                 |
//    +----------------|-----------------+                 |
//    |                |                 |-----------------|
//    |                |                 |                 |
//    |                |                 | CpmOvPat8(124)  |
//    |                |                 |-----------------|
//    | CpmOvPat3(1223)|                 |                 |
//    |                |CpmOvPat2(1396)  |                 |
//    |                |                 |                 |
//    |                |                 |                 |
//    |                |                 |CpmOvPat2(1396)  |
//    |                |                 |                 |
//    +----------------|                 |                 |
//    |                |                 |                 |
//    | CpmOvPat4(555) +-----------------+                 |
//    |                |                 |-----------------| 
//    +----------------|                 |
//    |                |                 |
//    +----------------|-----------------+-----------------|
//    

struct CpmOverLayLoadInfoStruct {
    char BurstName[256];
    bool ExpectedBurstResult;
    int NumPatterns;
    PatternLoadInfoStruct PatInfo[6];
};


CpmOverLayLoadInfoStruct CpmOverlayData[] = {
    { "CpmOvlTh1", true,  4,
        {
	    { "CpmX1Ovl1", PAT_CPM, true, CheckAllVecs, -1},
	    { "CpmX1Ovl2", PAT_CPM, true, CheckAllVecs, -1},
	    { "CpmX1Ovl3", PAT_CPM, true, CheckAllVecs, -1},
	    { "CpmX1Ovl4", PAT_CPM, true, CheckAllVecs, -1},
	},
    },
    { "CpmOvlTh2", true, 4,
        {
	    { "CpmX1Ovl3", PAT_CPM, true, CheckAllVecs, -1},
	    { "CpmX1Ovl5", PAT_CPM, true, CheckAllVecs, -1},
	    { "CpmX1Ovl1", PAT_CPM, true, CheckAllVecs, -1},
	    { "CpmX1Ovl2", PAT_CPM, true, CheckAllVecs, -1},
	},
    },
    { "CpmOvlTh3", true, 6,
        {
	    { "CpmX1Ovl6", PAT_CPM, true, CheckAllVecs, -1},
	    { "CpmX1Ovl5", PAT_CPM, true, CheckAllVecs, -1},
	    { "CpmX1Ovl3", PAT_CPM, true, CheckAllVecs, -1},
	    { "CpmX1Ovl1", PAT_CPM, true, CheckAllVecs, -1},
	    { "CpmX1Ovl8", PAT_CPM, true, CheckAllVecs, -1},
	    { "CpmX1Ovl2", PAT_CPM, true, CheckAllVecs, -1},
	},
    },
    { "CpmOvlTh1", true,  4,
        {
	    { "CpmX1Ovl1", PAT_CPM, true, CheckAllVecs, -1},
	    { "CpmX1Ovl2", PAT_CPM, true, CheckAllVecs, -1},
	    { "CpmX1Ovl3", PAT_CPM, true, CheckAllVecs, -1},
	    { "CpmX1Ovl4", PAT_CPM, true, CheckAllVecs, -1},
	},
    },
};

const unsigned int NumCpmOverlays = sizeof(CpmOverlayData) / sizeof(CpmOverLayLoadInfoStruct);

struct PatternTriggersStruct {
    std::string setupName;
    std::string testGroupName;
    PatternLoadInfoStruct patterns[3];
};

PatternTriggersStruct PatternTriggersData[] = {
    { 
        "SetupFmtUnX1", "FmtUnX1", 
        {
            { "CpmX1Triggers1", PAT_CPM, true, CheckAllVecs, -1},
            { "CpmX1Simple", PAT_CPM, true, CheckAllVecs, -1},
            { "CpmX1Triggers1", PAT_CPM, true, CheckAllVecs, -1},
        },
    },
    {
        "SetupFmtUnX2", "FmtUnX2", 
        {
            { "CpmX2Triggers1", PAT_CPM, true, CheckAllVecs, -1},
            { "CpmX2Simple", PAT_CPM, true, CheckAllVecs, -1},
            { "CpmX2Triggers1", PAT_CPM, true, CheckAllVecs, -1},
        },
    },
};

const unsigned int NumTriggers = sizeof(PatternTriggersData) / sizeof(PatternTriggersStruct);

////////////////////////////////////////////////////////////////////////////////
bool usePins(PinML pins)
{
    bool result = false;

    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    utl_HWAttr hwTypes = ipins.GetHWTypes();

    if (pins.GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
    {
        result |= hwTypes.Contains(XS_DIGITAL_DRIVER::GetFX1HWType());
        result |= hwTypes.Contains(XS_DIGITAL_DRIVER::GetFX2HWType());
        result |= hwTypes.Contains(XS_DIGITAL_DRIVER::GetFXHVHWType());
        result |= hwTypes.Contains(XS_DIGITAL_DRIVER::GetFXHSHWType());
    }
    return result;
}

#if DEBUG

unsigned int getTotalCycleCountFunc(const PinML &pins)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
    int error_code;
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        int tch = (*it1).GetInstance();
        int ret =tr_read_int(TPA_0, TSTCB, ~tch, &error_code); 
        if ((ret > 0) && (ret < TR_NO_INT))
            return ret;
    }
    return 0;
}

#endif
// ***************************************************************************** 

// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1075, 0, 100))); // FVLB2
}

static bool DBDone = false;

TEST(Initialize)		// This test needs to be the second test
{
    static int dig_slots[] = { 13, 14, 15, 16, 18, 19, 20, 21, 45, 46, 47, 48, 50, 51, 52, 53,
                               77, 78, 79, 80, 82, 83, 84, 85, 109, 110, 111, 112, 114, 115, 116, 117 };


    printf("in Initialize \n");
    if (DBDone == false) {
        BoolS slot_valid;
        StringS DB = "Site1_____";
        for (int ii = 0; ii < sizeof(dig_slots)/sizeof(dig_slots[0]); ii++) {
            BoardInfoStruct bd = SYS.TesterBoardInfo(TESTHEAD_CRATE, dig_slots[ii], slot_valid);
            if (slot_valid == true) {
                if (bd.PartName == "TH_PECFX")
                    DB[6] = '1';
                else if (bd.PartName == "TH_PECFX2")
                    DB[7] = '2';
                else if (bd.PartName == "TH_PECHV")
                    DB[8] = 'V';
                else if (bd.PartName == "TH_PECHS")
                    DB[9] = 'S';
            }
        }
        Adapterboard AB(DB);
        if (AB.Valid()) {
            BaseSymbol *symb = TR_FindSymbol((const char *)DB);
            if (symb != NULL) {
                EV_CURTP -> SetActiveLoadboard(symb);
                std::cout << "Setting Adapterboard to " << DB << std::endl;
                DBDone = true;
            }
        }
    }
    CHECK(DBDone == true);
    PinML pins("PinFilter");
    DLOG.Functional(pins, TM_PASS, UTL_VOID, "Pass", UTL_VOID, 10, ER_FAIL);
}



// Check the contents of the DPM memory vs the instrument PatternLV WorkSpace to verify the
// pattern was loaded correctly.
void CheckDpmPattern(XS_PatternLV *dpatlv, 
		     int domainId,
		     XS_TimeSetLookup* timeset_lookup, 
		     UTLSrcPatVarSupport& src_patlv,
		     const PatternLoadInfoStruct& patData)
		     
{
    IMPORT_UT_CONTEXT();
    bool status = true;
    int LoadAddr = dpatlv->GetPhysicalAddr();
    int dataRatio = dpatlv->GetDataRatio();

    const std::vector<unsigned8> &periods = timeset_lookup->GetPeriodLTSAddress(UTLDigitalSlice(dpatlv->GetDigitalSlice()));
    const unsigned8 *pts_addr_array = periods.empty() ? NULL : &periods[0];
    CHECK_ABORT_FAIL(pts_addr_array != NULL);

    std::vector<int> ltogVecId = src_patlv.GetLVectorIdToVectorIdLookup();
    
    XS_PatternWorkSpace* xs_ws = dpatlv->GetWSPtr();
    if (xs_ws == NULL) {
	dpatlv->OpenSession(XS_WS_RND);
        xs_ws = dpatlv->GetWSPtr();
    }
    
    CHECK_ABORT_FAIL(xs_ws != NULL);
    int num_blocks = xs_ws->GetNumBlocks();
    int block_offset = 0;
    int block_size = 0;
    for (int block = 0; block < num_blocks; block++) {
	block_offset = xs_ws->GetBlockOffset(block);
	block_size = xs_ws->GetBlockSize(block);
	std::vector<int> checkLocs;
	if (patData.patCheckType == CheckAllVecs) {
	    for (int checkloc = block_offset; checkloc < block_offset+block_size; checkloc++)
		checkLocs.push_back(checkloc);
	}
        else if (patData.patCheckType == CheckSpecificVecs)
        {
            for (int i = 0; i < patData.numSpecifcVecs; i++)
                checkLocs.push_back(patData.vecsToCheck[i]);
        }
        else
        {
	    // add checks for first 5 vectors of the block
	    for (int checkloc = block_offset; checkloc < block_offset+5 && checkloc < block_offset+block_size; checkloc++)
		checkLocs.push_back(checkloc);

	    // add checks for last 5 vectors of the block
	    for (int checkloc = block_offset+block_size-1; checkloc >= 0 && checkloc > block_offset+block_size-6; checkloc--)
		checkLocs.push_back(checkloc);


	    int numSamples = 0;
	    int vecOffset = (block_size-3) / patData.SamplesPerBlock;
	    if (vecOffset == 0 || vecOffset== 1) {
		vecOffset = 1;
		numSamples = block_size-3;
	    }
	    else {
		numSamples = patData.SamplesPerBlock;
		if (vecOffset & 0x1 == 0)
		    vecOffset = vecOffset-1;
	    }

	    // add checks for_ SamplesPerBlock number of random vectors to check in the block
	    int sampleLoc = block_offset+3;
	    for (int numRandomSamples = 0; numSamples < patData.SamplesPerBlock; numRandomSamples++) {
		checkLocs.push_back(sampleLoc);
		sampleLoc += vecOffset;
	    }
	}

	int32 regData0, regData1;
	int error_code;
	std::map<int, int> LVecidToPLTSA;
	std::map<int, int>::iterator lvecidIter;

	// check the requested locations for this block
	std::vector<int>::iterator locIter;
	for (locIter = checkLocs.begin(); locIter != checkLocs.end(); locIter++) {
	    int offset = *locIter;
	    int vectorAddress = LoadAddr+offset;
	    int shift_value = (3 - (vectorAddress % 4)) * 8;

	    // check the period timeset
	    int pts_ws = -1;
	    int lvecid = xs_ws->GetVectorId(offset);
	    lvecidIter = LVecidToPLTSA.find(lvecid);
	    if (lvecidIter == LVecidToPLTSA.end()) {
		int gvecid = ltogVecId[lvecid];
		EVP_VectorID vectorid(gvecid);
		int lrefid =  vectorid.GetWFTNameIdValue();
		pts_ws = pts_addr_array[lrefid];
		LVecidToPLTSA[lvecid] = pts_ws;
	    }
	    else {
		pts_ws = lvecidIter->second;
	    }


	    tr_write_int(DPASTR, ~0, vectorAddress, TR_SECURITY_CODE);	 
	    regData0 = tr_read_int(TPA_0, TSDLTSA, ~0, &error_code);

					
	    int32 pts_hw = (regData0 >> shift_value) & 0x3f;
	    CHECK(pts_hw == pts_ws);


	    //int microAddr = vectorAddress;
	    bool readInsr = true;
	    if (dataRatio == 2) {
		// in evX2 mode the micro-instructions are only on half the workpsace
		// vectors at mod 2 offsets (there are 1/2 the number of micro-instructons
		// as vector data, 1 tester cycle has 1 instruction and 2 tester vectors.
		// get the locations for the micro-instruction
		//microAddr = LoadAddr + offset/2;
		if ((offset %2) != 0)
		    // only check the instructions for the even vector offsets.
		    readInsr = false;
	    }

	    if (readInsr) {
		// check the micro-instruction
		XSmicro_instr_id microid;
		xs_ws->GetMicroInstId(offset);
		microid.data = xs_ws->GetMicroInstId(offset);
		const XSPatternMicroInstrData* xsmico = dpatlv->GetMicroInstData(microid);
		CHECK(xsmico != NULL);
		
		regData0 = tr_read_int(TPA_0, DPAIM0, ~0, &error_code);
		regData1 = tr_read_int(TPA_0, DPAIM1, ~0, &error_code);
		int rptLSB = (regData0 >> shift_value) & 0x3f;
		int rptMSB = (regData1 >> shift_value) & 0x1f;
		int lsfsRptValue = (rptMSB << 6) | rptLSB;
		
		if (xsmico->GetInstr() == EVi_VX6_RPT) {
		    int ws_rpt_value = xsmico->GetValue();
		    int ws_lsfr_rpt_value = XS_DpmMicroInstObj::GetRandomRepeat (ws_rpt_value-1);
		    CHECK_EQUAL(ws_lsfr_rpt_value, lsfsRptValue);
		    if (ws_lsfr_rpt_value != lsfsRptValue)
			std::cout << "--FAIL-- vecOffset = " << offset << " DPAIM not loaded corectly" << std::endl;
		}
		else
		    CHECK_EQUAL(0, lsfsRptValue); 
	    }
		
	    // check the vector_data
	    UTL::PinML patternPins = dpatlv->GetPatternPins(); 
	    utl_IPinMLIter pinItr;
	    bool displayedFailLoc = false;
	    if (patternPins.Valid()) {
		utl_IPinML ipins = UTL_GetInternalPinML(patternPins);
		// Disable NULL_PINS and pins not of this hwType
		ipins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());

		for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr) {
		    for (utl_IPinMLIter pinItr = ipins.Begin(*siteItr); !pinItr.End(); pinItr++) {
			unsigned32 site_bit = 1<<*siteItr;
			int pin_pgid = (*pinItr).GetPgid();
			
			std::vector<int> LtoGCellids = src_patlv.GetLCellIdToCellIdLookup(pin_pgid);
			int16 cellid = xs_ws->GetCellId(offset, pin_pgid);
			
			// lopp through sites to get number imodes for different sites
			
			int imode = timeset_lookup->GetIMode(pin_pgid, (*pinItr).GetSite());
                        const XS_PinLUData &lu_data = timeset_lookup->GetLTSAddress(pin_pgid, EV_PIN_PEC_MODE_DATA(imode));
                        int numCells = lu_data.LU.size();
                        const unsigned8 *lts_addr_array = &lu_data.LU[0];

			int ws_ltsa = lts_addr_array[LtoGCellids[cellid]];
			int channel = pinItr->GetInstance();

			tr_write_int(DPASTR, ~channel, vectorAddress, TR_SECURITY_CODE);	 
			regData0 = tr_read_int(TPA_0, FADPM, ~channel, &error_code);
			int vecDataFieldOffset = 0;
			int tsLtsa = 0;

			if (imode == EV_PIN_PEC_MODE_FX2_8CH) {
			    vecDataFieldOffset = (7 - (vectorAddress % 8)) * 4;
			    tsLtsa = (regData0 >> vecDataFieldOffset) & 0x7;
			    ws_ltsa &= 0x7;
			}
			else {
			    vecDataFieldOffset = (3 - (vectorAddress % 4)) * 8;
			    tsLtsa = (regData0 >> vecDataFieldOffset) & 0x3f;
			}
			if (displayedFailLoc == false && ws_ltsa != tsLtsa)
			    std::cout << "--FAIL-- vecOffset = " << offset << " FADPM not loaded corectly" << std::endl;
			CHECK_EQUAL(ws_ltsa, tsLtsa);

		    }
		}
				    
	    }
	    
	}
    }
}

enum MicroRegName_t {
    IGINS_MicroReg,
    IGDAT_MicroReg,
    DPACM_MicroReg,
    CTCON_MicroReg,
    APGINS4_MicroReg,
    LLAINC4_MicroReg,
    LAST_MicroReg
};

struct MicroInstRegsData_t {
    bool RegContainsData[LAST_MicroReg];
    int32 Igins;
    int32 Igdat;
    int32 Dpacm;   // lda/lla address data

    int32 ctcom;  // captureRef/RegSend  instr <next/hold, IFAIL, FLOG

    int32 apgins4;  // dsp 
    int32 llainc4;  // dsp 8CH mode
};


void GetMicroInstRegData(int instOffset, const XSPatternMicroInstrData* microData, MicroInstRegsData_t& instRegs, const std::map<int, int>& resolvedAddrsMap)
{
    for (int reginst = (int)IGINS_MicroReg ; reginst < LAST_MicroReg; reginst++) instRegs.RegContainsData[reginst]= false;
    unsigned32 inst = microData->GetInstr();

    //    instRegs.RegContainsData[DPACM_MicroReg] = true;
    //    instRegs.Dpacm = 0;;

    if (inst != EVi_VX6_NOP) {
	if ((microData->GetValue() == 1) && ((XS_MicroInstObj::EVm_VX6GetType1Inst (inst) == EVi_VX6_CPM_RPT_INST) ||
					     (XS_MicroInstObj::EVm_VX6GetType1Inst (inst) == EVi_VX6_CPM_RPTP_INST))) 
	    {
		instRegs.Igins = XS_MicroInstObj::EVm_VX6GetType2Inst (inst);
		instRegs.Igdat = (microData->GetValue () & 0xFFFF);
		instRegs.RegContainsData[IGINS_MicroReg] = true;
		instRegs.RegContainsData[IGDAT_MicroReg] = true;
	    }
	else 
	    {
		instRegs.Igins = XS_MicroInstObj::EVm_VX6GetType1Inst (inst) | XS_MicroInstObj::EVm_VX6GetType2Inst (inst);
		instRegs.Igdat = XS_MicroInstObj::EVm_VX6GetType1Data (inst) | (microData->GetValue () & 0xFFFF);
		const char* labelName = microData->GetLabelName();
		if (labelName != NULL && labelName[0] != '\0') {
		    std::map<int, int>::const_iterator addrIter = resolvedAddrsMap.find(instOffset);
		    if (addrIter != resolvedAddrsMap.end()) {
			int addr = addrIter->second;
			instRegs.Igdat = addr;
		    }
		}
		instRegs.RegContainsData[IGINS_MicroReg] = true;
		instRegs.RegContainsData[IGDAT_MicroReg] = true;
	    }
    }


    /* Type 3 instruction are parsed and stuffed into instr3 */
    unsigned32 type3_inst = XS_MicroInstObj::EVm_VX6GetType3Data (microData->GetType3Instrs()) & 0xe0000000;	// Only even cycle details to be passed here
    if (type3_inst != 0) {
	int addr = 0;
	const char* labelName = microData->GetLabelName();
	if (labelName != NULL && labelName[0] != '\0' && (type3_inst & 0x80000000) == 0x80000000) {
	    // LDA instruction
	    std::map<int, int>::const_iterator addrIter = resolvedAddrsMap.find(instOffset);
	    if (addrIter != resolvedAddrsMap.end()) {
		addr = addrIter->second;
	    }
	}


	if ((microData->GetType3Instrs() & EVi_VX6_SELECT) == EVi_VX6_SELECT) 
	{
	    int selectId = microData->GetValue ();

	    XS_DSPSendMgr *sendMgr = XS_DSPSendMgr::getInstance();
	    std::vector<int> *pSegmentSel = &(sendMgr->GetDspSendSelSegments());

	    int        numSelects = pSegmentSel->size();

	    if ((selectId >= 0) && (selectId < numSelects)) 
	    {
		    int dpmPid = pSegmentSel->at(selectId);
		    addr  = XS_PatternLV::GetPidAddr (dpmPid);
	    }
	}

	instRegs.Dpacm = type3_inst | addr;
	instRegs.RegContainsData[DPACM_MicroReg] = true;	
    }
}


bool GetReolvedRefs(XS_PatternLV *cpatlv, std::map<int, int>& resolvedAddrsMap)
{


    // get the global refrences and translate there resolved addrs to TS addresses then
    // add them to the list of Addrs/ResolvedAddrs/pids
    UTLInstrPatVarSupport PatLV(cpatlv->GetPatternLVId());
    int NumRefs = 0;
    int resolvedAddr = -1;
    int dataRatio = cpatlv->GetDataRatio();

    UTLSrcPatVarSupport src_patlv = PatLV.GetSourcePatLV();
    int num_golbal_refs = src_patlv.GetNumMicroInstrRefs();
    for (int gref_index = 0; gref_index < num_golbal_refs; gref_index++) {
	const char* refname = NULL;
	int gen_offset =0;
	int gen_resolved_addr = 0;
	UTL_MicroRefType ref_type;
	UTLSrcPatVarSupport resolved_patlv = src_patlv.GetMicroInstrRef(gref_index, refname, gen_offset, gen_resolved_addr, ref_type);
	if (resolved_patlv.Valid()) {
	    int ts_offset = -1;
	    int ts_offset_pid = -1;
	    bool status = ((XS_PatternLV*)cpatlv)->ConvertGenericOffset(gen_offset, ts_offset_pid, ts_offset);
	    if (status == false) return false;

	    XS_PatternLV* resolved_xspatlv = (XS_PatternLV*)cpatlv;
	    if (resolved_patlv != src_patlv) {

		// This label is resolved in a different pattern, need to get the XS_PatternLV object
		// where this is resolved to get the resolved address

		UTLPatternSupport parent =  resolved_patlv.GetParent();
		int domain_id = PatLV.GetDomainId();
		UTLPatternType pattype = PatLV.GetPatternType();
		int data_ratio = pattype.GetDataRatio();
		
		UTLDigitalSlice digSlice(domain_id, data_ratio);
		int digitalid = UTLPatternSupport::GetDigitalTypeId("FX");
		
		UTLPatternType patType(XS_CPM_PAT, digitalid, data_ratio);
		UTLInstrPatVarSupport dest_patlv =  parent.GetTranslatedPatternVar(digSlice, patType);
		resolved_xspatlv = XS_PatternLVManager::Instance()->GetPatternLV(dest_patlv.GetID());
	    }

	    if (resolved_xspatlv == NULL) return false;
	    
	    int ts_resolved_addr = -1;
	    int ts_resolved_pid = -1;
	    status = resolved_xspatlv->ConvertGenericOffset(gen_resolved_addr, ts_resolved_pid, ts_resolved_addr);
	    if (status == false) return false;

	    resolvedAddr = resolved_xspatlv->GetPhysicalAddr()/((dataRatio > 1) ? 2 : 1) + ts_resolved_addr;
	    resolvedAddrsMap[ts_offset] = resolvedAddr;
	}
    }
    
    // now get the tester specific references (ie, labels the translator added for Loops and LDA)
    const XS_TSMicroRefTable* XSMicroRefs = cpatlv->GetXSMicroRefs();
    int num_ts_refs = (XSMicroRefs != NULL) ? XSMicroRefs->GetNumReferences() : 0;
    for (int ts_ref_index = 0; ts_ref_index < num_ts_refs; ts_ref_index++) {
	int ref_offset = 0;
	int resolved_offset = 0;
	XS_PatternLV* resolved_pat = XSMicroRefs->GetReferenceInfo(ts_ref_index, ref_offset, resolved_offset);
	if (resolved_pat == NULL) return false;
	if (resolved_pat->GetPatternContent() == XS_CPM_PAT)
	    // resolving local jmps
	    resolvedAddr = resolved_pat->GetPhysicalAddr()/((dataRatio > 1) ? 2 : 1) + resolved_offset;
	else
	    // resolving the LDA location
	    resolvedAddr = resolved_pat->GetPhysicalAddr() + resolved_offset;
	resolvedAddrsMap[ref_offset] = resolvedAddr;
    }
    return true;
}


struct ApginsData_t {
    ApginsData_t(): apginsTestValue(0), pec_mode(0) {}
    ApginsData_t(const ApginsData_t& other): apginsTestValue(other.apginsTestValue), pec_mode(other.pec_mode) {}
    ApginsData_t(int tv, int pecmode): apginsTestValue(tv), pec_mode(pecmode) {}
    int apginsTestValue;
    int pec_mode;
};


enum PinRefDataType {
    pinRefStart,
    pinRefNext,
    pinRefHold
};

void CheckPinRefs(int microAddr, 
		  int dataRatio,
		  VBitArray& PinRefUsed,
		  PinRefDataType refDataType,
		  const XSPatternMicroInstrData* xsmicro, 
		  XS_TimeSetLookup* timeset_lookup, 
		  std::map<int,  UTL::PinML>& PinsPerDspControlRef,
		  std::map<int,  UTL_ReferenceType>& RefTypePerControlRef)
    
{


    IMPORT_UT_CONTEXT();

    VBitIterator bit_iterator(PinRefUsed);

    
    while (bit_iterator.Next()) {
	int pinRefId = bit_iterator.GetBitNumber();
	UTL::PinML sendPins = PinsPerDspControlRef[pinRefId];
	utl_IPinML ipins = UTL_GetInternalPinML(sendPins);
	UTL_ReferenceType refType = RefTypePerControlRef[pinRefId];
	
	switch (refType) {

	case UTL_PAT_REF_RegSend:
	    {
		std::map<int, unsigned32> expectValuePerTC;
		std::map<int, unsigned32>::iterator expectValuePerTCIter;
		for ( SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr ) {
		    for ( utl_IPinMLIter pinItr = ipins.Begin(*siteItr); !pinItr.End(); pinItr++ ) {
			const utl_PinSRec& pinRec = (*pinItr);
			unsigned32 site_bit = 1<<*siteItr;
			int pin_pgid = (*pinItr).GetPgid();
			
			unsigned int t_pin = pinRec.GetInstance();
			if ((t_pin >= 0) && (t_pin < PINS_PER_TPA)) {
			    
			    unsigned32 v0_inc_bit = 0x10000000;
			    if (refDataType == pinRefStart)
				v0_inc_bit = 0x20000000;
			    unsigned32 test_value = (v0_inc_bit >> ((microAddr & 0x3) << 4));
			    expectValuePerTCIter = expectValuePerTC.find(t_pin);
			    if (expectValuePerTCIter == expectValuePerTC.end()) {
				expectValuePerTC[t_pin] = test_value;
			    }
			    else {
				unsigned32& testValue = expectValuePerTC[t_pin];
				testValue |= test_value;
			    }
			}
		    }
		}
		
		for (expectValuePerTCIter = expectValuePerTC.begin(); expectValuePerTCIter != expectValuePerTC.end(); expectValuePerTCIter++) {
		    
		    int channel = expectValuePerTCIter->first;
		    unsigned32 expectValue = expectValuePerTCIter->second;
		    int error_code;
		    tr_write_int(CPMPTR, ~0, microAddr, TR_SECURITY_CODE);	 
		    int ctccon_value = tr_read_int(TPA_0, CTCCON, ~channel, &error_code);
		    if (refDataType == pinRefHold)
			expectValue = 0;
		    int vec_mask = (0x30000000 >> ((microAddr & 0x3) << 4));
		    // check the next instr is set for the vec/pin
		    ctccon_value &= vec_mask;
		    
		    CHECK_EQUAL(expectValue, ctccon_value);
		}
	    }
	    break;

	case UTL_PAT_REF_DSPSend:
	    {
		std::map<int, ApginsData_t> expectValuePerTC;
		std::map<int, ApginsData_t>::iterator expectValuePerTCIter;
		for ( SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr ) {
		    for ( utl_IPinMLIter pinItr = ipins.Begin(*siteItr); !pinItr.End(); pinItr++ ) {
			const utl_PinSRec& pinRec = (*pinItr);
			unsigned32 site_bit = 1<<*siteItr;
			int pin_pgid = (*pinItr).GetPgid();
			
			unsigned int t_pin = pinRec.GetInstance();
			int imode = timeset_lookup->GetIMode(pin_pgid, (*pinItr).GetSite());
			
			if ((t_pin >= 0) && (t_pin < PINS_PER_TPA)) {
			    
			    unsigned32 v0_inc_bit = 0x00010000;
			    if ((t_pin & 0x2) > 0)
				// increment bit for channel 2
				v0_inc_bit = 0x00020000;
			    int apgins_test_value = (v0_inc_bit >> ((microAddr & 0x1) << 4));
			    if (dataRatio == 2) {
				apgins_test_value |=  v0_inc_bit >> 16;
			    }
			    int mod_pin = (t_pin & (~0x3));
			    expectValuePerTCIter = expectValuePerTC.find(mod_pin);
			    if (expectValuePerTCIter == expectValuePerTC.end()) {
				ApginsData_t apgins_data(apgins_test_value, imode);
				expectValuePerTC[mod_pin] = apgins_data;
			    }
			    else {
				ApginsData_t apgins_data = expectValuePerTC[mod_pin];
				apgins_data.apginsTestValue |= apgins_test_value;
				expectValuePerTC[mod_pin] = apgins_data;
			    }
			}
		    }
		}
		
		for (expectValuePerTCIter = expectValuePerTC.begin(); expectValuePerTCIter != expectValuePerTC.end(); expectValuePerTCIter++) {
		    
		    int channel = expectValuePerTCIter->first;
		    ApginsData_t apginsData = expectValuePerTCIter->second;
		    int apgins_test_value = apginsData.apginsTestValue;
		    int pec_mode = apginsData.pec_mode;
		    int error_code;
		    bool In8PinMode = (pec_mode == EV_PIN_PEC_MODE_FX2_8CH);
		    tr_write_int(CPMPTR, ~0, microAddr, TR_SECURITY_CODE);	 
		    int apgins_value = (In8PinMode) ? tr_read_int(TPA_0, _LLAINC4, ~channel, &error_code) : tr_read_int(TPA_0, _APGINS4, ~channel, &error_code);
		    
		    if (refDataType == pinRefHold)
			apgins_test_value = 0;
		    int vec_mask = (0x000F0000 >> ((microAddr & 0x1) << 4));
		    if (dataRatio == 2)
			vec_mask |= vec_mask >> 16;
		    // check the next instr is set for the vec/pin
		    apgins_value &= vec_mask;
		    
		    CHECK_EQUAL(apgins_test_value, apgins_value);
		}


	    }
	    break;

	default:
	    break;

	}
    }
}	     

void CheckDspPinRefs(int microAddr, 
		      int dataRatio, 
		      const XSPatternMicroInstrData* xsmicro, 
		      XS_TimeSetLookup* timeset_lookup, 
		      std::map<int,  UTL::PinML>& PinsPerDspControlRef,
		      std::map<int,  UTL_ReferenceType>& RefTypePerControlRef)
{
    IMPORT_UT_CONTEXT();
    if (xsmicro->ContainsNext()) {
	// check the next instructions at microAddr
	VBitArray& nextUsed = ((XSPatternMicroInstrData*)xsmicro)->GetNextUsed();
	CheckPinRefs(microAddr, dataRatio, nextUsed, pinRefNext, xsmicro, timeset_lookup, PinsPerDspControlRef, RefTypePerControlRef);
    }
    if (xsmicro->ContainsHold()) {
	// check the hold instructions at microAddr
	VBitArray& holdUsed = ((XSPatternMicroInstrData*)xsmicro)->GetHoldUsed();
	CheckPinRefs(microAddr, dataRatio, holdUsed, pinRefHold, xsmicro, timeset_lookup, PinsPerDspControlRef, RefTypePerControlRef);
    }
    if (xsmicro->ContainsStart()) {
	// check the hold instructions at microAddr
	VBitArray& startUsed = ((XSPatternMicroInstrData*)xsmicro)->GetStartUsed();
	CheckPinRefs(microAddr, dataRatio, startUsed, pinRefStart, xsmicro, timeset_lookup, PinsPerDspControlRef, RefTypePerControlRef);
    }

}


// Check the contents of the DPM memory vs the instrument PatternLV WorkSpace to verify the
// pattern was loaded correctly.
void CheckCpmPattern(XS_PatternLV* cpatlv, 
		     int domainId,
		     XS_TimeSetLookup* timeset_lookup, 
		     UTLSrcPatVarSupport& src_patlv,
		     const PatternLoadInfoStruct& patData)
		     
{
    IMPORT_UT_CONTEXT();
    bool status = true;
    int LoadAddr = cpatlv->GetPhysicalAddr();
    int dataRatio = cpatlv->GetDataRatio();

    std::map<int, int> resolvedAddrsMap;
    bool labelStatus = GetReolvedRefs(cpatlv, resolvedAddrsMap);

    const std::vector<unsigned8> &periods = timeset_lookup->GetPeriodLTSAddress(UTLDigitalSlice(cpatlv->GetDigitalSlice()));
    const unsigned8 *pts_addr_array = &periods[0];
    CHECK_ABORT_FAIL(pts_addr_array != NULL);

    std::vector<int> ltogVecId = src_patlv.GetLVectorIdToVectorIdLookup();

    boolean PatternHasDspControlInstrs = FALSE;
    int num_dsp_refs = 0;
    int num_dsp_send_refs = src_patlv.GetNumPinReferences(UTL_PAT_REF_DSPSend);
    int num_reg_send_refs = src_patlv.GetNumPinReferences(UTL_PAT_REF_RegSend);
    int num_capture_refs = src_patlv.GetNumPinReferences(UTL_PAT_REF_Capture);
    std::map<int,  UTL::PinML> PinsPerDspControlRef;
    std::map<int,  UTL_ReferenceType> RefTypePerControlRef;

    num_dsp_refs = num_dsp_send_refs + num_reg_send_refs + num_capture_refs;
    if (num_dsp_refs > 0) {
	if (num_dsp_send_refs > 0) {
	    for(int dsp_ref_index = 0; dsp_ref_index < num_dsp_send_refs; dsp_ref_index++) {
		int CtrlRefId = src_patlv.GetPinReferenceId(UTL_PAT_REF_DSPSend, dsp_ref_index);
		const UTL::PinML pinml_pins = src_patlv.GetPinReferencePins(UTL_PAT_REF_DSPSend, dsp_ref_index);
		PinsPerDspControlRef[CtrlRefId] = pinml_pins;
		RefTypePerControlRef[CtrlRefId] = UTL_PAT_REF_DSPSend;
	    }
	}
	if (num_reg_send_refs > 0) {
	    for(int reg_ref_index = 0; reg_ref_index < num_reg_send_refs; reg_ref_index++) {
		int CtrlRefId = src_patlv.GetPinReferenceId(UTL_PAT_REF_RegSend, reg_ref_index);
		const UTL::PinML pinml_pins = src_patlv.GetPinReferencePins(UTL_PAT_REF_RegSend, reg_ref_index);
		PinsPerDspControlRef[CtrlRefId] = pinml_pins;
		RefTypePerControlRef[CtrlRefId] = UTL_PAT_REF_RegSend;
	    }
	}
    }

    XS_PatternWorkSpace* xs_ws = cpatlv->GetWSPtr();
    if (xs_ws == NULL) {
	cpatlv->OpenSession(XS_WS_RND);
        xs_ws = cpatlv->GetWSPtr();
    }
    CHECK_ABORT_FAIL(xs_ws != NULL);
    int num_blocks = xs_ws->GetNumBlocks();
    int block_offset = 0;
    int block_size = 0;
    for (int block = 0; block < num_blocks; block++) {
	block_offset = xs_ws->GetBlockOffset(block);
	block_size = xs_ws->GetBlockSize(block);
	std::vector<int> checkLocs;
	if (patData.patCheckType == CheckAllVecs) {
	    for (int checkloc = block_offset; checkloc < block_offset+block_size; checkloc++)
		checkLocs.push_back(checkloc);
	}
        else if (patData.patCheckType == CheckSpecificVecs)
        {
            for (int i = 0; i < patData.numSpecifcVecs; i++)
                checkLocs.push_back(patData.vecsToCheck[i]);
        }
	else {
	    // add checks for first 5 vectors of the block
	    for (int checkloc = block_offset; checkloc < block_offset+5 && checkloc < block_offset+block_size; checkloc++)
		checkLocs.push_back(checkloc);

	    // add checks for last 5 vectors of the block
	    for (int checkloc = block_offset+block_size-1; checkloc >= 0 && checkloc > block_offset+block_size-6; checkloc--)
		checkLocs.push_back(checkloc);

	    int numSamples = 0;
	    int vecOffset = (block_size-3) / patData.SamplesPerBlock;
	    if (vecOffset == 0 || vecOffset== 1) {
		vecOffset = 1;
		numSamples = block_size-3;
	    }
	    else {
		numSamples = patData.SamplesPerBlock;
		if (vecOffset & 0x1 == 0)
		    vecOffset = vecOffset-1;
	    }

	    // add checks for_ SamplesPerBlock number of random vectors to check in the block
	    int sampleLoc = block_offset+3;
	    for (int numRandomSamples = 0; numSamples < patData.SamplesPerBlock; numRandomSamples++) {
		checkLocs.push_back(sampleLoc);
		sampleLoc += vecOffset;
	    }
	}

	int32 regData0, regData1;
	int error_code;
	std::map<int, int> LVecidToPLTSA;
	std::map<int, int>::iterator lvecidIter;
	MicroInstRegsData_t instRegs;

        // check the requested locations for this block
	std::vector<int>::iterator locIter;
	for (locIter = checkLocs.begin(); locIter != checkLocs.end(); locIter++) {
	    int offset = *locIter;
	    int vectorAddress = LoadAddr+offset;
	    int shift_value = (3 - (vectorAddress % 4)) * 8;

	    // check the period timeset
	    int pts_ws = -1;
	    int lvecid = xs_ws->GetVectorId(offset);
	    lvecidIter = LVecidToPLTSA.find(lvecid);
	    if (lvecidIter == LVecidToPLTSA.end()) {
		int gvecid = ltogVecId[lvecid];
		EVP_VectorID vectorid(gvecid);
		int lrefid =  vectorid.GetWFTNameIdValue();
		pts_ws = pts_addr_array[lrefid];
		LVecidToPLTSA[lvecid] = pts_ws;
	    }
	    else {
		pts_ws = lvecidIter->second;
	    }


	    tr_write_int(CPMPTR, ~0, vectorAddress, TR_SECURITY_CODE);	 
	    regData0 = tr_read_int(TPA_0, TSCLTSA, ~0, &error_code);

					
	    int32 pts_hw = (regData0 >> shift_value) & 0x3f;
	    CHECK(pts_hw == pts_ws);


	    int microAddr = vectorAddress;
	    bool readInsr = true;
	    if (dataRatio == 2) {
		// in evX2 mode the micro-instructions are only on half the workpsace
		// vectors at mod 2 offsets (there are 1/2 the number of micro-instructons
		// as vector data, 1 tester cycle has 1 instruction and 2 tester vectors.
		// get the locations for the micro-instruction
		microAddr = (LoadAddr + offset)/2;
		if ((offset %2) != 0)
		    // only check the instructions for the even vector offsets.
		    readInsr = false;
	    }

	    if (readInsr) {
		// check the micro-instruction
		XSmicro_instr_id microid;
		xs_ws->GetMicroInstId(offset);
		microid.data = xs_ws->GetMicroInstId(offset);
		const XSPatternMicroInstrData* xsmicro = cpatlv->GetMicroInstData(microid);
		CHECK(xsmicro != NULL);
		GetMicroInstRegData(offset/((dataRatio > 1) ? 2 : 1), xsmicro, instRegs, resolvedAddrsMap);
		
		if (instRegs.RegContainsData[IGINS_MicroReg]) {
		    tr_write_int(IGSTART, ~0, microAddr, TR_SECURITY_CODE);	 
		    regData0 = tr_read_int(TPA_0, IGINS, ~0, &error_code);
		    regData1 = tr_read_int(TPA_0, IGDAT, ~0, &error_code);
		    
		    CHECK_EQUAL(instRegs.Igins, regData0);
		    if (instRegs.Igins != regData0)
			std::cout << "--FAIL-- vecOffset = " << offset << " IGINS not loaded corectly" << std::endl;
		    if (regData0 == 1)
			regData1 &= 0x10F;
		    CHECK_EQUAL(instRegs.Igdat, regData1);
		    if (instRegs.Igdat != regData1)
			std::cout << "--FAIL-- vecOffset = " << offset << " IGDAT not loaded corectly" << std::endl;
		}

		if (instRegs.RegContainsData[DPACM_MicroReg]) {
		    tr_write_int(CPMPTR, ~0, vectorAddress, TR_SECURITY_CODE);	 
		    regData0 = tr_read_int(TPA_0, DPACM, ~0, &error_code);
		    CHECK_EQUAL(instRegs.Dpacm, regData0);
		    if (instRegs.Dpacm != regData0)
			std::cout << "--FAIL-- vecOffset = " << offset << " DPACM not loaded corectly" << std::endl;
		}
		CheckDspPinRefs(vectorAddress, dataRatio, xsmicro, timeset_lookup, PinsPerDspControlRef, RefTypePerControlRef);
		
	    }
		
	    // check the vector_data
	    UTL::PinML patternPins = cpatlv->GetPatternPins(); 
	    utl_IPinMLIter pinItr;
	    bool pin_fail = false;
	    if (patternPins.Valid()) {
		utl_IPinML ipins = UTL_GetInternalPinML(patternPins);
		// Disable NULL_PINS and pins not of this hwType
		ipins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());

		int pec_mode = 0;
		for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr) {
		    for (utl_IPinMLIter pinItr = ipins.Begin(*siteItr); !pinItr.End(); pinItr++) {
			unsigned32 site_bit = 1<<*siteItr;
			int pin_pgid = (*pinItr).GetPgid();
			
			std::vector<int> LtoGCellids = src_patlv.GetLCellIdToCellIdLookup(pin_pgid);
			int16 cellid = xs_ws->GetCellId(offset, pin_pgid);
			int ws_ltsa = -1;
			int imode = timeset_lookup->GetIMode(pin_pgid, (*pinItr).GetSite());
			if (cellid == EVP_GenericSelectDPM)
			    ws_ltsa = 0x40;
			else {
			    
			    // lopp through sites to get number imodes for different sites
			    
			    const XS_PinLUData &lu_data = timeset_lookup->GetLTSAddress(pin_pgid, EV_PIN_PEC_MODE_DATA(imode));
                            int numCells = lu_data.LU.size();
                            const unsigned8 *lts_addr_array = &lu_data.LU[0];
			    
			    if (imode == EV_PIN_PEC_MODE_FX2_8CH) 			    
				ws_ltsa = lts_addr_array[LtoGCellids[cellid]] & 0xC7;
			    else
				ws_ltsa = lts_addr_array[LtoGCellids[cellid]] & 0xFF;
			}
			
			int channel = pinItr->GetInstance();

			//			tr_write_int(CPMPTR, ~channel, vectorAddress, TR_SECURITY_CODE);	 
			tr_write_int(CPMPTR, ~0, vectorAddress, TR_SECURITY_CODE);	 
			regData0 = tr_read_int(TPA_0, FACPM, ~channel, &error_code);
			int vecDataFieldOffset = 0;
			int tsLtsa = 0;
			

			vecDataFieldOffset = (3 - (vectorAddress % 4)) * 8;
			if (imode == EV_PIN_PEC_MODE_FX2_8CH) 
			    tsLtsa = (regData0 >> vecDataFieldOffset) & 0xC7;
			else
			    tsLtsa = (regData0 >> vecDataFieldOffset) & 0xff;
			CHECK_EQUAL(ws_ltsa, tsLtsa);
			if (pin_fail == false && ws_ltsa !=  tsLtsa)
			    std::cout << "--FAIL-- vecOffset = " << offset << " Channel=" << pinItr->GetPgid() << " FACPM not loaded corectly" << std::endl;
		    } // pinItr
		} // for siteItr
				    
	    } // if patternPins
	    
	} // for locIter
    } // for block
    

}

// Check the contents of the DPM memory vs the instrument PatternLV WorkSpace to verify the
// pattern was loaded correctly.
void CheckCpmPatternTriggers(XS_PatternLV* cpatlv, 
			     int domainId,
			     XS_TimeSetLookup* timeset_lookup, 
			     UTLSrcPatVarSupport& src_patlv,
			     const PatternLoadInfoStruct& patData)
		     
{
    IMPORT_UT_CONTEXT();
    bool status = true;
    int error_code;
    int LoadAddr = cpatlv->GetPhysicalAddr();
    int dataRatio = cpatlv->GetDataRatio();
    std::map<int, std::vector<std::pair<int,int> > > sync_ref_usages;
    src_patlv.GetSyncRefUsages (sync_ref_usages);
    const std::map<int, std::vector<UTL_PatternTrigger> >& syncRefMapping = cpatlv->GetSyncRefMapping();

    for (std::map<int, std::vector<std::pair<int,int> > >::const_iterator sync_ref_usages_iter = sync_ref_usages.begin();
          sync_ref_usages_iter != sync_ref_usages.end(); sync_ref_usages_iter++)
    {
        int syncRefId = sync_ref_usages_iter->first;
        std::vector<std::pair<int,int> > sync_ref_vecs = sync_ref_usages_iter->second;
        //
        // Build a list of bools describing whether or not each vector contains this SyncRef.
        int numVectors = cpatlv->GetPatternSize(); // PatternSize is in terms of vector data size, we want uinstr size
        vector<bool> vector_has_trigger(numVectors, false);
        vector<bool> vector_has_resync(numVectors, false);
        // Iterator over the source pattern vectors which contain this SyncRef
        for (std::vector<std::pair<int,int> >::const_iterator sync_ref_vecs_iter = sync_ref_vecs.begin();
              sync_ref_vecs_iter != sync_ref_vecs.end(); sync_ref_vecs_iter++)
        {
            int vector_offset = sync_ref_vecs_iter->first;
            int micro_instruction_id = sync_ref_vecs_iter->second;
            int dest_begin_vec = -1, dest_end_vec = -1;

            UTLPatternMicroInstrData microInstrData = src_patlv.GetMicroInstrData(micro_instruction_id);

            // Get the CPM patternlv vectors which correspond to this source pattern vector
            CHECK_ABORT_FAIL(cpatlv->GetGenericDestAddress(vector_offset, dest_begin_vec, dest_end_vec) == XS_CPM_PAT);
	    dest_begin_vec *= dataRatio;
	    dest_end_vec *= dataRatio;
            for (int dest_vec = dest_begin_vec; dest_vec <= dest_end_vec; dest_vec++)
            {
                CHECK_ABORT_FAIL(dest_vec < vector_has_trigger.size());
                if (microInstrData.ContainsResync())
                    vector_has_resync[dest_vec] = true; 
                if (microInstrData.ContainsTrig())
                    vector_has_trigger[dest_vec] = true; 
            }
        }
        const std::map<int, std::vector<UTL_PatternTrigger> >::const_iterator syncRefMappingIter= syncRefMapping.find(syncRefId);
        CHECK_ABORT_FAIL(syncRefMappingIter != syncRefMapping.end());
        const std::vector<UTL_PatternTrigger>& triggers = syncRefMappingIter->second;


        for (std::vector<UTL_PatternTrigger>::const_iterator triggersIter = triggers.begin();
             triggersIter != triggers.end(); triggersIter++)
        {
            int pattern_trig_tchan = XS_PatternLV::GetTesterChannelForSlot(triggersIter->slotId);
            for (int cpm_vec = 0; cpm_vec < vector_has_trigger.size(); cpm_vec++)
            {
                int cpmMicroInstAddress = LoadAddr + cpm_vec;
                evReg.Write(CPMPTR, ~0, cpmMicroInstAddress);
                uint32_t ctccon = evReg.Read(CTCCON, pattern_trig_tchan);
                static int ctcconTriggerBits[] = { 27, 19, 11, 3 };
                static int ctcconResyncBits[] = {31, 23, 15, 7 };
                bool pattern_trig_set = (ctccon & (0x1 << ctcconTriggerBits[cpmMicroInstAddress%4]));
                CHECK_EQUAL(vector_has_trigger[cpm_vec], pattern_trig_set);
                bool pattern_resync_set = (ctccon & (0x1 << ctcconResyncBits[cpmMicroInstAddress%4]));
                CHECK_EQUAL(vector_has_resync[cpm_vec], pattern_resync_set);
            }
        }
    }
}

// Check the contents of the DPM memory vs the instrument PatternLV WorkSpace to verify the
// pattern was loaded correctly.
void CheckPatternLoad(const PatternLoadInfoStruct& patData)
{
    IMPORT_UT_CONTEXT();
    
    EVO_TIPattern *tipat_ptr = (EVO_TIPattern *)TR_FindSymbol(patData.PatName, EV_TI_PATTERN);
    CHECK_ABORT_FAIL(tipat_ptr != NULL);
    UTLPatternSupport patSupport(tipat_ptr->GetTIPatternID());
    UTLPatternNamespaceSupport patternNamespaceSupport = patSupport.GetPatternNameSpace();
    XS_TimeSetLookup* timeset_lookup = XS_TSLookupManager::Instance()->GetTimeSetLookup(patternNamespaceSupport.GetID());
    CHECK_ABORT_FAIL(timeset_lookup != NULL);
 
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");

    UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();

    // Iterate digital slices
    for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
	int dataRatio = (*dsIter).GetDataRatio();
	int domainId = (*dsIter).GetDomainId();
	UTLSrcPatVarSupport src_patlv = patSupport.GetSourcePatternVar(*dsIter);

	UTLPatternType cpatType(XS_CPM_PAT, digital_typeid, dataRatio);
        UTLPatternType dpatType(XS_DPM_PAT, digital_typeid, dataRatio);
        UTLPatternType kpatType(UTL_KAP_PAT, digital_typeid, dataRatio);
	UTLInstrPatVarSupport cpat_translv = patSupport.GetTranslatedPatternVar(*dsIter, cpatType);
	XS_PatternLV *cpatlv = XS_PatternLVManager::Instance()->GetPatternLV(cpat_translv.GetID());
	if (patData.patType == PAT_CPM || patData.patType == PAT_BOTH)
	    CHECK(cpatlv != NULL);
	if (cpatlv != NULL) {
	    // check the contents of the CPM pattern memory
	    const std::vector<unsigned8> &periods = timeset_lookup->GetPeriodLTSAddress(UTLDigitalSlice(cpatlv->GetDigitalSlice()));
            CHECK_ABORT_FAIL(periods.size() > 0);
	    CheckCpmPattern(cpatlv, domainId, timeset_lookup, src_patlv, patData);
            CheckCpmPatternTriggers(cpatlv, domainId, timeset_lookup, src_patlv, patData);
	}


	UTLInstrPatVarSupport dpat_translv = patSupport.GetTranslatedPatternVar(*dsIter, dpatType);
	XS_PatternLV *dpatlv = XS_PatternLVManager::Instance()->GetPatternLV(dpat_translv.GetID());

	if (patData.patType == PAT_DPM || patData.patType == PAT_BOTH)
	    CHECK(dpatlv != NULL);
	if (dpatlv != NULL) {
	    // check the contents of the DPM pattern memory
	    const std::vector<unsigned8> &periods = timeset_lookup->GetPeriodLTSAddress(UTLDigitalSlice(dpatlv->GetDigitalSlice()));
            CHECK_ABORT_FAIL(periods.size() > 0);
	    CheckDpmPattern(dpatlv, domainId, timeset_lookup, src_patlv, patData);
	}

        UTLInstrPatVarSupport kpat_translv = patSupport.GetTranslatedPatternVar(*dsIter, kpatType);
        XS_PatternLV *kpatlv = XS_PatternLVManager::Instance()->GetPatternLV(kpat_translv.GetID());
        if (patData.patType == PAT_KAP)
            CHECK(kpatlv != NULL);
        if (kpatlv != NULL) {
            // check the contents of the DPM pattern memory
            const std::vector<unsigned8> &periods = timeset_lookup->GetPeriodLTSAddress(UTLDigitalSlice(kpatlv->GetDigitalSlice()));
            CHECK_ABORT_FAIL(periods.size() > 0);
            CheckDpmPattern(kpatlv, domainId, timeset_lookup, src_patlv, patData);
        }
    }
}

// note: m_details and testResults_ are UnitTest::Test class member data or member function parameters.
//       Passing them as parameters allows the CHECK macros to be used inside validateCycleCount() which
//       is not a member of UnitTest::Test.
void validateCycleCount(const PinML &pins, int expectedCycleCount, bool is_evX2 = false)
{
    IMPORT_UT_CONTEXT();
    int32 cycleCount = 0;
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
    int multi = is_evX2 ? 2 : 1;
    int32 error_code;
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        int tch = (*it1).GetInstance();
        cycleCount =tr_read_int(TPA_0, TSTCB, ~tch, &error_code) * multi; 
        if ((cycleCount > 0) && (cycleCount < TR_NO_INT))
            break;
    }
    CHECK(cycleCount == expectedCycleCount);
    if (cycleCount != expectedCycleCount)
        cout << "    executed cycle count = " << cycleCount << ", Expected = " << expectedCycleCount << endl;
}




// This TEST should be the first test to load any pattern in this HUT.
// If this TEST is commented out and/or moved, the spr125321 test which gets executed later will fail.
// This TEST does not actually validate the condition for spr125321, it only loads the patterns at the beginning
// of memory (CPM Address 64).
TEST(Initialize_spr125321)
{
    {
        UnitTestSetupObjects setupObjects("FmtUnX1", "DCMask", "ACMask", "FmtLevels", "SetupFmtUnX1_spr125321_CPM_calling_DPM");
        CHECK(setupObjects.Valid());
    }
    {
        UnitTestSetupObjects setupObjects("FmtUnX1", "DCMask", "ACMask", "FmtLevels", "SetupFmtUnX1_spr125321_CPM_for_DSPSend_Data");
        CHECK(setupObjects.Valid());
    }
}

// This test is just to verify that we fixed a bug that was loading every
// cpm pattern at location 64. The load addresses are sensitive to the order
// in which they occur in bursts and also the order in which individual patterns
// are executed.
TEST(CheckCPMPatternAllocation)
{
    OpVar tr_var("EnableCheckCPMPatternAllocation");

    cout << "====================================================================================="  << endl;
    cout <<  "Start of CheckCPMPatternAllocation" << endl;
    cout << "====================================================================================="  << endl << endl;


    UnitTestSetupObjects setupObjects("SetupFmtUnX1");
    vector<string> patternNameVec = {
            "CpmX1Simple",
            "CpmX1Ovl1",
            "CpmX1Ovl2",
            "CpmX1Ovl3",
            "CpmX1Ovl4",
            "CpmX1Ovl5",
            "CpmX1Ovl6",
            "CpmX1Ovl7",
            "CpmX1Ovl8",
            "CpmX1Triggers1",
            "PatCPM_WithKA"
    }; 
 
   int expCpmAddress = 64;
   bool allPatternsAt64 = true;	

    for (auto patternNameVecIter = patternNameVec.begin(); 
          patternNameVecIter != patternNameVec.end(); patternNameVecIter++)
    {
        const char* patternName = patternNameVecIter->c_str();

        DIGITAL.ExecutePattern(patternName);
        EVO_TIPattern *tipat = (EVO_TIPattern*)TR_FindSymbol(patternName, EV_TI_PATTERN);
        CHECK_ABORT_FAIL (tipat);
        UTLDigitalSlice digSlice(0,1);

        XS_PatternLV *cpatlv = XS_PatternLVManager::Instance()->GetPatternLV(patternName, XS_CPM_PAT, digSlice);
        allPatternsAt64 &= (cpatlv->GetPhysicalAddr()  == expCpmAddress);
    }
    CHECK(!allPatternsAt64);
}


void TestPatternLoad(const char* testName, const char* testGroupName, const char* patSetupName, int numPatterns, PatEditStruct* patModData)

{
    IMPORT_UT_CONTEXT();
    if (DBDone == false)
        return;

    bool checkResults = true;
    OpVar tr_var("CheckTestResults");
    if (tr_var.Valid() && (tr_var.GetContent().GetBoolValue() == false))
	checkResults = false;

    cout << "====================================================================================="  << endl;
    cout <<  "Start of " << testName << " PatternLoad tests" << endl;
    cout << "====================================================================================="  << endl << endl;

    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects(testGroupName, "DCMask", "ACMask", "FmtLevels", patSetupName);

    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("HiPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup(patSetupName);
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        bool has_fail = false;

        for (int patIndex = 0; patIndex < numPatterns; patIndex++) {
    	    const char* PatName = patModData[patIndex].patData.PatName;
	    int expectedCount = patModData[patIndex].startCount;

	    EVO_TIPattern *tipat = (EVO_TIPattern*)TR_FindSymbol(PatName, EV_TI_PATTERN);
	    CHECK(tipat!= NULL);
	    PatternLV* generic_patlv = tipat->GetGenericPatternLVI(0);
	    CHECK(generic_patlv != NULL);
	    bool bstatus = false;
            if (strcmp(PatName, "CpmX1Ovl6") == 0) {
                EV_Cpgid cpgid = generic_patlv->GetCpgid();

                // check to make sure alias "3" is not used on pgid 0 in this pattern. This is being
                // done because one of the tests is checking for an unused cellid, a vertor is editted
                // to "3", then back to "2" so alias "3" will have 0 usages.
                EV_WFTid wftid("T2", cpgid, generic_patlv);
                EV_WFTData* wftdata = wftid.GetData();
                if (wftdata != NULL) {
                    EVP_PatRefReqTable& patrefreq = wftdata->GetPatRefReqTable();
                    int num_gcells = patrefreq.GetNumGCellIdsUsed(0);
                    int* gcellids = patrefreq.GetGCellIDList (0);
                    for (int gcell_index = 0; gcell_index < num_gcells; gcell_index++) {
                        EVP_GCellID gcellid(gcellids[gcell_index]);
                        char alias = gcellid.GetAlias(0);
                        CHECK(alias != '3');
                    }
                }
            }

	    for (int editIndex = 0; editIndex < patModData[patIndex].numEdits; editIndex++) {
		if (patModData[patIndex].PatOperation[editIndex].Operation != EditNone)
		    cout << "----------------------------------------------------------------------------"  << endl;
		switch (patModData[patIndex].PatOperation[editIndex].Operation) {
		case EditVector: 
		    {
			for (int offset = 0; offset < patModData[patIndex].PatOperation[editIndex].numVecs; offset++) {
			    if (patModData[patIndex].PatOperation[editIndex].vectorAliases  != NULL) {
				cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset + offset << ", Edit Aliases " << endl;
				bstatus = generic_patlv->SetVectorAliases(patModData[patIndex].PatOperation[editIndex].vecOffset+offset, std::string(patModData[patIndex].PatOperation[editIndex].vectorAliases));
				CHECK(bstatus==true);
			    }
			    if (patModData[patIndex].PatOperation[editIndex].microInstr  != NULL) {
				cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset + offset << ", Edit Micro = " << patModData[patIndex].PatOperation[editIndex].microInstr << endl;
				bstatus = generic_patlv->SetMicroInstruction(patModData[patIndex].PatOperation[editIndex].vecOffset+offset, std::string(patModData[patIndex].PatOperation[editIndex].microInstr));
				CHECK(bstatus==true);
				expectedCount += patModData[patIndex].PatOperation[editIndex].incCount;

			    }
			    if (patModData[patIndex].PatOperation[editIndex].wftRef  != NULL) {
				cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset + offset << ", Edit WFTRef = " << patModData[patIndex].PatOperation[editIndex].wftRef << endl;
				bstatus = generic_patlv->SetWFTRef(patModData[patIndex].PatOperation[editIndex].vecOffset+offset, std::string(patModData[patIndex].PatOperation[editIndex].wftRef));
				CHECK(bstatus==true);
			    }
			}
		    }
		    break;
		case EditInsertVec:
		    {
			cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset << ", InsertVector num vectors = " << patModData[patIndex].PatOperation[editIndex].numVecs << endl;
			bstatus = generic_patlv->InsertVector(patModData[patIndex].PatOperation[editIndex].vecOffset, patModData[patIndex].PatOperation[editIndex].numVecs);

			for (int offset = 0; offset < patModData[patIndex].PatOperation[editIndex].numVecs; offset++) {
			    if (patModData[patIndex].PatOperation[editIndex].vectorAliases  != NULL) {
				bstatus = generic_patlv->SetVectorAliases(patModData[patIndex].PatOperation[editIndex].vecOffset+offset, std::string(patModData[patIndex].PatOperation[editIndex].vectorAliases));
				CHECK(bstatus==true);
			    }

			    if (patModData[patIndex].PatOperation[editIndex].wftRef  != NULL) {
				bstatus = generic_patlv->SetWFTRef(patModData[patIndex].PatOperation[editIndex].vecOffset+offset, std::string(patModData[patIndex].PatOperation[editIndex].wftRef));
				CHECK(bstatus==true);
			    }

			}
			expectedCount += patModData[patIndex].PatOperation[editIndex].numVecs;
		    }
		    break;
		case EditDeleteVec:
		    {
			cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset << ", DeleteVector num vectors = " << patModData[patIndex].PatOperation[editIndex].numVecs << endl;
			int istatus =  generic_patlv->DeleteVector(patModData[patIndex].PatOperation[editIndex].vecOffset, patModData[patIndex].PatOperation[editIndex].numVecs);
			CHECK(istatus==0);
			expectedCount -= patModData[patIndex].PatOperation[editIndex].numVecs;
			expectedCount += patModData[patIndex].PatOperation[editIndex].incCount;
		    }
		    break;


		case EditDeleteLabels: 
		    {
			cout << "  Modify " << PatName << " Delete label at vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset << endl;
			std::string label;
			bstatus = generic_patlv->SetLabel(patModData[patIndex].PatOperation[editIndex].vecOffset, label);
			CHECK(bstatus==true);
		    }
		    break;

		case EditAddLabel: 
		    {
			cout << "  Modify " << PatName << " Add label at vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset << endl;
			std::string label(patModData[patIndex].PatOperation[editIndex].vectorAliases);
			bstatus = generic_patlv->SetLabel(patModData[patIndex].PatOperation[editIndex].vecOffset, label);
			CHECK(bstatus==true);
		    }
		    break;
		case EditSavePattern: 
                    cout << "  Save Pattern " << PatName << endl;
                    // save the changes to the upf file.
                    tipat->SavePattern(NULL, 0);
                    break;

		case EditRemapPattern: 
                    {
                        cout << "  Remap Pattern " << PatName << endl;
                        const char* upfPath = tipat->GetOrigEpfPathName();
                        CHECK(upfPath != NULL);
                        const char* unoPath = tipat->GetEvoPathName();
                        CHECK(unoPath != NULL);
                        const char* fileName = tipat->GetFileName();
                        CHECK(fileName != NULL);
                        EV_Cpgid cpgid = tipat->GetCpgid();
                        const char* pgname = cpgid.GetName();
                        
                        int istatus = tipat->RemapPattern(upfPath, unoPath, fileName, pgname, 0);
                        CHECK(istatus == 0);
                    }
		    break;


		}
		if (patModData[patIndex].PatOperation[editIndex].Translate == false) continue;

		if (patModData[patIndex].PatOperation[editIndex].Operation != EditNone)
		    cout << "----------------------------------------------------------------------------"  << endl;

		patModData[patIndex].patData.patType = patModData[patIndex].PatOperation[editIndex].modPatType;

		if (patModData[patIndex].PatOperation[editIndex].Operation == EditNone)
		    cout << "  Test PatternName = " << PatName << endl;
		resultM = DIGITAL.TestPattern(StringS(PatName), true, (patModData[patIndex].PatOperation[editIndex].expectPass)?TM_PASS:TM_FAIL);
		DLOG.Functional(logPins, resultM, UTL_VOID, "FailUnX1", UTL_VOID, 20, ER_PASS);
		if (checkResults) {
		    if (patModData[patIndex].PatOperation[editIndex].expectPass) {
			CHECK(resultM == TM_PASS);
			// check the count and verify it is the expected count.
			validateCycleCount(pins, expectedCount);
		    }
		    else
        	        CHECK(resultM == TM_FAIL);
		    
		    if (patModData[patIndex].patData.ExpectedResult && resultM != TM_PASS) {
			for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
			    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
		    }
		}
		
		if (RunTime.BreakpointActive("AfterBurst"))
		    RunTime.Breakpoint("AfterBurst", StringS("Incremental Edit\n"));
		
		CheckPatternLoad(patModData[patIndex].patData);
	    }
	}
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}




// ***************************************************************************** 
// evX1 Unidirectional Format Tests

TEST(X1Pats)
{
    if (DBDone == false)
        return;

    OpVar var("EnableX1Tests");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestPatternLoad("evX1","FmtUnX1", "SetupFmtUnX1", NumX1Pats, PatternLoaderX1Pats);
}


TEST(X1PatsOnePin)
{
    if (DBDone == false)
        return;

    PinML pins("P00");
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    // Disable NULL_PINS and pins not of this hwType
    ipins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
    int numPins = 0;
    for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr) {
	for (utl_IPinMLIter pinItr = ipins.Begin(*siteItr); !pinItr.End(); pinItr++) {
	    numPins++;
	}
    }

    // check to see if the pin is used for this hardware. skip the test if not.
    if (numPins == 0) return; 

    OpVar var("EnableX1OnePinTests");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestPatternLoad("evX1 OnePin","FmtUnX1OnePin", "SetupFmtUnX1OnePin", NumX1OnePinPats, PatternLoaderX1OnePinPats);
}


// ***************************************************************************** 
// evX2 Unidirectional Format Tests

TEST(DpmX2Pats)
{
    if (DBDone == false)
        return;

    OpVar var("EnableX2Tests");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestPatternLoad("evX2","FmtUnX2", "SetupFmtUnX2", NumX2Pats, PatternLoaderX2Pats);
}



TEST(X2OnePinPats)
{
    if (DBDone == false)
        return;

    PinML pins("P00");
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    // Disable NULL_PINS and pins not of this hwType
    ipins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
    int numPins = 0;
    for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr) {
	for (utl_IPinMLIter pinItr = ipins.Begin(*siteItr); !pinItr.End(); pinItr++) {
	    numPins++;
	}
    }

    // check to see if the pin is used for this hardware. skip the test if not.
    if (numPins == 0) return; 

    OpVar var("EnableX2OnePinTests");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestPatternLoad("evX2 OnePin","FmtUnX2OnePin", "SetupFmtUnX2OnePin", NumX2OnePinPats, PatternLoaderX2OnePinPats);

}


TEST(CpmOverlay)
{
    if (DBDone == false)
        return;
    bool checkResults = true;
    OpVar tr_var("CheckTestResults");
    if (tr_var.Valid() && (tr_var.GetContent().GetBoolValue() == false))
	checkResults = false;

    OpVar var("EnableCpmOverlayTest");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of CpmOverlay Tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("FmtUnX1", "DCMask", "ACMask", "FmtLevels", "SetupFmtUnX1");
    CHECK(setupObjects.Valid());
    {

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing CpmOverlay PatternLoad test" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("HiPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("SetupFmtUnX1");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        bool has_fail = false;


	for (int OvlIndex = 0; OvlIndex < NumCpmOverlays; OvlIndex++) {
	    const char* BurstName = CpmOverlayData[OvlIndex].BurstName;
	    
	    cout << "  Test Burst = " << BurstName << endl;
	    
	    
	    resultM = DIGITAL.TestPattern(StringS(BurstName), true, TM_PASS);
	    DLOG.Functional(logPins, resultM, UTL_VOID, "FailUnX1", UTL_VOID, 20, ER_PASS);
	    if (checkResults) {
		if (CpmOverlayData[OvlIndex].ExpectedBurstResult)
		    CHECK(resultM == TM_PASS);
		else
		    CHECK(resultM == TM_FAIL);
		
		if (CpmOverlayData[OvlIndex].ExpectedBurstResult && resultM != TM_PASS) {
		    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
			cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
		}
	    }
	    
	    if (RunTime.BreakpointActive("AfterBurst"))
		RunTime.Breakpoint("AfterBurst", StringS("Cpm Overlay TestPattern\n"));
	    
	    for (int patIndex = 0; patIndex < CpmOverlayData[OvlIndex].NumPatterns; patIndex++) {
		CheckPatternLoad(CpmOverlayData[OvlIndex].PatInfo[patIndex]);
	    }
	    
	}
	
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

// This TEST is to verify the SW workaround applied for FW bug identified via spr125321.
//
// The FW requires that both even and odd pins of the pair (of the DSPSendRef) are programmed to CPM(0x0)
//     in PatSelect bits of FACPM reg on vectors with <SELECT> microinstruction for DSPSend to work correctly
// The SW workaround makes sures that if DSPSend pattern has only even pins the corresponding odd pins are identified (or vice versa)
//     and both are programmed to CPM(0x0).
//
// This TEST relies on test (Initialize_spr125321) to load the patterns in beginning of memory (CPM Address 64).
// If Initialize_spr125321 test is commented out and/or moved, this TEST will fail.
//
// The PatternSetup (SetupFmtUnX1_spr125321_CPM_for_DSPSend_Data) exercise even pin only.
// The PatternSetup (SetupFmtUnX1_spr125321_CPM_calling_DPM) exercise odd pins only.
//
// sub-TEST-1 : The pattern (ParallelDspSendX1_spr125321) is loaded at CPM Address 64.  Since the pattern is nearly 4K, 
//                  it swaps out all other patterns.
//              Calling DIGITAL::StartSend() and DIGITAL::TestPattern() triggers PatternManagement::LoadDSPSendSelect() to go off
//                  and make sure PatSelect bits of FACPM at vector offset 7 (which has SELECT micro instruction) are 
//                  programmed to CPM(0x0) for both even and odd pins.
//
// sub-TEST-2 : The pattern (DpmX1Simple_spr125321) is loaded at CPM Address 64 overriding previous pattern.  
//              Verify PatSelect at vector offset 7 is programmed to DPM(0x40) for odd pins
//
// sub-TEST-3 : The pattern (ParallelDspSendX1_spr125321) is loaded at CPM Address 64 again swapping out previous pattern.
//              On first run, verify PatSelect at vector offset 7 is programmed to CPM(0x0) again for both even and odd pins
//                  (Since this pattern was already fixed at sub-TEST-1, it does NOT trigger PatternManagement::LoadDSPSendSelect() to go off)
//              On second run, move <SELECT> micro instruction from vector offset 7 to 11 which triggers PatternManagement::LoadDSPSendSelect() 
//                  to go off and verify PatSelect at vector offset 11 is programmed to CPM(0x0) for both even and odd pins
//              On third run, modify some other micro instruction (just for cofirmation) which triggers PatternManagement::LoadDSPSendSelect() 
//                  to go off and verify PatSelect at vector offset 11 is still programmed to CPM(0x0) for both even and odd pins
//                  (Any change in micro instruction will trigger PatternManagement::LoadDSPSendSelect() to go off)
//
// This workaround will have effect on StartPattern()/ExecutePattern()/TestPattern()                 

void CheckPatSelect(XS_PatternLV* patlv, 
                    XS_TimeSetLookup* timeset_lookup, 
	            UTLSrcPatVarSupport& src_patlv,
                    int vecOffset,
                    patType_t patType)
		     
{
    IMPORT_UT_CONTEXT();
    bool status = true;
    bool pin_fail = false;
    int LoadAddr = patlv->GetPhysicalAddr();
    int vectorAddress = LoadAddr+vecOffset;
    int expPatSelect = ((patType == PAT_DPM) ? 0x40 : 0x0);


    UTL::PinML checkPins;
    if (patType == PAT_DPM)
        checkPins = patlv->GetPatternPins();
    else
        checkPins = src_patlv.GetPinReferencePins(UTL_PAT_REF_DSPSend, 0);
    
    if (checkPins.Valid()) {
        utl_IPinML ipins = UTL_GetInternalPinML(checkPins);
        // Disable NULL_PINS and pins not of this hwType
        ipins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());

        int vecDataFieldOffset = (3 - (vectorAddress % 4)) * 8;
        int32 regData0;
        int error_code;

        for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr) {
            for (utl_IPinMLIter pinItr = ipins.Begin(*siteItr); !pinItr.End(); pinItr++) {

                int channel = pinItr->GetInstance();

                // tr_write_int(CPMPTR, ~channel, vectorAddress, TR_SECURITY_CODE);	 
                tr_write_int(CPMPTR, ~0, vectorAddress, TR_SECURITY_CODE);	 

                if (patType == PAT_DPM) {
                    // channel
                    regData0 = tr_read_int(TPA_0, FACPM, ~channel, &error_code);
                    int patSelect = (regData0 >> vecDataFieldOffset) & 0xC0;
                    CHECK_EQUAL(expPatSelect, patSelect);
                    if (pin_fail == false && (patSelect != expPatSelect))
                        std::cout << "--FAIL-- vecOffset = " << vecOffset << " Channel=" << channel << " FACPM PatSelect not loaded corectly" << std::endl;
                }
                else {
                    // even channel
                    int even_channel = channel & ~0x1;
                    regData0 = tr_read_int(TPA_0, FACPM, ~even_channel, &error_code);
                    int patSelect = (regData0 >> vecDataFieldOffset) & 0xC0;
                    CHECK_EQUAL(expPatSelect, patSelect);
                    if (pin_fail == false && (patSelect != expPatSelect))
                        std::cout << "--FAIL-- vecOffset = " << vecOffset << " even Channel=" << even_channel << " FACPM PatSelect not loaded corectly" << std::endl;

                    // odd channel
                    int odd_channel  = channel | 0x1;
                    regData0 = tr_read_int(TPA_0, FACPM, ~odd_channel, &error_code);
                    patSelect = (regData0 >> vecDataFieldOffset) & 0xC0;
                    CHECK_EQUAL(expPatSelect, patSelect);
                    if (pin_fail == false && (patSelect != expPatSelect))
                        std::cout << "--FAIL-- vecOffset = " << vecOffset << " odd Channel=" << odd_channel << " FACPM PatSelect not loaded corectly" << std::endl;

                    int pin_pgid = (*pinItr).GetPgid();
                    int imode = timeset_lookup->GetIMode(pin_pgid, (*pinItr).GetSite());

                    // 32 ch mode
                    if (imode == EV_PIN_PEC_MODE_FX2_8CH) {
                        // alternate even channel
                        int alternate_even_channel = (even_channel < FX1_MAX_TESTER_PINS) ? (even_channel + FX1_MAX_TESTER_PINS) : (even_channel - FX1_MAX_TESTER_PINS);
                        regData0 = tr_read_int(TPA_0, FACPM, ~alternate_even_channel, &error_code);
                        patSelect = (regData0 >> vecDataFieldOffset) & 0xC0;
                        CHECK_EQUAL(expPatSelect, patSelect);
                        if (pin_fail == false && (patSelect != expPatSelect))
                            std::cout << "--FAIL-- vecOffset = " << vecOffset << " alternate_even Channel=" << alternate_even_channel << " FACPM PatSelect not loaded corectly" << std::endl;

                        // alternate odd channel
                        int alternate_odd_channel = (odd_channel < FX1_MAX_TESTER_PINS) ? (odd_channel + FX1_MAX_TESTER_PINS) : (odd_channel - FX1_MAX_TESTER_PINS);
                        regData0 = tr_read_int(TPA_0, FACPM, ~alternate_odd_channel, &error_code);
                        patSelect = (regData0 >> vecDataFieldOffset) & 0xC0;
                        CHECK_EQUAL(expPatSelect, patSelect);
                        if (pin_fail == false && (patSelect != expPatSelect))
                            std::cout << "--FAIL-- vecOffset = " << vecOffset << " alternate_odd Channel=" << alternate_odd_channel << " FACPM PatSelect not loaded corectly" << std::endl;
                    } // imode
                } // !(patType == PAT_DPM)
            } // pinItr
        } // for siteItr
    } // if checkPins
} 

TEST(spr125321)
{
    if (DBDone == false)
        return;

    OpVar var("EnableSPR125321Test");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    PinML pins("PinFilter");
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test

    cout << endl << "Start of spr125321 Tests" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing spr125321 test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    //  sub-TEST-1
    {
        UnitTestSetupObjects setupObjects("FmtUnX1", "DCMask", "ACMask", "FmtLevels", "SetupFmtUnX1_spr125321_CPM_for_DSPSend_Data");
        CHECK(setupObjects.Valid());
        {
            PinML logPins("HiPins");
            logPins *= pins;
            utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
            logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());

	    UnsignedS maxWords = 64;
	    DIGITAL.ClearAllSends();
	    DIGITAL.DefineParallelSend("SendRef1Pins_even", "DspSend1", "DspRef1", "DspGroup1", maxWords);
	    
	    UnsignedM1D sendData1(maxWords, 0);
	    DIGITAL.LoadSend("DspSend1", sendData1);

            StringS1D names(1);
            names[0] = "DspSend1";
            DIGITAL.StartSend(names);

            StringS burstName("ParallelDspSendX1_spr125321");
            cout << "  Test Burst = " << burstName << endl;
            DIGITAL.TestPattern(burstName, true, TM_PASS);
            if (RunTime.BreakpointActive("spr125321"))
                RunTime.Breakpoint("spr125321", StringS("DSPSend-Init\n"));
        }
    } // DSPSend Init

    //  sub-TEST-2
    {
        UnitTestSetupObjects setupObjects("FmtUnX1", "DCMask", "ACMask", "FmtLevels", "SetupFmtUnX1_spr125321_CPM_calling_DPM");
        CHECK(setupObjects.Valid());
        {
            PinML logPins("HiPins");
            logPins *= pins;
            utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
            logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());

            StringS burstName("DpmX1Simple_spr125321");
            cout << "  Test Burst = " << burstName << endl;
            DIGITAL.TestPattern(burstName, true, TM_PASS);
            if (RunTime.BreakpointActive("spr125321"))
                RunTime.Breakpoint("spr125321", StringS("CPM-calling-DPM\n"));

            EVO_TIPattern *tipat_ptr = (EVO_TIPattern *)TR_FindSymbol(burstName, EV_TI_PATTERN);
            CHECK_ABORT_FAIL(tipat_ptr != NULL);
            PatternLV* generic_patlv = tipat_ptr->GetGenericPatternLVI(0);
            CHECK(generic_patlv != NULL);

            UTLPatternSupport patSupport(tipat_ptr->GetTIPatternID());
            UTLPatternNamespaceSupport patternNamespaceSupport = patSupport.GetPatternNameSpace();

            XS_TimeSetLookup* timeset_lookup = XS_TSLookupManager::Instance()->GetTimeSetLookup(patternNamespaceSupport.GetID());
            CHECK_ABORT_FAIL(timeset_lookup != NULL);

            unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");

            UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();

            // Iterate digital slices
            for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
                int dataRatio = (*dsIter).GetDataRatio();
                UTLSrcPatVarSupport src_patlv = patSupport.GetSourcePatternVar(*dsIter);

                UTLPatternType cpatType(XS_CPM_PAT, digital_typeid, dataRatio);

                UTLInstrPatVarSupport cpat_translv = patSupport.GetTranslatedPatternVar(*dsIter, cpatType);
                XS_PatternLV *cpatlv = XS_PatternLVManager::Instance()->GetPatternLV(cpat_translv.GetID());
                if (cpatlv != NULL) {
                    // check the contents of the CPM pattern memory
                    int vecOffset = 7; 
                    CheckPatSelect(cpatlv, timeset_lookup, src_patlv, vecOffset, PAT_DPM);
                } //  (cpatlv != NULL)
            } // dsIter
        }
    } // CPM_calling_DPM

    //  sub-TEST-3
    {
        UnitTestSetupObjects setupObjects("FmtUnX1", "DCMask", "ACMask", "FmtLevels", "SetupFmtUnX1_spr125321_CPM_for_DSPSend_Data");
        CHECK(setupObjects.Valid());
        {
            PinML logPins("HiPins");
            logPins *= pins;
            utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
            logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());

            StringS burstName("ParallelDspSendX1_spr125321");
            cout << "  Test Burst = " << burstName << endl;

            for (int ii=0; ii<3; ++ii) {
                DIGITAL.TestPattern(burstName, true, TM_PASS);
                if (RunTime.BreakpointActive("spr125321")) {
                    ostringstream ss;
                    ss << "Overlay-" << ii; 
                    RunTime.Breakpoint("spr125321", StringS(ss.str().c_str()));
                }

                EVO_TIPattern *tipat_ptr = (EVO_TIPattern *)TR_FindSymbol(burstName, EV_TI_PATTERN);
                CHECK_ABORT_FAIL(tipat_ptr != NULL);
                PatternLV* generic_patlv = tipat_ptr->GetGenericPatternLVI(0);
                CHECK(generic_patlv != NULL);

                UTLPatternSupport patSupport(tipat_ptr->GetTIPatternID());
                UTLPatternNamespaceSupport patternNamespaceSupport = patSupport.GetPatternNameSpace();

                XS_TimeSetLookup* timeset_lookup = XS_TSLookupManager::Instance()->GetTimeSetLookup(patternNamespaceSupport.GetID());
                CHECK_ABORT_FAIL(timeset_lookup != NULL);

                unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");

                UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
                int vecOffset = ((ii == 0) ? 7  : 11); 

                // Iterate digital slices
                for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
                    int dataRatio = (*dsIter).GetDataRatio();
                    UTLSrcPatVarSupport src_patlv = patSupport.GetSourcePatternVar(*dsIter);

                    UTLPatternType cpatType(XS_CPM_PAT, digital_typeid, dataRatio);

                    UTLInstrPatVarSupport cpat_translv = patSupport.GetTranslatedPatternVar(*dsIter, cpatType);
                    XS_PatternLV *cpatlv = XS_PatternLVManager::Instance()->GetPatternLV(cpat_translv.GetID());
                    if (cpatlv != NULL) {
                        // check the contents of the CPM pattern memory
                        CheckPatSelect(cpatlv, timeset_lookup, src_patlv, vecOffset, PAT_CPM);
                    } //  (cpatlv != NULL)
                } // dsIter

                if (ii==0) {
                    std::cout << "Modifying MicroInstrn 1..." << std::endl;                
                    bool bstatus = generic_patlv->SetMicroInstruction(7, "NOP");
                    CHECK(bstatus==true);
                    bstatus = generic_patlv->SetMicroInstruction(11, "SELECT 0");
                    CHECK(bstatus==true);
                }
                else if (ii==1) {
                    std::cout << "Modifying MicroInstrn 2..." << std::endl;                
                    bool bstatus = generic_patlv->SetPinReferences(18, "N ");
                    CHECK(bstatus==true);
                }
            }
        }
    } // DSPSend

    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
} // spr125321

TEST(PatternTriggerLoadTest)
{
    if (DBDone == false)
        return;
    //bool checkResults = true;
    OpVar tr_var("CheckTestResults");
    //if (tr_var.Valid() && (tr_var.GetContent().GetBoolValue() == false))
        //checkResults = false;

    OpVar var("EnablePatternTriggerLoadTest");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    PinML pins("PinFilter");

    cout << endl;
    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Pattern Trigger Load test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    for (int index = 0; index < NumTriggers; index++)
    {
        UnitTestSetupObjects setupObjects(PatternTriggersData[index].testGroupName.c_str(), 
                                          PatternTriggersData[index].setupName.c_str(),
                                          "DCMask", "ACMask", "FmtLevels", "SyncTablePat");
        CHECK_ABORT_FAIL(setupObjects.Valid());

        TMResultM resultM;

        int numPatterns = sizeof(PatternTriggersData[index].patterns) / sizeof(PatternLoadInfoStruct);
        for (int patternIndex = 0; patternIndex < numPatterns; patternIndex++)
        {
            const char *burstName = PatternTriggersData[index].patterns[patternIndex].PatName;
            cout << "  Test Burst = " << burstName << endl;

            resultM = DIGITAL.TestPattern(StringS(burstName), true, TM_PASS);
            std::string breakpointName = "Pattern Trigger Load test ";
            breakpointName += (const char *)burstName;
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("Pattern Trigger Load test"));

            CheckPatternLoad(PatternTriggersData[index].patterns[patternIndex]);
        }
    }
}


struct DspSendPinData_t {
    DspSendPinData_t(PinML ipina, PinML ipinb, PinML opina, PinML opinb):
	inpina(ipina), inpinb(ipinb), outpina(opina), outpinb(opinb) {}
    PinML inpina;
    PinML inpinb;
    PinML outpina;
    PinML outpinb;
};


void TestDspSend(const char* testName, const char* testGroupName, const char* patSetupName,  int numPats, PatEditStruct* patModData)
{
    IMPORT_UT_CONTEXT();
    bool checkResults = true;
    OpVar tr_var("CheckTestResults");
    if (tr_var.Valid() && (tr_var.GetContent().GetBoolValue() == false))
	checkResults = false;


    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects(testGroupName, "DCMask", "ACMask", "FmtLevels", patSetupName);
    CHECK(setupObjects.Valid());
    {

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing " << testName << " DspSend test" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PatternSetup patSetup(patSetupName);
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        bool has_fail = false;

	// find the first set of dsp pins that are valid for the tester we are on some we can execute the pattern.
	// we only need to test one set of pins because we are just executing the pattern to test the Select loacation
	// resolve. It will be the same for all the board types.
	
	vector<DspSendPinData_t> params;
	PinML sendPins1; 
	PinML sendPins2;
	PinML sendPins1c; 
	PinML sendPins2c;
	
	PinML pinMl1a("InPins1a");
	PinML pinMl1b("InPins1b");
	PinML pinMl1oa("OutPins1a");
	PinML pinMl1ob("OutPins1b");
	
	PinML pinMl2a("InPins2a");
	PinML pinMl2b("InPins2b");
	PinML pinMl2oa("OutPins2a");
	PinML pinMl2ob("OutPins2b");
		
	PinML pinMl3a("InPins3a");
	PinML pinMl3b("InPins3b");
	PinML pinMl3oa("OutPins3a");
	PinML pinMl3ob("OutPins3b");
		
	PinML pinMl4a("InPins4a");
	PinML pinMl4b("InPins4b");
	PinML pinMl4oa("OutPins4a");
	PinML pinMl4ob("OutPins4b");
	
	PinML pinMl5a("InPins5a");
	PinML pinMl5b("InPins5b");
	PinML pinMl5oa("OutPins5a");
	PinML pinMl5ob("OutPins5b");
	
	PinML pinMl6a("InPins6a");
	PinML pinMl6b("InPins6b");
	PinML pinMl6oa("OutPins6a");
	PinML pinMl6ob("OutPins6b");
	
	
	DspSendPinData_t dspPins1(pinMl1a, pinMl1b, pinMl1oa, pinMl1ob);
	DspSendPinData_t dspPins2(pinMl2a, pinMl2b, pinMl2oa, pinMl2ob);
	DspSendPinData_t dspPins3(pinMl3a, pinMl3b, pinMl3oa, pinMl3ob);
	DspSendPinData_t dspPins4(pinMl4a, pinMl4b, pinMl4oa, pinMl4ob);
	DspSendPinData_t dspPins5(pinMl5a, pinMl5b, pinMl5oa, pinMl5ob);
	DspSendPinData_t dspPins6(pinMl6a, pinMl6b, pinMl6oa, pinMl6ob);
	
	params.push_back(dspPins1);
	params.push_back(dspPins2);
	params.push_back(dspPins3);
	params.push_back(dspPins4);
	params.push_back(dspPins5);
	params.push_back(dspPins6);
	for (vector<DspSendPinData_t>::iterator it = params.begin(); it != params.end(); it++) {
	    sendPins1 = it->inpina;
	    sendPins2 = it->inpinb;
	    sendPins1c = it->outpina;
	    sendPins2c = it->outpinb;
	    if (!usePins(sendPins1) || !usePins(sendPins2)) continue;
	    break;
	}
	
		

	for (int patIndex = 0; patIndex < numPats; patIndex++) {
    	    const char* PatName = patModData[patIndex].patData.PatName;
	    int expectedCount = patModData[patIndex].startCount;

	    EVO_TIPattern *tipat = (EVO_TIPattern*)TR_FindSymbol(PatName, EV_TI_PATTERN);
	    CHECK(tipat!= NULL);
	    PatternLV* generic_patlv = tipat->GetGenericPatternLVI(0);
	    CHECK(generic_patlv != NULL);
	    bool bstatus = false;

	    // setup dsp send waveforms with 64 elements
	    UnsignedS maxWords = 64;
	    DIGITAL.ClearAllSends();
	    DIGITAL.DefineParallelSend(sendPins1, "DspSend1", "DspRef1", "DspGroup1", maxWords);
	    DIGITAL.DefineParallelSend(sendPins2, "DspSend2", "DspRef2", "DspGroup1", maxWords);
	    
	    UnsignedM1D sendData1(maxWords, 0);
	    UnsignedM1D sendData2(maxWords, 0);
	    
	    int dindex =0;
	    for (int index = 0; index < 4; index++) {
		for (uint32_t wordNo = 0; wordNo < 16; wordNo++)   {
		    sendData1.SetValue(dindex++, wordNo);
		}
	    }
	    
	    // setup dsp send waveforms with 64 elements
	    dindex =0;
	    for (int index = 0; index < 4; index++) {
		int wordNo2 = 15;
		for (int vindex =0; vindex < 16; vindex++)    {
		    sendData2.SetValue(dindex++, wordNo2);
		    wordNo2--;
		}
	    }
	    
	    
	    DIGITAL.LoadSend("DspSend1", sendData1);
	    DIGITAL.LoadSend("DspSend2", sendData2);
	    
	    for (int editIndex = 0; editIndex < patModData[patIndex].numEdits; editIndex++) {
		cout << "----------------------------------------------------------------------------"  << endl;
		switch (patModData[patIndex].PatOperation[editIndex].Operation) {
		case EditVector: 
		    {
			cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset << ", Edit PinReference = " << patModData[patIndex].PatOperation[editIndex].microInstr << endl;
			bstatus = generic_patlv->SetPinReferences(patModData[patIndex].PatOperation[editIndex].vecOffset, std::string(patModData[patIndex].PatOperation[editIndex].microInstr));
			CHECK(bstatus==true);
		    }
		    break;
		default:
		    break;
		}

		
		if (patModData[patIndex].PatOperation[editIndex].Translate == false) continue;

		cout << "----------------------------------------------------------------------------"  << endl;
		
		patModData[patIndex].patData.patType = patModData[patIndex].PatOperation[editIndex].modPatType;
		

	    
		cout << "  Test PatternName = " << PatName << endl;
		
		
		StringS1D names(1);
		names[0] = "DspSend1";
		//	    names[1] = "DspSend2";
		
		DIGITAL.StartSend(names);
		
		if (RunTime.BreakpointActive("AfterSetup"))
		    RunTime.Breakpoint("AfterSetup", StringS("DspSend setup\n"));

		//-------------------------------------------------------------------------------------------------
		// temporary workaround because of bug processing SetActivePins in incremental changes
		// Remove this block (SetActivePins/TestPattern) when the incremental issue is fixed.
		patSetup.SetActivePins(sendPins1c+sendPins2c);
		resultM = DIGITAL.TestPattern(StringS(PatName), true, (patModData[patIndex].PatOperation[editIndex].expectPass)?TM_PASS:TM_FAIL);
		//-------------------------------------------------------------------------------------------------
		    
		patSetup.SetActivePins(sendPins1c+sendPins2c);

		if (RunTime.BreakpointActive("AfterDspSendBurst"))
		    RunTime.Breakpoint("AfterDspSendBurst", StringS("DspSend SetActivePins(sendPins1c+SendPins2c)\n"));
		

		resultM = DIGITAL.TestPattern(StringS(PatName), true, (patModData[patIndex].PatOperation[editIndex].expectPass)?TM_PASS:TM_FAIL);
		if (checkResults) {
		    if (patModData[patIndex].PatOperation[editIndex].expectPass) {
			CHECK(resultM == TM_PASS);
			// check the count and verify it is the expected count.
			validateCycleCount(pins, expectedCount);
		    }
		    else
        	        CHECK(resultM == TM_FAIL);
		    
		    if (patModData[patIndex].patData.ExpectedResult && resultM != TM_PASS) {
			for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
			    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
		    }
		}

		if (RunTime.BreakpointActive("AfterDspSendBurst"))
		    RunTime.Breakpoint("AfterDspSendBurst", StringS("DspSend TestPattern\n"));
		
		CheckPatternLoad(patModData[patIndex].patData);
		
	    }  // edit index loop

	    DIGITAL.ClearAllSends();
	}
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}





TEST(DspSendX1Pats)
{
    if (DBDone == false)
        return;

    OpVar var("EnableDspSendX1Tests");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
	return;

    TestDspSend("X1 Dsp Send Load","FmtUnX1", "SetupFmtUnX1", EV_DIM(PatternLoaderX1DspSendPats), PatternLoaderX1DspSendPats);
 }


TEST(DspSendX2Pats)
{
    if (DBDone == false)
        return;

    OpVar var("EnableDspSendX2Tests");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
	return;

    TestDspSend("X2 Dsp Send Load","FmtUnX2", "SetupFmtUnX2", EV_DIM(PatternLoaderX2DspSendPats), PatternLoaderX2DspSendPats);
 }







struct RegSendPinData_t {
    RegSendPinData_t(PinML ipina, PinML ipinb, PinML opina, PinML opinb):
	inpina(ipina), inpinb(ipinb), outpina(opina), outpinb(opinb) {}
    PinML inpina;
    PinML inpinb;
    PinML outpina;
    PinML outpinb;
};


void TestRegSend(const char* testName, const char* testGroupName, const char* patSetupName,  int numPats, PatEditStruct* patModData)
{
    IMPORT_UT_CONTEXT();
    bool checkResults = true;
    OpVar tr_var("CheckTestResults");
    if (tr_var.Valid() && (tr_var.GetContent().GetBoolValue() == false))
	checkResults = false;


    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects(testGroupName, "DCMask", "ACMask", "FmtLevels", patSetupName);
    CHECK(setupObjects.Valid());
    {

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing " << testName << " RegSend test" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PatternSetup patSetup(patSetupName);
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        bool has_fail = false;

	// find the first set of reg send pins that are valid for the tester we are on some we can execute the pattern.
	// we only need to test one set of pins because we are just executing the pattern to test the Select loacation
	// resolve. It will be the same for all the board types.
	
	vector<RegSendPinData_t> params;
	PinML sendPins1; 
	PinML sendPins1c; 
	
	PinML pinMl1a("InPins1a");
	PinML pinMl1b("InPins1b");
	PinML pinMl1oa("OutPins1a");
	PinML pinMl1ob("OutPins1b");
	
	PinML pinMl2a("InPins2a");
	PinML pinMl2b("InPins2b");
	PinML pinMl2oa("OutPins2a");
	PinML pinMl2ob("OutPins2b");
	
	PinML pinMl3a("InPins3a");
	PinML pinMl3b("InPins3b");
	PinML pinMl3oa("OutPins3a");
	PinML pinMl3ob("OutPins3b");
	
	PinML pinMl4a("InPins4a");
	PinML pinMl4b("InPins4b");
	PinML pinMl4oa("OutPins4a");
	PinML pinMl4ob("OutPins4b");
	
	PinML pinMl5a("InPins5a");
	PinML pinMl5b("InPins5b");
	PinML pinMl5oa("OutPins5a");
	PinML pinMl5ob("OutPins5b");
	
	PinML pinMl6a("InPins6a");
	PinML pinMl6b("InPins6b");
	PinML pinMl6oa("OutPins6a");
	PinML pinMl6ob("OutPins6b");
	
	
	RegSendPinData_t regSendPins1(pinMl1a, pinMl1b, pinMl1oa, pinMl1ob);
	RegSendPinData_t regSendPins2(pinMl2a, pinMl2b, pinMl2oa, pinMl2ob);
	RegSendPinData_t regSendPins3(pinMl3a, pinMl3b, pinMl3oa, pinMl3ob);
	RegSendPinData_t regSendPins4(pinMl4a, pinMl4b, pinMl4oa, pinMl4ob);
	RegSendPinData_t regSendPins5(pinMl5a, pinMl5b, pinMl5oa, pinMl5ob);
	RegSendPinData_t regSendPins6(pinMl6a, pinMl6b, pinMl6oa, pinMl6ob);
	
	params.push_back(regSendPins1);
	params.push_back(regSendPins2);
	params.push_back(regSendPins3);
	params.push_back(regSendPins4);
	params.push_back(regSendPins5);
	params.push_back(regSendPins6);
	for (vector<RegSendPinData_t>::iterator it = params.begin(); it != params.end(); it++) {
	    sendPins1 = it->inpina + it->inpinb;
	    sendPins1c = it->outpina + it->outpinb;
	    if (!usePins(sendPins1)) continue;
	    break;
	}
	
	for (int patIndex = 0; patIndex < numPats; patIndex++) {
    	    const char* PatName = patModData[patIndex].patData.PatName;
	    int expectedCount = patModData[patIndex].startCount;

	    EVO_TIPattern *tipat = (EVO_TIPattern*)TR_FindSymbol(PatName, EV_TI_PATTERN);
	    CHECK(tipat!= NULL);
	    PatternLV* generic_patlv = tipat->GetGenericPatternLVI(0);
	    CHECK(generic_patlv != NULL);
	    bool bstatus = false;

	    // setup dsp send waveforms with 64 elements
	    UnsignedS maxWords = 64;
            DIGITAL.ClearAllSends();
            DIGITAL.DefineParallelSend(sendPins1, "RegSend1", "RegRef1", "RegGroup1", maxWords);

            UnsignedM1D sendData1(maxWords, 0);

	    int dindex =0;
	    for (uint32_t wordNo = 0; wordNo < 64; wordNo++)   {
		sendData1.SetValue(dindex++, wordNo);
	    }


            DIGITAL.LoadSend("RegSend1", sendData1);
	    
	    for (int editIndex = 0; editIndex < patModData[patIndex].numEdits; editIndex++) {
		cout << "----------------------------------------------------------------------------"  << endl;
		switch (patModData[patIndex].PatOperation[editIndex].Operation) {
		case EditVector: 
		    {
			cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset << ", Edit PinReference = " << patModData[patIndex].PatOperation[editIndex].microInstr << endl;
			bstatus = generic_patlv->SetPinReferences(patModData[patIndex].PatOperation[editIndex].vecOffset, std::string(patModData[patIndex].PatOperation[editIndex].microInstr));
			CHECK(bstatus==true);
		    }
		    break;
		default:
		    break;
		}

		
		if (patModData[patIndex].PatOperation[editIndex].Translate == false) continue;

		cout << "----------------------------------------------------------------------------"  << endl;
		
		patModData[patIndex].patData.patType = patModData[patIndex].PatOperation[editIndex].modPatType;
		

	    
		cout << "  Test PatternName = " << PatName << endl;
		
		StringS1D names(1);
		names[0] = "RegSend1";
		
		DIGITAL.StartSend(names);
		
		if (RunTime.BreakpointActive("AfterSetup"))
		    RunTime.Breakpoint("AfterSetup", StringS("RegSend setup\n"));

		//-------------------------------------------------------------------------------------------------
		// temporary workaround because of bug processing SetActivePins in incremental changes
		// Remove this block (SetActivePins/TestPattern) when the incremental issue is fixed.
		patSetup.SetActivePins(sendPins1c);
		resultM = DIGITAL.TestPattern(StringS(PatName), true, (patModData[patIndex].PatOperation[editIndex].expectPass)?TM_PASS:TM_FAIL);
		//-------------------------------------------------------------------------------------------------

		patSetup.SetActivePins(sendPins1c);
		
		if (RunTime.BreakpointActive("AfterDspSendBurst"))
		    RunTime.Breakpoint("AfterDspSendBurst", StringS("RegSend SetActivePins(sendPins1c+SendPins2c)\n"));

		resultM = DIGITAL.TestPattern(StringS(PatName), true, (patModData[patIndex].PatOperation[editIndex].expectPass)?TM_PASS:TM_FAIL);

		if (checkResults) {
		    if (patModData[patIndex].PatOperation[editIndex].expectPass) {
			CHECK(resultM == TM_PASS);
			// check the count and verify it is the expected count.
			validateCycleCount(pins, expectedCount);
		    }
		    else
        	        CHECK(resultM == TM_FAIL);
		    
		    if (patModData[patIndex].patData.ExpectedResult && resultM != TM_PASS) {
			for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
			    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
		    }
		}

		if (RunTime.BreakpointActive("AfterRegSendBurst"))
		    RunTime.Breakpoint("AfterRegSendBurst", StringS("RegSend TestPattern\n"));
		
		CheckPatternLoad(patModData[patIndex].patData);
		
	    }  // edit index loop

	    DIGITAL.ClearAllSends();
	}
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}



TEST(RegSendX1Pats)
{
    if (DBDone == false)
        return;

    OpVar var("EnableRegSendX1Tests");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
	return;

    TestRegSend("X1 Reg Send Load","FmtUnX1", "SetupFmtUnX1", EV_DIM(PatternLoaderX1RegSendPats), PatternLoaderX1RegSendPats);
 }


TEST(RegSendX2Pats)
{
    if (DBDone == false)
        return;

    OpVar var("EnableRegSendX2Tests");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
	return;

    TestRegSend("X2 Reg Send Load","FmtUnX2", "SetupFmtUnX2", EV_DIM(PatternLoaderX2RegSendPats), PatternLoaderX2RegSendPats);
}





PatEditStruct patModData[] = {
    { { "CpmX1Ovl6" , PAT_CPM  , true, CheckAllVecs, -1, 0, {}}, 21, 53,
      {
      { EditVector, 2, 1, "11111111HHHHHHHH11111111HHHHHHHH11111111HHHHHHHH11111111HHHHHHHH11111111HHHHHHHH11111111HHHHHHHHCCCCCCCCCCCCCCCCCCCCCCCC", NULL, NULL, PAT_CPM, true, true },   // modify Aliases on 1 vector
      { EditVector, 6, 1, "22252221AAAAAAAH22252221AAAAAAAH22252221AAAAAAAH22252221AAAAAAAH22252221AAAAAAAH22225221AAAAAAAHCCCCCCCCCCCCCCCCCCCCCCCC", NULL, NULL, PAT_CPM, false, true },   // modify Aliases on 1 vector
      { EditSavePattern, 4, 1, NULL, "nop", NULL, PAT_CPM, false, true, -99},  
      { EditRemapPattern, 4, 1, NULL, "nop", NULL, PAT_CPM, false, true, -99},  
      { EditVector, 6, 1, "22222221AAAAAAAH22222221AAAAAAAH22222221AAAAAAAH22222221AAAAAAAH22222221AAAAAAAH22222221AAAAAAAHCCCCCCCCCCCCCCCCCCCCCCCC", NULL, NULL, PAT_CPM, true, true },   // modify Aliases on 1 vector
      { EditSavePattern, 4, 1, NULL, "nop", NULL, PAT_CPM, true, true, -99},  
      { EditVector, 8, 1, NULL, NULL, "T1", PAT_CPM, true, true},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 5, 1, NULL, "rpt 10", NULL, PAT_CPM, true, true, 9},                                                                                                                        // modify micro-instruction  on 1 vector
      { EditVector, 11, 1, NULL, "lca 10", NULL, PAT_CPM, true, true},                                                                                                                   // modify micro-instruction  on 1 vector
      { EditInsertVec, 15, 11, "22222111AAAAAHHH22222111AAAAAHHH22222111AAAAAHHH22222111AAAAAHHH22222111AAAAAHHH22222111AAAAAHHHCCCCCCCCCCCCCCCCCCCCCCCC", NULL, "T2", PAT_CPM, true, true },
      { EditDeleteVec, 15, 6, NULL, NULL, NULL, PAT_CPM, true, true},
      { EditVector, 4, 1, NULL, "rpt 100", NULL, PAT_BOTH, true, true, 99},  
      { EditInsertVec, 20, 41, "00000000LLLLLLLL00000000LLLLLLLL00000000LLLLLLLL00000000LLLLLLLL00000000LLLLLLLL00000000LLLLLLLLCCCCCCCCCCCCCCCCCCCCCCCC", NULL, "T2", PAT_BOTH, true, true },
      { EditVector, 22, 1, NULL, "LoopA 100", NULL, PAT_BOTH, true, false},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 25, 1, NULL, "EndLoopA",  NULL, PAT_BOTH, true, true, 396},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 28, 1, NULL, "LoopB 50",  NULL, PAT_BOTH, true, false},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 31, 1, NULL, "EndLoopB",  NULL, PAT_BOTH, true, true, 196},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 26, 1, NULL, "SetFlag(F1)",  NULL, PAT_BOTH, true, true},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 28, 1, NULL, "CLoopB 50",  NULL, PAT_BOTH, true, false},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 31, 1, NULL, "CEndLoopB F1",  NULL, PAT_BOTH, true, true, 2},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 22, 1, NULL, "Nop",  NULL, PAT_BOTH, true, false},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 25, 1, NULL, "Nop",  NULL, PAT_BOTH, true, true, -396},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 23, 1, NULL, "rpt 500000", NULL, PAT_BOTH, true, true, 499999},  
      { EditVector, 23, 1, NULL, "Nop",  NULL, PAT_BOTH, true, true, -499999},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 23, 1, NULL, "rpt 100000", NULL, PAT_BOTH, true, true, 99999},  
      { EditVector, 23, 1, NULL, "Nop",  NULL, PAT_BOTH, true, true, -99999},                                                                                                                            // modify WFTref on 1 vector
      { EditDeleteVec, 4, 1, NULL, NULL, NULL, PAT_CPM, true, true, -99},
      { EditInsertVec, 40, 100, "11111111HHHHHHHH11111111HHHHHHHH11111111HHHHHHHH11111111HHHHHHHH11111111HHHHHHHH11111111HHHHHHHHCCCCCCCCCCCCCCCCCCCCCCCC", NULL, "T2", PAT_BOTH, true, true },   // modify Aliases on 1 vector
      { EditVector, 10, 1, NULL, "Nop", NULL, PAT_BOTH, true, true},                                                                                                                   // modify micro-instruction  on 1 vector
      { EditVector, 25, 1, NULL, "Nop", NULL, PAT_BOTH, true, false},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 27, 1, NULL, "Nop", NULL, PAT_BOTH, true, false},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 30, 1, NULL, "Nop", NULL, PAT_BOTH, true, true, -198},                                                                                                                            // modify WFTref on 1 vector
      { EditDeleteLabels, 0, 1, NULL, NULL, NULL, PAT_DPM, true, true},
      { EditInsertVec, 4, 1, "22222111AAAAAHHH22222111AAAAAHHH22222111AAAAAHHH22222111AAAAAHHH22222111AAAAAHHH22222111AAAAAHHHCCCCCCCCCCCCCCCCCCCCCCCC", NULL, "T2", PAT_DPM, true, true },   // modify Aliases on 1 vector
      { EditVector, 5, 1, NULL, "Nop", NULL, PAT_DPM, true, true, -9},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 4, 1, NULL, "rpt 100", NULL, PAT_DPM, true, true, 99},  
      { EditVector, 100, 1, NULL, "rpt 200000", NULL, PAT_DPM, true, true, 199999},  
      { EditVector, 120, 1, NULL, "rpt 1000", NULL, PAT_DPM, true, true, 999}, 
      { EditVector, 6, 1, "32222221AAAAAAAH32222221AAAAAAAH32222221AAAAAAAH32222221AAAAAAAH32222221AAAAAAAH32222221AAAAAAAHCCCCCCCCCCCCCCCCCCCCCCCC", NULL, NULL, PAT_CPM, false, true },   // modify Aliases on 1 vector
      { EditVector, 6, 1, "22222221AAAAAAAH22222221AAAAAAAH22222221AAAAAAAH22222221AAAAAAAH22222221AAAAAAAH22222221AAAAAAAHCCCCCCCCCCCCCCCCCCCCCCCC", NULL, NULL, PAT_CPM, true, true },   // modify Aliases on 1 vector
      { EditSavePattern, 4, 1, NULL, "nop", NULL, PAT_DPM, true, true, -99},  
      { EditRemapPattern, 4, 1, NULL, "nop", NULL, PAT_DPM, true, true, -99},  
      { EditVector, 80, 1, NULL, "rpt 3000", NULL, PAT_DPM, true, true, 2999},  
      { EditVector, 2, 1, "22211111AAAHHHHH22211111AAAHHHHH22211111AAAHHHHH22211111AAAHHHHH22211111AAAHHHHH22211111AAAHHHHHCCCCCCCCCCCCCCCCCCCCCCCC", NULL, NULL, PAT_DPM, true, true },   // modify Aliases on 1 vector
      { EditAddLabel, 0, 1,  "cpm0vlS", NULL, NULL, PAT_BOTH, true, true},
      { EditVector, 100, 1, NULL, "Nop", NULL, PAT_BOTH, true, true, -199999},                                                                                                                   // modify micro-instruction  on 1 vector
      { EditVector, 80, 1, NULL, "Nop", NULL, PAT_BOTH, true, true, -2999},                                                                                                                   // modify micro-instruction  on 1 vector
      { EditVector, 101, 1, "11101111HHHHHHHH11111011HHHHHHHH11011111HHHHHHHH10111111HHHHHHHH11110111HHHHHHHH11011111HHHHHHHHCCCCCCCCCCCCCCCCCCCCCCCC", NULL, NULL, PAT_BOTH, false, true },   // modify Aliases on 1 vector
      { EditDeleteVec, 20, 141, NULL, NULL, NULL, PAT_BOTH, true, true, -999},
      { EditVector, 4, 1, NULL, "nop", NULL, PAT_CPM, true, true, -99},  
      { EditVector, 8, 1, NULL, NULL, "T2", PAT_CPM, true, true},                                                                                                                            // modify WFTref on 1 vector
      { EditDeleteVec, 15, 5, NULL, NULL, NULL, PAT_CPM, true, true},
      { EditSavePattern, 4, 1, NULL, "nop", NULL, PAT_CPM, true, true, -99},  
      },
    },
};


PatEditStruct patModX2Data[] = {
    { { "CpmX2Simple" , PAT_CPM  , true, CheckAllVecs, -1, 0, {}}, 1515, 59,
      {
	  { EditVector, 10, 1, NULL, "Nop",  NULL, PAT_CPM, true, false},                                                                                                                            
	  { EditVector, 14, 1, NULL, "Nop",  NULL, PAT_CPM, true, false, -70},                                                                                                                            
	  { EditVector, 18, 1, NULL, "Nop",  NULL, PAT_CPM, true, false},                                                                                                                            
	  { EditVector, 20, 1, NULL, "Nop",  NULL, PAT_CPM, true, false},                                                                                                                            
	  { EditVector, 24, 1, NULL, "Nop",  NULL, PAT_CPM, true, false},                                                                                                                            
	  { EditVector, 25, 1, NULL, "Nop",  NULL, PAT_CPM, true, false, -1393},                                                                                                                            
	  { EditVector, 28, 1, NULL, "Nop",  NULL, PAT_CPM, true, true, -10},                                                                                                                            
	  { EditVector, 2, 1, "0100000000000000LHLLLLLLLLLLLLLL0100000000000000LHLLLLLLLLLLLLLL0100000000000000LHLLLLLLLLLLLLLL0100000000000000LHLLLLLLLLLLLLLL0100000000000000LHLLLLLLLLLLLLLL0100000000000000LHLLLLLLLLLLLLLLCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC", NULL, NULL, PAT_CPM, true, true },   // modify Aliases on 1 vector
	  { EditVector, 6, 1, "0000010000000111LLLLLLLLLLLLLHHH0000001000000111LLLLLLLLLLLLLHHH0000010000000111LLLLLLLLLLLLLHHH0000000010000111LLLLLLLLLLLLLHHH0000000000100111LLLLLLLLLLLLLHHH0000100000000111LLLLLLLLLLLLLHHHCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC", NULL, NULL, PAT_CPM, false, true },   // modify Aliases on 1 vector
	  { EditVector, 6, 1, "0000000000000111LLLLLLLLLLLLLHHH0000000000000111LLLLLLLLLLLLLHHH0000000000000111LLLLLLLLLLLLLHHH0000000000000111LLLLLLLLLLLLLHHH0000000000000111LLLLLLLLLLLLLHHH0000000000000111LLLLLLLLLLLLLHHHCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC", NULL, NULL, PAT_CPM, true , true },   // modify Aliases on 1 vector
	  { EditVector, 8, 1, NULL, NULL, "T1", PAT_CPM, true, true},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 5, 1, NULL, "rpt 10", NULL, PAT_CPM, true, true, 9},                                                                                                                        // modify micro-instruction  on 1 vector
	  { EditVector, 11, 1, NULL, "lca 10", NULL, PAT_CPM, true, true},                                                                                                                   // modify micro-instruction  on 1 vector
	  { EditInsertVec, 15, 11, "0000000000000000XXXXXXXXXXXXXXXX0000000000000000XXXXXXXXXXXXXXXX0000000000000000XXXXXXXXXXXXXXXX0000000000000000XXXXXXXXXXXXXXXX0000000000000000XXXXXXXXXXXXXXXX0000000000000000XXXXXXXXXXXXXXXXCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC", NULL, "T2", PAT_CPM, true, true },
	  { EditDeleteVec, 15, 6, NULL, NULL, NULL, PAT_CPM, true, true},
	  { EditVector, 4, 1, NULL, "rpt 100", NULL, PAT_BOTH, true, true, 99},  
	  { EditInsertVec, 20, 41, "0000000000000000XXXXXXXXXXXXXXXX0000000000000000XXXXXXXXXXXXXXXX0000000000000000XXXXXXXXXXXXXXXX0000000000000000XXXXXXXXXXXXXXXX0000000000000000XXXXXXXXXXXXXXXX0000000000000000XXXXXXXXXXXXXXXXCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC", NULL, "T2", PAT_CPM, true, true },
	  { EditVector, 22, 1, NULL, "LoopA 100", NULL, PAT_BOTH, true, false},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 25, 1, NULL, "EndLoopA",  NULL, PAT_BOTH, true, true, 396},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 28, 1, NULL, "LoopB 50",  NULL, PAT_BOTH, true, false},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 31, 1, NULL, "EndLoopB",  NULL, PAT_BOTH, true, true, 196},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 26, 1, NULL, "SetFlag(F1)",  NULL, PAT_BOTH, true, true},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 28, 1, NULL, "CLoopB 50",  NULL, PAT_BOTH, true, false},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 31, 1, NULL, "CEndLoopB F1",  NULL, PAT_BOTH, true, true, 2},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 22, 1, NULL, "Nop",  NULL, PAT_BOTH, true, false},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 25, 1, NULL, "Nop",  NULL, PAT_BOTH, true, true, -396},                                                                                                                            // modify WFTref on 1 vector
	  { EditDeleteVec, 4, 1, NULL, NULL, NULL, PAT_CPM, true, true, -99},
	  { EditInsertVec, 40, 100, "0000000000000000XXXXXXXXXXXXXXXX0000000000000000XXXXXXXXXXXXXXXX0000000000000000XXXXXXXXXXXXXXXX0000000000000000XXXXXXXXXXXXXXXX0000000000000000XXXXXXXXXXXXXXXX0000000000000000XXXXXXXXXXXXXXXXCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC", NULL, "T2", PAT_CPM, true, true },
	  { EditVector, 10, 1, NULL, "Nop", NULL, PAT_BOTH, true, true},                                                                                                                   // modify micro-instruction  on 1 vector
	  { EditVector, 25, 1, NULL, "Nop", NULL, PAT_BOTH, true, false},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 27, 1, NULL, "Nop", NULL, PAT_BOTH, true, false},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 30, 1, NULL, "Nop", NULL, PAT_BOTH, true, true, -198},                                                                                                                            // modify WFTref on 1 vector
	  { EditDeleteLabels, 0, 1, NULL, NULL, NULL, PAT_BOTH, true, false},
	  { EditDeleteLabels, 19, 1, NULL, NULL, NULL, PAT_BOTH, true, false},
	  { EditDeleteLabels, 176, 1, NULL, NULL, NULL, PAT_DPM, true, true},
	  { EditInsertVec, 4, 1, "0100000000000000LHLLLLLLLLLLLLLL0100000000000000LHLLLLLLLLLLLLLL0100000000000000LHLLLLLLLLLLLLLL0100000000000000LHLLLLLLLLLLLLLL0100000000000000LHLLLLLLLLLLLLLL0100000000000000LHLLLLLLLLLLLLLLCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC", NULL, "T2", PAT_CPM, true, true },
	  { EditVector, 5, 1, NULL, "Nop", NULL, PAT_DPM, true, true, -9},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 4, 1, NULL, "rpt 100", NULL, PAT_DPM, true, true, 99},  
	  { EditVector, 100, 1, NULL, "rpt 10000", NULL, PAT_DPM, true, true, 9999},  
	  { EditVector, 120, 1, NULL, "rpt 1000", NULL, PAT_DPM, true, true, 999},  
	  { EditVector, 80, 1, NULL, "rpt 3000", NULL, PAT_DPM, true, true, 2999},  
	  { EditVector, 2, 1, "0100000000000000LHLLLLLLLLLLLLLL0100000000000000LHLLLLLLLLLLLLLL0100000000000000LHLLLLLLLLLLLLLL0100000000000000LHLLLLLLLLLLLLLL0100000000000000LHLLLLLLLLLLLLLL0100000000000000LHLLLLLLLLLLLLLLCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC", NULL, NULL, PAT_DPM, true, true },   // modify Aliases on 1 vector
	  { EditAddLabel, 0, 1,  "start", NULL, NULL, PAT_BOTH, true, true},
	  { EditVector, 100, 1, NULL, "Nop", NULL, PAT_BOTH, true, true, -9999},                                                                                                                   // modify micro-instruction  on 1 vector
	  { EditVector, 80, 1, NULL, "Nop", NULL, PAT_BOTH, true, true, -2999},                                                                                                                   // modify micro-instruction  on 1 vector
	  { EditVector, 101, 1, "0000010000000111LLLLLLLLLLLLLHHH0000001000000111LLLLLLLLLLLLLHHH0000010000000111LLLLLLLLLLLLLHHH0000000010000111LLLLLLLLLLLLLHHH0000000000100111LLLLLLLLLLLLLHHH0000100000000111LLLLLLLLLLLLLHHHCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC", NULL, NULL, PAT_CPM, false, true },   // modify Aliases on 1 vector
	  { EditDeleteVec, 20, 141, NULL, NULL, NULL, PAT_BOTH, true, true, -999},
	  { EditVector, 4, 1, NULL, "nop", NULL, PAT_CPM, true, true, -99},  
	  { EditVector, 8, 1, NULL, NULL, "T2", PAT_CPM, true, true},                                                                                                                            // modify WFTref on 1 vector
	  { EditDeleteVec, 15, 5, NULL, NULL, NULL, PAT_CPM, true, true},
	  { EditAddLabel, 19, 1,  "LoopStartX2", NULL, NULL, PAT_CPM, true, true},
	  { EditAddLabel, 31, 1,  "lastVector", NULL, NULL, PAT_CPM, true, true},
          { EditVector, 10, 1, NULL, "LoopA 15", NULL, PAT_CPM, true, false},                                                                                                                            // modify WFTref on 1 vector
          { EditVector, 14, 1, NULL, "EndLoopA", NULL, PAT_CPM, true, false, 70},  
          { EditVector, 18, 1, NULL, "LCA 200", NULL, PAT_CPM, true, false},                                                                                                                            // modify WFTref on 1 vector
          { EditVector, 20, 1, NULL, "SetFlag (F1)", NULL, PAT_CPM, true, false},                                                                                                                            // modify WFTref on 1 vector
          { EditVector, 24, 1, NULL, "COND NZCA", NULL, PAT_CPM, true, true},                                                                                                                            // modify WFTref on 1 vector
          { EditVector, 25, 1, NULL, "CJMP LoopStartX2, CA--", NULL, PAT_CPM, true, false, 1400},                                                                                                                            // modify WFTref on 1 vector
          { EditVector, 28, 1, NULL, "rpt 11", NULL, PAT_CPM, true, true, 10},                                                                                                                            // modify WFTref on 1 vector

      },
    },
};



PatEditStruct patModX1DspSendData[] = {
    { { "ParallelDspSendX1" , PAT_CPM  , true, CheckAllVecs, -1, 0, {}}, 507, 22,
      {
	  { EditVector, 20, 1, NULL, "N ",  NULL, PAT_CPM, false, true},
	  { EditVector, 32, 1, NULL, "N ",  NULL, PAT_CPM, false, true},
	  { EditVector, 40, 1, NULL, "H ",  NULL, PAT_CPM, false, true},
	  { EditVector, 70, 1, NULL, "H ",  NULL, PAT_CPM, false, true},
	  { EditVector, 20, 1, NULL, "H ",  NULL, PAT_CPM, false, true},
	  { EditVector, 32, 1, NULL, "H ",  NULL, PAT_CPM, false, true},
	  { EditVector, 40, 1, NULL, "N ",  NULL, PAT_CPM, false, true},
	  { EditVector, 70, 1, NULL, "N ",  NULL, PAT_CPM, true, true},
	  { EditVector, 268, 1, NULL, " H",  NULL, PAT_CPM, false, true},
	  { EditVector, 265, 1, NULL, " N",  NULL, PAT_CPM, false, true},
	  { EditVector, 290, 1, NULL, " H",  NULL, PAT_CPM, false, true},
	  { EditVector, 268, 1, NULL, " N",  NULL, PAT_CPM, false, true},
	  { EditVector, 265, 1, NULL, " H",  NULL, PAT_CPM, false, true},
	  { EditVector, 290, 1, NULL, " N",  NULL, PAT_CPM, true, true},
	  { EditVector, 395, 1, NULL, "HN",  NULL, PAT_CPM, false, true},
	  { EditVector, 397, 1, NULL, "NN",  NULL, PAT_CPM, false, true},
	  { EditVector, 400, 1, NULL, "NN",  NULL, PAT_CPM, false, true},
	  { EditVector, 405, 1, NULL, "HH",  NULL, PAT_CPM, false, true},
	  { EditVector, 395, 1, NULL, "NN",  NULL, PAT_CPM, false, true},
	  { EditVector, 397, 1, NULL, "HN",  NULL, PAT_CPM, false, true},
	  { EditVector, 400, 1, NULL, "  ",  NULL, PAT_CPM, false, true},
	  { EditVector, 405, 1, NULL, "NN",  NULL, PAT_CPM, true, true},
	  
      },
    },
};


PatEditStruct patModX2DspSendData[] = {
    { { "ParallelDspSendX2" , PAT_CPM  , true, CheckAllVecs, -1, 0, {}}, 315, 20,
      {
	  { EditVector, 20, 1, NULL, "N ",  NULL, PAT_CPM, false, true},
	  { EditVector, 32, 1, NULL, "H ",  NULL, PAT_CPM, false, true},
	  { EditVector, 40, 1, NULL, "H ",  NULL, PAT_CPM, false, true},
	  { EditVector, 70, 1, NULL, "H ",  NULL, PAT_CPM, false, true},
	  { EditVector, 20, 1, NULL, "H ",  NULL, PAT_CPM, false, true},
	  { EditVector, 32, 1, NULL, "N ",  NULL, PAT_CPM, false, true},
	  { EditVector, 40, 1, NULL, "N ",  NULL, PAT_CPM, false, true},
	  { EditVector, 70, 1, NULL, "N ",  NULL, PAT_CPM, true, true},
	  { EditVector, 100, 1, NULL, " H",  NULL, PAT_CPM, false, true},
	  { EditVector, 120, 1, NULL, " H",  NULL, PAT_CPM, false, true},
	  { EditVector, 100, 1, NULL, " N",  NULL, PAT_CPM, false, true},
	  { EditVector, 120, 1, NULL, " N",  NULL, PAT_CPM, true, true},
	  { EditVector, 163, 1, NULL, "NH",  NULL, PAT_CPM, false, true},
	  { EditVector, 177, 1, NULL, "HN",  NULL, PAT_CPM, false, true},
	  { EditVector, 181, 1, NULL, "NN",  NULL, PAT_CPM, false, true},
	  { EditVector, 208, 1, NULL, "HH",  NULL, PAT_CPM, false, true},
	  { EditVector, 163, 1, NULL, "NN",  NULL, PAT_CPM, false, true},
	  { EditVector, 177, 1, NULL, "NN",  NULL, PAT_CPM, false, true},
	  { EditVector, 181, 1, NULL, "H ",  NULL, PAT_CPM, false, true},
	  { EditVector, 208, 1, NULL, "NN",  NULL, PAT_CPM, true, true},
	  
      },
    },
};


PatEditStruct patModX1RegSendData[] = {
    { { "ParallelRegSendX1" , PAT_CPM  , true, CheckAllVecs, -1, 0, {}}, 152, 8,
      {
	  { EditVector, 20, 1, NULL, "H",  NULL, PAT_CPM, false, true},
	  { EditVector, 32, 1, NULL, "N",  NULL, PAT_CPM, false, true},
	  { EditVector, 40, 1, NULL, "H",  NULL, PAT_CPM, false, true},
	  { EditVector, 70, 1, NULL, "H",  NULL, PAT_CPM, false, true},
	  { EditVector, 20, 1, NULL, "N",  NULL, PAT_CPM, false, true},
	  { EditVector, 32, 1, NULL, "H",  NULL, PAT_CPM, false, true},
	  { EditVector, 40, 1, NULL, "N",  NULL, PAT_CPM, false, true},
	  { EditVector, 70, 1, NULL, "N",  NULL, PAT_CPM, true, true},
	  
      },
    },
};

PatEditStruct patModX2RegSendData[] = {
    { { "ParallelRegSendX2" , PAT_CPM  , true, CheckAllVecs, -1, 0, {}}, 56, 6,
      {
	  { EditVector, 20, 1, NULL, "N",  NULL, PAT_CPM, false, true},
	  { EditVector, 32, 1, NULL, "H",  NULL, PAT_CPM, false, true},
	  { EditVector, 40, 1, NULL, "H",  NULL, PAT_CPM, false, true},
	  { EditVector, 20, 1, NULL, "H",  NULL, PAT_CPM, false, true},
	  { EditVector, 32, 1, NULL, "N",  NULL, PAT_CPM, false, true},
	  { EditVector, 40, 1, NULL, "N",  NULL, PAT_CPM, true, true},
	  
      },
    },
};





TEST(TestX1IncEdit)
{
    //bool checkResults = true;
    OpVar tr_var("CheckTestResults");
    //if (tr_var.Valid() && (tr_var.GetContent().GetBoolValue() == false))
	//checkResults = false;

    OpVar var("EnableX1IncEdit");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestPatternLoad("X1 Incremental","FmtUnX1", "SetupFmtUnX1", EV_DIM(patModData), patModData);
}

TEST(TestX2IncEdit)
{
    //bool checkResults = true;
    OpVar tr_var("CheckTestResults");
    //if (tr_var.Valid() && (tr_var.GetContent().GetBoolValue() == false))
	//checkResults = false;

    OpVar var("EnableX2IncEdit");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestPatternLoad("X2 Incremental","FmtUnX2", "SetupFmtUnX2", EV_DIM(patModX2Data), patModX2Data);
}






TEST(TestX1DspSendIncEdit)
{
    OpVar var("EnableDspSendX1IncEdit");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestDspSend("X1 Dsp Send Incremental","FmtUnX1", "SetupFmtUnX1", EV_DIM(patModX1DspSendData), patModX1DspSendData);
}

TEST(TestX2DspSendIncEdit)
{
    OpVar var("EnableDspSendX2IncEdit");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestDspSend("X2 Dsp Send Incremental","FmtUnX2", "SetupFmtUnX2", EV_DIM(patModX2DspSendData), patModX2DspSendData);
}


TEST(TestX1RegSendIncEdit)
{
    OpVar var("EnableRegSendX1IncEdit");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestRegSend("X1 Reg Send Incremental","FmtUnX1", "SetupFmtUnX1", EV_DIM(patModX1RegSendData), patModX1RegSendData);
}


TEST(TestX2RegSendIncEdit)
{
    OpVar var("EnableRegSendX2IncEdit");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestRegSend("X2 Reg Send Incremental","FmtUnX2", "SetupFmtUnX2", EV_DIM(patModX2RegSendData), patModX2RegSendData);
}


PatEditStruct KeepAlivePats[] = {
    { { "PatCPM_WithKA", PAT_CPM, true, CheckAllVecs, -1}, 96, 1,
      { EditNone, 0, 1, NULL, NULL,  NULL, PAT_CPM, true, true},
    },
    { { "PatKAPCountUp" , PAT_KAP, true, CheckAllVecs, -1}, 96, 1, 
      { EditNone, 0, 1, NULL, NULL,  NULL, PAT_KAP, true, true},
    }
};
const unsigned int NumKeepAlivePats = sizeof(KeepAlivePats) / sizeof(PatEditStruct);

// skip checking vector 14 (where we substituted JMP to end of pattern in place of STOP_KA) and vector 24
// where we substituted the first vector of the keep alive pattern
PatternLoadInfoStruct KAPPat = {
     "PatCPM_WithKA", PAT_CPM, true, CheckSpecificVecs, -1, 23, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 15, 16, 17, 18, 19, 20, 21, 22, 23}
};

TEST(TestKAPSubstitution)
{
    if (DBDone == false) 
        return;

    OpVar var("EnableKeepAliveTests");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing TestKAPSubstitution test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    UnitTestSetupObjects utso ("SetupFmtUnX1");
    UTLDigitalSlice digSlice(0,1);
    XS_PatternLV *cpatlv = XS_PatternLVManager::Instance()->GetPatternLV("PatCPM_WithKA", XS_CPM_PAT, digSlice);
    XS_PatternLV *kpatlv = XS_PatternLVManager::Instance()->GetPatternLV("PatKAPCountUp", UTL_KAP_PAT, digSlice);

    EVO_TIPattern *tipat_ptr = (EVO_TIPattern *)TR_FindSymbol("PatCPM_WithKA", EV_TI_PATTERN);
    CHECK_ABORT_FAIL(tipat_ptr != NULL);
    UTLPatternSupport patSupport(tipat_ptr->GetTIPatternID());
    //
    // Mark keep alive pattern as the current one for this pattern
    DIGITAL.SetActiveKeepAlivePattern(UTL::Pattern("PatKAPCountUp"));
    DIGITAL.ExecutePattern("PatCPM_WithKA");

    XS_TimeSetLookup* timeset_lookup = cpatlv->GetTimeSetLookup();
    CHECK_ABORT_FAIL(timeset_lookup != NULL);

    // First do the normal checks on the parts of the pattern that have not been modified by keep alive
    // Which is all but vectors 14 and 24
    UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
    for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
        int dataRatio = (*dsIter).GetDataRatio();
        int domainId = (*dsIter).GetDomainId();
        UTLSrcPatVarSupport src_patlv = patSupport.GetSourcePatternVar(*dsIter);
        CheckCpmPattern(cpatlv, domainId, timeset_lookup, src_patlv, KAPPat);
    }
    //
    // Check the branch address of vector 14, it should point to vector 24
    evReg.Write (IGSTART, 0, cpatlv->GetPhysicalAddr() + 14);
    uint32_t igdatValue = evReg.Read (IGDAT, ~0);
    CHECK_EQUAL (cpatlv->GetPhysicalAddr() + 24, igdatValue);

    //
    // Check the vector data of vector 24, it should match the first vector of the KAP pattern
    XS_PatternWorkSpace* xs_ws = kpatlv->GetWSPtr();
    UTLSrcPatVarSupport kap_src_patlv = kpatlv->GetSourcePatLV();
    const std::vector<int>& pins = cpatlv->GetPinPgidList();
    int kap_offset = 0;       // first vector of the keep alive pattern
    int cpatlv_offset = 24;   // last vector of the CPM pattern
    for (auto pinIter = pins.begin(); pinIter != pins.end(); pinIter++)
    {
        std::vector<int> LtoGCellids = kap_src_patlv.GetLCellIdToCellIdLookup(*pinIter);
        int imode = timeset_lookup->GetIMode(*pinIter, SITE_1);
        const XS_PinLUData &lu_data = timeset_lookup->GetLTSAddress(*pinIter, EV_PIN_PEC_MODE_DATA(imode));
        utl_PinSRec pinSRec = UTL_GetPinRecFromPgid(*pinIter, SITE_1);
        int16 cellid = xs_ws->GetCellId(kap_offset, *pinIter);
        int gcellid = LtoGCellids[cellid];
        int ws_tsaddr = lu_data.LU[gcellid];

        XSMemoryReadHelper readHelper(pinSRec.GetInstance(), cpatlv->GetPhysicalAddr(), FACPM, FACPMA, 4);
        CHECK_EQUAL (ws_tsaddr, readHelper.Read(cpatlv_offset));
    }

    // clear the keep alive pattern and verify the STOP_KA is now a STOP
    DIGITAL.ClearActiveKeepAlivePattern();

    DIGITAL.ExecutePattern("PatCPM_WithKA");
    //
    // Check the instruction at the STOP_KA location (vector 14), it should be STOP
    evReg.Write (IGSTART, 0, cpatlv->GetPhysicalAddr() + 14);
    uint32_t iginsValue = evReg.Read (IGINS, ~0);
    CHECK_EQUAL (iginsValue, VX6_CPMMicroType1Bits[EVi_VX6_CPM_STOP].inst);
    igdatValue = evReg.Read (IGDAT, ~0);
    CHECK_EQUAL (igdatValue, VX6_CPMMicroType1Bits[EVi_VX6_CPM_STOP].data);

    // force pattern overlay to happen

    for (int OvlIndex = 0; OvlIndex < 2; OvlIndex++) {
        const char* BurstName = CpmOverlayData[OvlIndex].BurstName;
        DIGITAL.ExecutePattern(BurstName);
    }

    // run pattern with STOP_KA and verify it is STOP after the overlay has happend
    DIGITAL.ExecutePattern("PatCPM_WithKA");
    //
    // Check the instruction at the STOP_KA location (vector 14), it should be STOP
    evReg.Write (IGSTART, 0, cpatlv->GetPhysicalAddr() + 14);
    iginsValue = evReg.Read (IGINS, ~0);
    CHECK_EQUAL (iginsValue, VX6_CPMMicroType1Bits[EVi_VX6_CPM_STOP].inst);
    igdatValue = evReg.Read (IGDAT, ~0);
    CHECK_EQUAL (igdatValue, VX6_CPMMicroType1Bits[EVi_VX6_CPM_STOP].data);


}








