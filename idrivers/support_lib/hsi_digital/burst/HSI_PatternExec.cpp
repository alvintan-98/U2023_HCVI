#include "UTL_CosmosExceptions.h"
#include <Profiler/Region_Timer.hxx>

#include "include/dev/UTLDigitalSupport.h"
#include "phx_event_folder_manager.h"
#include "HSI_PatternExec.h"
#include "HSI_BurstLoader.h"
#include "map"
#include "vector"
#include "testerbus/resource/SitelessHwResource.h"
#include "testerbus/resource/SiteHelper.h"
//#include "CInstrumentManager.h"
#include "UTL_ModelInterface.h"
#include "config/phx_hsi1x/HeliosGlobals.h"

#include <algorithm>
#include <utility>
#include "HSI_PatternLV.h"

//#define SCAN_LOAD_CHAN_OFFSET_MEM_DEBUG 1

using namespace LTXC;

namespace {
    //---------------------------------------------------------------------
    typedef UTL::SITE SiteNo;
    typedef uint32_t SegmentNo;

    const unsigned int noChgIgnFail              = 0x0 << 20;
    const unsigned int disableIgnFail            = 0x1 << 20;
    const unsigned int initOffIgnFail            = 0x2 << 20;
    const unsigned int initOnIgnFail             = 0x3 << 20;


    const unsigned int StopOnFailFlag            = 0x1;
    const unsigned int StopOnCountFlag           = 0x2;
    const unsigned int IgnoreCountFlag           = 0x4;

    const int          minUserCycleCount         = 256;
    const int          minUserVecs               = 8;
    const int          minUserCycleCountAtEnd    = 192;
    const int          minVecsAfterBranch        = 2;
    const int       minUserVecsPerSinglePatBurst = 2;
    const unsigned int waitTimeout               = 2e6;         // 2seconds
    //---------------------------------------------------------------------

#if 0
    utl_HWAttr getHwTypeAttr()
    {
        return HSIPatternAllocator::GetHWTypeAttr();
    }        

    void GetSegmentIds(const utl_IPinML& iPins, int /* hwType */, std::vector<unsigned int>& segmentIds)
    {
        segmentIds.clear();
        for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); pinItr++) {
            unsigned int segmentId = (*pinItr).GetTesterBusResourceItem().getRegisterBus().getUid();
            bool found = false;
            for (std::vector<unsigned int>::iterator itr = segmentIds.begin(); itr != segmentIds.end(); ++itr) {
                if (segmentId == *itr) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                segmentIds.push_back(segmentId);
            }
        }
    }
#endif

    // DebugDump() output assistant
    const char* Indent(int indent)
    {
        static char buffer[257];
        if (indent > 64) indent = 64;
        memset(buffer, ' ', indent*4);
        buffer[indent*4] = '\0';
        return buffer;
    }

    static HSI_PatternLV *GetPatternLV(const UTLDigitalSlice& digSlice, UTLPatternSupport &patSupport)
    {
        HSI_PatternLV* hsiPatLV = NULL;
        unsigned int digitalTypeId = UTLPatternSupport::GetDigitalTypeId("HSI");
        UTLPatternType hsiPatType(HSI_PAT, digitalTypeId, digSlice.GetDataRatio());
        UTLInstrPatVarSupport translv = patSupport.GetTranslatedPatternVar(digSlice, hsiPatType);
        if ( translv.Valid() )
            hsiPatLV = HSI_PatternLVManager::Instance()->GetPatternLV(translv);

        return hsiPatLV;
    }


}; // end namespace


// ------------------------------------------------------------------------------------------------
//                                      Class HSI_PatternExecMgr (done)
// Singleton class that creates / delivers instances of HSI_PatternExec for a given burstId
// ------------------------------------------------------------------------------------------------

HSI_PatternExecMgr* HSI_PatternExecMgr::_instance = NULL;

// Debug printout control flags.  They're static so they can be set within the totalview
// debugger.  They should also be set if an appropriate environment variable is defined.
bool HSI_PatternExec::_debugPrint = false;
bool HSI_PatternExec::_captureAll = false;
bool HSI_PatternExec::_singleThread = false;
bool HSI_PatternExec::_stopOnFail = false;

HSI_PatternExecMgr::
~HSI_PatternExecMgr()
{
    for (std::map<unsigned int, HSI_PatternExec *>::iterator iter = _patternExecs.begin(); iter != _patternExecs.end(); ++iter) {
        delete (*iter).second;
    }
}

