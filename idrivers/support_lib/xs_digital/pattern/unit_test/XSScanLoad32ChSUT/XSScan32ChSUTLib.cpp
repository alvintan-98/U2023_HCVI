// ***************************************************************************** 
// File:     XSPatternLoadSUTLIB.cpp
// Header:   
// 06/12/2015 Gary Tellgren Created
// ***************************************************************************** 

#include <unit_test/LtxSutMacros.h>
#include "RunTimeData.hxx"
#include "XS_WFCompiler.h"

#include "rtts_stubs.h" 
#include "TIPattern.hxx"
#include "XS_MicroInstObj.h"
#include "XS_TimesetLookup.h"
#include "utility_macros.h"
#include <algorithm>

using namespace std;
using namespace XS;
using namespace UTL;
using namespace XSPatWS;

// #define WFCompilerBug  0

enum checkType_t {
    CheckAllVecs,
    CheckRandomSampleVecs,   // vecs at block boundaries + random locations
    CheckSpecificVecs,
};

enum patType_t {
    PAT_CPM,
    PAT_DPM,
    PAT_KAP,
    PAT_SCAN,
    PAT_BOTH
}; 

struct PatternLoadInfoStruct {
    char PatName[256];
    patType_t patType;
    bool ExpectedResult;
    checkType_t patCheckType;
    int SamplesPerPin;
    int numSpecifcVecs;
    vector<int> vecsToCheck;
};


