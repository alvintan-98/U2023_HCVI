// ***************************************************************************** 
// XS_DSPSend.cpp
// ***************************************************************************** 


#include "msd/etic/EVm_RegSend.h"     // for EVm_RegSendEnable()
#include "pattern_load.h"             // for ev_PT_alloc_internal()
#include "rtts_stubs.h"               // for ev_PT_dealloc()

#include "dev/UTLDigitalSupport.h"    // for DSPSendStatus in XS_DSPSend.h
#include "dev/UTL_ModelSupport.h"
#include "XS_DSPSend.h"

using namespace std;

// number of DSP licenses acquired
int DSP_License = 0;

// Convert MSD_STATUS to XS_MSD_STATUS
// used for track/generate error message
enum XS_MSD_STATUS
{
    XS_MSD_OK = 0,               // MSD_OK
    XS_MSD_ERROR,                // MSD_ERROR
    XS_MSD_UNKNOWN_TIMESET,      // MSD_UNKNOWN_TIMESET
    XS_MSD_BAD_TIMESET,          // MSD_BAD_TIMESET
    XS_MSD_BAD_ARRAY_SIZE,       // MSD_BAD_ARRAY_SIZE
    XS_MSD_BAD_PARAM,            // MSD_BAD_PARAM
    XS_MSD_UNKNOWN_WAVEFORM,     // MSD_UNKNOWN_WAVEFORM
    XS_MSD_INVALID_LABEL,        // MSD_INVALID_LABEL
    XS_MSD_ALREADY_DEFINED,      // MSD_ALREADY_DEFINED
    XS_MSD_NOT_READY,            // MSD_NOT_READY
    XS_MSD_ALLOCATION_FAILED,    // MSD_ALLOCATION_FAILED
    XS_MSD_UNSUPPORTED_HW,       // MSD_UNSUPPORTED_HW
    XS_MSD_TIMEOUT,              // MSD_TIMEOUT
    XS_MSD_SITE_CONFLICT,        // MSD_SITE_CONFLICT
    XS_MSD_REDEFINE_OK,          // MSD_REDEFINE_OK. Not an actual error, but required to take care of memory leakage
    NUM_XS_MSD_ERRORS
};


// Convert MSD_STATUS to XS_MSD_STATUS
// adopted from Etic/VX driver's error message
static const char *MSD_ErrorMsg[] = {
    "No error",                  // MSD_OK
    "previous error(s)",         // MSD_ERROR
    "unknown timeset",           // MSD_UNKNOWN_TIMESET
    "bad timeset",               // MSD_BAD_TIMESET
    "bad array size",            // MSD_BAD_ARRAY_SIZE
    "bad parameters",            // MSD_BAD_PARAM
    "unknown waveform",          // MSD_UNKNOWN_WAVEFORM
    "invalid pattern label",     // MSD_INVALID_LABEL
    "reference name defined",    // MSD_ALREADY_DEFINED
    "set up not ready",          // MSD_NOT_READY
    "memory allocation failed",  // MSD_ALLOCATION_FAILED
    "hardware unsupported",      // MSD_UNSUPPORTED_HW
    "hardware timeout",          // MSD_TIMEOUT
    "site resource conflict",    // MSD_SITE_CONFLICT
    "redefine o.k.",             // MSD_REDEFINE_OK. Not an actual error, but required to take care of memory leakage
    "unknown MSD error"
}; // by index of XS_MSD_STATUS;

static XS_MSD_STATUS decodeMSD_Status(const MSD_STATUS &msdStatus)
{
    XS_MSD_STATUS retCode;

    switch (msdStatus)
    {
        case MSD_OK:                 retCode = XS_MSD_OK; break;
        case MSD_ERROR:              retCode = XS_MSD_ERROR; break;
        case MSD_UNKNOWN_TIMESET:    retCode = XS_MSD_UNKNOWN_TIMESET; break;
        case MSD_BAD_TIMESET:        retCode = XS_MSD_BAD_TIMESET; break;
        case MSD_BAD_ARRAY_SIZE:     retCode = XS_MSD_BAD_ARRAY_SIZE; break;
        case MSD_BAD_PARAM:          retCode = XS_MSD_BAD_PARAM; break;
        case MSD_UNKNOWN_WAVEFORM:   retCode = XS_MSD_UNKNOWN_WAVEFORM; break;
        case MSD_INVALID_LABEL:      retCode = XS_MSD_INVALID_LABEL; break;
        case MSD_ALREADY_DEFINED:    retCode = XS_MSD_ALREADY_DEFINED; break;
        case MSD_NOT_READY:          retCode = XS_MSD_NOT_READY; break;
        case MSD_ALLOCATION_FAILED:  retCode = XS_MSD_ALLOCATION_FAILED; break;
        case MSD_UNSUPPORTED_HW:     retCode = XS_MSD_UNSUPPORTED_HW; break;
        case MSD_TIMEOUT:            retCode = XS_MSD_TIMEOUT; break;
        case MSD_SITE_CONFLICT:      retCode = XS_MSD_REDEFINE_OK; break;
        case MSD_REDEFINE_OK:
        default:                     retCode = NUM_XS_MSD_ERRORS; break;
    }
    return retCode;
}

// Supports for DSP Send and Capture
// Error messages can be shared
enum DS_ERROR_TYPE
{
    DS_Error_Scope = 0,
    DS_Error_Context,
    DS_Error_Param,
    DS_Error_Unsupported,
    DS_Error_Improper_Setup,
    DS_Error_Map_Error,
    DS_Error_Etic_Error,
    DS_Error_MSD_Error,
    DS_Error_Data_Size,
    DS_Error_Mixed_Ref,
    DS_Error_Invalid,
    DC_Error_Invalid
};


// one to one error message with enum DS_ERROR_TYPE
static const char *DSP_ErrorFormat[] =
{
    "Attempt made to perform \"%s\" when no proper pattern setup object has set up.",         // DS_Error_Scope
    "Attempt made to perform \"%s\" when no %s pattern setup object is in scope.",            // DS_Error_Context
    "Attempt made to perform \"%s\" with invalid parameter \"%s\" setting.",                  // DS_Error_Param
    "Attempt made to perform \"%s\" which is not ready for this time.",                       // DS_Error_Unsupported
    "Attempt made to perform \"%s\" while no proper parameter(s) set correctly.",             // DS_Error_Improper_Setup
    "Attempt made to perform \"%s\" while Map return error.",                                 // DS_Error_Map_Error
    "Attempt made to perform \"%s\" while Etic return error status %d.",                      // DS_Error_Etic_Error
    "Failed to \"%s\" due to %s.",                                                            // DS_Error_MSD_Error
    "%s : Data size\'%d\' is more than it can be loaded into specified allowed\'%d\'",        // DS_rror_Data_Size
    "Attempt made to perform \"%s\" with mixed %s Send \"%s\" and %s Send \"%s\" setting.",   // DS_Error_Mixed_Ref
    "Illegal calls(valid are DefineParallelSend, DefineSerialSend, LoadSend,GetDSPNames,GetSendInfo, ClearSend, ClearAllSends, StartSend)",// DS_Error_Invalid
    "Illegal calls(valid are DefineParallelCapture, DefineSerialCapture, LoadCapture,GetCaptureNames,GetCaptureInfo, ClearCapture, ClearAllCaptures, StartCapture, WaitForCapture, ReadCapture, ReadCaptureWordCount)"  // DC_Error_Invalid
};

static void reportMSDError(const MSD_STATUS &msdStatus, const char *functName)
{
    char errMsg[400];
    sprintf(errMsg, DSP_ErrorFormat[DS_Error_MSD_Error], functName, MSD_ErrorMsg[decodeMSD_Status(msdStatus)]);
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
}

//==============================================================================
// DSP Send Supports 
//==============================================================================