// Return pointer to singleton
HSI_PatternExecMgr* HSI_PatternExecMgr::
getInstance()
{
    if (_instance == NULL) {
        _instance = new HSI_PatternExecMgr();
        // Initialize the class members one time
        HSI_PatternExec::_debugPrint = (getenv("HSI_PatternExecDebug") != NULL);
        HSI_PatternExec::_captureAll = (getenv("HSI_CaptureAll") != NULL);
        HSI_PatternExec::_singleThread = (getenv("USING_SINGLETHREAD") != NULL);
        HSI_PatternExec::_stopOnFail = (getenv("HSI_StopOnFail") != NULL);
    }
    
    return _instance;
}

// Return a reference to an instance of HSI_PatternExec for a burstId; create one if necessary
HSI_PatternExec& HSI_PatternExecMgr::
getPatternExec(unsigned int burstId)
{
    std::map<unsigned int, HSI_PatternExec *>::iterator iter = _patternExecs.find(burstId);
    if (iter == _patternExecs.end()) {
        HSI_PatternExec* patExec = new HSI_PatternExec(burstId);
        _patternExecs[burstId] = patExec;
        return *patExec;
    }
    return *((*iter).second);
}


// ------------------------------------------------------------------------------------------------
//                                      Class HSI_PatternExec
// ------------------------------------------------------------------------------------------------

// A PatternBurst is now embedded in a PatternSetup, so there is no sharing of a PatternExec instance
// across multiple PatternSetups.  Thus there is no need for a per-section cache of PatternExec data.
// The PatternExec instance (burstId) is unique per section.

HSI_PatternExec::
HSI_PatternExec(unsigned int burstId) :
    _burstId(burstId), _lastSetupIdx(-1), _maxDataRatio(-1),
    _evaluateTransactionCount(-1), _allocateTransactionCount(-1), _digSlices(), _burstExecSupport(burstId),
    _activeKap(-1)
{
//   if (_singleThread) 
//       std::cout << "Running burst in single thread" << std::endl;
}

HSI_PatternExec::
~HSI_PatternExec()
{

    for (std::vector<HSI_PatternExec::BurstSetup *>::iterator iter = _burstSetups.begin(); iter != _burstSetups.end(); ++iter) {
        delete *iter;
    }
}

HSI_PatternExec::BurstSetup* HSI_PatternExec::
findBurstSetup(int idx) const
{
    return (idx >= 0 && idx < _burstSetups.size()) ? _burstSetups[idx] : NULL;
}

HSI_PatternExec::BurstSetup* HSI_PatternExec::
getBurstSetup(int idx)
{
    //Region_Timer rt("HSI_PatternExec::getBurstSetup()", __FILE__, __LINE__, 0);
    BurstSetup *retBS = NULL;
    if (idx >= 0) {
        if (idx >= _burstSetups.size())
            _burstSetups.resize(idx + 1);
        if (_burstSetups[idx] == NULL)
            _burstSetups[idx] = new HSI_PatternExec::BurstSetup();
        retBS = _burstSetups[idx];
    }
    return retBS;
}