PatternLoadInfoStruct PatternLoaderDPMHDScanSetupPats[] = {
    { "PatScan4141HD", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan4141", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
};

const unsigned int NumDpmHDScanSetupPats = sizeof(PatternLoaderDPMHDScanSetupPats) / sizeof(PatternLoadInfoStruct);



// ***************************************************************************** 


#if DEBUG
void DumpDpmScanData(XS_PatternLV *dpatlv, UTLSrcPatVarSupport& src_patlv)
{
    IMPORT_UT_CONTEXT();
    std::vector<int> scanPins = src_patlv.GetScanPinList();
    if (!scanPins.size())
        return;

    int LoadAddr = dpatlv->GetPhysicalAddr();
    // Get the list of scan vectors in this pattern
    std::vector<std::pair<int, int> > scanOffsets = src_patlv.GetScanVectorList();
    // iterate over scan vectors
    for (vector<std::pair<int, int> >::const_iterator scanOffsetsIter = scanOffsets.begin(); scanOffsetsIter != scanOffsets.end(); scanOffsetsIter++)
    {
        int vectorOffset = scanOffsetsIter->first;
        int scanChainLength = scanOffsetsIter->second;
        int destBeginAddr = -1, destEndAddr = -1, loadOffset = -1, loadOffsetEnd = -1;
        dpatlv->GetGenericDestAddress(vectorOffset, destBeginAddr, destEndAddr);
        dpatlv->GetDestLoadAddress(destBeginAddr, loadOffset, loadOffsetEnd);
        for (int ii = 0; ii < scanPins.size(); ++ii) 
        {
            PinML scanPinML(UTL_GetPinMLFromPgid(scanPins[ii]));
            utl_IPinML iScanPins = UTL_GetInternalPinML(scanPinML);
            // iterate over scan pins
            for (utl_IPinMLIter pinItr = iScanPins.Begin(); !pinItr.End(); ++pinItr)
            {
                // get scan chain for this scan pin
                std::vector<int> scanData = src_patlv.GetScanVectorData(vectorOffset, pinItr->GetPgid());

                // get the list of tester channels for this scan chain
                std::vector<int> scanShiftOrder = dpatlv->GetScanShiftOrder(UTL_GetPinMFromPgid(scanPins[ii]), (*pinItr).GetSite());
                if (scanShiftOrder.empty()) continue;

                // read the loaded scan data from DPM
                std::vector<int> loadedScanData = dpatlv->ReadDpmScanData (loadOffset+1, loadOffsetEnd, scanShiftOrder);
                cout << "scanData = ";
                int chainLen = 0;
                for (vector<int>::const_iterator scanDataIter = scanData.begin(); (scanDataIter != scanData.end()); 
                    scanDataIter++, chainLen++)
                    cout << *scanDataIter;
                cout << endl;
                cout << "loadData = ";
                int iChain = 0;
                for (vector<int>::const_iterator loadedScanDataIter = loadedScanData.begin(); 
                    ( (iChain < chainLen) && (loadedScanDataIter != loadedScanData.end()) ); 
                    iChain++, loadedScanDataIter++) 
                    cout << *loadedScanDataIter;
                cout << endl;
            }
        }
    }
}
#endif

#if DEBUG
// Check the contents of the DPM memory vs the instrument PatternLV WorkSpace to verify the
// pattern was loaded correctly.
void DumpDpmPattern(XS_PatternLV *patlv)
{
    IMPORT_UT_CONTEXT();
    cout << __PRETTY_FUNCTION__ << " " << patlv->GetName() << endl;
    EVO_TIPattern *tipat_ptr = (EVO_TIPattern *)TR_FindSymbol(patlv->GetName(), EV_TI_PATTERN);
    CHECK_ABORT_FAIL(tipat_ptr != NULL);
    UTLPatternSupport patSupport(tipat_ptr->GetTIPatternID());
    int namespaceId = patSupport.GetPatternNameSpace().GetID();

    UTLPatternNamespaceSupport patternNamespaceSupport = patSupport.GetPatternNameSpace();
    XS_TimeSetLookup* timeset_lookup = XS_TSLookupManager::Instance()->GetTimeSetLookup(patternNamespaceSupport.GetID());
    CHECK_ABORT_FAIL(timeset_lookup != NULL);

    bool status = true;
    int LoadAddr = patlv->GetPhysicalAddr();
    int dataRatio = patlv->GetDataRatio();

    const std::vector<unsigned8> &periods = timeset_lookup->GetPeriodLTSAddress(UTLDigitalSlice(patlv->GetDigitalSlice()));
    const unsigned8 *pts_addr_array = &periods[0];
    CHECK_ABORT_FAIL(pts_addr_array != NULL);


    UTL::PinML patternPins = patlv->GetPatternPins();
    utl_IPinMLIter pinItr;
    if (patternPins.Valid())
    {
        utl_IPinML ipins = UTL_GetInternalPinML(patternPins);
        // Disable NULL_PINS and pins not of this hwType
        ipins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());

        for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr)
        {
            for (utl_IPinMLIter pinItr = ipins.Begin(*siteItr); !pinItr.End(); pinItr++)
            {
                unsigned32 site_bit = 1 << *siteItr;
                int pin_pgid = (*pinItr).GetPgid();
                cout << EV_Pgid(pin_pgid).GetName() << " ";
            }
            cout << endl;
        }
    }
    XS_PatternWorkSpace* xs_ws = patlv->GetWSPtr();
    if (xs_ws == NULL) {
	patlv->OpenSession(XS_WS_RND);
        xs_ws = patlv->GetWSPtr();
    }
    CHECK_ABORT_FAIL(xs_ws != NULL);
    int num_blocks = xs_ws->GetNumBlocks();
    int block_offset = 0;
    int block_size = 0;
    for (int block = 0; block < num_blocks; block++) {
        block_offset = xs_ws->GetBlockOffset(block);
        block_size = xs_ws->GetBlockSize(block);
        std::vector<int> checkLocs;
        for (int checkloc = block_offset; checkloc < block_offset+block_size; checkloc++)
            checkLocs.push_back(checkloc);

        int32 regData0, regData1;
        int error_code;
        std::map<int, int>::iterator lvecidIter;
        // check the requested locations for this block
        std::vector<int>::iterator locIter;
        for (locIter = checkLocs.begin(); locIter != checkLocs.end(); locIter++) {
            int offset = *locIter;
            int vectorAddress = LoadAddr+offset;
            int shift_value = (3 - (vectorAddress % 4)) * 8;
            tr_write_int(DPASTR, ~0, vectorAddress, TR_SECURITY_CODE);	 
            regData0 = tr_read_int(TPA_0, TSDLTSA, ~0, &error_code);
            int32 pts_hw = (regData0 >> shift_value) & 0x3f;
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
            int lsfsRptValue = 0;
            if (readInsr) {
                // check the micro-instruction
                XSmicro_instr_id microid;
                xs_ws->GetMicroInstId(offset);
                microid.data = xs_ws->GetMicroInstId(offset);
                const XSPatternMicroInstrData* xsmico = patlv->GetMicroInstData(microid);
                CHECK(xsmico != NULL);
                regData0 = tr_read_int(TPA_0, DPAIM0, ~0, &error_code);
                regData1 = tr_read_int(TPA_0, DPAIM1, ~0, &error_code);
                int rptLSB = (regData0 >> shift_value) & 0x3f;
                int rptMSB = (regData1 >> shift_value) & 0x1f;
                lsfsRptValue = (rptMSB << 6) | rptLSB;
            }
            // check the vector_data
            UTL::PinML patternPins = patlv->GetPatternPins(); 
            utl_IPinMLIter pinItr;
            if (patternPins.Valid()) {
                utl_IPinML ipins = UTL_GetInternalPinML(patternPins);
                // Disable NULL_PINS and pins not of this hwType
                ipins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
                for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr) {
                    for (utl_IPinMLIter pinItr = ipins.Begin(*siteItr); !pinItr.End(); pinItr++) {
                        unsigned32 site_bit = 1<<*siteItr;
                        int pin_pgid = (*pinItr).GetPgid();
                        int16 cellid = xs_ws->GetCellId(offset, pin_pgid);
                        // lopp through sites to get number imodes for different sites
                        int imode = timeset_lookup->GetIMode(pin_pgid, (*pinItr).GetSite());
                        const XS_PinLUData &lu_data = timeset_lookup->GetLTSAddress(pin_pgid, EV_PIN_PEC_MODE_DATA(imode));
                        int numCells = lu_data.LU.size();
                        const unsigned8 *lts_addr_array = &lu_data.LU[0];
                        int channel = pinItr->GetInstance();
                        int32 dpastr_addr = vectorAddress;
                        if (imode  == EV_PIN_PEC_MODE_FX2_8CH)
                            dpastr_addr = LoadAddr + (offset & (~0x7));
                        tr_write_int(DPASTR, 0, dpastr_addr, TR_SECURITY_CODE);	 
                        regData0 = tr_read_int(TPA_0, FADPM, ~channel, &error_code);
                        int vecDataFieldOffset = 0;
                        unsigned8 tsLtsa = 0;
                        if (imode == EV_PIN_PEC_MODE_FX2_8CH) {
                            vecDataFieldOffset = (7 - (vectorAddress % 8)) * 4;
                            tsLtsa = (regData0 >> vecDataFieldOffset) & 0x7;
                        } else {
                            vecDataFieldOffset = (3 - (vectorAddress % 4)) * 8;
                            tsLtsa = (regData0 >> vecDataFieldOffset) & 0x3f;
                        }
                        int cell = (std::find(lts_addr_array, lts_addr_array+numCells, tsLtsa) - lts_addr_array);
                        EVP_GCellID gcellId(cell, namespaceId, EVP_ID_GCellID);
                        cout << hex << (int)tsLtsa << " " << dec;
                        // if (cell == numCells)
                        //     cout << "? ";
                        // else
                        //     cout << gcellId.GetAlias(pin_pgid) << " ";
                    }
                    if (lsfsRptValue)
                        cout <<  " RPT" << lsfsRptValue;
                    cout << endl;
                }
            }
        }
    }
}
#endif

