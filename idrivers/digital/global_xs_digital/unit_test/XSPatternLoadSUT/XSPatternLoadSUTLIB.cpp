
// ***************************************************************************** 
// File:     XSPatternLoadSUTLIB.cpp
// Header:   
// 06/12/2015 Gary Tellgren Created
// 09/21/2015 Denise Nguyen Seperate from original XPPatternLoadSUT.cpp and rename to XSPatternLoadSUTLIB.cpp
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


PatternLoadInfoStruct PatternLoaderDPMX1ScanSetupPats[] = {
    { "PatScan0000", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0001", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0002", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0003", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0004", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0011", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0012", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0013", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0014", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0022", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0023", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0024", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0033", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0034", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0044", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},

    { "PatScan0111", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0112", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},

    { "PatScan0113", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0114", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0122", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0123", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0124", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0133", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0134", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0144", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0222", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0223", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0224", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0233", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0234", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0244", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0333", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0334", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0344", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0444", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan1111", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan1112", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan1113", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan1114", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan1122", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan1123", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan1124", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan1122", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan1134", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan1144", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan1222", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan1223", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan1224", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan1233", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan1234", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan1244", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan1333", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan1334", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan1344", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan1444", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan2222", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan2223", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan2224", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan2233", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan2234", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan2244", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan2333", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan2334", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan2344", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan2444", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan3333", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan3334", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan3444", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan4444", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScanHM0001", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScanHM0004", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScanHM0011", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScanHM0044", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScanHM0111", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScanHM0444", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScanHM1111", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScanHM4444", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScanMix3", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScanMix6", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScanMix13", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScanMix26", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},
    { "PatScan0001_32", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},   
    { "PatScan0002_32", PAT_SCAN  , true, CheckAllVecs, -1, 0, {}},   
};

const unsigned int NumDpmX1ScanSetupPats = sizeof(PatternLoaderDPMX1ScanSetupPats) / sizeof(PatternLoadInfoStruct);


PatternLoadInfoStruct PatternLoaderDPMX1Pats[] = {
    { "DpmX1Simple", PAT_DPM  , true, CheckAllVecs, -1, 0, {}},
    { "DpmX1Multi" , PAT_DPM  , true, CheckAllVecs, -1, 0, {}},
    { "DpmX1Fail"  , PAT_DPM  , false, CheckAllVecs, -1, 0, {}},
    { "DpmX1HWComp", PAT_DPM  , true, CheckRandomSampleVecs, 100},
    { "DpmX1Kap"  ,  PAT_KAP  , false, CheckAllVecs, -1, 0, {}},
    /*
    { "DpmX1_1M"   , Pat_DPM  , true, CheckRandomSampleVecs, 100},
    { "DpmX1_2M"   , Pat_DPM  , true, CheckRandomSampleVecs, 200},
    { "DpmX1_4M"   , Pat_DPM  , true, CheckRandomSampleVecs, 400},
    { "DpmX1_8M"   , Pat_DPM  , true, CheckRandomSampleVecs, 800},
    */
};

const unsigned int NumDpmX1Pats = sizeof(PatternLoaderDPMX1Pats) / sizeof(PatternLoadInfoStruct);

PatternLoadInfoStruct PatternLoaderDPMX2Pats[] = {
    { "DpmX2Simple", PAT_DPM  , true, CheckAllVecs, -1, 0, {}},
    { "DpmX2Multi" , PAT_DPM  , true, CheckAllVecs, -1, 0, {}},
    { "DpmX2Fail"  , PAT_DPM  , false, CheckAllVecs, -1, 0, {}},
    /*
    { "DpmX1_1M"   , Pat_DPM  , true, CheckRandomSampleVecs, 100},
    { "DpmX1_2M"   , Pat_DPM  , true, CheckRandomSampleVecs, 200},
    { "DpmX1_4M"   , Pat_DPM  , true, CheckRandomSampleVecs, 400},
    { "DpmX1_8M"   , Pat_DPM  , true, CheckRandomSampleVecs, 800},
    */
};

const unsigned int NumDpmX2Pats = sizeof(PatternLoaderDPMX2Pats) / sizeof(PatternLoadInfoStruct);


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

TEST(DpmX1Pats)
{
    bool checkResults = true;
    OpVar tr_var("CheckTestResults");
    if (tr_var.Valid() && (tr_var.GetContent().GetBoolValue() == false))
	checkResults = false;

    OpVar var("EnaEvx1PatternLoad");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS Dpm evX1 pattern load tests" << endl;
    PinML pins("TPins");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("Evx1PatternLoadTest", "Mask1", "diag_levels", "Evx1PatSetup");
    CHECK(setupObjects.Valid());
    {
        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Dpm evX1 PatternLoad test" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("TPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("Evx1PatSetup");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        bool has_fail = false;
        for (int patIndex = 0; patIndex < NumDpmX1Pats; patIndex++) {
    	    const char* PatName = PatternLoaderDPMX1Pats[patIndex].PatName;
    	    cout << "  Test PatternName = " << PatName << endl;
    	    resultM = DIGITAL.TestPattern(StringS(PatName), true, (PatternLoaderDPMX1Pats[patIndex].ExpectedResult)?TM_PASS:TM_FAIL);
    	    DLOG.Functional(logPins, resultM, UTL_VOID, UTL_VOID, UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    	    if (checkResults) {
                if (PatternLoaderDPMX1Pats[patIndex].ExpectedResult)
                    CHECK(resultM == TM_PASS);
                else
        	        CHECK(resultM == TM_FAIL);
        		
                if (PatternLoaderDPMX1Pats[patIndex].ExpectedResult && resultM != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                        cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
	    
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("evX1 Dpm Pattern Load Test TestPattern\n"));

            CheckPatternLoad(PatternLoaderDPMX1Pats[patIndex]);
        }
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

// evX2 Unidirectional Format Tests

TEST(DpmX2Pats)
{
    bool checkResults = true;
    OpVar tr_var("CheckTestResults");
    if (tr_var.Valid() && (tr_var.GetContent().GetBoolValue() == false))
         checkResults = false;

    OpVar var("EnaEvx2PatternLoad");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS Dpm evX2 pattern load tests" << endl;
    PinML pins("TPins");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("Evx1PatternLoadTest", "Mask1", "diag_levels", "Evx2PatSetup");
    CHECK(setupObjects.Valid());
    {
        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Dpm evX2 PatternLoad test" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("TPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("Evx2PatSetup");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        bool has_fail = false;
        for (int patIndex = 0; patIndex < NumDpmX2Pats; patIndex++) {
            const char* PatName = PatternLoaderDPMX2Pats[patIndex].PatName;
            cout << "  Test PatternName = " << PatName << endl;
            resultM = DIGITAL.TestPattern(StringS(PatName), true,  (PatternLoaderDPMX1Pats[patIndex].ExpectedResult)?TM_PASS:TM_FAIL);
	        DLOG.Functional(logPins, resultM, UTL_VOID, PatName, UTL_VOID, 20, ER_PASS);
            if (checkResults) {
                if (PatternLoaderDPMX2Pats[patIndex].ExpectedResult)
                    CHECK(resultM == TM_PASS);
                else
                    CHECK(resultM == TM_FAIL);
		
                if (PatternLoaderDPMX2Pats[patIndex].ExpectedResult && resultM != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                        cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("evX1 dpm Patterns Load Test"));
            CheckPatternLoad(PatternLoaderDPMX2Pats[patIndex]);
        }
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}


// ***************************************************************************** 
// evX1 Scan Pattern Load Tests : Test all diffrent combination of Scan setup
// test 16 and 32 channel scan mode,
// test background vector load
// test simple RPT microinstruction
// test different shift chain length

TEST(DpmX1ScanPats)
{
    bool checkResults = true;
    OpVar tr_var("CheckTestResults");
    if (tr_var.Valid() && (tr_var.GetContent().GetBoolValue() == false))
	checkResults = false;

    OpVar var("EnaScanPatternLoad");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of XS Dpm evX1 Scan pattern load tests" << endl;
    PinML pins("TPins");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("ScanPatternLoadTest", "Mask1", "diag_levels", "ScanPatSetup");
    CHECK(setupObjects.Valid());
    {

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Dpm evX1 ScanPatternLoad test" << endl;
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
        for (int patIndex = 0; patIndex < NumDpmX1ScanSetupPats; patIndex++) {
            const char* PatName = PatternLoaderDPMX1ScanSetupPats[patIndex].PatName;
            cout << "  Test PatternName = " << PatName << endl;
            resultM = DIGITAL.TestPattern(StringS(PatName), true, (PatternLoaderDPMX1ScanSetupPats[patIndex].ExpectedResult)?TM_PASS:TM_FAIL);
            DLOG.Functional(logPins, resultM, UTL_VOID, UTL_VOID, UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            if (checkResults) {
                if (PatternLoaderDPMX1ScanSetupPats[patIndex].ExpectedResult)
                    CHECK(resultM == TM_PASS);
                else
                    CHECK(resultM == TM_FAIL);
                if (PatternLoaderDPMX1ScanSetupPats[patIndex].ExpectedResult && resultM != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                        cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("evX1 Dpm ScanPatternLoad Test TestPattern\n"));
            CheckPatternLoad(PatternLoaderDPMX1ScanSetupPats[patIndex]);
        }
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}


enum XSEditOp {
    EditInsertVec,
    EditDeleteVec,
    EditVector,
};


struct PatEditOperation {
    XSEditOp     Operation;
    int          vecOffset;
    int          numVecs;
    const char*  vectorAliases;
    const char*   microInstr;
    const char*  wftRef;
    bool         Translate;
    bool         error;
};

struct PatEditStruct {
    PatternLoadInfoStruct patData;
    int                   numEdits;
    PatEditOperation      PatOperation[40];
};


PatEditStruct patModData[] = {
    { { "DpmX1Multi" , PAT_DPM  , true, CheckSpecificVecs, -1, 14, {2,4,20,48,49,50,51,52,53,54,55,56,57,58}}, 19,
      {
	  { EditVector, 2, 1, "00000000XXXXXXXX 00000000XXXXXXXX 00000000XXXXXXXX 00000000XXXXXXXX 00000000XXXXXXXX 0000000000 XXXXXXXXXX 00001 X XX XXXX", NULL, NULL, true, false },   // modify Aliases on 1 vector
	  { EditVector, 4, 1, NULL, NULL, "T1", true, false},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 4, 1, NULL, "rpt 10", NULL, true, false},                                                                                                                        // modify micro-instruction  on 1 vector
	  { EditVector, 168, 1, "00000000XXXXXXXX 00000000XXXXXXXX 00000000XXXXXXXX 00000000XXXXXXXX 00000000XXXXXXXX 0000000000 XXXXXXXXXX 00001 X XX HXXX", NULL, NULL, true, false },   // Create new cell in pin P108; "H"
	  { EditVector, 169, 1, "00000000LLLLLLLL 00000000XXXXXXXX 00000000LLLLLLLL 00000000XXLLLXXX 00000000LLHHHLLL 0000000000 XXXXXXXXXX 10001 X XX XXXX", NULL, NULL, true, false },   // Create New Cell on pin P100  "1"
	  { EditVector, 20, 1, NULL, "rpt 30000", NULL, true, false},                                                                                                                   // modify micro-instruction  on 1 vector
	  { EditInsertVec, 48, 10, "00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 0000000000 LLLLLLLLLL 00001 X XX XXXX", NULL, "T0", true, false },
	  { EditDeleteVec, 50, 5, NULL, NULL, NULL, true, false},
	  { EditVector, 48, 5, "00000000XXXXXXXX 00000000XXXXXXXX 00000000XXXXXXXX 00000000XXXXXXXX 00000000XXXXXXXX 0000000011 XXXXXXXXXX 00001 X XX XXXX", NULL, NULL, true, false },   // modify Aliases on  vector 48 .. 53
	  { EditVector, 20, 1, NULL, "rpt 444", NULL, true, false},                                                                                                                       // modify micro-instruction  on 1 vector
	  { EditVector, 4, 1, NULL, "rpt 10000", NULL, true, false},                                                                                                                      // modify micro-instruction  on 1 vector
	  { EditDeleteVec, 48, 5, NULL, NULL, NULL, true, false},
	  { EditVector, 20, 1, NULL, "NOP", NULL, false, false},                                                                                                                           // modify micro-instruction  on 1 vector
	  { EditVector, 4, 1, NULL, "NOP", NULL, false, false},                                                                                                                            // modify micro-instruction  on 1 vector
	  { EditVector, 2, 1, "11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 1111111111 HHHHHHHHHH 00001 X XX XXXX", NULL, NULL, true, false },     // modify Aliases on 1 vector
	  { EditVector, 2, 1, "111H1111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 1111111111 HHHHHHHHHH 00001 X XX XXXX", NULL, NULL, true, true },      // invalid alias not defined in waveform table.
	  { EditVector, 2, 1, "11101111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 1111111111 HHHHHHHHHH 00001 X XX XXXX", NULL, NULL, true, false },     // fix error
	  { EditVector, 2, 1, "11101111HHH0HHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 1111111111 HHHHHHHHHH 00001 X XX XXXX", NULL, NULL, true, true },      // fix error
	  { EditVector, 2, 1, "11101111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 1111111111 HHHHHHHHHH 00001 X XX XXXX", NULL, NULL, true, false },     // fix error
      },
    },
    { { "DpmX1HWComp" , PAT_DPM  , true, CheckSpecificVecs, -1, 28, {2,4,20,48,49,50,51,52,53,54,55,56,57,58, 8202, 8204,8220,8248,8249,8250,8251,8252,8253,8254,8255,8256,8257,8258}}, 26,
      {
	  { EditVector, 2, 1, "00000000XXXXXXXX 00000000XXXXXXXX 00000000XXXXXXXX 00000000XXXXXXXX 00000000XXXXXXXX 0000000011 XXXXXXXXXX 00001 X XX XXXX", NULL, NULL, true, false },   // modify Aliases on 1 vector
	  { EditVector, 4, 1, NULL, NULL, "T1", true, false},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 4, 1, NULL, "rpt 10", NULL, true, false},                                                                                                                        // modify micro-instruction  on 1 vector
	  { EditVector, 20, 1, NULL, "rpt 30000", NULL, true, false},                                                                                                                   // modify micro-instruction  on 1 vector
	  { EditInsertVec, 48, 10, "00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 0000000000 LLLLLLLLLL 00001 X XX XXXX", NULL, "T0", true, false },
	  { EditDeleteVec, 50, 5, NULL, NULL, NULL, true, false},
	  { EditVector, 48, 5, "00000000XXXXXXXX 00000000XXXXXXXX 00000000XXXXXXXX 00000000XXXXXXXX 00000000XXXXXXXX 0000000000 XXXXXXXXXX 00001 X XX XXXX", NULL, NULL, true, false },   // modify Aliases on  vector 48 .. 53
	  { EditVector, 20, 1, NULL, "rpt 444", NULL, true, false},                                                                                                                       // modify micro-instruction  on 1 vector
	  { EditVector, 4, 1, NULL, "rpt 10000", NULL, true, false}, 
	  { EditVector, 8202, 1, "00000000XXXXXXXX 00000000XXXXXXXX 00000000XXXXXXXX 00000000XXXXXXXX 00000000XXXXXXXX 0000000000 XXXXXXXXXX 00001 X XX XXXX", NULL, NULL, true, false },   // modify Aliases on 1 vector
	  { EditVector, 8204, 1, NULL, NULL, "T1", true, false},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 8204, 1, NULL, "rpt 10", NULL, true, false},                                                                                                                        // modify micro-instruction  on 1 vector
	  { EditVector, 8220, 1, NULL, "rpt 30000", NULL, true, false},                                                                                                                   // modify micro-instruction  on 1 vector
	  { EditInsertVec, 8248, 10, "00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 0000000000 LLLLLLLLLL 00001 X XX XXXX", NULL, "T0", true, false },
	  { EditDeleteVec, 8250, 5, NULL, NULL, NULL, true, false},
	  { EditVector, 8248, 5, "00000000XXXXXXXX 00000000XXXXXXXX 00000000XXXXXXXX 00000000XXXXXXXX 00000000XXXXXXXX 0000000011 XXXXXXXXXX 00001 X XX XXXX", NULL, NULL, true, false },   // modify Aliases on  vector 48 .. 53
	  { EditVector, 8220, 1, NULL, "rpt 444", NULL, true, false},                                                                                                                       // modify micro-instruction  on 1 vector
	  { EditVector, 8204, 1, NULL, "rpt 10000", NULL, true, false},                                                                                                                      // modify micro-instruction  on 1 vector
	  { EditDeleteVec, 8248, 5, NULL, NULL, NULL, true, false},
	  { EditVector, 20, 1, NULL, "NOP", NULL, false, false},                                                                                                                           // modify micro-instruction  on 1 vector
	  { EditVector, 4, 1, NULL, "NOP", NULL, false, false},                                                                                                                            // modify micro-instruction  on 1 vector
	  { EditVector, 2, 1, "11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 1111111111 HHHHHHHHHH 00001 X XX XXXX", NULL, NULL, true, false },     // modify Aliases on 1 vector
	  { EditDeleteVec, 8248, 5, NULL, NULL, NULL, true, false},
	  { EditVector, 8220, 1, NULL, "NOP", NULL, false, false},                                                                                                                           // modify micro-instruction  on 1 vector
	  { EditVector, 8204, 1, NULL, "NOP", NULL, false, false},                                                                                                                            // modify micro-instruction  on 1 vector
	  { EditVector, 8202, 1, "11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 1111111111 HHHHHHHHHH 00001 X XX XXXX", NULL, NULL, true, false },     // modify Aliases on 1 vector

      },
    },
};


PatEditStruct patModX2Data[] = {
    { { "DpmX2Multi" , PAT_DPM  , true, CheckSpecificVecs, -1, 14, {2,4,20,48,49,50,51,52,53,54,55,56,57,58}}, 13,
      {
	  { EditVector, 2, 1,      "1100110011001100LLHHLLHHLLHHLLHH 1100110011001100LLHHLLHHLLHHLLHH 1100110011001100LLHHLLHHLLHHLLHH 1100110011001100LLHHLLHHLLHHLLHH 1100110011001100LLHHLLHHLLHHLLHH 11001100110011001100 LLHHLLHHLLHHLLHHLLHH 0000000000 XX XXXX XXXXXXXX", NULL, NULL, true, false },     // modify Aliases on 0 vector
	  { EditVector, 4, 1, NULL, NULL, "T1", true, false},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 4, 1, NULL, "rpt 10", NULL, true, false},                                                                                                                        // modify micro-instruction  on 1 vector
	  { EditVector, 20, 1, NULL, "rpt 30000", NULL, true, false},                                                                                                                   // modify micro-instruction  on 1 vector
	  { EditInsertVec, 48, 10, "0000000000000000XXXXXXXXXXXXXXXX 0000000000000000XXXXXXXXXXXXXXXX 0000000000000000XXXXXXXXXXXXXXXX 0000000000000000XXXXXXXXXXXXXXXX 0000000000000000XXXXXXXXXXXXXXXX 00000000000000001111 XXXXXXXXXXXXXXXXXXXX 0000000000 XX XXXX XXXXXXXX", NULL, "T0", true, false },
	  { EditDeleteVec, 50, 5, NULL, NULL, NULL, true, false},
	  { EditVector, 48, 5,     "0000000000000000LLLLLLLLLLLLLLLL 0000000000000000LLLLLLLLLLLLLLLL 0000000000000000LLLLLLLLLLLLLLLL 0000000000000000LLLLLLLLLLLLLLLL 0000000000000000LLLLLLLLLLLLLLLL 00000000000000001111 LLLLLLLLLLLLLLLLLLLL 0000000000 LL LLLL LLLLLLLL", NULL, "T0", true, false },
	  { EditVector, 20, 1, NULL, "rpt 444", NULL, true, false},                                                                                                                       // modify micro-instruction  on 1 vector
	  { EditVector, 4, 1, NULL, "rpt 10000", NULL, true, false},                                                                                                                      // modify micro-instruction  on 1 vector
	  { EditDeleteVec, 48, 5, NULL, NULL, NULL, true, false},
	  { EditVector, 20, 1, NULL, "NOP", NULL, false, false},                                                                                                                           // modify micro-instruction  on 1 vector
	  { EditVector, 4, 1, NULL, "NOP", NULL, false, false},                                                                                                                            // modify micro-instruction  on 1 vector
	  { EditVector, 2, 1,      "0011001100110011LLHHLLHHLLHHLLHH 0011001100110011LLHHLLHHLLHHLLHH 0011001100110011LLHHLLHHLLHHLLHH 0011001100110011LLHHLLHHLLHHLLHH 0011001100110011LLHHLLHHLLHHLLHH 00110011001100110011 LLHHLLHHLLHHLLHHLLHH 0000000000 XX XXXX XXXXXXXX", NULL, NULL, true, false },     // modify Aliases on 1 vector
      },
    },
};

PatEditStruct scanPatModData[] = {
    { { "PatScan0001" , PAT_DPM  , true, CheckSpecificVecs, -1, 5, {4,10,15,20}}, 16,
      {
	  { EditVector, 10, 1, "11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HH HHHHHH1111 1111H H HH HHHH", NULL, NULL, true, false },   // modify Aliases on vec 10
	  { EditVector, 10, 1, "11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HH HHHHHH1111 L111H H HH HHHH", NULL, NULL, true, false },   // error creating new cell not loaded
	  { EditVector, 10, 1, "11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HH HHHHHH1111 1111H H HH HHHH", NULL, NULL, true, false },   // fix error

	  { EditVector, 10, 1, "11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HH HHHHHH1111 1111H H HH 0HHH", NULL, NULL, true, false },   // error creating new cell 
	  { EditVector, 10, 1, "11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HH HHHHHH1111 1111H H HH HHHH", NULL, NULL, true, false },   // fix error

	  { EditVector, 4, 1, NULL, NULL, "T0", true, false},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 4, 1, NULL, "rpt 10", NULL, true, false},                                                                                                                        // modify micro-instruction  on 1 vector
	  { EditVector, 20, 1, NULL, "rpt 30000", NULL, true, false},                                                                                                                   // modify micro-instruction  on 1 vector

	  { EditInsertVec, 12, 1 , "00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LL LLLLLL0000 0000L L LL LLLL", NULL, "T0", true, false },
	  { EditInsertVec, 12, 1 , "00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LL LLLLLL0000 0000L L LL LLLL", NULL, "T0", true, false },
	  { EditInsertVec, 12, 1 , "00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LL LLLLLL0000 0000L L LL LLLL", NULL, "T0", true, false },
	  { EditInsertVec, 12, 1 , "00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LL LLLLLL0000 0000L L LL LLLL", NULL, "T0", true, false },
	  { EditDeleteVec, 13, 2, NULL, NULL, NULL, true, false},
	  { EditVector, 17, 1, "0011001100110011001100110011001100110011001100110011001100110011;1111000011110000111100001111000011110000111100001111000011110000;" , NULL, NULL, true, false },   // modify scen Aliases on  vector 16
	  { EditVector, 22, 1, NULL, "rpt 444", NULL, true, false},                                                                                                                       // modify micro-instruction  on 1 vector
	  { EditVector, 4, 1, NULL, "rpt 10000", NULL, true, false},                                                                                                                      // modify micro-instruction  on 1 vector
	  { EditDeleteVec, 12, 2, NULL, NULL, NULL, true, false},

	  { EditVector, 20, 1, NULL, "NOP", NULL, false, false},                                                                                                                           // modify micro-instruction  on 1 vector
	  { EditVector, 4, 1, NULL, NULL, "T1", true, false},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 4, 1, NULL, "NOP", NULL, false, false},                                                                                                                            // modify micro-instruction  on 1 vector
	  { EditVector, 15, 1, "0000000111111100 0000011111110000 0001111111000000 0111111100000001;0000000111111100 0000011111110000 0001111111000000 0111111100000001;" , NULL, NULL, false, false},   // modify Aliases on  vector 16
	  { EditVector, 10, 1, "10000001LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LL LLLLLL0000 0000L L LL LLLL", NULL, NULL, true, false },   // modify Aliases on vec 10
      },
    },
    { { "PatScan0002" , PAT_DPM  , true, CheckSpecificVecs, -1, 5, {4,10,15,20}}, 12,
      {
	  { EditVector, 10, 1, "11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HH HHHHHH1111 1111H H HH HHHH", NULL, NULL, true, false },   // modify Aliases on vec 10
	  { EditVector, 4, 1, NULL, NULL, "T0", true, false},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 4, 1, NULL, "rpt 10", NULL, true, false},                                                                                                                        // modify micro-instruction  on 1 vector
	  { EditVector, 20, 1, NULL, "rpt 30000", NULL, true, false},                                                                                                                   // modify micro-instruction  on 1 vector

	  { EditInsertVec, 12, 4 , "00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LL LLLLLL0000 0000L L LL LLLL", NULL, "T0", true, false },
	  { EditDeleteVec, 13, 2, NULL, NULL, NULL, true, false},
      { EditVector, 17, 0, "1111111000000011111110000000111111100000001111111000000011111110; \
111111100000001111111000000011111110000000111111 1000000011111110; \
111111100000001111111000000011111110000000111111 1000000011111110; \
111111100000001111111000000011111110000000111111 1000000011111110;",  NULL, NULL, true, false },   // modify scen Aliases on  vector 06
	  { EditVector, 22, 1, NULL, "rpt 444", NULL, true, false},                                                                                                                       // modify micro-instruction  on 1 vector
	  { EditVector, 4, 1, NULL, "rpt 10000", NULL, true, false},                                                                                                                      // modify micro-instruction  on 1 vector
	  { EditDeleteVec, 12, 2, NULL, NULL, NULL, true, false},

	  { EditVector, 20, 1, NULL, "NOP", NULL, false, false},                                                                                                                            // modify micro-instruction  on 1 vector
	  { EditVector, 4, 1, NULL, NULL, "T1", true, false},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 4, 1, NULL, "NOP", NULL, false, false},                                                                                                                            // modify micro-instruction  on 1 vector
      { EditVector, 15, 1, "0000000111111100000001111111000000011111110000000111111100000001;\
000000011111110000000111111100000001111111000000 0111111100000001;\
000000011111110000000111111100000001111111000000 0111111100000001;\
000000011111110000000111111100000001111111000000 0111111100000001;",  NULL, NULL, true, false },   // modify scen Aliases on  vector 16
	  { EditVector, 10, 1, "10000001LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LL LLLLLL0000 0000L L LL LLLL", NULL, NULL, true, false },   // modify Aliases on vec 10
      },
    },
    { { "PatScan0003" , PAT_DPM  , true, CheckSpecificVecs, -1, 5, {4,10,15,20}}, 12,
      {
	  { EditVector, 10, 1, "11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HH HHHHHH1111 1111H H HH HHHH", NULL, NULL, true, false },   // modify Aliases on vec 10
	  { EditVector, 4, 1, NULL, NULL, "T0", true, false},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 4, 1, NULL, "rpt 10", NULL, true, false},                                                                                                                        // modify micro-instruction  on 1 vector
	  { EditVector, 20, 1, NULL, "rpt 30000", NULL, true, false},                                                                                                                   // modify micro-instruction  on 1 vector

	  { EditInsertVec, 12, 4 , "00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LL LLLLLL0000 0000L L LL LLLL", NULL, "T0", true, false },
	  { EditDeleteVec, 13, 2, NULL, NULL, NULL, true, false},

      { EditVector, 17, 0, "111111100000001111111000000011111110000000111111 1000000011111110; \
111111100000001111111000000011111110000000111111 1000000011111110;\
111111100000001111111000000011111110000000111111 1000000011111110;\
111111100000001111111000000011111110000000111111 1000000011111110;\
111111100000001111111000000011111110000000111111 1000000011111110;\
111111100000001111111000000011111110000000111111 1000000011111110; ",  NULL, NULL, true, false },   // modify scen Aliases on  vector 06
	  { EditVector, 22, 1, NULL, "rpt 444", NULL, true, false},                                                                                                                       // modify micro-instruction  on 1 vector
	  { EditVector, 4, 1, NULL, "rpt 10000", NULL, true, false},                                                                                                                      // modify micro-instruction  on 1 vector
	  { EditDeleteVec, 12, 2, NULL, NULL, NULL, true, false},

	  { EditVector, 20, 1, NULL, "NOP", NULL, false, false},                                                                                                                           // modify micro-instruction  on 1 vector
	  { EditVector, 4, 1, NULL, NULL, "T1", true, false},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 4, 1, NULL, "NOP", NULL, false, false},                                                                                                                            // modify micro-instruction  on 1 vector
      { EditVector, 15, 1, "000000011111110000000111111100000001111111000000 0111111100000001;\
 000000011111110000000111111100000001111111000000 0111111100000001;\
 000000011111110000000111111100000001111111000000 0111111100000001;\
 000000011111110000000111111100000001111111000000 0111111100000001;\
 000000011111110000000111111100000001111111000000 0111111100000001;\
 000000011111110000000111111100000001111111000000 0111111100000001; ",  NULL, NULL, true, false },   // modify scen Aliases on  vector 16
	  { EditVector, 10, 1, "10000001LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LL LLLLLL0000 0000L L LL LLLL", NULL, NULL, true, false },   // modify Aliases on vec 10
      },
    },
    { { "PatScan0004" , PAT_DPM  , true, CheckSpecificVecs, -1, 5, {4,10,15,20}}, 12,
      {
	  { EditVector, 10, 1, "11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HHHHHHHH 11111111HH HHHHHH1111 1111H H HH HHHH", NULL, NULL, true, false },   // modify Aliases on vec 10
	  { EditVector, 4, 1, NULL, NULL, "T0", true, false},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 4, 1, NULL, "rpt 10", NULL, true, false},                                                                                                                        // modify micro-instruction  on 1 vector
	  { EditVector, 20, 1, NULL, "rpt 30000", NULL, true, false},                                                                                                                   // modify micro-instruction  on 1 vector
	  { EditInsertVec, 12, 4 , "00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LL LLLLLL0000 0000L L LL LLLL", NULL, "T0", true, false },
	  { EditDeleteVec, 13, 2, NULL, NULL, NULL, true, false},
      { EditVector, 17, 1, "1111111000000011111110000000111111100000001111111000000011111110; \
1111111000000011111110000000111111100000001111111000000011111110;\
1111111000000011111110000000111111100000001111111000000011111110;\
1111111000000011111110000000111111100000001111111000000011111110;\
1111111000000011111110000000111111100000001111111000000011111110;\
1111111000000011111110000000111111100000001111111000000011111110;\
1111111000000011111110000000111111100000001111111000000011111110;\
1111111000000011111110000000111111100000001111111000000011111110;" , NULL, NULL, true, false },   // modify scen Aliases on  vector 16
	  { EditVector, 23, 1, NULL, "rpt 444", NULL, true, false},                                                                                                                       // modify micro-instruction  on 1 vector
	  { EditVector, 4, 1, NULL, "rpt 10000", NULL, true, false},                                                                                                                      // modify micro-instruction  on 1 vector
	  { EditDeleteVec, 12, 2, NULL, NULL, NULL, true, false},

	  { EditVector, 20, 1, NULL, "NOP", NULL, false, false},                                                                                                                           // modify micro-instruction  on 1 vector
	  { EditVector, 4, 1, NULL, NULL, "T1", true, false},                                                                                                                            // modify WFTref on 1 vector
	  { EditVector, 4, 1, NULL, "NOP", NULL, false, false},                                                                                                                            // modify micro-instruction  on 1 vector

      { EditVector, 15, 0, "0000000111111100000001111111000000011111110000000111111100000001;\
0000000111111100000001111111000000011111110000000111111100000001;\
0000000111111100000001111111000000011111110000000111111100000001;\
0000000111111100000001111111000000011111110000000111111100000001;\
0000000111111100000001111111000000011111110000000111111100000001;\
0000000111111100000001111111000000011111110000000111111100000001;\
0000000111111100000001111111000000011111110000000111111100000001;\
0000000111111100000001111111000000011111110000000111111100000001;" , NULL, NULL, true, false },   // modify scen Aliases on  vector 06
	  { EditVector, 10, 1, "10000001LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LLLLLLLL 00000000LL LLLLLL0000 0000L L LL LLLL", NULL, NULL, true, false },   // modify Aliases on vec 10
      },
    },
};