enum DSP_FUNCTION_NAME_TYPE
{
    DSP_DS_PSEND_1 = 0,        // DIGITAL_PR_DS_PSEND
    DSP_DS_PSEND_2,            // DIGITAL_PR_DS_PSEND
    DSP_DS_PSEND_3,            // DIGITAL_PR_DS_PSEND
    DSP_DS_PSEND_4,            // DIGITAL_PR_DS_PSEND
    DSP_DS_SSEND_1,            // DIGITAL_PR_DS_SSEND
    DSP_DS_SSEND_2,            // DIGITAL_PR_DS_SSEND
    DSP_DS_SNAMES,             // DIGITAL_PR_DS_SNAMES
    DSP_DS_NAME,               // DIGITAL_PR_DS_NAME
    DSP_DS_SINFO,              // DIGITAL_PR_DS_SINFO
    DSP_DS_SDATA_1,            // DIGITAL_PR_DS_SDATA
    DSP_DS_SDATA_2,            // DIGITAL_PR_DS_SDATA
    DSP_DS_SDATA_3,            // DIGITAL_PR_DS_SDATA
    DSP_DS_START_1,            // DIGITAL_PR_DS_START
    DSP_DS_START_2,            // DIGITAL_PR_DS_START
    DSP_INVALID_FUNCTION
};

const char *DSP_FunctionName[] =
{
    "DefineParallelSend ",                       // index DSP_DS_PSEND_1 = 0,
    "DefineParallelSend using SendRef ",         // index DSP_DS_PSEND_2
    "ClearSend ",                                // index DSP_DS_PSEND_3
    "ClearAllSends ",                            // index DSP_DS_PSEND_4
    "DefineSerialSend ",                         // index DSP_DS_SSEND_1
    "DefineSerialSend using SendRef ",           // index DSP_DS_SSEND_2
    "GetSendName ",                              // index DSP_DS_SNAMES
    "GetSendInfo ",                              // index DSP_DS_NAME
    "GetSendInfo ",                              // index DSP_DS_SINFO
    "LoadSend ",                                 // index DSP_DS_SDATA_1,
    "LoadSend using Offset ",                    // index DSP_DS_SDATA_2,
    "LoadSend using Offset and Ratio ",          // index DSP_DS_SDATA_3,
    "StartSend ",                                // index DSP_DS_START_1,
    "StartSend using Offset, SwitchMode ",       // index DSP_DS_START_2,
    "Unsupported Function"                       //  DSP_INVALID_FUNCTION
};

/*
static int getNumLoadedSites()
{
    int nLoadedSites = 0;
    for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter)
    {
        nLoadedSites++;
    }
    return nLoadedSites;
}
*/

// ***************************************************************************************
//     XS_DSPSendMgr class
// ***************************************************************************************

XS_DSPSendMgr * XS_DSPSendMgr::getInstance()
{
    static std::map<int, XS_DSPSendMgr*>* instanceList = new std::map<int, XS_DSPSendMgr*>;

    XS_DSPSendMgr*& instance = (*instanceList)[UTLTestProgSupport::GetActiveNamespaceID()];

    if (instance == NULL)
    {
        instance = new XS_DSPSendMgr();
    }

    return instance;
}

XS_DSPSendMgr::XS_DSPSendMgr()
{
}

XS_DSPSendMgr::~XS_DSPSendMgr()
{
    clearDSPSendMap(UTL_VOID);
}


bool XS_DSPSendMgr::debugDump(FILE *fp) const
                              {
    fprintf(fp, "Start of XS_DSPSendMgr::debugDump ()\n");

    for (XS_DSPSendMap::const_iterator itr = _dspSends.begin(); itr != _dspSends.end(); ++itr)
    {
        (itr->second)->debugDump(fp);
    }

    fprintf(fp, "End of XS_DSPSendMgr::debugDump ()\n");

    return true;
}


XS_DSPSend * XS_DSPSendMgr::findDSPSend(const StringS & name)
{
    XS_DSPSend *dspSend = NULL;

    XS_DSPSendMap::iterator itr = _dspSends.find(name);

    if (itr != _dspSends.end())
    {
        dspSend = itr->second;
    }
    return dspSend;
}

XS_DSPSend * XS_DSPSendMgr::addDSPSend(const DigitalSendTypeS &type,
                                       const PinML &pins,
                                       const StringS& name,
                                       const StringS &sendRef,
                                       const StringS &groupName,
                                       const UnsignedS &wordCount,
                                       const UnsignedS &wordSize,
                                       const WordOrientationS &orient)
{
    XS_DSPSend *dspSend = findDSPSend(name);

    if (dspSend != NULL)
    {  //logic of generic driver prevents this to happen.
        bool deleteDSPSegment = false;
        clearDSPSendMap(name, deleteDSPSegment);
        dspSend = NULL;
    }

    PinML refPins;
    bool isRefPinsInvalid = false;
    UTL_MuxModeType muxModeType = UTL_noMux;
    UTL_ReferenceType refType = UTL_ReferenceType(UTLPatternSupport::ValidatePinReferenceInfo(sendRef, refPins, isRefPinsInvalid, muxModeType));

    StringS segmentName = ((groupName == UTL_VOID) ? name : groupName);
    XS_DSPSendDoubleLoad doubleLoad = XS_DSPSendDoubleLoad_None;

    if ((refType == UTL_PAT_REF_DSPSend))
    {

        doubleLoad = XS_DSPSend::evaluateNeedForDoubleLoad(pins, type, wordCount, wordSize, muxModeType);
        int numVectors = XS_DSPSend::getNumVectors(type, wordCount, wordSize, muxModeType);
        if (doubleLoad) numVectors *= 2;
        StringS longestSendName;
        // this can be smaller then the mem allocated for the segment if the largest send in the segmant has been deleted since mem alloc
        int segmentLength = getSegmentLength(segmentName, longestSendName);

        // If memory has already been allocated for the segment and it is smaller than what's needed to load this send, issue error.
        //
        // Henk: We know that this can happens because double load is needed(SPR137001), which is not an user error.
        // But the chance is small and user can reorder the API calls to work around it.
        XS_DSPSegment * dspSegment = findSegment(segmentName);

        if ((dspSegment != NULL) &&  // memory has already been allocated
        (numVectors > dspSegment->GetLength()))
        {  // allocated mem is too small
            UTL_ErrorValueList errorList;
            errorList.push_back(UTL_ErrorValueInfo("Send Name", name));
            errorList.push_back(UTL_ErrorValueInfo("Group Name", segmentName));
            errorList.push_back(UTL_ErrorValueInfo("WordCount", wordCount));
            errorList.push_back(UTL_ErrorValueInfo("WordSize", wordSize));
            if (dspSegment->GetLength() <= segmentLength)
            {
                errorList.push_back(UTL_ErrorValueInfo("ConflictSend Name", longestSendName));

                XS_DSPSend *conflictSend = findDSPSend(longestSendName);
                if (conflictSend != NULL)
                {
                    UnsignedS wc = conflictSend->getMaxWordCount();
                    UnsignedS ws = conflictSend->getWordSize();
                    errorList.push_back(UTL_ErrorValueInfo("ConflictSend WordCount", wc));
                    errorList.push_back(UTL_ErrorValueInfo("ConflictSend WordSize", ws));
                }
            }
            else
            {  // the DSP send whose length has been used to allocate DPM memory memory for the segment has been deleted since
                errorList.push_back(UTL_ErrorValueInfo("Memory Size Needed", IntS(numVectors)));
                errorList.push_back(UTL_ErrorValueInfo("Memory Size Allocated", IntS(dspSegment->GetLength())));
            }
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unable to define waveform. When defining multiple waveforms belonging to a common group, the largest waveform must be defined first.",
                            NO_SITES,
                            errorList,
                            __FILE__,
                            __LINE__);
            return dspSend;
        }
    }

    int numPins = pins.GetNumPins();
    const utl_IPinML ipins = UTL_GetInternalPinML(pins);
    int pgid = -1;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        for (int pinIdx = 0; pinIdx < numPins; pinIdx++) {
            utl_PinSRec pinRec = ipins.GetPinRec(*siteItr, pinIdx);
            if (pinRec.Valid()) {
                pgid = pinRec.GetPgid();
                break;
            }
        }
        if (pgid > 0) break;
    }
    UTLPatternNamespaceSupport ns(UTLTestProgSupport::GetActiveNamespaceID());
    int slice = ns.GetSlice(pgid);

    dspSend = new XS_DSPSend(type, pins, name, sendRef, groupName, wordCount, wordSize, orient, refType, segmentName, muxModeType, doubleLoad, slice);

    if (dspSend != NULL)
    {
        _dspSends[name] = dspSend;
        if (dspSend->getRefType() == UTL_PAT_REF_DSPSend)
        {
            _dspSegmentSendLookup.insert(pair<StringS, XS_DSPSend*>(segmentName, dspSend));
        }
    }

    return dspSend;
}