// Get pointer to instrument-specific PatternLV, given a slice and generic UTLPatternSupport object
HSI_PatternLV* HSI_PatternExec::
getPatternLV(const UTLDigitalSlice& digSlice, const UTLPatternSupport& patSupport)
{
    //Region_Timer rt("HSI_PatternExec::getPatternLV()", __FILE__, __LINE__, 0);
    HSI_PatternLV* hsiPatLV = NULL;
    if (!patSupport.Valid()) {
        UTLBurstExecSupport burstExecSupport(UTLBurstExecSupport::GetActiveBurstId());
        std::stringstream msg;
        msg << "Internal error: Invalid parameter patSupport "
            << "for pattern burst \"" << (const char *)(burstExecSupport.GetFullName()) << "\" of digital type HSI";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    else {
        unsigned int digitalTypeId = UTLPatternSupport::GetDigitalTypeId("HSI");
        UTLPatternType hsiPatType(HSI_PAT, digitalTypeId, digSlice.GetDataRatio());

        UTLInstrPatVarSupport transLV = patSupport.GetTranslatedPatternVar(digSlice, hsiPatType);
        if (transLV.Valid()) {
            hsiPatLV = HSI_PatternLVManager::Instance()->GetPatternLV(transLV);
        }
    }
    return hsiPatLV;
}


// Return the burst count for the slice which uses the specified pins.
unsigned int HSI_PatternExec::
GetBurstCount(utl_IPinML pins)
{
    unsigned int burstCount = 0;
    UTLDigitalSliceIter dsIter = _burstExecSupport.GetDigitalSliceIter();
    for ( dsIter.Begin(); !dsIter.End() && burstCount == 0; dsIter++ ) {
        SliceData& sliceData = _sliceDataMap[*dsIter];
        utl_IPinML slicePins = sliceData.GetPins();
        if (slicePins.HasIntersection(pins)) 
            burstCount = sliceData.GetCount();
    }
    return burstCount;
}


// Return the last pattern in the for the slice which uses the specified pins.
unsigned int HSI_PatternExec::
GetBurstLastVecOffset(utl_IPinML pins, std::string& patName)
{
    unsigned int lastVecOffset = 0;
    patName = std::string();
    UTLDigitalSliceIter dsIter = _burstExecSupport.GetDigitalSliceIter();
    for ( dsIter.Begin(); !dsIter.End() && lastVecOffset == 0; dsIter++ ) {
        SliceData& sliceData = _sliceDataMap[*dsIter];
        utl_IPinML slicePins = sliceData.GetPins();
        if (slicePins.HasIntersection(pins)) {
            lastVecOffset = sliceData.GetLastVecOffset();
            patName = sliceData.GetLastPattern();
        }
    }
    return lastVecOffset;
}



// Build up _digSlices list for this pattern exec
bool HSI_PatternExec::
Evaluate()
{
    Region_Timer rt("HSI_PatternExec::Evaluate()", __FILE__, __LINE__, 0);
    UTLBurstLoaderSupport burstLoader = _burstExecSupport.GetLoader();
    PatternSetup PSetup = RunTime.GetActivePatternSetup();


    StringS kapPatName = UTL_VOID;
    int kapPatID = -1;
    int numKapPats = 0;
    bool kapModified = false;
    UTL::Pattern kapPat;
    if (PSetup.Valid()) {
        kapPat = UTLBurstExecSupport::GetActiveKAP();
        if (kapPat.Valid()) {
            kapPatID = kapPat.GetIdentifier();
            if (_activeKap != kapPatID) {
                kapModified = true;
                kapPatName = kapPat.GetName();
                numKapPats = 1;
            }
        }
    }

    // Return if no change to the transaction count; we're up-to-date
    int transCount = _burstExecSupport.GetResolveTransactionCount();
    if (transCount == _evaluateTransactionCount && kapModified == false)
        return true;



    StringS sequenceName = _burstExecSupport.GetFullName();


    // get the pattern slot mapping for the burst
    int numPats = _burstExecSupport.GetNumRows();

    // check for maximum elements in a burst and for padded patterns that are not at the end
    // of the burst.
    bool paddedPatError = false;
    std::stringstream paddedPatErrorDetail;

    std::map<UTLDigitalSlice, unsigned int> burstCount;
    UTLDigitalSliceIter dsIter = _burstExecSupport.GetDigitalSliceIter();

    for ( dsIter.Begin(HSIPatternAllocator::GetHWTypeAttr()); !dsIter.End(); dsIter++ ) {
        UTL::PinML burstPins = _burstExecSupport.GetPins(*dsIter);
        utl_IPinML slicePins = UTL_GetInternalPinML(burstPins);
        slicePins.SetFilter(HSIPatternAllocator::GetHWTypeAttr());
        
        unsigned int burstCount = 0;
        std::vector<std::string> patterns;
        unsigned int lastVecOffset = -1;
        std::string lastPattern;

        for (int row = 0; row < numPats + numKapPats; row++) {
            UTLPatternSupport pat;
            if (row < numPats)
                pat = _burstExecSupport.GetPattern(row);
            else
                pat = UTLPatternSupport(kapPatID);
            
            UTLSrcPatVarSupport srcPatLV = pat.GetSourcePatternVar(*dsIter);
            int numSrcVecs = srcPatLV.GetPatternSize();

            HSI_PatternLV* patLV = GetPatternLV(*dsIter, pat);
            if ( patLV != NULL ) {
                std::string tsPatName = patLV->GetName();
                int numSubPats = patLV->GetNumSubPats();
                for (int subPatNum = 0; subPatNum < numSubPats; subPatNum++) {
                    int numVecs = patLV->GetPatternSize();
                    HSISubPatType loopData = patLV->GetSubPatData(subPatNum);
                    // do not include the counts for the KAP pattern
                    if (row < numPats)
                        burstCount += numVecs*loopData.rptValue;
                    std::stringstream patNameStr;
                    std::string patName;
                    patNameStr << tsPatName << "." << subPatNum;
                    patNameStr >> patName;
                    patterns.push_back(patName);
                }
                if (patLV->IsPatternPadded() && row < numPats + numKapPats-1) {
                    // padded patterns are only allowed on the last row of a burst
                    if (paddedPatError == false) {
                        paddedPatErrorDetail << "Unable to load PatternBurst \"" << (const char*)sequenceName << " \" for type HSI digital. " << std::endl << "Patterns that were automatically padded can only be the last pattern in a burst. ";
                        if (numKapPats > 0)
                            paddedPatErrorDetail << "The burst ends in a user KAP pattern. " << std::endl;
                        paddedPatErrorDetail << "The following patterns were padded and are not the last pattern in the burst: ";
                    }
                    else 
                        paddedPatErrorDetail << ", ";
                    paddedPatErrorDetail << patLV->GetName() << " ";
                    paddedPatError = true;
                }
                if ((_burstExecSupport.GetFlags(row) & UTL_PB_ROW_HAS_ENTRY_LABEL) && 
                    _burstExecSupport.GetEntryLabel(row).GetStartVector(*dsIter) > 0) {

                    UTLPatLabelSupport labelSupport = _burstExecSupport.GetEntryLabel(row);
                    StringS labelName = labelSupport.GetName();
                    char errMsg[1024];
                    sprintf(errMsg, "Invalid start label %s.%s for Pattern Burst \"%s\" of digital type HSI. Cannot start at pattern label.", srcPatLV.GetName().c_str(), (const char*)labelName, (const char *)(_burstExecSupport.GetFullName()));
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);


                }
                if ((_burstExecSupport.GetFlags(row) & UTL_PB_ROW_HAS_EXIT_LABEL) &&
                    (_burstExecSupport.GetExitLabel(row).GetEndVector(*dsIter) != numSrcVecs- 1)) {

                    UTLPatLabelSupport labelSupport = _burstExecSupport.GetExitLabel(row);
                    StringS labelName = labelSupport.GetName();
                    char errMsg[1024];
                    sprintf(errMsg, "Invalid exit label %s.%s for Pattern Burst \%s\" of digital type HSI. Cannot end at pattern label.", srcPatLV.GetName().c_str(), (const char*)labelName, (const char *)(_burstExecSupport.GetFullName()));
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                }

                if (row == numPats-1) {
                    // lastPattern in the row, get the number of vectors in the pattern
                    int lastVec = patLV->GetPatternSize() -1;
                    int lvoff, dummy;
                    int oneVec = patLV->GetSrcOffset(lastVec, lvoff, dummy);
                    lastVecOffset = lvoff;
                    lastPattern = tsPatName;
                }
            }
        }
        if (numKapPats == 0) {
            patterns.push_back(std::string("ALL_ZERO"));

            if (patterns.size() > 12) {
                std::stringstream errorDetail;
                
                errorDetail << "Unable to load PatternBurst \"" << (const char*)sequenceName << " \" for type HSI digital. The instrument requires that the last entry of a multi pattern ";
                errorDetail << " sequence be a  Keep Alive pattern. If the user does not terminate their sequence with a Keep Alive pattern then the";
                errorDetail << " system will automatically add an ALL_ZERO Keep Alive pattern as the last entry. The combined sequence";
                errorDetail << " of user patterns and Keep Alive pattern requires " << (patterns.size()) << " Sequence locations. which exceeds the ";
                errorDetail << " maximum number of 12 Sequence locations.";
                
                std::stringstream warningMsg;
                warningMsg << errorDetail.str();
                warningMsg << "\nSequence Location   Pattern\n";
                warningMsg << "______________________________________________________________\n";
                for(unsigned int pindex = 0; pindex < patterns.size(); pindex++) {
                    warningMsg << std::setw(20) << std::left << pindex << " " << patterns[pindex];
                    warningMsg << (pindex>=12 ? "   *** Error ***\n" : "\n");
                }
                UTL_ReportError (UTL_ERR_GENERIC_WARNING, warningMsg.str().c_str());
                
                std::stringstream errorMsg;
                errorMsg << errorDetail.str() << " See transcript for details.";
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorMsg.str().c_str());
                
                
                return false;
            }
        }

        if (paddedPatError) {
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, paddedPatErrorDetail.str().c_str());
            return false;
            }

        _sliceDataMap[*dsIter] = SliceData(burstCount, slicePins, lastVecOffset, lastPattern);

    }    
    _evaluateTransactionCount = transCount;
    
    return true;
}