void TestX1IncEdit(const char* testName, const char* testGroupName, const char* patSetupName, int numPatterns, const PatEditStruct* patModData)


{
    IMPORT_UT_CONTEXT();
    bool checkResults = true;
    OpVar tr_var("CheckTestResults");
    if (tr_var.Valid() && (tr_var.GetContent().GetBoolValue() == false))
	checkResults = false;

    OpVar var("EnaEvx1IncEdit");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;
    cout << endl << "Start of " << testName << " Incremental Edit tests" << endl;
    PinML pins("TPins");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects(testGroupName, "Mask1", "diag_levels", patSetupName);
    CHECK(setupObjects.Valid());
    {
        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing " << testName << " Incremental PatternLoad test" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("TPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("Evx1PatSetup");
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        bool has_fail = false;
        for (int patIndex = 0; patIndex < numPatterns; patIndex++) {
    	    const char* PatName = patModData[patIndex].patData.PatName;

	    EVO_TIPattern *tipat = (EVO_TIPattern*)TR_FindSymbol(PatName, EV_TI_PATTERN);
	    CHECK(tipat!= NULL);
	    PatternLV* generic_patlv = tipat->GetGenericPatternLVI(0);
	    CHECK(generic_patlv != NULL);
	    bool bstatus = false;

	    for (int editIndex = 0; editIndex < patModData[patIndex].numEdits; editIndex++) {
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
			}
		    }
		    break;
		case EditDeleteVec:
		    {
			cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset << ", DeleteVector num vectors = " << patModData[patIndex].PatOperation[editIndex].numVecs << endl;
			bstatus = generic_patlv->DeleteVector(patModData[patIndex].PatOperation[editIndex].vecOffset, patModData[patIndex].PatOperation[editIndex].numVecs);
		    }
		    break;
		}
		if (patModData[patIndex].PatOperation[editIndex].Translate == false) continue;

		resultM = DIGITAL.TestPattern(StringS(PatName), true, (patModData[patIndex].patData.ExpectedResult)?TM_PASS:TM_FAIL);
		DLOG.Functional(logPins, resultM, UTL_VOID, UTL_VOID, UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
		if (checkResults) {
		    if (patModData[patIndex].patData.ExpectedResult)
			CHECK(resultM == TM_PASS);
		    else
        	        CHECK(resultM == TM_FAIL);
		    
		    if (PatternLoaderDPMX1Pats[patIndex].ExpectedResult && resultM != TM_PASS) {
			for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
			    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
		    }
		}
		
		if (RunTime.BreakpointActive("AfterBurst"))
		    RunTime.Breakpoint("AfterBurst", StringS("Incremental Edit\n"));
		
		if (patModData[patIndex].PatOperation[editIndex].error == false)
		    CheckPatternLoad(patModData[patIndex].patData);
	    }


	    // Revert the pattern 

	    const char *upfPath = tipat->GetOrigEpfPathName();
	    CHECK(upfPath != NULL);
	    const char *unoPath = tipat->GetEvoPathName();
	    CHECK(unoPath != NULL);
	    const char *fileName = tipat->GetFileName();
	    CHECK(fileName != NULL);
	    EV_Cpgid cpgid = tipat->GetCpgid();
	    const char *pgname = cpgid.GetName();

	    bool istatus = tipat->RemapPattern(upfPath, unoPath, fileName, pgname, 0);
	    CHECK(istatus == 0);
	}
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}