XS_DSPSegment * XS_DSPSendMgr::findSegment(const StringS & segmentName)
{
    XS_DSPSegment *dspSegment = NULL;

    XS_DSPSegmentMap::iterator itr = _dspSegments.find(segmentName);

    if (itr != _dspSegments.end())
    {
        dspSegment = itr->second;
    }
    return dspSegment;
}

XS_DSPSegment * XS_DSPSendMgr::addSegment(const StringS& segmentName, const int pid, const int length, const int dpmAddr, const int dpmLength)
{
    XS_DSPSegment *dspSegment = NULL;
    XS_DSPSegmentMap::iterator itr = _dspSegments.find(segmentName);

    if (itr == _dspSegments.end())
    {
        dspSegment = new XS_DSPSegment(segmentName, pid, length, dpmAddr, dpmLength);
    }
    else
    {
        dspSegment = itr->second;
    }

    if (dspSegment != NULL)
    {
        _dspSegments[segmentName] = dspSegment;
    }

    return dspSegment;
}

// returns -1 if segment doesn't exist
int XS_DSPSendMgr::getSegmentLength(const StringS &segmentName, StringS &longestSendName)
{
    int maxLength = -1;

    XS_DSPLookupMMap::iterator iterLookup;
    pair<XS_DSPLookupMMap::iterator, XS_DSPLookupMMap::iterator> ret = _dspSegmentSendLookup.equal_range(segmentName);
    for (iterLookup = ret.first; iterLookup != ret.second; ++iterLookup)
    {
        XS_DSPSend *dspSend = iterLookup->second;
        int curLength = XS_DSPSend::getNumVectors(dspSend->getType(), dspSend->getMaxWordCount(), dspSend->getWordSize(), dspSend->getMuxMode())
                        * ((dspSend->getDoubleLoad() != XS_DSPSendDoubleLoad_None) ? 2 : 1);

        if (curLength > maxLength)
        {
            maxLength = curLength;
            longestSendName = dspSend->getName();
        }
    }

    return maxLength;
}

void XS_DSPSendMgr::clearDSPSendMap(const StringS& name, const bool deleteDSPSegment)
{
    //std::cout << "---------------------Begin Send Map Dump-----------------" << endl;
    //debugDump(stdout);
    //std::cout << "---------------------  End Send Map Dump-----------------" << endl;

    if ((name == UTL_VOID) || !(name.Valid()) || (name.Length() == 0))
    {
        // delete all Sends
        for (XS_DSPSendMap::iterator iterSend = _dspSends.begin(); iterSend != _dspSends.end(); ++iterSend)
        {
            delete iterSend->second;
        }
        // delete all Segments and release DPM memory
        for (XS_DSPSegmentMap::iterator iterSegment = _dspSegments.begin(); iterSegment != _dspSegments.end(); ++iterSegment)
        {
            ev_PT_dealloc(iterSegment->second->GetPid());
            delete iterSegment->second;
        }
        // clear maps
        _dspSends.clear();
        _dspSegments.clear();
        _dspSegmentSendLookup.clear();
    }
    else
    {
        XS_DSPSendMap::iterator iterSend = _dspSends.find(name);
        if (iterSend != _dspSends.end())
        {
            if ((iterSend->second)->getRefType() == UTL_PAT_REF_DSPSend)
            {
                // delete entry from Segment-->Send lookup
                StringS segmentName = (iterSend->second)->getSegmentName();
                XS_DSPLookupMMap::iterator iterLookup;
                pair<XS_DSPLookupMMap::iterator, XS_DSPLookupMMap::iterator> ret = _dspSegmentSendLookup.equal_range(segmentName);
                for (iterLookup = ret.first; iterLookup != ret.second; ++iterLookup)
                {
                    if (iterLookup->second == iterSend->second)
                    {
                        _dspSegmentSendLookup.erase(iterLookup);
                        break;
                    }
                }

                // if this is the last Send with this Segment name, delete Segment and release DPM
                if (_dspSegmentSendLookup.count(segmentName) == 0)
                {
                    if (deleteDSPSegment == true)
                    {
                        XS_DSPSegmentMap::iterator iterSegment = _dspSegments.find(segmentName);
                        if (iterSegment != _dspSegments.end())
                        {
                            ev_PT_dealloc(iterSegment->second->GetPid());
                            delete iterSegment->second;
                            _dspSegments.erase(iterSegment);
                        }
                    }
                }
            }
            // delete Send
            delete iterSend->second;
            _dspSends.erase(iterSend);
        }
    }
}

void XS_DSPSendMgr::startDSPSend(const StringS1D &names, const UnsignedS1D &offset,
                                 const UnsignedS1D &length,
                                 const DigitalSendSwitchModeS& SwitchMode)
{
    IntS1D dspSegments(names.GetSize());
    int dspSendCount = 0;

    for (int idx = 0; idx < names.GetSize(); idx++)
    {
        XS_DSPSend *dspSend = findDSPSend(names[idx]);

        if (dspSend->getRefType() == UTL_PAT_REF_DSPSend)
        {
            XS_DSPSegment * dspSegment = findSegment(dspSend->getSegmentName());
            if (dspSegment != NULL)
            {
                dspSegments[dspSendCount++] = dspSegment->GetPid();
            }
        }
        else if (dspSend->getRefType() == UTL_PAT_REF_RegSend)
        {
            UnsignedS off, len;
            if (offset == UTL_VOID)
            {
                off = 0;
            }
            else
            {
                off = offset[idx];
            }

            if (length == UTL_VOID)
            {
                len = dspSend->getMaxWordCount();
            }
            else
            {
                len = length[idx];
            }

            enum DIGITAL_SEND_SWITCH_MODE switchMode = SwitchMode;
            unsigned short trigger = FXWAVE_CPU_START;

            switch (switchMode)
            {
                case DIGITAL_SEND_SWITCH_START:     // Start a send upon a START (default)
                    trigger = FXWAVE_CPU_START;
                break;
                case DIGITAL_SEND_SWITCH_NEXT:  // Start a send with the very next NEXT
                    trigger = FXWAVE_CPU_START_IMMED;
                break;
                case DIGITAL_SEND_SWITCH_LAST:  // Start a send after the end of the current
                    trigger = FXWAVE_CPU_START_END;
                break;
                default:
                    break;
            }

            MSD_STATUS msdStatus = EVm_RegSendEnable(dspSend->getName(),
                                                     off,
                                                     len,
                                                     trigger);
            if (msdStatus != MSD_OK)
            {
                reportMSDError(msdStatus, DSP_FunctionName[DSP_DS_START_1]);
                return;
            }
        }
    }   // for

    // enable all UTL_PAT_REF_DSPSend together
    if (dspSendCount > 0)
    {
        dspSegments.Resize(dspSendCount, SV_CONTENT_KEEP);

        std::vector<int> *pSegmentSel = &GetDspSendSelSegments();
        pSegmentSel->resize(dspSendCount);

        for ( int idx = 0; idx < dspSendCount; ++idx)
        {
        	pSegmentSel->at(idx) = dspSegments[idx];
        }
    }
}


// ***************************************************************************************
//     XS_DSPSend class
// ***************************************************************************************