void CheckParallelVectorData(XS_PatternLV *dpatlv, UTLSrcPatVarSupport& src_patlv, XS_PatternWorkSpace* xs_ws, XS_TimeSetLookup* timeset_lookup, utl_IPinML &iPatternPins, int vectorOffset, int loadAddr)
{
    IMPORT_UT_CONTEXT();
    int loadOffset = -1, loadOffsetEnd = -1;
    dpatlv->GetDestLoadAddress(vectorOffset, loadOffset, loadOffsetEnd);

    for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr) 
    {
        for (utl_IPinMLIter pinItr = iPatternPins.Begin(*siteItr); !pinItr.End(); pinItr++) {
            unsigned32 site_bit = 1<<*siteItr;
            int pin_pgid = (*pinItr).GetPgid();
            std::vector<int> LtoCellids = src_patlv.GetLCellIdToCellIdLookup(pin_pgid);
            int16 lcellid = xs_ws->GetCellId(vectorOffset, pin_pgid);
            // loop through sites to get number imodes for different sites
            int imode = timeset_lookup->GetIMode(pin_pgid, (*pinItr).GetSite());
            const XS_PinLUData &lu_data = timeset_lookup->GetLTSAddress(pin_pgid, EV_PIN_PEC_MODE_DATA(imode));

            int cellid = LtoCellids[lcellid];
	    int invalid_timeset = -1;
#if !defined(WFCompilerBug)	    
	    invalid_timeset = 0;
#endif
	    
            int wsltsa = (cellid < lu_data.LU.size()) ? (lu_data.LU[cellid] & ((imode == EV_PIN_PEC_MODE_FX2_8CH) ? 0x7 : 0x3f)) : invalid_timeset;
            int channel = (*pinItr).GetInstance();

            XSMemoryReadHelper readHelper(channel, dpatlv->GetPhysicalAddr(), FADPM, _DPASTR4, (imode == EV_PIN_PEC_MODE_FX2_8CH) ? 8 : 4);
            int data = readHelper.Read (loadOffset); 
            CHECK_EQUAL(wsltsa, data);

            if (wsltsa != data)
            {
                cout << endl << "failure in pattern " << dpatlv->GetName() << " pin=" << EV_Pgid(pin_pgid).GetName() << " site=" << *siteItr << " channel=" << channel << "physAddr=" << dpatlv->GetPhysicalAddr() << " offset=" << vectorOffset << " loadOffset=" << loadOffset << " exp=" << hex << wsltsa << " act=" << data << dec << " lcellid=" << lcellid << endl;
            }            
        }
    }
}