TEST(DpmX1IncEdit)
{
    //bool checkResults = true;
    OpVar tr_var("CheckTestResults");
    //if (tr_var.Valid() && (tr_var.GetContent().GetBoolValue() == false))
	//checkResults = false;

    OpVar var("EnaEvx1IncEdit");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestX1IncEdit("X1 Dpm", "Evx1PatternLoadTest", "Evx1PatSetup", EV_DIM(patModData), patModData);
}

TEST(DpmX2IncEdit)
{
    //    return; // PAR - test not working
    //bool checkResults = true;
    OpVar tr_var("CheckTestResults");
    //if (tr_var.Valid() && (tr_var.GetContent().GetBoolValue() == false))
	//checkResults = false;

    OpVar var("EnaEvx2IncEdit");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestX1IncEdit("X2 Dpm", "Evx2PatternLoadTest", "Evx2PatSetup", EV_DIM(patModX2Data), patModX2Data);
}



TEST(DpmX1IncScanEdit)
{
    //    return; // PAR - test not working
    //bool checkResults = true;
    OpVar tr_var("CheckTestResults");
    //if (tr_var.Valid() && (tr_var.GetContent().GetBoolValue() == false))
	//checkResults = false;

    OpVar var("EnaEvx1IncEdit");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false))
        return;

    TestX1IncEdit("X1 Scan", "ScanPatternLoadTest", "ScanPatSetup", EV_DIM(scanPatModData), scanPatModData);
}