// Validate burst constraints
// Validate burst:
bool HSI_PatternExec::
Allocate()
{
    Region_Timer rt("HSI_PatternExec::Allocate()", __FILE__, __LINE__, 0);
    bool retStatus = true;
    char errMsg[1000];
//    if (_debugPrint)
//        printf("HSI_PatternExec::Allocate(): Pattern Burst \"%s\"\n", (const char *)(_burstExecSupport.GetFullName());

    // Get out, if ther are no digital slices to allocate (possible if there are no HSI1 pins involved)
    if (_digSlices.size() == 0) {
        return true;
    }

    // Return if no change to the transaction count; we're up-to-date
    int transCount = _burstExecSupport.GetResolveTransactionCount();
    if (transCount == _allocateTransactionCount) {
        return true;
    }

    _allocateTransactionCount = transCount;

    return retStatus;
}

// Create a BurstSetup for this burst (row-selection) if one doesn't exist.  Check the
// PatternSetup PatternBurst transaction count and rebuild and reload segment order tables
// and jump tables to DRAM and record their location.  Validate overall burst usage doesn't
// exceed the maximum size for any table.
bool HSI_PatternExec::
ExecPrep()
{
    //    HSI_TesterBusTracer TraceScope(HSI_TesterBusTracer::PB_Execute);
    Region_Timer rt("HSI_PatternExec::ExecPrep()", __FILE__, __LINE__, 0);
    bool status = true;

    int patRow = _burstExecSupport.GetPatternRow();     // patRow = -1 if no pattern row selected
    if (patRow < -1) patRow = -1;
 
    HSI_PatternExec::BurstSetup *burstSetup = getBurstSetup(patRow + 1);
    if (burstSetup == NULL) {
        char errMsg[256];
        sprintf(errMsg, "Internal error: Invalid pattern row %d for Pattern Burst \"%s\" of digital type HSI.", patRow + 1, (const char *)(_burstExecSupport.GetFullName())); //SPR 161389
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }

    SitesContext sitesContext(LOADED_SITES_TYPE);


    StringS kapPatName = UTL_VOID;
    bool kapModified = false;
    bool currentKap = false;
    int kapPatID = -1;
    int numKapPats = 0;
    UTL::Pattern kapPat =  UTLBurstExecSupport::GetActiveKAP();
    if (kapPat.Valid()) {
        kapPatID = kapPat.GetIdentifier();
        if (_activeKap != kapPatID) {
            if (_activeKap != -1)
                // switch from one kap to another kap
                currentKap = true;
            kapModified = true;
            kapPatName = kapPat.GetName();
        }
        numKapPats = 1;
    }
    else {
        if (_activeKap != -1) {
            kapModified = true;
        }
        _activeKap = -1;
    }

    UTL_PROPERTY_MANAGER *SerdesPMan = HSI_BurstLoader::GetSerderPropertyManager();
    StringS sequenceName = _burstExecSupport.GetFullName();
    
    // Return if no change to the transaction count; we're up-to-date
    int transCount = _burstExecSupport.GetResolveTransactionCount();
    if (transCount == burstSetup->_execPrepTransactionCount && kapModified == false)
        return true;

    if (kapModified) {
        _activeKap = kapPatID;
        if (currentKap) {
            // remove old kap from the sequence adding a empty pattern
            StringS emptyPat = UTL_VOID;
            UTL_SERDES_SEQUENCER_CNTRL_STRUCT st(UTL_SERDES_CHANGE_DIG_KAP_PAT_TASK, sequenceName, emptyPat);
            SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, st);
        }

        UTL_SERDES_SEQUENCER_CNTRL_STRUCT st(UTL_SERDES_CHANGE_DIG_KAP_PAT_TASK, sequenceName, kapPatName);
        SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, st);
    }


    UTL_SERDES_SEQUENCER_CNTRL_STRUCT stSelect(UTL_SERDES_SEQUENCE_DIG_SELECT_TASK, sequenceName);
    SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, stSelect);

    TMResultM result = TM_PASS;
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT st(UTL_SERDES_SEQUENCE_DIG_LOAD_PATTERNS_TASK, sequenceName, result);
    SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, st);
    if (st.Result == TM_FAIL) 
        status = false;

    // get the pattern slot mapping for the burst
    int numPats = _burstExecSupport.GetNumRows();
    HSIPatternAllocator *PA = HSIPatternAllocator::Instance();
    
    for (int row = 0; row < numPats + numKapPats; row++) {
        UTLPatternSupport pat;
        if (row < numPats)
            pat = _burstExecSupport.GetPattern(row);
        else
            pat = UTLPatternSupport(kapPatID);

        UTLDigitalSliceIter dsIter = pat.GetDigitalSliceIter();
        for ( dsIter.Begin(HSIPatternAllocator::GetHWTypeAttr()); !dsIter.End(); dsIter++ ) {
            HSI_PatternLV* patLV = GetPatternLV(*dsIter, pat);
            if ( patLV != NULL ) {
                int numSubPats = patLV->GetNumSubPats();
                for (int subPatNum = 0; subPatNum < numSubPats; subPatNum++) {
                    std::stringstream patNameStr;
                    std::string patName;
                    patNameStr << patLV->GetName() << "." << subPatNum;
                    patNameStr >> patName;
                    int pid = patLV->GetPID();
                    HSIPatObjectData& patData = PA->GetPatternInfo(pid);
                    if (subPatNum >= patData.subPatUsage.size()) {
                        SlotUsage usageData;
                        patData.subPatUsage.push_back(usageData);
                    }
                    SlotUsage& slotUsageData = patData.subPatUsage[subPatNum];

                    StringS targetPat = patName.c_str();
                    std::map<int, std::vector<int>>* patSlots = NULL;
                    if (status == true) 
                        patSlots = &slotUsageData;
                    
                    UTL_SERDES_SEQUENCER_CNTRL_STRUCT st(UTL_SERDES_SEQUENCE_DIG_GET_PAT_SLOTS_TASK, targetPat, patSlots, (row == numPats+numKapPats-1) && (subPatNum == numSubPats-1));
                    SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, st);
                }
            }
        }
    }

    if (status == true)
        burstSetup->_execPrepTransactionCount = transCount;
    return status;
}