// ***************************************************************************** 
void CheckDpmScanData (XS_PatternLV *dpatlv, UTLSrcPatVarSupport& src_patlv, XS_TimeSetLookup* timeset_lookup, XS_PatternWorkSpace* xs_ws)
{
    IMPORT_UT_CONTEXT();
    std::vector<int> scanPins = src_patlv.GetScanPinList();
    if (!scanPins.size())
        return;
    
    std::sort(scanPins.begin(), scanPins.end());

    UTL::PinML patternPins = src_patlv.GetPins();
    utl_IPinML iPatternPins = UTL_GetInternalPinML(patternPins);
    iPatternPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
    int error_code;
    cout << "    ScanPin: ";

    int loadAddr = dpatlv->GetPhysicalAddr();
    int iPin = 0;
    bool printPin = true;
    // Process and check the initial vector
    for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr) {
        iPin = 0;
        for (utl_IPinMLIter pinItr = iPatternPins.Begin(*siteItr); !pinItr.End(); pinItr++) {
            unsigned32 site_bit = 1<<*siteItr;
            int pin_pgid = (*pinItr).GetPgid();
            // loop through sites to get number imodes for different sites
            int imode = timeset_lookup->GetIMode(pin_pgid, (*pinItr).GetSite());
            const XS_PinLUData &lu_data = timeset_lookup->GetLTSAddress(pin_pgid, EV_PIN_PEC_MODE_DATA(imode));
            int numCells = lu_data.LU.size();
            const unsigned8 *lts_addr_array = &lu_data.LU[0];
            int vecDataFieldOffset = 0;
            bool scanPin = false;
            int tchan = (*pinItr).GetInstance();
            tr_write_int(DPASTR, 0, loadAddr, TR_SECURITY_CODE);
            int32 data = tr_read_int(TPA_0, FADPM, ~tchan, &error_code);
            if (imode  == EV_PIN_PEC_MODE_FX2_8CH) 
            {
                vecDataFieldOffset = (7 - (loadAddr % 8)) * 4;
                data = (data >> vecDataFieldOffset) & 0x7;
                if (data & 0x4) scanPin = true;
            } else {
                vecDataFieldOffset = (3 - (loadAddr % 4)) * 8;
                data = (data >> vecDataFieldOffset) & 0x3f;
                if (data & 0x20) scanPin = true;
            }
            if (scanPin)  {
                if (printPin) {
                    cout << EV_Pgid(pin_pgid).GetName() << " ";
                }
                CHECK_EQUAL(scanPins[iPin], pin_pgid);
                CHECK_EQUAL(EV_Pgid(pin_pgid).GetName(), EV_Pgid(scanPins[iPin]).GetName());
                iPin++;
            }
        }
        printPin = false;        
    }
    cout << endl;
    // Process and check background vectors
    // Get the list of scan vectors in this pattern
    std::vector<std::pair<int, int> > scanOffsets = src_patlv.GetScanVectorList();
    // iterate over scan offset vectors
    for (vector<std::pair<int, int> >::const_iterator scanOffsetsIter = scanOffsets.begin(); scanOffsetsIter != scanOffsets.end(); scanOffsetsIter++)
    {
        // source scan vector offset
        int vectorOffset = scanOffsetsIter->first;
        // check background vector
        CheckParallelVectorData(dpatlv, src_patlv, xs_ws, timeset_lookup, iPatternPins, vectorOffset, loadAddr);

        int destBeginAddr = -1, destEndAddr = -1, loadOffset = -1, loadOffsetEnd = -1;
        dpatlv->GetGenericDestAddress(vectorOffset, destBeginAddr, destEndAddr);
        // get scan vector loadOffset
        dpatlv->GetDestLoadAddress(destBeginAddr, loadOffset, loadOffsetEnd);
        for (int ii = 0; ii < scanPins.size(); ++ii) 
        {
            PinML scanPinML(UTL_GetPinMLFromPgid(scanPins[ii]));
            utl_IPinML iScanPins = UTL_GetInternalPinML(scanPinML);
            // iterate over scan pins
            for (utl_IPinMLIter pinItr = iScanPins.Begin(); !pinItr.End(); ++pinItr)
            {
                // get scan chain for this scan pin
                std::vector<int> scanData = src_patlv.GetScanVectorData(vectorOffset, pinItr->GetPgid());

                // get the list of tester channels for this scan chain
                std::vector<int> scanShiftOrder = dpatlv->GetScanShiftOrder(UTL_GetPinMFromPgid(scanPins[ii]), (*pinItr).GetSite());
                if (scanShiftOrder.empty()) continue;
                
                // read the loaded scan data from DPM
                std::vector<int> loadedScanData = dpatlv->ReadDpmScanData (loadOffset+1, loadOffsetEnd, scanShiftOrder);

                // iterate through the data to compare one by one
                for (vector<int>::const_iterator scanDataIter = scanData.begin(), loadedScanDataIter = loadedScanData.begin(); 
                    ((scanDataIter != scanData.end()) && (loadedScanDataIter != loadedScanData.end())); 
                    scanDataIter++, loadedScanDataIter++) 
                    CHECK_EQUAL (*scanDataIter, *loadedScanDataIter);
            }
        }
    }
}