TEST(CheckPatternPinCompilationNegativeTest)
{
    string patSetupName("CheckPatternPinCompilationSetup");
    UnitTestSetupObjects setupObjects(patSetupName.c_str());
    CHECK(setupObjects.Valid());
}

namespace {

    //--------------------------------------------------------------------------
    class CheckReport
    {
    public:
        CheckReport(const char* patsetup)
        {
            IMPORT_UT_CONTEXT();

            EVO_PatSetup* pat_setup = (EVO_PatSetup*)TR_FindSymbol(patsetup, EV_PAT_SETUP);
            CHECK_ABORT_FAIL(pat_setup != NULL);

            // For debugging just run the report without redirecting to file and/or checking gold file.
            static bool skipRedirect = !!::getenv("SKIP_REDIRECT");
            static bool skipCheck    = !!::getenv("SKIP_CHECK");

            std::stringstream reportName, goldName;
            reportName << "ResourceReport_" << patsetup << ".txt";
            goldName << reportName.str() << ".gold";

            if(!skipRedirect) {
                // Pattern report uses std::cout and is checked by this unit test.
                // RedirectCout constructor will re-direct cout to a file.
                // RedirectCout destructor will restore cout.
                RedirectCout rco(reportName.str().c_str());
                CHECK(pat_setup->GetPatternCompileInfo() == true);
            }
            else {
                CHECK(pat_setup->GetPatternCompileInfo() == true);
            }

            if(skipRedirect || skipCheck)
                return;

            // Check that the files match
            std::stringstream cmd;
            cmd << "diff -q " << reportName.str().c_str() << " " << goldName.str().c_str();
            CHECK(system(cmd.str().c_str()) == 0);
        }