// Prepare registers to execute a burst, including address pointers to segment tables and
// jump tables.  The burst is actually started later by sending a trigger from the global
// digital driver.
bool HSI_PatternExec::
Execute()
{
    //    HSI_TesterBusTracer TraceScope(HSI_TesterBusTracer::PB_Execute);
    Region_Timer rt("HSI_PatternExec::Execute()", __FILE__, __LINE__, 0);
    char errMsg[1000];
    bool status = true;

    // Run Evaluate(), Allocate(), and ExecPrep() in case an incremental edit of the pattern burst requires
    // updating the BurstSetup. This will do nothing (and return true) if the burst setup is already up to date.
    if (Evaluate() == false || Allocate() == false || ExecPrep() == false)
        return false;

    // Get out, if ther are no digital slices to execute (possible if there are no HSI1 pins involved)
    if (_digSlices.size() == 0) {
        return true;
    }


    return (status);
}



// Dump member data and subordinate class member data
void HSI_PatternExec::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sDump of HSI_PatternExec for burst  \"%s\" (_burstId = %u, 0x%08x):\n", Indent(indent), (const char *)(_burstExecSupport.GetFullName()), _burstId, _burstId);
    fprintf(fp, "%s_lastSetupIdx = %d\n", Indent(indent+1), _lastSetupIdx);
    fprintf(fp, "%s_maxDataRatio = %d\n", Indent(indent+1), _maxDataRatio);

    fprintf(fp, "%s_evaluateTransactionCount = %d\n", Indent(indent+1), _evaluateTransactionCount);
    fprintf(fp, "%s_allocateTransactionCount = %d\n", Indent(indent+1), _allocateTransactionCount);
    int ds_size = _digSlices.size();
    fprintf(fp, "%sDump of _digSlices: _digSlices.size()  = %d \n", Indent(indent+1), ds_size);
    int i = 0;
    for (std::vector<UTLDigitalSlice>::const_iterator dsIter = _digSlices.begin(); dsIter != _digSlices.end(); ++dsIter) {
        UTLDigitalSlice ds = *dsIter;
        fprintf(fp, "%s_digSlices[%d]: _domainId = %d, _dataRatio = %d", Indent(indent+2), i++, ds.GetDomainId(), ds.GetDataRatio());
    }
    fprintf(fp, "%sEnd Dump of _digSlices\n", Indent(indent+1));
    // dump burst setups / slice setups
    int size = _burstSetups.size();
    for (int i = 0; i < size; ++i) {
        if (_burstSetups[i] != NULL) {
            _burstSetups[i]->debugDump(fp, indent+2);
        }
    }
}