// Check the contents of the DPM memory vs the instrument PatternLV WorkSpace to verify the
// pattern was loaded correctly.
void CheckDpmPattern(XS_PatternLV *dpatlv, 
                     int load_offset,
		     int domainId,
		     XS_TimeSetLookup* timeset_lookup, 
		     UTLSrcPatVarSupport& src_patlv,
		     const PatternLoadInfoStruct& patData)
{
    IMPORT_UT_CONTEXT();
    bool status = true;
    int loadAddr = dpatlv->GetPhysicalAddr() + load_offset;
    int dataRatio = dpatlv->GetDataRatio();

    const std::vector<unsigned8> &periods = timeset_lookup->GetPeriodLTSAddress(UTLDigitalSlice(dpatlv->GetDigitalSlice()));
    const unsigned8 *pts_addr_array = &periods[0];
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
        switch(patData.patCheckType) {
        case CheckAllVecs: {
            for (int checkloc = block_offset; checkloc < block_offset+block_size; checkloc++)
                checkLocs.push_back(checkloc);
        }
        break;
        case CheckRandomSampleVecs: {
            // add checks for first 5 vectors of the block
            for (int checkloc = block_offset; checkloc < block_offset+5 && checkloc < block_offset+block_size; checkloc++)
                checkLocs.push_back(checkloc);
            // add checks for last 5 vectors of the block
            for (int checkloc = block_offset+block_size-1; checkloc >= 0 && checkloc > block_offset+block_size-6; checkloc--)
                checkLocs.push_back(checkloc);
            srand (time(NULL));
            // add checks for SamplesPerPin number of random vectors to check in the block
            for (int numRandomSamples = 0; numRandomSamples < patData.SamplesPerPin; numRandomSamples++) {
                int randLoc = (rand() % block_size) + block_offset;
                checkLocs.push_back(randLoc);
            }
        }
        break;
        case CheckSpecificVecs:
            checkLocs = patData.vecsToCheck;
            break;
        }
        int32 regData0, regData1;
        int error_code;
        std::map<int, int> LVecidToPLTSA;
        std::map<int, int>::iterator lvecidIter;
        // check the requested locations for this block
        std::vector<int>::iterator locIter;
        int count = 0;
        for (locIter = checkLocs.begin(); locIter != checkLocs.end(); locIter++) {
            int offset = *locIter;
            UTL::PinML patternPins = dpatlv->GetPatternPins(); 
            // enable for dump of pattern data
            // cout << offset << ": ";
            // for (int i = 0; i < patternPins.GetNumPins(); i++)
            // {
            //     int pin_pgid = UTL_GetPgidFromPinM(patternPins[i]);
            //     std::vector<unsigned int> LtoGCellids = src_patlv.GetLCellIdToGCellIdLookup(pin_pgid);
            //     int16 cellid = xs_ws->GetCellId(offset, pin_pgid);
            //     cout << EVP_GCellID(LtoGCellids[cellid]).GetAlias(pin_pgid);
            // }
            // cout << endl;
            // run this vector offset through the loadXRef
            int loadOffset = -1, loadOffsetEnd = -1;
            dpatlv->GetDestLoadAddress(offset, loadOffset, loadOffsetEnd);

            int vectorAddress = loadAddr+loadOffset;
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
            if (pts_hw != pts_ws)
                fprintf(stdout, "Pattern %20s, offset %3d, pts = %d, expected %d\n", dpatlv -> GetName(), offset, pts_hw, pts_ws);
            //int microAddr = vectorAddress;
            bool readInsr = true;
            if (dataRatio == 2) {
    	        // in evX2 mode the micro-instructions are only on half the workpsace
    	        // vectors at mod 2 offsets (there are 1/2 the number of micro-instructons
    	        // as vector data, 1 tester cycle has 1 instruction and 2 tester vectors.
    	        // get the locations for the micro-instruction
    	        //microAddr = loadAddr + loadOffset/2;
    	        if ((loadOffset %2) != 0)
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
                    if (lsfsRptValue != ws_lsfr_rpt_value)
                        cout << "expected " << ws_rpt_value << " at vector " << offset << "->" << loadOffset << " instr=" << xsmico->GetInstStr() << endl;
                    CHECK_EQUAL(ws_lsfr_rpt_value, lsfsRptValue);
                } else {
                    if (lsfsRptValue != 0)
                        cout << "expected " << 0 << " at vector " << offset << "->" << loadOffset << " instr=" << xsmico->GetInstStr() << endl;
                    CHECK_EQUAL(0, lsfsRptValue); 
                }
            }
            // check the vector_data

            if (patternPins.Valid()) {
                utl_IPinML iPatternPins = UTL_GetInternalPinML(patternPins);
                // Disable NULL_PINS and pins not of this hwType
                iPatternPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
                CheckParallelVectorData(dpatlv, src_patlv, xs_ws, timeset_lookup, iPatternPins, offset, loadAddr);
            }
        }
    }

    CheckDpmScanData (dpatlv, src_patlv, timeset_lookup, xs_ws);
}