XS_DSPSend::XS_DSPSend(const DigitalSendTypeS &type, const PinML &pins, const StringS &name, const StringS &sendRef,
                       const StringS &groupName,
                       const UnsignedS &wordCount, const UnsignedS &wordSize,
                       const WordOrientationS &orient,
                       const UTL_ReferenceType &refType, const StringS &segmentName,
                       const UTL_MuxModeType &muxModeType,
                       XS_DSPSendDoubleLoad doubleLoad,
                       const int slice) :

        _type(type),
        _pins(pins),
        _name(name),
        _sendRef(sendRef),
        _groupName(groupName),
        _maxWordCount(wordCount),
        _wordSize(wordSize),
        _orientation(orient),
        _refType(refType),
        _segmentName(segmentName),
        _muxModeType(muxModeType),
        _doubleLoad(doubleLoad),
        _digitalSliceId(slice)
{
    if (_refType == UTL_PAT_REF_RegSend)
    {
        EV_Pgid pgid = UTL_GetPgidFromPinML(_pins);

        if (_type == DIGITAL_SEND_PARALLEL || (_type == DIGITAL_SEND_SERIAL) && wordSize == 1)  // serial send word size 1 doesn't work, use parallel
        {
            MSD_STATUS msdStatus = EVm_RegSendDefineParallel(pgid, (const char *) _name, _maxWordCount);
            if (msdStatus != MSD_OK)
            {
                reportMSDError(msdStatus, DSP_FunctionName[DSP_DS_PSEND_1]);
                return;
            }
        }
        else
        {
            MSD_STATUS msdStatus = EVm_RegSendDefineSerial(pgid,
                                                           (const char *) _name,
                                                           _maxWordCount,
                                                           _wordSize,
                                                           _orientation == WORD_MSB_FIRST);
            if (msdStatus != MSD_OK)
            {
                reportMSDError(msdStatus, DSP_FunctionName[DSP_DS_SSEND_1]);
                return;
            }
        }
    }
    else // _refType == UTL_PAT_REF_DSPSend
    {
        // Just check DSP license
        if (DSP_License < 1)
        {
            if(!UTLRuntimeSupport::TestAndCheckoutLicense("DSP"))
            {
                std::ostringstream err;
                err << "DSP Send waveform \"" << _name << "\" failed the DSP license validation.";
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, err.str().c_str());

                if (_type == DIGITAL_SEND_PARALLEL || (_type == DIGITAL_SEND_SERIAL) && wordSize == 1)
                    reportMSDError(MSD_LICENSE_FAILED, DSP_FunctionName[DSP_DS_PSEND_1]);
                else
                    reportMSDError(MSD_LICENSE_FAILED, DSP_FunctionName[DSP_DS_SSEND_1]);
                return;
            }
            else 
            {
                DSP_License = 1;
            }
        }
    }
}

XS_DSPSend::~XS_DSPSend()
{
    if (_refType == UTL_PAT_REF_RegSend)
    {
        if (_sendRef == NULL || strlen(_sendRef) == 0) return;

        MSD_STATUS msdStatus = EVm_RegSendClear((const char *) _name);

        if (msdStatus != MSD_OK)
        {
            reportMSDError(msdStatus, DSP_FunctionName[DSP_DS_PSEND_3]);
            return;
        }
    }
}


bool XS_DSPSend::debugDump(FILE *fp) const
                           {
    fprintf(fp, "Start of XS_DSPSend::debugDump ()\n");
    fprintf(fp, "       This = %p\n", this);	// 32_to_64_porting
    fprintf(fp, "       Type = %s\n", (_type == DIGITAL_SEND_SERIAL) ? "DIGITAL_SEND_SERIAL" : "DIGITAL_SEND_PARALLEL");
    fprintf(fp, "       Name = %s\n", (const char *) _name);
    fprintf(fp, "       SendRef = %s\n", (const char *) _sendRef);
    fprintf(fp, "       SendRef = %s\n", (_groupName == UTL_VOID ? "" : (const char *) _groupName));
    fprintf(fp, "       WordCount = %d\n", _maxWordCount);
    fprintf(fp, "       WordSize = %d\n", _wordSize);
    fprintf(fp, "       Orientation = %s\n", (_orientation == WORD_MSB_FIRST) ? "WORD_MSB_FIRST" : "WORD_LSB_FIRST");
    fprintf(fp, "End of XS_DSPSend::debugDump ()\n");

    return true;
}

int XS_DSPSend::getDataSize(const int wordCount, const int wordSize)
{
    return (wordCount * ((wordSize + DSP_WORD_SIZE - 1) / DSP_WORD_SIZE));
}

int XS_DSPSend::getNumVectors(const DigitalSendTypeS type, const int wordCount, const int wordSize, const UTL_MuxModeType &muxModeType)
{
    int muxMode = 1;
    if (muxModeType == UTL_DualMux)
    {
        muxMode = 2;
    }
    else if (muxModeType == UTL_QuadMux)
    {
        muxMode = 4;
    }
    // for serial send, wordSize is always multiples of muxMode.
    return ((type == DIGITAL_SEND_PARALLEL) ? (wordCount + muxMode - 1) / muxMode : wordCount * wordSize / muxMode);
}

int XS_DSPSend::getNumDataPass(const int wordSize)
{
    return ((wordSize + DSP_WORD_SIZE - 1) / DSP_WORD_SIZE);
}