// ------------------------------------------------------------------------------------------------
//                                      Class HSI_PatternExec::BurstSetup (Done)
// ------------------------------------------------------------------------------------------------

// TODO: If we delete the slices, the allocated pattern memory will be deallocated.  Should we retain
// the slice setups so we retain the allocated memory segments and simply reuse them unless they grow in size?

void HSI_PatternExec::BurstSetup::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sDump BurstSetup: \n", Indent(indent));
    fprintf(fp, "%s_allocateTransactionCount = %d\n", Indent(indent+1), _allocateTransactionCount);
    fprintf(fp, "%s_execPrepTransactionCount = %d\n", Indent(indent+1), _execPrepTransactionCount);
    fprintf(fp, "%sEnd Dump BurstSetup: \n", Indent(indent));
}

// ------------------------------------------------------------------------------------------------
//                                      Class HSI_PatternExec::SliceData
// ------------------------------------------------------------------------------------------------





// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

HSI_SiteBool::HSI_SiteBool() :
    m_hwms(false), m_bool(false), m_bitmask()
{
    /* Intentionally left blank */
}

// ---------------------------------------------------------------------------

HSI_SiteBool::~HSI_SiteBool()
{
    /* Intentionally left blank */
}

// ---------------------------------------------------------------------------

HSI_SiteBool::HSI_SiteBool(const HSI_SiteBool&ot) :
    m_hwms(ot.m_hwms), m_bool(ot.m_bool), m_bitmask(ot.m_bitmask)
{
    /* Intentionally left blank */
}