    private:
        class RedirectCout
        {
        public:
            RedirectCout(const char* outFile)
            {
                fileOFS.open (outFile);
                backupSB = std::cout.rdbuf();
                std::streambuf *fileSB = fileOFS.rdbuf();
                std::cout.rdbuf(fileSB);
            }
            ~RedirectCout()
            {
                std::cout.rdbuf(backupSB);
                fileOFS.close();
            }
        private:
            std::streambuf *backupSB;
            std::ofstream fileOFS;
        };
    };
};

TEST(ResourceReportTest)
{
    cout << endl << "Start of Resource Report Tests" << endl;
    {
        UnitTestSetupObjects setupObjects("Evx1PatternLoadTest", "Mask1", "diag_levels", "Evx1PatSetup");
        CHECK(setupObjects.Valid());
        CheckReport("Evx1PatSetup");
    }

    {
        UnitTestSetupObjects setupObjects("Evx1PatternLoadTest", "Mask1", "diag_levels", "Evx2PatSetup");
        CHECK(setupObjects.Valid());
        CheckReport("Evx2PatSetup");
    }

    {
        UnitTestSetupObjects setupObjects("ScanPatternLoadTest", "Mask1", "diag_levels", "ScanPatSetup");
        CHECK(setupObjects.Valid());
        CheckReport("ScanPatSetup");
    }
}