bool XS_DSPSend::checkLoadDataForSharedPins(const UnsignedM1D &data)
{
    bool hasSharedPins(false);
    std::map<int, LTXC::Cosmos::BitMask> mapRsrcToSites; // map<ResourceId, sites> > sites that share same resource
    std::map<int, LTXC::Cosmos::BitMask>::iterator iterMap; 

    int numPins = _pins.GetNumPins();
    const utl_IPinML ipins = UTL_GetInternalPinML(_pins);

    SiteIter siteItr = (_refType == UTL_PAT_REF_DSPSend) ? LoadedSites.Begin() : ActiveSites.Begin();
    for (; !siteItr.End(); ++siteItr) {
        for (int pinIdx = 0; pinIdx < numPins; pinIdx++) {
            utl_PinSRec pinRec = ipins.GetPinRec(*siteItr, pinIdx);
            int rscId = pinRec.GetResource(); 
            iterMap = mapRsrcToSites.find(rscId);
            if (iterMap != mapRsrcToSites.end()) {
                (iterMap->second) += siteItr.GetValue();
                hasSharedPins = true;
            }
            else {
                LTXC::Cosmos::BitMask siteMask;
                siteMask += siteItr.GetValue();
                mapRsrcToSites.insert(std::pair<int, LTXC::Cosmos::BitMask>(rscId, siteMask));
            }
        }
    }

    if (! hasSharedPins) {
        return true;
    }
  
    if (_type == DIGITAL_SEND_SERIAL) { 

        // Generic layer guarantees there is only one pin in SERIAL send
        if (numPins > 1) {
            UTL_ReportError(UTL_ERR_INTERNAL, "XS_DSPSend::checkLoadDataForSharedPins() - More than one pin in Serial Send", NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }

        LTXC::Cosmos::BitMask checkedSites;
        SiteIter siteItr = (_refType == UTL_PAT_REF_DSPSend) ? LoadedSites.Begin() : ActiveSites.Begin();
        for (; !siteItr.End(); ++siteItr) {
            if (checkedSites[siteItr.GetValue()]) {
                continue;
            }

            utl_PinSRec pinRec = ipins.GetPinRec(*siteItr, 0);
            int rscId = pinRec.GetResource(); 
            iterMap = mapRsrcToSites.find(rscId);

            if (iterMap != mapRsrcToSites.end() && iterMap->second.isMulti()) {
                LTXC::Cosmos::BitMask::iterator bitMaskIter = iterMap->second.begin(); 
                unsigned int firstSite = ( *bitMaskIter );
                UnsignedS1D firstSiteData = data[ (UTL::SITE) firstSite ];
                ++bitMaskIter;
                for (; bitMaskIter != iterMap->second.end(); ++bitMaskIter)
                {
                    UnsignedS1D siteData = data[(UTL::SITE) *bitMaskIter];
                    if ( (siteData.Equal(firstSiteData)).AnyEqual(false) ) {
                        stringstream ss;
                        ss << "The pin \"" << (_pins) << "\" shares the same resource for Site " << firstSite << " and Site " 
                           << (*bitMaskIter) << ", however, the supplied data for waveform \"" << (_name) 
                           << "\" is not the same for these sites.";
                        UTL_ReportExtValidationWarning(ss.str().c_str());
                        return false;
                    }
                    checkedSites += (*bitMaskIter);                                       
                }
            }
            checkedSites += (siteItr.GetValue());
        } // siteItr
    }
    else if (_type == DIGITAL_SEND_PARALLEL) {
        int Mask[XS_DSPSend::MAX_PINS_PER_WORD];
        int DataOffset[XS_DSPSend::MAX_PINS_PER_WORD];

        // data for 35 bit send is expected to be packed in this format by user regardless of the orientation (MSB/LSB)
        //          data[0] = Bit31-Bit0            
        //          data[1] = Bit34-Bit32  

        // The Mask array defines the mask value for each bit in a data word to retrieve that bit.  
        // DataOffset array defines the offset into data for that bit
        int numDataPass = XS_DSPSend::getNumDataPass(_wordSize);
        for (int pass = 1; pass <= numDataPass; ++pass) 
        {
            int start = DSP_WORD_SIZE * (pass - 1);
            int end = (start + DSP_WORD_SIZE) > _wordSize ? (_wordSize - 1) : (start + DSP_WORD_SIZE - 1);  
            for (int bit = start; bit <= end; ++bit) 
            {            
                DataOffset[bit] = pass - 1;
                Mask[bit] = (1 << (bit % DSP_WORD_SIZE));    
            }
        }

        if (numDataPass > 1) {
            int bit=0;
            for (int pinIdx = numPins-1; pinIdx>=0; --pinIdx, ++bit) {

                LTXC::Cosmos::BitMask checkedSites;

                SiteIter siteItr = (_refType == UTL_PAT_REF_DSPSend) ? LoadedSites.Begin() : ActiveSites.Begin();
                for (; !siteItr.End(); ++siteItr) {
                    if (checkedSites[siteItr.GetValue()]) {
                        continue;
                    }

                    utl_PinSRec pinRec = ipins.GetPinRec(*siteItr, pinIdx);
                    int rscId = pinRec.GetResource(); 
                    iterMap = mapRsrcToSites.find(rscId);

                    if (iterMap != mapRsrcToSites.end() && iterMap->second.isMulti()) {
                        LTXC::Cosmos::BitMask::iterator bitMaskIter = iterMap->second.begin(); 
                        unsigned int firstSite = ( *bitMaskIter );
                        ++bitMaskIter;
                        for (; bitMaskIter != iterMap->second.end(); ++bitMaskIter)
                        {
                            for (int wordCount = 0; wordCount < _maxWordCount; ++wordCount)
                            {

                                unsigned int firstSiteData = data[(UTL::SITE) firstSite][(wordCount * numDataPass) + DataOffset[bit]] & Mask[bit];
                                unsigned int siteData = data[(UTL::SITE) *bitMaskIter][(wordCount * numDataPass) + DataOffset[bit]] & Mask[bit];

                                if ( firstSiteData != siteData ) {
                                    stringstream ss;
                                    ss << "The pin \"" << (_pins) << "\" shares the same resource for Site " << firstSite << " and Site " 
                                       << (*bitMaskIter) << ", however, the supplied data for waveform \"" << (_name) 
                                       << "\" is not the same for these sites.";
                                    UTL_ReportExtValidationWarning(ss.str().c_str());
                                    return false;
                                }
                            }
                            checkedSites += (*bitMaskIter);                                       
                        }
                    }
                    checkedSites += (siteItr.GetValue());
                } // siteItr
            } // pinIdx
        } // numDataPass 
        else {
            int bit=0;
            for (int pinIdx = numPins-1; pinIdx>=0; --pinIdx, ++bit) {

                std::map<int, LTXC::Cosmos::BitMask>::iterator iterMap; 
                LTXC::Cosmos::BitMask checkedSites;

                SiteIter siteItr = (_refType == UTL_PAT_REF_DSPSend) ? LoadedSites.Begin() : ActiveSites.Begin();
                for (; !siteItr.End(); ++siteItr) {
                    if (checkedSites[siteItr.GetValue()]) {
                        continue;
                    }

                    utl_PinSRec pinRec = ipins.GetPinRec(*siteItr, pinIdx);
                    int rscId = pinRec.GetResource(); 
                    iterMap = mapRsrcToSites.find(rscId);

                    if (iterMap != mapRsrcToSites.end() && iterMap->second.isMulti()) {
                        LTXC::Cosmos::BitMask::iterator bitMaskIter = iterMap->second.begin(); 
                        unsigned int firstSite = ( *bitMaskIter );
                        UnsignedS1D firstSiteData = data[ (UTL::SITE) firstSite ];
                        ++bitMaskIter;
                        for (; bitMaskIter != iterMap->second.end(); ++bitMaskIter)
                        {
                            UnsignedS1D siteData = data[(UTL::SITE) *bitMaskIter];
                            if ( (siteData.Equal(firstSiteData)).AnyEqual(false) ) {
                                stringstream ss;
                                ss << "The pin \"" << (_pins) << "\" shares the same resource for Site " << firstSite << " and Site " 
                                   << (*bitMaskIter) << ", however, the supplied data for waveform \"" << (_name) 
                                   << "\" is not the same for these sites.";
                                UTL_ReportExtValidationWarning(ss.str().c_str());
                                return false;
                            }
                            checkedSites += (*bitMaskIter);                                       
                        }
                    }
                    checkedSites += (siteItr.GetValue());
                } // siteItr
            } // pinIdx
        } // numDataPass
    } // type
    return true;
}

void XS_DSPSend::loadRegSend(const UnsignedM1D &data, const UnsignedS &offset, const UnsignedS &word_count)
{
    unsigned int num_array_elements_per_word = (_wordSize + 31) / 32;

    ev_multi_int32 *dataArray = new ev_multi_int32[_maxWordCount * num_array_elements_per_word];

    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
    {
        // Kui: Is there any more efficient way to copy the data?
        if (_type == DIGITAL_SEND_SERIAL && _orientation == WORD_MSB_FIRST)
        {
            for (unsigned int idx = 0; idx < ((unsigned int) word_count * num_array_elements_per_word); idx += num_array_elements_per_word)
            {
                for (unsigned int idx_2 = 0; idx_2 < num_array_elements_per_word; idx_2++)
                {
                    dataArray[idx + idx_2][*siteIter] = data[*siteIter][idx + num_array_elements_per_word - 1 - idx_2];
                }
            }
        }
        else
        {
            for (unsigned int idx = 0; idx < ((unsigned int) word_count * num_array_elements_per_word); idx++)
                dataArray[idx][*siteIter] = data[*siteIter][idx];
        }
    }

    MSD_STATUS msdStatus = EVm_RegSendLoad((const char *) _name,
                                           offset,
                                           word_count,
                                           dataArray,
                                           true);  // for Unison, use longword interface
    if (msdStatus != MSD_OK)
    {
        reportMSDError(msdStatus, DSP_FunctionName[DSP_DS_SDATA_2]);
        delete[] dataArray;
        return;
    }

    delete[] dataArray;
}

// UTL_PAT_REF_DSPSend has no support for offset and wordCount
void XS_DSPSend::loadDSPSend(const UnsignedM1D &data, const UnsignedS &ratio)
{
    XS_DSPSendMgr *sendMgr = XS_DSPSendMgr::getInstance();
    if (sendMgr == NULL)
    {
        UTL_ReportError(UTL_ERR_INTERNAL, "Cannot get instance of XS_DSPSendMgr()", NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }

    _data.Resize(data.GetSize(), SV_CONTENT_LOSE);
    _data = data;
    // fill in dummy values if data provided is less
    int dataSize = XS_DSPSend::getDataSize(_maxWordCount, _wordSize);
    if (data.GetSize() < dataSize)
    {
        _data.Resize(dataSize, 0, SV_CONTENT_KEEP);
    }

    _ratio = ratio;

    int pid;
    int segmentLength = 0;
    int dpmAddr = -1;
    int dpmLength = 0;

    StringS longestSendName;
    XS_DSPSegment * dspSegment = sendMgr->findSegment(_segmentName);
    
    if (dspSegment != NULL)
    {
        pid = dspSegment->GetPid();
    }
    else
    {
        segmentLength = sendMgr->getSegmentLength(_segmentName, longestSendName);
        pid = -1 * segmentLength;
    }

    setupDPM(pid, dpmAddr, dpmLength);

    {
        // enforce LoadedSites for the duration of this scope
        SitesContext site_cxt(LOADED_SITES_TYPE);
        loadDPMData(dpmAddr, dpmLength);
    }

    if (dspSegment == NULL)
    {
        sendMgr->addSegment(_segmentName, pid, segmentLength, dpmAddr, dpmLength);
    }
}

// Acording to http://pdeng.ltxc.com/projects/PATFX_2/patgenfx2_spec_technical/PatGenFX2_Issues.doc
// The software will allocated 2X memory and double load the DSP-pattern vectors when the hardware pattern length is calculated as:
// >= 2017 and <= 2544 when the waveform utilizes any FX2-16ch or FXHS pins
// >= 1033 and <= 1284 when the waveform utilizes any FX2-32ch pins

XS_DSPSendDoubleLoad XS_DSPSend::evaluateNeedForDoubleLoad(const PinML &pins, const DigitalSendTypeS type, const int wordCount, const int wordSize, const UTL_MuxModeType &muxModeType)
{
    // Get the hardware pattern length
    int numVectors = XS_DSPSend::getNumVectors(type, wordCount, wordSize, muxModeType);

    // Find out if there is any FXHS, FX2_16ch or FX2_32ch pins
    bool hasFXHSPins = false;
    bool hasFX2_16ChPins = false;
    bool hasFX2_32ChPins = false;

    unsigned short numPins = pins.GetNumPins();
    const utl_IPinML utl_Pins = UTL_GetInternalPinML(pins);
    int muxMode = 1;
    if (muxModeType == UTL_DualMux)
    {
        muxMode = 2;
    }
    else if (muxModeType == UTL_QuadMux)
    {
        muxMode = 4;
    }

    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
    {
        for (int pinIndex = numPins - 1; pinIndex >= 0; pinIndex--)
        {
            const utl_PinSRec pinSrec = utl_Pins.GetPinRec(*siteIter, pinIndex);
//            int t_pin = pinSrec.GetResource ();
            int t_pin = pinSrec.GetInstance();

            int MuxPins[muxMode];
            getMuxPins(MuxPins, t_pin, muxModeType);

            for (int ii = 0; ii < muxMode; ++ii)
            {
                evTestChAttr *pconf = ev_conf.GetTesterChannelAttr(MuxPins[ii]);

                if (pconf != NULL)
                {  // FX2 (PECHD) and FXHS (PECHS)
                    if (pconf->IsAttrFlagSet(evAttr_PECHS) == true)
                    {
                        hasFXHSPins = true;
                    }
                    else if (pconf->IsAttrFlagSet(evAttr_PECHD) == true)
                    {
                        if (pconf->IsAttrFlagSet(evAttr_MD32CH))
                        {
                            hasFX2_32ChPins = true;
                        }
                        else
                        {
                            hasFX2_16ChPins = true;
                        }
                    }
                }
            }
        }
    }
    // determine if double load is needed
    if ((hasFX2_16ChPins || hasFXHSPins) && (numVectors >= 2017) && (numVectors <= 2544))
    {
        return XS_DSPSendDoubleLoad_16Ch;
    }
    if ((hasFX2_32ChPins && (numVectors >= 1033) && (numVectors <= 1284)))
    {
        return XS_DSPSendDoubleLoad_32Ch;
    }
    return XS_DSPSendDoubleLoad_None;
}

// Given a mux mode pin, fill in the pins array with up to 4 associated mux pins
void XS_DSPSend::getMuxPins(int * retarray, int pin, const UTL_MuxModeType &muxModeType)
{
    retarray[0] = -1;
    if (muxModeType == UTL_noMux)
    {
        retarray[0] = pin;
    }
    else if (muxModeType == UTL_DualMux)
    {
        retarray[0] = pin;
        retarray[1] = pin + 1;
    }
    else if (muxModeType == UTL_QuadMux)
    {
        retarray[0] = pin - 2;
        retarray[1] = pin - 1;
        retarray[2] = pin;
        retarray[3] = pin + 1;
    }
    else
    {
        UTL_ReportError(UTL_ERR_INTERNAL, "XS_DSPSend::getMuxPins() - Invalid Mux Mode", NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
}

// for UTL_PAT_REF_DSPSend only
void XS_DSPSend::setupDPM(int &pid, int &dpmAddr, int &dpmLength)
{
    if (pid < 0)
    {
        int NumVecs = (pid * -1) + 4;           // extra four for rate ratio

        // Must allocate on a modulo 8 boundary for DSP Send on VX6 and FX1
        pid = ev_PT_alloc_internal(getDigitalSliceId(), EVr_DPM,
                                   (NumVecs + 3) & 0x7FFFFFFC,
                                   FALSE, 8, EVr_LOAD_NONE, XS_ExecuteNormal);

        int loc = PatternManagement::GetPidAddr(pid);
        int size = PatternManagement::GetPidSize(pid);
        TR_DEBUG3(ZIPPER, BIT_1, 0, "XS_DSPSend::Execute () - NumVecs %d, pid = %d, size %d",
                  NumVecs, pid, size);

        // only on hw because sw all-pin is slow - initialize DPM Memory slot to all zeroes
        if (RunTime.ConnectedToTester() || (TR_DEBUG_PROD (FLOW_SUPPORT, BIT_31, FALSE)))
        {
            evReg.Write(CBALL, 0, 3);          // all-pin write on
            for (int ii = 0; ii < size; ii += 4)
            {
                evReg.Write(FADPST, 0, loc + ii);
                evReg.Write(FADPM, 0, 0);
            }
            evReg.Write(CBALL, 0, 2);          // all-pin write off
        }
    }
    dpmAddr = PatternManagement::GetPidAddr(pid);

//    cout << "dpm select addr = " << dpmAddr << endl;
    dpmLength = PatternManagement::GetPidSize(pid) - 4;        // remove ratio vectors
}

// for UTL_PAT_REF_DSPSend only
void XS_DSPSend::loadDPMData(const int dpmAddr, const int dpmLength)
{
    //int numLoadedSites;
    int site;
    //UTL_SiteInfo::GetLoadedSites(numLoadedSites);   // works in UOP, not available in UTLX
    //numLoadedSites = getNumLoadedSites();

    const utl_IPinML utl_Pins = UTL_GetInternalPinML(_pins);
    unsigned short numPins = _pins.GetNumPins();

    int muxMode = 1;
    if (_muxModeType == UTL_DualMux)
    {
        muxMode = 2;
    }
    else if (_muxModeType == UTL_QuadMux)
    {
        muxMode = 4;
    }

    int t_pins[ev_MaxSite][XS_DSPSend::MAX_PINS_PER_WORD];
    XS_DSPSend_PatLdr * Ldr[ev_MaxSite][XS_DSPSend::MAX_PINS_PER_WORD] = { NULL };
    bool toLoad[2][ev_MaxSite][XS_DSPSend::MAX_PINS_PER_WORD];  // should we load data for this round of load, this site, this (mux) pin.

    // Create Ldr for each pin and its mux pins
    site = 0; 
    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter, ++site)
    {
        int muxPinIndex = 0;
        for (int pinIndex = numPins - 1; pinIndex >= 0; pinIndex--)
        {
            const utl_PinSRec pinSrec = utl_Pins.GetPinRec(*siteIter, pinIndex);
            int t_pin = pinSrec.GetInstance();
//            int t_pin = pinSrec.GetResource ();

            // getMuxPins will return a list of pins that participate in mux for which t_pin
            // is the surviving channel.  If muxMode == 1 (NonMux) then MuxPins will contain
            // t_pin alone.  If muxMode == 2/4 then MuxPins will contain all participating
            // muxed pins in the order they are accessed in hw.
            int MuxPins[muxMode];
            getMuxPins(MuxPins, t_pin, _muxModeType);

            // Copy muxed pins into t_pins array.  Note: It will be only a single pin in NonMux mode
            for (int ii = 0; ii < muxMode; ++ii, ++muxPinIndex)
            {
                t_pins[site][muxPinIndex] = MuxPins[ii];

                // determine channel type and use appropriate PatLdr
                evTestChAttr *pconf = ev_conf.GetTesterChannelAttr(t_pins[site][muxPinIndex]);

                toLoad[0][site][muxPinIndex] = true;  // always load the firest time
                toLoad[1][site][muxPinIndex] = false;  // default to not double load

                if (NULL != pconf)
                {  // FX2 (PECHD) and FXHS (PECHS)
                    if ((pconf->IsAttrFlagSet(evAttr_PECHS) == true) || (pconf->IsAttrFlagSet(evAttr_PECHD) == true))
                    {
                        boolean Pg8Mode = pconf->IsAttrFlagSet(evAttr_MD32CH);
                        Ldr[site][muxPinIndex] = new XS_DSPSend_PatLdr_FX2(Pg8Mode);
                        if (Pg8Mode)
                        {
                            if (_doubleLoad == XS_DSPSendDoubleLoad_32Ch)
                            {
                                toLoad[1][site][muxPinIndex] = true;  // load twice
                            }
                        }
                        else
                        {
                            if (_doubleLoad == XS_DSPSendDoubleLoad_16Ch)
                            {
                                toLoad[1][site][muxPinIndex] = true;  // load twice
                            }
                        }
                    }
                    else
                    {  // FX1 (PECFX) and FXHV (PECHV)
                        Ldr[site][muxPinIndex] = new XS_DSPSend_PatLdr_FX1;
                    }
                }
                else
                {
                    //  UTL_ReportError(UTL_ERR_INTERNAL, "XS_DSPSend::loadDPMData() - Unable to determine DSP Send Loader.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
                }
            }  // ii
        }  // pinIndex
    }  // siteIter

    int Shift[XS_DSPSend::MAX_PINS_PER_WORD];
    int DataOffset[XS_DSPSend::MAX_PINS_PER_WORD];

    // data for 35 bit send is expected to be packed in this format by user regardless of the orientation (MSB/LSB)
    //          data[0] = Bit31-Bit0            
    //          data[1] = Bit34-Bit32  

    // the Shift array defines the shift value for each bit in a data word
    // to retrieve that bit.  DataOffset array defines the offset into data for that bit
    int numDataPass = XS_DSPSend::getNumDataPass(_wordSize);
    for (int pass = 1; pass <= numDataPass; ++pass) 
    {
        int start = DSP_WORD_SIZE * (pass - 1);
        int end = (start + DSP_WORD_SIZE) > _wordSize ? (_wordSize - 1) : (start + DSP_WORD_SIZE - 1);  
        for (int bit = start; bit <= end; ++bit) 
        {            
            DataOffset[bit] = pass - 1;    
            Shift[bit] = bit % DSP_WORD_SIZE;
        }
    }
 
    int WFAddr = PatternManagement::GetPidAddr (dpmAddr) + dpmLength;
    XS_ExecutionMode ExecMode = XS_ExecuteNormal;
    int RealRate = ((ExecMode >= XS_ExecuteDVM) && (_ratio > 1)) ? _ratio >> 1 : _ratio;       // why do we need this?

    // Write data into HW
    site = 0;
    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter, ++site)
    {
        // read and prep reference waveform
        evReg.Write(CBALL, 0, 3);
        evReg.Write(FACPMA, 0, WFAddr);
        evReg.Write(CBALL, 0, 2);

        unsigned8 Lo = 0;
        unsigned8 Hi = 1;
        for (int pin = 0; pin < numPins * muxMode; pin++)
        {
            TR_DEBUG3(ZIPPER, BIT_4, 0, "    t_pin %3d WF - Lo 0x%02X, Hi 0x%02X", t_pins[site][pin], Lo, Hi);
            if (t_pins[site][pin] >= 0)
                Ldr[site][pin]->Init(t_pins[site][pin], dpmAddr, ExecMode);
        }

        int numLoads = (_doubleLoad != XS_DSPSendDoubleLoad_None) ? 2 : 1;

        for (int loadIdx = 0; loadIdx < numLoads; loadIdx++)
        {
            const UnsignedS1D siteData = _data[*siteIter];
            if (_type == DIGITAL_SEND_PARALLEL)
            {
                for (int wordCount = 0; wordCount < _maxWordCount;)
                {
                    for (int muxIdx = 0; (muxIdx < muxMode) && (wordCount < _maxWordCount); ++muxIdx, ++wordCount)
                    {
                        for (int bit = 0; bit < _wordSize; ++bit)
                        {
                            if (toLoad[loadIdx][site][(muxMode * bit) + muxIdx])
                            {
                                unsigned8 data = ((siteData[(wordCount * numDataPass) + DataOffset[bit]] >> Shift[bit]) & 1) ? Hi : Lo;
                                if (Ldr[site][(muxMode * bit) + muxIdx])
                                    Ldr[site][(muxMode * bit) + muxIdx]->Write(data);
                            }
                        }
                    }
                }
            }
            else if (_type == DIGITAL_SEND_SERIAL && _orientation == WORD_LSB_FIRST)
            {
                int muxIdx = 0;
                for (int wordCount = 0; wordCount < _maxWordCount; ++wordCount)
                {
                    for (int bit = 0; bit < _wordSize; ++bit)
                    {
                        if (toLoad[loadIdx][site][muxIdx])
                        {
                            unsigned8 data = ((siteData[(wordCount * numDataPass) + DataOffset[bit]] >> Shift[bit]) & 1) ? Hi : Lo;
                            if (Ldr[site][muxIdx])
                                Ldr[site][muxIdx]->Write(data);
                        }
                        muxIdx = (muxIdx+1) % muxMode;
                    }
                }
            }
            else if (_type == DIGITAL_SEND_SERIAL && _orientation == WORD_MSB_FIRST)
            {
                int muxIdx = 0;
                for (int wordCount = 0; wordCount < _maxWordCount; ++wordCount)
                {
                    for (int bit = _wordSize - 1; bit >= 0; --bit)
                    {
                        if (toLoad[loadIdx][site][muxIdx])
                        {
                            unsigned8 data = ((siteData[(wordCount * numDataPass) + DataOffset[bit]] >> Shift[bit]) & 1) ? Hi : Lo;
                            if (Ldr[site][muxIdx])
                                Ldr[site][muxIdx]->Write(data);
                        }
                        muxIdx = (muxIdx+1) % muxMode;
                    }
                }
            }
        }

        for (int pin = 0; pin < (numPins * muxMode); pin++)
        {
            if (Ldr[site][pin])
                Ldr[site][pin]->Finish(dpmAddr, RealRate);
        }
    }   // site

    // Let's delete/remove Ldr array elements
    for (site = 0; site < ev_MaxSite; site++)
    {
        for (int pin = 0; pin < (numPins * muxMode); pin++)
        {
            if (Ldr[site][pin] != NULL)
            {
                delete Ldr[site][pin];
                Ldr[site][pin] = NULL;
            }
        }
    }
}

// ***************************************************************************************
//     XS_DSPSend_PatLdr_FX1 class
// ***************************************************************************************
void XS_DSPSend_PatLdr_FX1::Init(int tChannel, int start, XS_ExecutionMode execMode)
{
    _sendWord = 0;
    _vecCnt = 0;
    _tChannel = tChannel;
    _ptr = _ptrInc + start;
    _execMode = execMode;
}

void XS_DSPSend_PatLdr_FX1::Write(unsigned8 data)
{
    TR_DEBUG3(ZIPPER, BIT_9, 0, "XS_DSPSend_PatLdr_FX1::Write - data=%d, VecCnt=%d, Word=0x%08X", data, _vecCnt, _sendWord);

    if (data & 1)
    {
        _sendWord |= GetSendVector(_vecCnt).dataBit;
    }

    _vecCnt++;

    if (_vecCnt >= XS_DSPSend_PatLdr_FX1::NUM_VECTORS_PER_WORD)
    {
        TR_DEBUG3(ZIPPER, BIT_1, 0, "XS_DSPSend_PatLdr_FX1::Write - TChannel %d, Ptr %d, Word 0x%08X", _tChannel, _ptr, _sendWord);
        evReg.Write(FADPST, _tChannel, _ptr);
        evReg.Write(FADPM, _tChannel, _sendWord);
        _sendWord = 0;
        _vecCnt = 0;
        _ptr += _ptrInc;
    }
}

void XS_DSPSend_PatLdr_FX1::Finish(int startAddr, int rate)
{
    int start = startAddr + _ptrInc;

    TR_DEBUG6(ZIPPER, BIT_1, 0, "XS_DSPSend_PatLdr_FX1::Finish (%d, %d) - TChannel %d, VecCnt %d, Ptr %d, Word 0x%08X",
              start, rate, _tChannel, _vecCnt, _ptr, _sendWord);

    int mate_pin = (_tChannel & 0x1) ? _tChannel - 1 : _tChannel + 1;

    if (_vecCnt > 0)
    {  //Finish writing last word to the register
        if (rate > 0)
        {
            _sendWord |= GetSendVector(_vecCnt - 1).endBit;
        }
        evReg.Write(FADPST, _tChannel, _ptr);
        evReg.Write(FADPM, _tChannel, _sendWord);

        // Program End bit on mating channel
        // On FX1 for Rate ratio to work correctly, the End bit need to be programmed on 
        // both odd and even channel (even if only one channel is used).
        evReg.Write(FADPST, mate_pin, _ptr);
        _sendWord = evReg.Read(FADPM, mate_pin);
        _sendWord |= GetSendVector(_vecCnt - 1).endBit;
        evReg.Write(FADPM, mate_pin, _sendWord);
    }
    else
    {   // Read Modify Write the last word to add End bit
        evReg.Write(FADPST, _tChannel, _ptr - 1);
        _sendWord = evReg.Read(FADPM, _tChannel);
        _sendWord |= GetSendVector(XS_DSPSend_PatLdr_FX1::NUM_VECTORS_PER_WORD - 1).endBit;
        evReg.Write(FADPM, _tChannel, _sendWord);

        // Program End bit on mating channel
        // On FX1 for Rate ratio to work correctly, the End bit need to be programmed on 
        // both odd and even channel (even if only one channel is used).
        evReg.Write(FADPST, mate_pin, _ptr - 1);
        _sendWord = evReg.Read(FADPM, mate_pin);
        _sendWord |= GetSendVector(XS_DSPSend_PatLdr_FX1::NUM_VECTORS_PER_WORD - 1).endBit;
        evReg.Write(FADPM, mate_pin, _sendWord);
    }
    // write Rate ratio to both odd and even channel
    evReg.Write(FADPST, _tChannel, startAddr);
    evReg.Write(FADPM, _tChannel, GetRateWord(rate));
    evReg.Write(FADPM, mate_pin, GetRateWord(rate));
}

// Format Rate for writing to h/w
int XS_DSPSend_PatLdr_FX1::GetRateWord(int rate)
{
    int retValue = 0;

    retValue |= (rate & 0x3f) << 24;
    retValue |= ((rate >> 6) & 0x3f) << 16;
    retValue |= ((rate >> 12) & 0xf) << 8;

    return retValue;
}

// *****************************************************************************
//     XS_DSPSend_PatLdr_FX2 class
// *****************************************************************************
XS_DSPSend_PatLdr_FX2::XS_DSPSend_PatLdr_FX2(boolean pg8mode) :
        _patGen8Mode(pg8mode)
{
    _sendBitSize = NUM_VECTORS_PER_WORD;
    if (_patGen8Mode == true)
    {
        _sendBit = GetSendBit8();
        _ptrInc = 8;
    }
    else
    {
        _sendBit = GetSendBit4();
        _ptrInc = 4;
    }
}

XS_DSPSend_PatLdr_FX2::~XS_DSPSend_PatLdr_FX2()
{
}

void XS_DSPSend_PatLdr_FX2::Init(int tChannel, int start, XS_ExecutionMode execMode)
{
    _sendWord = 0;
    _vecCnt = 0;
    _tChannel = tChannel;
    _ptr = _ptrInc + start;
    _execMode = execMode;
}

void XS_DSPSend_PatLdr_FX2::Write(unsigned8 data)
{
    TR_DEBUG3(ZIPPER, BIT_9, 0, "XS_DSPSend_PatLdr_FX2::Write - data=%d, VecCnt=%d, Word=0x%08X", data, _vecCnt, _sendWord);

    if (data & 1)
    {
        _sendWord |= _sendBit[_vecCnt];
    }

    _vecCnt++;
    if (_vecCnt >= _sendBitSize)
    {
        TR_DEBUG3(ZIPPER, BIT_1, 0, "XS_DSPSend_PatLdr_FX2::Write - TChannel %d, Ptr %d, Word 0x%08X", _tChannel, _ptr, _sendWord);
        evReg.Write(FADPST, _tChannel, _ptr);
        evReg.Write(FADPM, _tChannel, _sendWord);
        _sendWord = 0;
        _vecCnt = 0;
        _ptr += _ptrInc;
    }
}

void XS_DSPSend_PatLdr_FX2::Finish(int startAddr, int rate)
{
    int start = startAddr + _ptrInc;
    int numVectors = (((_ptr - start) / _ptrInc) * _sendBitSize) + _vecCnt;

    TR_DEBUG5(ZIPPER, BIT_1, 0, "XS_DSPSend_PatLdr_FX2::Finish (%d) - TChannel %d, VecCnt %d, Ptr %d, Word 0x%08X",
              start, _tChannel, _vecCnt, _ptr, _sendWord);

    // Write the last Data word (if one was started)
    if (0 < _vecCnt)
    {
        evReg.Write(FADPST, _tChannel, _ptr);
        evReg.Write(FADPM, _tChannel, _sendWord);
    }

    // The following code reflects the move away from using "pmdp" to determine if DSP Send
    // is being used or not.  This means that the sequence table "sqcn" is used instead.  In this mode,
    // SC (Stop/Vector/Repeat Count) always goes in even channel and Rate ratio (divide by) always goes in odd channel.  
    // Since an individual pin doesn't know if its mate is programmed or not we always program both (odd & even) channels.
    
    // Always program SC and Rate to lower 512 tester channel (for FX2 operating in 32TCH mode)
    int TPinMod512 = _tChannel & FX1_512PIN_MASK;

    if (0x1 == (_tChannel & 0x1))
    {   // odd channel
        TR_DEBUG4(ZIPPER, BIT_1, 0, "XS_DSPSend_PatLdr_FX2::Finish -  TChannel %d, TPinMod512 %d, PatStart %d, Count %d",
                  _tChannel, TPinMod512, startAddr, numVectors);

        // Write SC (Stop/Vector/Repeat Count) to even numbered (mate) pin
        evReg.Write(FADPST, (TPinMod512 - 1), startAddr);
        evReg.Write(FADPM, (TPinMod512 - 1), GetCountWord(numVectors));
        // Write Rate ratio (divide by) to odd numbered (this) pin
        evReg.Write(FADPST, (TPinMod512), startAddr);
        evReg.Write(FADPM, (TPinMod512), GetRateWord(rate));
    }
    else
    {   // even channel
        TR_DEBUG4(ZIPPER, BIT_1, 0, "XS_DSPSend_PatLdr_FX2::Finish -  TChannel %d, TPinMod512 %d, PatStart %d, Count %d",
                  _tChannel, TPinMod512, startAddr, numVectors);

        // Write SC (Stop/Vector/Repeat Count) to even numbered (this) pin
        evReg.Write(FADPST, (TPinMod512), startAddr);
        evReg.Write(FADPM, (TPinMod512), GetCountWord(numVectors));
        // Write the Rate ratio (divide by) to odd numbered (mate) pin
        evReg.Write(FADPST, (TPinMod512 + 1), startAddr);
        evReg.Write(FADPM, (TPinMod512 + 1), GetRateWord(rate));
    }
}

// Format Rate for writing to h/w
int XS_DSPSend_PatLdr_FX2::GetRateWord(int rate)
{
    int retValue = 0;

    if (true == _patGen8Mode)
    {  // 8 PG channel mode
        retValue |= (rate & 0x7) << 28;
        retValue |= ((rate >> 3) & 0x7) << 24;
        retValue |= ((rate >> 6) & 0x7) << 20;
        retValue |= ((rate >> 9) & 0x7) << 16;
        retValue |= ((rate >> 12) & 0x7) << 12;
        retValue |= ((rate >> 15) & 0x1) << 8;
    }
    else
    {  // 4 PG channel mode
        retValue |= (rate & 0x3f) << 24;
        retValue |= ((rate >> 6) & 0x3f) << 16;
        retValue |= ((rate >> 12) & 0xf) << 8;
    }

    return retValue;
}

// Format Stop Count for writing to h/w
int XS_DSPSend_PatLdr_FX2::GetCountWord(int count)
{
    int retValue = 0;

    if (true == _patGen8Mode)
    {   // 8 PG channel mode
        retValue |= (count & 0x7) << 28;
        retValue |= ((count >> 3) & 0x7) << 24;
        retValue |= ((count >> 6) & 0x7) << 20;
        retValue |= ((count >> 9) & 0x7) << 16;
        retValue |= ((count >> 12) & 0x7) << 12;
        retValue |= ((count >> 15) & 0x7) << 8;
        retValue |= ((count >> 18) & 0x7) << 4;
        retValue |= ((count >> 21) & 0x7);
    }
    else
    {   // 4 PG channel mode
        retValue |= (count & 0x3f) << 24;
        retValue |= ((count >> 6) & 0x3f) << 16;
        retValue |= ((count >> 12) & 0x3f) << 8;
        retValue |= ((count >> 18) & 0x3f);
    }

    return retValue;
}