// ---------------------------------------------------------------------------

HSI_SiteBool& HSI_SiteBool::operator=(const HSI_SiteBool& ot)
{
    m_hwms = ot.m_hwms;
    m_bool = ot.m_bool;
    m_bitmask = ot.m_bitmask;
    return (*this);
}

// ---------------------------------------------------------------------------

HSI_SiteBool& HSI_SiteBool::operator= (const bool& b)
{
    m_bool = b;
    if (m_hwms) {
        LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        if (b) {
            m_bitmask += hwc.getSites();
        }
        else {
            m_bitmask -= hwc.getSites();
        }
    }
    return (*this);
}

// ---------------------------------------------------------------------------

void HSI_SiteBool::SetHWMS(bool hwms)
{
    m_hwms = hwms;
}

// ---------------------------------------------------------------------------

bool HSI_SiteBool::GetHWMS() const
{
    return m_hwms;
}


// ---------------------------------------------------------------------------

bool HSI_SiteBool::IsEqual(const bool& b, int siteIndex) const
{
    if (siteIndex && m_hwms) 
        return (m_bitmask[siteIndex] == b) ;
    else
        return (m_bool == b);
}

// ---------------------------------------------------------------------------

bool HSI_SiteBool::AnyEqual(const bool& b) const
{
    if (m_hwms) {
        const LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        const LTXC::Cosmos::BitMask &hwc_sites = hwc.getSites();
        if (b) {
            return (m_bitmask.hasIntersect(hwc_sites));
        }
        return (m_bitmask.fullyContains(hwc_sites) ? false : true);
    }
    return (m_bool == b);
}

// ---------------------------------------------------------------------------

bool HSI_SiteBool::AllEqual(const bool& b) const
{
    if (m_hwms) {
        const LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        const LTXC::Cosmos::BitMask &hwc_sites = hwc.getSites();
        if (b) {
            return (m_bitmask.fullyContains(hwc_sites));
        }
        return (m_bitmask.empty() || m_bitmask.isExclusive(hwc_sites));
    }
    return (m_bool == b);
}

// ---------------------------------------------------------------------------

std::ostream &operator<<(std::ostream& ostr, const HSI_SiteBool& sb)
{
    ostr << "HSI_SiteBool (this=" << &sb << ") { m_hwms: " << sb.m_hwms << ", m_bool: " << sb.m_bool << ", m_bitmask: " << sb.m_bitmask << " }";
    return ostr;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