// This test is to make sure a XS translate bug is fixed. Previously if a pattern was translated 
// because of an incremental edit and that pattern contained a micro-instruction reference with a label
// the translation would fail.
TEST(TestCPMTranslate)
{

    bool checkResults = true;
    cout << endl << "Start of CPM translate Tests" << endl;
    PinML pins("TPins");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("Evx1PatternLoadTest", "Mask1", "diag_levels", "Evx1PatSetup");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("TPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());

        EVO_TIPattern *tipat = (EVO_TIPattern*)TR_FindSymbol("CpmX1Simple", EV_TI_PATTERN);
        CHECK(tipat!= NULL);
        PatternLV* generic_patlv = tipat->GetGenericPatternLVI(0);
        CHECK(generic_patlv != NULL);
        bool bstatus = false;

        bstatus = generic_patlv->SetMicroInstruction(1, std::string("rpt 8"));
        CHECK(bstatus==true);
 
        resultM = DIGITAL.TestPattern(StringS("CpmX1Simple"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, UTL_VOID, UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        if (checkResults) {
            CHECK(resultM == TM_PASS);
        }
        bool translationError = tipat->GetTranslationErrorFlag();
        CHECK(translationError == false);
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}


extern int tr_sw_test_program;
extern int ev_i_am_utlrt;
extern bool LtxUseExceptionsInUnitTest;

void EnableThrowErrors()
{
    LtxUseExceptionsInUnitTest = true;
}

void DisableThrowErrors()
{
    LtxUseExceptionsInUnitTest = false;
}


struct microInstTest_t {
    std::string microInstr;
    unsigned int vectorNo;
    bool translate;
    bool passFail;
};

// invalid translate save test
struct microInstTest_t testInvalidSave[] = {

    // clear instructions
    {"NOP",      1, false, true},    // index = 0
    {"LOOPA 10", 2, false, true },   // index = 1
    {"NOP",      4, false, true},    // index = 2
    {"ENDLOOPA", 5, true, true},     // index = 3

    
    {"RPT 10",   1, true,  false },  // index = 4,  modify vector 1 to rpt 10, expect error, inst before loop

    
    {"RPT 11",  0,  true,  false},   // index = 5,  modify vector 0 to rpt 11, translate, expect error

    // put the pattern back
    {"RPT 10",      0, false,  true },
    {"NOP",         1, false,  true },
    {"COND F1",     2, false,  true},
    {"CJMP label1", 4, false,  true},
    {"NOP",         5, true,   true },

};


TEST(GXTranslationErrorSave)
{

    std::cout << std::endl;
    std::cout << "Start of GXTranslationErrorSave test" << std::endl;

    // This test makes sure a pattern with a translation error cannot be saved.  The way
    // to make this happen using the tools is as follows:
    // 1. Modify pattern adding translation error
    // 2. Save program (save aborts because of the error)
    // 3. Modify the pattern (leaving the same translation error) modify a rpt that is not part of the error.
    // 4. Run the program (run time translation is done)
    // 5  Save the program (saves the pattern with no errors) should not save because translaton error still exist

    // The problem happens because the run-time translation and save translation have different behaviors
    // when UTL_ReportError is called. When UTL_ReportError is called during runtime translations a throw
    // is done, when it is called during Save, the error returns to the caller. This different behavior caused
    // the a problem because the transaled pattern was not properly handling the case when the error returned
    // to the caller. This test will recreate the same conditions that cause the pattern to be saved even though
    // it contained translation errors.

    // The runtime translation will be simulated by calling the EnableThrowErrors() method before the translation
    // is done, after the translation is done the DisableThrowErrors method will set of the translation to do
    // the Save translation behavior which is the default behavior of a unit test. 

    PinML pins("TPins");
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("Evx1PatternLoadTest", "Mask1", "diag_levels", "Evx1PatSetup");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid())  {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("TPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());

        EVO_TIPattern *tipat = (EVO_TIPattern*)TR_FindSymbol("CpmX1Simple", EV_TI_PATTERN);
        CHECK(tipat!= NULL);
        PatternLV* generic_patlv = tipat->GetGenericPatternLVI(0);
        CHECK(generic_patlv != NULL);
        bool bstatus = false;
        DisableThrowErrors();

        for (int ii = 0; ii < sizeof(testInvalidSave)/sizeof(microInstTest_t); ++ii ) {
            try {
                std::cout << "Changing vector " << testInvalidSave[ii].vectorNo << " to " << testInvalidSave[ii].microInstr << std::endl;
                if (ii == 5)
                    EnableThrowErrors();
                
                bstatus = generic_patlv->SetMicroInstruction(testInvalidSave[ii].vectorNo, testInvalidSave[ii].microInstr);
                CHECK(bstatus==true);
                if (testInvalidSave[ii].translate == false) continue;
                
                resultM = DIGITAL.TestPattern(StringS("CpmX1Simple"), true, TM_PASS);
                if (testInvalidSave[ii].passFail == true)
                    CHECK_EQUAL(false, tipat->GetTranslationErrorFlag());
                else
                    CHECK_EQUAL(true, tipat->GetTranslationErrorFlag());
            }
            catch (std::exception &e) {
                DisableThrowErrors();
                
                // do another  translation, this is equivalent to a Save Translation
                int transStatus = tipat->Translate();  
                // translation should fail because of error in the pattern
                CHECK_EQUAL(-1, transStatus);
            }
        }
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }
}
    
#define TEST_INC_MAPPING 1

#if TEST_INC_MAPPING

int NumPatsLoaded = 0;


utl_HWAttr &GetXSDigitalFilter()
{
    static utl_HWAttr DigitalFilter;
    if (DigitalFilter.GetNumHWTypes() == 0) {
        UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
        static int const XS_HWTypeFX1  = PM->GetHardwareType("FX1");
        static int const XS_HWTypeFXHV = PM->GetHardwareType("FXHV");
        static int const XS_HWTypeFX2 = PM->GetHardwareType("FX2");
        static int const XS_HWTypeFXHS = PM->GetHardwareType("FXHS");

	DigitalFilter.Add(XS_HWTypeFX1);
	DigitalFilter.Add(XS_HWTypeFXHV);
	DigitalFilter.Add(XS_HWTypeFX2);
	DigitalFilter.Add(XS_HWTypeFXHS);
        DigitalFilter.DisableInvalidPins();
    }
    return DigitalFilter;
}

std::vector<int> GetValidPins(UTL::PinML& patPins)

{
    // get a list of the pins used by this pattern object
    utl_IPinMLIter pinItr;
    std::vector<int> validPins;

    utl_IPinML ipins = UTL_GetInternalPinML(patPins);
    // Disable NULL_PINS and pins not of this hwType
    ipins.SetFilter(GetXSDigitalFilter());
    for (pinItr = ipins.Begin(NO_SITES); !pinItr.End(); ++pinItr) {
        const utl_PinSRec& pinRec = (*pinItr);
        int pgid = pinRec.GetPgid();
        validPins.push_back(pgid);
    } // all pins

    return validPins;
}


XS_PatternLV* GetPatternInfo(const char* PatName, int& namespaceId,  UTLSrcPatVarSupport& utlSrcPat, UTL::PinML& patPins)
{
    UTL::Pattern pat(PatName);
    int patid = pat.GetIdentifier();
    UTLPatternSupport utlpat(patid);
    const UTLDigitalSlice digSlice(0,1);
    const UTLPatternNamespaceSupport namespaceSupport = utlpat.GetPatternNameSpace();
    namespaceId = namespaceSupport.GetID();
    utlSrcPat = utlpat.GetSourcePatternVar(digSlice);

    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
    UTLPatternType dpatType(XS_DPM_PAT, digital_typeid, 1);

    UTLInstrPatVarSupport dpat_translv = utlpat.GetTranslatedPatternVar(digSlice, dpatType);
    XS_PatternLV *dpatlv = XS_PatternLVManager::Instance()->GetPatternLV(dpat_translv.GetID());

    patPins = utlSrcPat.GetPins();
    return dpatlv;
}

void GetLTSALookup( UTL::PinML& patPins,
                    UTLSrcPatVarSupport& utlSrcPat,
                    int namespaceId,
                    XS_TimeSetLookup* timeset_lookup,
                    std::vector<int>& validPins,
                    std::map<int, std::map<unsigned int, std::vector<unsigned char>>>& lookup)

{
    IMPORT_UT_CONTEXT();
    lookup.clear();

    std::vector<int>::iterator pinIter;
    for (pinIter = validPins.begin(); pinIter != validPins.end(); pinIter++) {
        int pgid = *pinIter;
        std::vector <int > ltog = utlSrcPat.GetLCellIdToCellIdLookup(pgid);
        std::vector <int >::iterator cellIter;
        std::map<unsigned int, std::vector<unsigned char>> cellToLtsa;
        for (cellIter = ltog.begin(); cellIter != ltog.end(); cellIter++) {
            int cellid = *cellIter;
            if (cellid >= 0) {
                std::vector<unsigned char> ltsaPerMode(2);
                for (int imode = EV_PIN_PEC_MODE_4CH; imode < EV_PIN_PEC_MODE_MAX; imode++) {
                    const XS_PinLUData &lookup_data = timeset_lookup -> GetLTSAddress(pgid, EV_PIN_PEC_MODE_DATA(imode));
                    if (lookup_data.LU.empty())
                        ltsaPerMode[imode] = 0xFF;
                    else
                        ltsaPerMode[imode] = lookup_data.LU[cellid];
                }
                cellToLtsa[cellid] = ltsaPerMode;
            }
        }
        lookup[pgid] = cellToLtsa;
    }
}


void GetPeridLTSAMapping(UTLSrcPatVarSupport& utlSrcPat, 
                         const UTLDigitalSlice& digSlice, 
                         XS_TimeSetLookup* timeset_lookup,
                         std::map<int, unsigned8>& patPerLtsaMap)

{

    const std::vector<unsigned8> &periods = timeset_lookup->GetPeriodLTSAddress(digSlice);
            
    std::vector<int> ltogvectorid_lookup = utlSrcPat.GetLVectorIdToVectorIdLookup();
    std::vector<int>::iterator vecidIter;
    for (vecidIter = ltogvectorid_lookup.begin(); vecidIter != ltogvectorid_lookup.end(); vecidIter++) {
        unsigned int vectoridV = *vecidIter;
        UTLVectorIdSupport vectorId(vectoridV);
        UTLWFTNameSupport wftnameid = vectorId.GetWFTName();
        int wftnameidv = wftnameid.GetID();
        unsigned8 ptset = periods[wftnameidv] & 0x1F;
        patPerLtsaMap[wftnameidv] = ptset;
    }
}


// This test verifies that a pattern will be reloaded if the timeset mapping for the
// pattern was modified.
TEST(XSTestIncrementalMapping)

{
    NumPatsLoaded = 0;
    
    cout << endl << endl << "Start of TestDirtyReload test" << endl;
    const UTLDigitalSlice digSlice(0,1);
    int numPatLoad = 0;


    {
        UnitTestSetupObjects setupObjects("Evx1PatternLoadTest", "Mask1", "diag_levels", "IncrAliasMapEdit1_PatSetup");
        CHECK(setupObjects.Valid());
    }

    UTL::PinML patPins;
    int namespaceId;
    UTLSrcPatVarSupport utlSrcPat;
    XS_PatternLV* xsPatLVIncrEdit1 = GetPatternInfo("PatIncrAliasMap1", namespaceId, utlSrcPat, patPins);
    std::vector<int> validPinsIncrAlias1 = GetValidPins(patPins);

    // verify the PatIncrAliasMap1 pattern was loaded.
    numPatLoad = xsPatLVIncrEdit1->GetPatternLoadCount();
    CHECK_EQUAL(1, numPatLoad);

    const UTLPatternNamespaceSupport pat_group = utlSrcPat.GetPatternNameSpace();
    int cpgid = pat_group.GetID();
    XS_TimeSetLookup* timeset_lookup = XS_TSLookupManager::Instance()->GetTimeSetLookup(cpgid);

    // get the timeset mapping for the PatIncrAliasMap1 pattern
    std::map<int, std::map<unsigned int, std::vector<unsigned char>>> ltsaLookup1;
    GetLTSALookup( patPins, utlSrcPat, namespaceId, timeset_lookup, validPinsIncrAlias1, ltsaLookup1);


    {
        // execute the PatIncrAliasMap2 pattern. This pattern causes the timeset mapping to be modified.
        UnitTestSetupObjects setupObjects("Evx1PatternLoadTest", "Mask1", "diag_levels", "IncrAliasMapEdit2_PatSetup");
        CHECK(setupObjects.Valid());
    }

    int namespaceId2;
    UTLSrcPatVarSupport utlSrcPat2;
    UTL::PinML patPins2;
    XS_PatternLV* xsPatLVIncrEdit2 = GetPatternInfo("PatIncrAliasMap2", namespaceId2, utlSrcPat2, patPins2);
    std::vector<int> validPinsIncrAlias2 = GetValidPins(patPins);
    CHECK(namespaceId == namespaceId2);

    // verify the  PatIncrAliasMap2 was loaded.
    numPatLoad = xsPatLVIncrEdit2->GetPatternLoadCount();
    CHECK_EQUAL(1, numPatLoad);

    // Get the timeset mapping for the PatIncrAliasMap2 pattern
    std::map<int, std::map<unsigned int, std::vector<unsigned char>>> ltsaLookup2;
    GetLTSALookup( patPins, utlSrcPat2, namespaceId2, timeset_lookup, validPinsIncrAlias2, ltsaLookup2);


    // verify the timeset mapping is different than the original mapping used for the PatIncrAliasMap1 pattern.
    std::map<int, std::map<unsigned int, std::vector<unsigned char>>>::iterator lookupIter;
    int pinIndex = 0;
    bool ltsaMapModified = false;
    for (lookupIter = ltsaLookup1.begin(); lookupIter != ltsaLookup1.end(); lookupIter++) {
        int pgid = lookupIter->first;
        std::map<unsigned int, std::vector<unsigned char>>& pinLookup = lookupIter->second;
        std::map<unsigned int, std::vector<unsigned char>>::iterator cellIter;
        for (cellIter = pinLookup.begin(); cellIter != pinLookup.end(); cellIter++) {
            unsigned int origCellId = cellIter->first;
            std::vector<unsigned char>& origLtsaArray = cellIter->second;
            for (int imode = EV_PIN_PEC_MODE_4CH; imode < EV_PIN_PEC_MODE_MAX; imode++) {
                unsigned char origLtsa = origLtsaArray[imode];
                const XS_PinLUData &lookup_data = timeset_lookup -> GetLTSAddress(pgid, EV_PIN_PEC_MODE_DATA(imode));
                
                unsigned char newLtsa = 0xFF;
                if (lookup_data.LU.empty() == false)
                    newLtsa = lookup_data.LU[origCellId];
                if (origLtsa != newLtsa)
                    ltsaMapModified = true;
            }

            CHECK_EQUAL(pgid, validPinsIncrAlias1[pinIndex]);
        }
        pinIndex++;
    }

    CHECK(ltsaMapModified == true);
    // update the ltsaLookup1
    GetLTSALookup( patPins, utlSrcPat, namespaceId, timeset_lookup, validPinsIncrAlias1, ltsaLookup1);

    {
        // Execute the PatIncrAliasMap1 pattern again, it should be reloaded because the timeset mapping
        // was modified when the PatIncrAliasMap2 was executed.
        UnitTestSetupObjects setupObjects("Evx1PatternLoadTest", "Mask1", "diag_levels", "IncrAliasMapEdit1_PatSetup");
        CHECK(setupObjects.Valid());
    }

    // make sure the PatIncrAliasMap2 was not reloaded when we re-executed IncrAliasMapEdit1
    numPatLoad = xsPatLVIncrEdit2->GetPatternLoadCount();
    CHECK_EQUAL(1, numPatLoad);

    // make sure the PatIncrAliasMap1 was reloaded when we re-executed IncrAliasMapEdit1
    numPatLoad = xsPatLVIncrEdit1->GetPatternLoadCount();
    CHECK_EQUAL(2, numPatLoad);


    // verify the timeset mapping for PatIncrAliasMap2 was not modified by re-executing PatIncrAliasMap1.
    ltsaMapModified = false;
    pinIndex = 0;
    for (lookupIter = ltsaLookup2.begin(); lookupIter != ltsaLookup2.end(); lookupIter++) {
        int pgid = lookupIter->first;
        std::map<unsigned int, std::vector<unsigned char>>& pinLookup = lookupIter->second;
        std::map<unsigned int, std::vector<unsigned char>>::iterator cellIter;
        for (cellIter = pinLookup.begin(); cellIter != pinLookup.end(); cellIter++) {
            unsigned int origCellId = cellIter->first;
            std::vector<unsigned char>& origLtsaArray = cellIter->second;
            for (int imode = EV_PIN_PEC_MODE_4CH; imode < EV_PIN_PEC_MODE_MAX; imode++) {
                unsigned char origLtsa = origLtsaArray[imode];
                const XS_PinLUData &lookup_data = timeset_lookup -> GetLTSAddress(pgid, EV_PIN_PEC_MODE_DATA(imode));
                
                unsigned char newLtsa = 0xFF;
                if (lookup_data.LU.empty() == false)
                    newLtsa = lookup_data.LU[origCellId];
                if (origLtsa != newLtsa)
                    ltsaMapModified = true;
            }

            CHECK_EQUAL(pgid, validPinsIncrAlias2[pinIndex]);
        }
        pinIndex++;
    }

    CHECK(ltsaMapModified == false);

    // verify the timeset mapping for PatIncrAliasMap1 was not modified by re-executing PatIncrAliasMap1.
    ltsaMapModified = false;
    pinIndex = 0;
    for (lookupIter = ltsaLookup1.begin(); lookupIter != ltsaLookup1.end(); lookupIter++) {
        int pgid = lookupIter->first;
        std::map<unsigned int, std::vector<unsigned char>>& pinLookup = lookupIter->second;
        std::map<unsigned int, std::vector<unsigned char>>::iterator cellIter;
        for (cellIter = pinLookup.begin(); cellIter != pinLookup.end(); cellIter++) {
            unsigned int origCellId = cellIter->first;
            std::vector<unsigned char>& origLtsaArray = cellIter->second;
            for (int imode = EV_PIN_PEC_MODE_4CH; imode < EV_PIN_PEC_MODE_MAX; imode++) {
                unsigned char origLtsa = origLtsaArray[imode];
                const XS_PinLUData &lookup_data = timeset_lookup -> GetLTSAddress(pgid, EV_PIN_PEC_MODE_DATA(imode));
                
                unsigned char newLtsa = 0xFF;
                if (lookup_data.LU.empty() == false)
                    newLtsa = lookup_data.LU[origCellId];
                if (origLtsa != newLtsa)
                    ltsaMapModified = true;
            }

            CHECK_EQUAL(pgid, validPinsIncrAlias1[pinIndex]);
        }
        pinIndex++;
    }

    CHECK(ltsaMapModified == false);

    {
    UnitTestSetupObjects setupObjects("Evx1PatternLoadTest", "Mask1", "diag_levels", "IncrPeriodTS1_PatSetup");
    CHECK(setupObjects.Valid());
    }


    UTL::PinML patPins3;
    int namespaceId3;
    UTLSrcPatVarSupport utlSrcPat3;
    XS_PatternLV* xsPatLIncrPer1 = GetPatternInfo("PatIncrPeriodTS1", namespaceId3, utlSrcPat3, patPins3);
    std::vector<int> validPinsIncrPer1 = GetValidPins(patPins);

    timeset_lookup = XS_TSLookupManager::Instance()->GetTimeSetLookup(namespaceId3);
    const std::vector<unsigned8> &periods = timeset_lookup->GetPeriodLTSAddress(digSlice);


    // Get the Period Timeset mapping for PatIncrPeriodTS1
    std::map<int, unsigned8> patPerLtsaMap1;
    GetPeridLTSAMapping(utlSrcPat3, digSlice, timeset_lookup, patPerLtsaMap1);




    {
        // execute the PatIncrPeriodTS2 pattern and verify the timeset mapping was not modified
        UnitTestSetupObjects setupObjects("Evx1PatternLoadTest", "Mask1", "diag_levels", "IncrPeriodTS2_PatSetup");
        CHECK(setupObjects.Valid());
    }


    UTL::PinML patPins4;
    int namespaceId4;
    UTLSrcPatVarSupport utlSrcPat4;
    XS_PatternLV* xsPatLIncrPer2 = GetPatternInfo("PatIncrPeriodTS2", namespaceId4, utlSrcPat4, patPins4);
    std::vector<int> validPinsIncrPer2 = GetValidPins(patPins);

    // Get the Period timeset mapping for PatIncrPeriodTS2
    std::map<int, unsigned8> patPerLtsaMap2;
    GetPeridLTSAMapping(utlSrcPat4, digSlice, timeset_lookup, patPerLtsaMap2);

    // verify the Tset and Fset mapping was not modified for PatIncrPeriodTS1 when PatIncrPeriodTS2 was loaded.
    bool peroidTsetMapModified = false;
    std::map<int, unsigned8>::iterator patTsetIter;
    for (patTsetIter = patPerLtsaMap1.begin(); patTsetIter != patPerLtsaMap1.end(); ++patTsetIter) {
        unsigned int wftnameid = patTsetIter->first;
        short origPTset = patTsetIter->second;
        short tset = periods[wftnameid];
        if (origPTset != tset)
            peroidTsetMapModified = true;
    }

    CHECK(peroidTsetMapModified == false);



    {
        // re-execute the PatIncrPeriodTS1 pattern and verify the timeset mapping was not modified
        UnitTestSetupObjects setupObjects("Evx1PatternLoadTest", "Mask1", "diag_levels", "IncrPeriodTS1_PatSetup"); 
        CHECK(setupObjects.Valid());
    }
    
    // verify the period timeset  mapping was not modified for PatIncrPeriodTS2
    peroidTsetMapModified = false;
    for (patTsetIter = patPerLtsaMap2.begin(); patTsetIter != patPerLtsaMap2.end(); ++patTsetIter) {
        unsigned int wftnameid = patTsetIter->first;
        short origPTset = patTsetIter->second;
        short tset = periods[wftnameid];
        if (origPTset != tset)
            peroidTsetMapModified = true;
    }

    CHECK(peroidTsetMapModified == false);

    // verify the period timeset  mapping was not modified for PatIncrPeriodTS1
    peroidTsetMapModified = false;
    for (patTsetIter = patPerLtsaMap1.begin(); patTsetIter != patPerLtsaMap1.end(); ++patTsetIter) {
        unsigned int wftnameid = patTsetIter->first;
        short origPTset = patTsetIter->second;
        short tset = periods[wftnameid];
        if (origPTset != tset)
            peroidTsetMapModified = true;
    }

    CHECK(peroidTsetMapModified == false);


}

#endif // TEST_INC_MAPPING