// Check the contents of the DPM memory vs the instrument PatternLV WorkSpace to verify the
// pattern was loaded correctly.
void CheckCpmPattern(XS_PatternLV* cdpatlv, 
		     int domainId,
		     XS_TimeSetLookup* timeset_lookup, 
		     UTLSrcPatVarSupport& src_patlv)
		     
{
    IMPORT_UT_CONTEXT();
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
        const std::vector<unsigned8> &periods = timeset_lookup->GetPeriodLTSAddress(UTLDigitalSlice(domainId, dataRatio));
        const unsigned8 *pts_addr_array = &periods[0];
        CHECK_ABORT_FAIL(pts_addr_array != NULL);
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
    	    CheckCpmPattern(cpatlv, domainId, timeset_lookup, src_patlv);
        }

    	UTLInstrPatVarSupport dpat_translv = patSupport.GetTranslatedPatternVar(*dsIter, dpatType);
    	XS_PatternLV *dpatlv = XS_PatternLVManager::Instance()->GetPatternLV(dpat_translv.GetID());

    	if (patData.patType == PAT_DPM || patData.patType == PAT_BOTH || patData.patType == PAT_SCAN)
    	    CHECK(dpatlv != NULL);
    	if (dpatlv != NULL) {
    	    // check the contents of the DPM pattern memory
    	    CheckDpmPattern(dpatlv, 0, domainId, timeset_lookup, src_patlv, patData);
    	}

    	UTLInstrPatVarSupport kpat_translv = patSupport.GetTranslatedPatternVar(*dsIter, kpatType);
    	XS_PatternLV *kpatlv = XS_PatternLVManager::Instance()->GetPatternLV(kpat_translv.GetID());
    	if (patData.patType == PAT_KAP)
    	    CHECK(kpatlv != NULL);
    	if (kpatlv != NULL) {
    	    // check the contents of the DPM pattern memory
            int load_offset = 0;
            int num_vectors = kpatlv->GetPatternFileSize();
            for(int idx = 0; idx < kpatlv->GetKapMultiplier(); idx++, load_offset +=num_vectors) {
                CheckDpmPattern(kpatlv, load_offset, domainId, timeset_lookup, src_patlv, patData);
            }
        }
    }
}

// ***************************************************************************** 
// evX1 Unidirectional Format Tests

TEST (ScanLoadProblem)
{

    OpVar tr_var("CheckTestResults");
    bool checkResults = false;
    if (tr_var.Valid() && (tr_var.GetContent().GetBoolValue() == false))
        checkResults = false;
    
    OpVar var("Ena32ChPatternLoad");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS  Scan 32ch pattern load tests" << endl;
    PinML pins("TPins");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;
    
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("ScanPatternLoadTest", "Mask1", "diag_levels", "ScanPatSetup");
    CHECK(setupObjects.Valid());
    {
        
        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Dpm ScanPatternLoad32ch test" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;
        
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("TPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("ScanPatSetup");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        bool has_fail = false;
        for (int patIndex = 0; patIndex < NumDpmHDScanSetupPats; patIndex++) {
            const char* PatName = PatternLoaderDPMHDScanSetupPats[patIndex].PatName;
            cout << "  Test PatternName = " << PatName << endl;
            resultM = DIGITAL.TestPattern(StringS(PatName), true, (PatternLoaderDPMHDScanSetupPats[patIndex].ExpectedResult)?TM_PASS:TM_FAIL);

            DLOG.Functional(logPins, resultM, UTL_VOID, UTL_VOID, UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            if (checkResults) {
                if (PatternLoaderDPMHDScanSetupPats[patIndex].ExpectedResult)
                    CHECK(resultM == TM_PASS);
                else
                    CHECK(resultM == TM_FAIL);
                if (PatternLoaderDPMHDScanSetupPats[patIndex].ExpectedResult && resultM != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                        cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("HD Dpm ScanPatternLoad Test TestPattern\n"));
            CheckPatternLoad(PatternLoaderDPMHDScanSetupPats[patIndex]);
        }
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

