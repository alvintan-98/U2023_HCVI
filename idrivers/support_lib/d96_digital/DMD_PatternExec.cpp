// ***************************************************************************** 
// DMD_PatternExec.cpp
// ***************************************************************************** 

#include <cinttypes> // 32_to_64_porting
#include "D96_Plid.h"
#include "DMD_PatternExec.h"
#include "DMD_BurstLoader.h"
#include <vector>
#include <string>
#include "CSCPT_SeqBufDPIN96.h"
#include "DMD_DigCaptMemMgr.h"
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class
#include "DMD_DSPSend.h"
#include "DMD_DSPCapt.h"
#include "primitives.h"
#include "testerbus/manager/TesterBusIf.h"

#include "Profiler/Region_Timer.hxx"
#include "boost/algorithm/string.hpp"
#include <sstream>

using namespace std;

using namespace LTXC::Cosmos;

template <typename T> PtrVector<T>::~PtrVector()
{
    for (typename vector<T>::iterator itr = this->begin(); itr != this->end(); itr++)
        delete *itr;
}

template <typename T> DMD_PatternChanges::PtrVector<T>::~PtrVector()
{
    for (typename vector<T>::iterator itr = this->begin(); itr != this->end(); itr++)
        delete *itr;
}

static utl_HWAttr &GetDigitalFilter()
{
    static utl_HWAttr DigitalFilter;
    if (DigitalFilter.GetNumHWTypes() == 0) {
        UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
        DigitalFilter.Add(PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_32));
        DigitalFilter.Add(PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_64));
        DigitalFilter.DisableInvalidPins();
    }
    return DigitalFilter;
}

static void exceptionMessage(const char *method, std::string &s)
{
    boost::replace_last(s, "\n", "");
    std::stringstream ss;
    ss << "Internal error in " << method << "(): ";
    ss << std::endl << s;
    s = ss.str().c_str();
}

static int disableFunctionalFailLimitFix()
{
    static int FunctionalFailLimitFixCheck_disable = -1;
    bool dmd = false;
    if (FunctionalFailLimitFixCheck_disable < 0) {
        FunctionalFailLimitFixCheck_disable = 0;
        //std::cout << __LINE__ << " FunctionalFailLimitFixCheck_disable = " << FunctionalFailLimitFixCheck_disable << std::endl;
        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
        if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("DMD"))
            dmd = true;

        if (instrMgr->isFirmwareValidForMaxFailModeEnable() == false || dmd == true)
            FunctionalFailLimitFixCheck_disable = 1;
        //std::cout << __LINE__ << " FunctionalFailLimitFixCheck_disable = " << FunctionalFailLimitFixCheck_disable << std::endl;                
    }   
    return FunctionalFailLimitFixCheck_disable;
}

// ***************************************************************************************
//     DMD_PatExecMgr class
// ***************************************************************************************

DMD_PatExecMgr * DMD_PatExecMgr::_instance = 0;    // static singleton pointer

DMD_PatExecMgr::~DMD_PatExecMgr()
{
    DMD_PatExecArrayMap::iterator patExecItr (_patExecArray.begin());
    for (; patExecItr != _patExecArray.end(); ++patExecItr) {
        delete patExecItr->second;
        }
}

// get pointer to singleton
DMD_PatExecMgr * DMD_PatExecMgr::Instance()
{
    if (_instance == NULL) {
        _instance = new DMD_PatExecMgr();
    }
    return _instance;
}

// get pointer to PatternExec instance, or create one if missing
DMD_PatternExec * DMD_PatExecMgr::GetPatternExec(unsigned int burstId)
{
    if (burstId == UTLBaseWrapper::InvalidID) {
        EV_String errorStr;
        errorStr.sprintf ("Internal error in DMD_PatExecMgr::GetPatternExec(): Attempt to get a PatternExec object with an invalid burst id.");
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString ());
        return NULL;
    }

    DMD_PatExecArrayMap::const_iterator execItr;
    execItr = _patExecArray.find(burstId);
    if (execItr == _patExecArray.end()) {
        DMD_PatternExec *patExec = new DMD_PatternExec(burstId);
        _patExecArray.insert(make_pair( burstId,patExec ));
        return patExec;
    }
    else {
        return execItr->second;
    }
}

// ***************************************************************************************
//     DMD_PatternExec class
// ***************************************************************************************
typedef UTL::SITE SiteNo;
typedef uint32_t VmcSlotNo;

bool DMD_PatternExec::_debugPrint = false;
bool DMD_PatternExec::_captPrint = false;
PtrVector<DMD_PatternExec::DMD_PE_ConcurrentCache *> DMD_PatternExec::_pe_cache;

DMD_PatternExec::DMD_PE_ConcurrentCache::DMD_PE_ConcurrentCache() :
    _modifiedVMCInstructionMap(),
    _insertedIgnoreFailRegions(),
    _insertedCaptureStarts(),
    _insertedCaptureStops(),
    _insertedCaptureModes(),
    _insertedMatchCaptureModes(),

    _lastTriggerOnCountBoardIdx( -1 ),
    _lastTriggerOnCountVmcNum( -1 ),
    _lastTriggerOnCountSyncLine( -1 ),

    _lastBurstStartAddr( -1 ),
    _lastBurstStopAddr( -1 ),
    _lastBurstScanStartAddr( 0xffffffff ),
    _lastBurstScanOffset( 0 ),
    _lastBurstJumpTableSlot( 1, 0 ),
    _lastBurstJumpTableFromAddr(1, 0 ),
    _lastBurstJumpTableToAddr( 1, 0 )
{
}

DMD_PatternExec::DMD_PE_ConcurrentCache::~DMD_PE_ConcurrentCache()
{
}


DMD_PatternExec::DMD_PatternExec(unsigned int burstId) :
  _burstId(burstId), _scanConfigId(-1), _transactionCount(-1), _evaluateTransactionCount(-1), _needEvaluateOnExecute(true), _execPrepTransactionCount(-1), _needExecPrepOnExecute(true), _needInitSetStopOnFailEnable(true),
  _needFilterForD96Pins(true), _haveDpin96ToProcess(false), _numRowsInBurst(0), _patRow(-1), _stopOnCount(0),
  _needInitSetIgnoreFailCountEnable(true), _hasDspSendRefs(false), _hasDspCaptureRefs(false), _burstExecSupport(burstId), _sharedVmcSlotSite(false), _checkOverflow(false), _collectedDatalogSize(0)
{
    _burstLoader = _burstExecSupport.GetLoader();
    _debugPrint = (getenv("PatternExecDebug") != NULL);
    _captPrint = (getenv("DisplayCaptureAddr") != NULL);
}

DMD_PatternExec::~DMD_PatternExec()
{
}

DMD_PatternExec::DMD_PE_ConcurrentCache * DMD_PatternExec::pe_cache( void )
{
    int sectionNum = UTLRuntimeSupport::GetActiveSection();
    if ( sectionNum < 0 ) {
       sectionNum = 0;
    }
    if ( sectionNum >= _pe_cache.size() ) {
      _pe_cache.resize( sectionNum + 1);
    }
    DMD_PatternExec::DMD_PE_ConcurrentCache *return_pe_cache_ptr = _pe_cache[ sectionNum ];
    if (return_pe_cache_ptr == NULL) {
        return_pe_cache_ptr = new DMD_PatternExec::DMD_PE_ConcurrentCache;
        _pe_cache[ sectionNum ] = return_pe_cache_ptr;
    }
    return return_pe_cache_ptr;
}

// ***************************************************************************************
//     SliceSetup class
// ***************************************************************************************
DMD_PatternExec::BurstSetup::BurstSetup(const BurstSetup &Other)   // Copy Constructor
{
     _patRow = Other._patRow;

     DigSliceSetupMap::const_iterator sliceItr;
     for (sliceItr = Other.digSliceSetup.begin(); sliceItr != Other.digSliceSetup.end(); ++sliceItr) {
         SliceSetup *ss = sliceItr->second;
         if (ss) {
             SliceSetup *sliceSetup = new SliceSetup();
             digSliceSetup.insert(make_pair(sliceItr->first, sliceSetup));
             sliceSetup->_digSlice          = ss->_digSlice;
             sliceSetup->_fromPatLVId       = ss->_fromPatLVId;
             sliceSetup->_toPatLVId         = ss->_toPatLVId;
             sliceSetup->_startAddr         = ss->_startAddr;
             sliceSetup->_stopAddr          = ss->_stopAddr;
             sliceSetup->_stopTiPatId       = ss->_stopTiPatId;
             sliceSetup->_scanStartAddr     = ss->_scanStartAddr;
             sliceSetup->_scanOffset        = ss->_scanOffset;
             sliceSetup->_stopOnCount       = ss->_stopOnCount;
             sliceSetup->_numSeqInstr       = ss->_numSeqInstr;
             sliceSetup->_jumpTableFromAddr = ss->_jumpTableFromAddr;
             sliceSetup->_jumpTableSlot     = ss->_jumpTableSlot;
             sliceSetup->_jumpTableToAddr   = ss->_jumpTableToAddr;
             sliceSetup->_maskedMatchVectors = ss->_maskedMatchVectors;

             if ((ss->_omniSeqImage != NULL) && (ss->_numSeqInstr > 0)) {
                 sliceSetup->_omniSeqImage = new unsigned int[OmniInstrSize * ss->_numSeqInstr];
                 memcpy(sliceSetup->_omniSeqImage, ss->_omniSeqImage, (OmniInstrSize * ss->_numSeqInstr * sizeof(unsigned int)));
             }
             else {
                 sliceSetup->_omniSeqImage = NULL;
             }
         }
     }

}

DMD_PatternExec::SliceSetup::SliceSetup(const SliceSetup &Other)   // Copy Constructor
{
}

bool DMD_PatternExec::CheckForAnyDPin96ToProcess(int transCount)
{
    if ( _needFilterForD96Pins || transCount != _transactionCount ) {
        _needFilterForD96Pins = false;
        // check and see if there are any DPIN96 types to process
        const UTL::PinML  pins = _burstExecSupport.GetPins();
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.SetFilter(GetDigitalFilter());
        utl_IPinMLIter iPinIter = iPins.Begin(NO_SITES);
        if (iPinIter.End()) {
            _haveDpin96ToProcess = false;
        }
        else {
            _haveDpin96ToProcess = true;
        }
    }
    return _haveDpin96ToProcess;
}

bool DMD_PatternExec::Evaluate()
{
    Region_Timer rt( "DMD_PatternExec::Evaluate()", __FILE__, __LINE__, 0 );
    if ( EvaluateBurst() == false ) {
        _needEvaluateOnExecute = _needExecPrepOnExecute = true;
        return false;
    }
    return true;
}

bool DMD_PatternExec::EvaluateBurst()
{
    if (_debugPrint) {
        const char* threadName = (const char *)(_burstExecSupport.GetFullName());
        printf("DMD_PatternExec::EvaluateBurst(): Pattern Burst \"%s\"\n", threadName);
    }

    bool status = true;
    int transCount = _burstExecSupport.GetResolveTransactionCount();
    if ( (_evaluateTransactionCount == transCount) && (!_needEvaluateOnExecute) ) 
        return true;  // no change.

    if (CheckForAnyDPin96ToProcess(transCount) == false)
        return true;    // No pins to process for D96
        
    // Determine whether to enable max 16 fails per pin capture
    const UTL::PinML  pins = _burstExecSupport.GetPins();
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    iPins.SetFilter(GetDigitalFilter());    
    std::map<VmcSlotNo, SiteNo> CombinedVmcSlotToSite;
    std::set<VmcSlotNo> CombinedVmcSlotSet;
    _sharedVmcSlotSite = false;
    // only doing this if user wants to enable restricted 15 fails datalog persite feature
    if (!disableFunctionalFailLimitFix())
        for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End() && !_sharedVmcSlotSite; ++siteItr) {
            for (utl_IPinMLIter piter = iPins.Begin(*siteItr); !piter.End() && !_sharedVmcSlotSite; piter++) { // walk user pins
                VmcSlotNo vmcSlotNum = (*piter).GetBoardSlot() * ((*piter).GetBoardChannel()/48);
                if (CombinedVmcSlotSet.find(vmcSlotNum) == CombinedVmcSlotSet.end()) {
                    CombinedVmcSlotSet.insert(vmcSlotNum);
                    CombinedVmcSlotToSite[vmcSlotNum] = *siteItr;
                } else {
                    if (CombinedVmcSlotToSite[vmcSlotNum] != *siteItr)
                        _sharedVmcSlotSite = true;
                }
            }
        }

    // Remove all modified VMC instructions and inserted ignore fail or capture regions from a prior
    // burst execution.  This is also done in loadSetupToHardware() before setting up for the next burst.
    // It is called here to force the removal of modifications from VMC memory before a pattern is
    // reloaded due to pattern editing.  Without first removing prior changes before loading a pattern,
    // the act of running another burst can restore obsolete data and corrupt a newly reloaded pattern.
    removeAllVMCModifications();

    // Walk the pattern rows and check if the scan setup is consistent
    _scanConfigId = -1;
    int num_loader_rows = _burstLoader.GetNumPatterns();
    // find first and last executable rows
    int first_executable_row = -1, last_executable_row = -1;
    for (int pi = 0; pi < num_loader_rows; pi++) {
        if ((_burstExecSupport.GetFlags(pi) & UTL_PB_ROW_HAS_REF_PATTERN) == 0)
        {
            if (first_executable_row == -1) first_executable_row = pi;
            last_executable_row = pi;
        }
    }
    for (int pi = 0; pi < num_loader_rows; pi++) {
        UTLPatternSupport patSupport = GetPatternFromBurstLoader(pi);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
            DMD_PatternLV* patLV = GetPatLV(*dsIter, patSupport);  // will be NULL if this slice has no D96 pins
            if (patLV) {
                UTLSrcPatVarSupport srcPatVar = patSupport.GetSourcePatternVar(*dsIter);
                if (srcPatVar.Valid() && srcPatVar.GetPatternSize(UTL_ScanBlk) > 0) {
                    int pat_scan_id = patLV->GetScanConfigId();
		    if (pat_scan_id == -1) {
			ArrayOfPinML arrayPinML(srcPatVar.GetScanPins());
			pat_scan_id = DMD_ScanSetup::SubmitScanSetup(arrayPinML,_burstLoader.GetID());
			    patLV->SetScanConfigId(pat_scan_id);
		    }
                    if (pat_scan_id >= 0) {
                        if (_scanConfigId < 0) {
                            _scanConfigId = pat_scan_id;
                        }
                        else {
                            char errMsg[1000];
                            sprintf(errMsg, "D96: More than one Scan pattern found in Burst \"%s.\"  Diamond supports a single Scan pattern per Burst.", (const char *)_burstExecSupport.GetFullName() );
                            // error, more than one scan pattern in the Burst is not supported on Diamond.
                            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg);
                            status = false;
                            return false;
                        }
                        if(_burstExecSupport.GetFlags(pi) & UTL_PB_ROW_HAS_ENTRY_LABEL) {
                            D96_Plid pLid(*dsIter, _burstExecSupport.GetEntryLabel(pi));
                            if(pLid.GetStartVector() != 0) {
                                char errMsg[1000];
                                sprintf(errMsg, "D96: In Burst \"%s\", Start Label \"%s\" is not at the first vector in scan pattern \"%s\".  On Diamond, it's required that scan pattern has to be run from the beginning.", (const char *)_burstExecSupport.GetFullName(), (const char*)pLid.GetLabelName(), srcPatVar.GetName().c_str() );
                                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg);
                                status = false;
                                return false;
                            }
                        }
                    }
                    else {
                        status = false;
                        // the scanConfig has not been created yet, need to re EvaluateBurst after the
                        // scanConfig has been created.
                        _needEvaluateOnExecute = true;
                    }
                }
                if ((_burstExecSupport.GetFlags(pi) & UTL_PB_ROW_HAS_REF_PATTERN) == 0)
                {
                    // Check if this is not the first pattern in the burst and it has an entry label.
                    if(pi != first_executable_row && (_burstExecSupport.GetFlags(pi) & UTL_PB_ROW_HAS_ENTRY_LABEL)) {
                        ostringstream errMsg;
                        errMsg << "D96: Entry label found on row " << pi << " of burst " << _burstExecSupport.GetFullName() 
                               << ". On Diamond, an entry label is only supported on the first executable row of a burst.";
                        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str());
                        status = false;
                        return false;
                    }

                    // Check if this is not the last pattern in the burst and it has an exit label.
                    // Check if this is not the first pattern in the burst and it has an entry label.
                    if(pi != last_executable_row && (_burstExecSupport.GetFlags(pi) & UTL_PB_ROW_HAS_EXIT_LABEL)) {
                        ostringstream errMsg;
                        errMsg << "D96: Exit label found on row " << pi << " of burst " << _burstExecSupport.GetFullName() 
                               << ". On Diamond, an exit label is only supported on the last executable row of a burst.";
                        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str());
                        status = false;
                        return false;
                    }
                }
            }
        }
    }

    // Scan and DSP send can't co-exist in the same burst
    _hasDspSendRefs = HasDspControlRefs(UTL_PAT_REF_DSPSend);
    if(_hasDspSendRefs && (_scanConfigId >= 0)) {
        char errMsg[1000];
        const char* threadName = (const char *)(_burstExecSupport.GetFullName());
        sprintf(errMsg, "D96: Burst \"%s\" contains both scan and DSP send. Diamond supports either scan or DSP send per Burst, not both.",
                threadName);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg);
        status = false;
        return false;
    }

    _hasDspCaptureRefs = HasDspControlRefs(UTL_PAT_REF_Capture);
    if (status == true) {
        _evaluateTransactionCount = transCount;
        _needEvaluateOnExecute = false;
    }
    return true;
}

// Use this function to determine if a pattern burst has DSP send or DSP Capture in it.
// A burst can't have both scan and DSP send, since DSP send uses scan memory for it's data.
bool DMD_PatternExec::HasDspControlRefs(UTL_ReferenceType type)
{
    int num_loader_rows = _burstLoader.GetNumPatterns();

    for (int patIdx = 0; patIdx < num_loader_rows; patIdx++) 
    {
        UTLPatternSupport patSupport = GetPatternFromBurstLoader(patIdx);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
            DMD_PatternLV* patLV = GetPatLV(*dsIter, patSupport);  // will be NULL if this slice has no D96 pins
            if (patLV) {
                UTLSrcPatVarSupport srcPatVar = patSupport.GetSourcePatternVar(*dsIter);
            if (!srcPatVar.Valid())
                return false;
                if (srcPatVar.GetNumPinReferences(type) > 0 )
                return true;
            }
        }
    }
    return false;
}

bool DMD_PatternExec::updateBurstSetupWithDspControlInfo(SliceSetup *digSliceSetup)
{
    Region_Timer rt( "DMD_PatternExec::updateBurstSetupWithDspControlInfo()", __FILE__, __LINE__, 0 );
    if(_hasDspSendRefs) {
        // burst setup pertains to DSP send(s)
        // DSP capture setup was done when user called the StartCapture() API
	int DomainIdx = digSliceSetup->_digSlice.GetDomainIndex();
        _scanConfigId = DMD_DSPSendMgrs::getInstance()->getScanConfigId(DomainIdx);
        digSliceSetup->_scanStartAddr = DMD_DSPSendMgrs::getInstance()->getScanAddr(DomainIdx);
        if (_debugPrint)
            printf("  Pattern has DSP send ref(it is used in this exec if scan_config_id >= 0 ), scan_config_id = %d, scan_start_addr = 0x%" __PRI64_PREFIX "x\n", _scanConfigId, digSliceSetup->_scanStartAddr); // 32_to_64_porting
    }

    {
        Region_Timer rt( "DMD_PatternExec::registerDspCapturePins", __FILE__, __LINE__, 0 );

        // Register DSP capture pins with Diamond services layer.  If there are no DSP Capture
        // pins, this call has the effect of clearing any previously registered DSP Capture pins.
        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
        instrMgr->clearPinFailCountFilter();
        if ( _hasDspCaptureRefs ) {
            int namespaceID = UTLTestProgSupport::GetActiveNamespaceID();
            if(namespaceID == UTLBaseWrapper::InvalidID) {
                UTL_ReportError (UTL_ERR_INVALID_CONTEXT, "No active pattern Namespace found.");
                return false;
            }
            NS_DMD_DSPCAPT::DMD_DSPCaptMgr::getInstance(namespaceID)->registerDspCapturePins();
        }
    }
    return true;
} // updateBurstSetupWithDspControlInfo()

bool DMD_PatternExec::ExecPrep()
{
    Region_Timer rt( "DMD_PatternExec::ExecPrep()", __FILE__, __LINE__, 0 );
    if (_debugPrint) {
        const char* threadName = (const char *)(_burstExecSupport.GetFullName());
        printf("DMD_PatternExec::ExecPrep(): Pattern Burst \"%s\"\n", threadName);
    }

    int transCount = _burstExecSupport.GetResolveTransactionCount();
    if ( (_execPrepTransactionCount == transCount) && (!_needExecPrepOnExecute) ) 
        return true;  // no change.

    if (CheckForAnyDPin96ToProcess(transCount) == false)
        return true;    // No pins to process for D96

    // We're creating the setup, either for the first time or because the user has edited the burst thread.
    // The setup may have changed due to editing, so remove any VMC Stop instruction changes to the patterns
    // in this thread.
    removeBurstPatternChanges(-1, -1);

    // mark current burst setup of hardware as dirty
    DMD_PatExecMgr::Instance()->setActiveBurstId(-1);

    // Only do burst setup extraction/validation on the entire burst here.  Setup extraction
    // for single row execution is done on-demand for all patterns collectively during Execute().
    _burstSetups.clear();
    _burstSetups.resize(1);

    if (createSetupForEntireBurst() == false) {
        _needEvaluateOnExecute = _needExecPrepOnExecute = true;
        return false;
    }
    _execPrepTransactionCount = transCount;
    _needExecPrepOnExecute = false;
    return true;
} // ExecPrep()

bool DMD_PatternExec::Execute()
{
    Region_Timer rt("DMD_PatternExec::Execute()", __FILE__, __LINE__, 0);

    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    bool status = true;

    int transCount = _burstExecSupport.GetResolveTransactionCount();
    if (CheckForAnyDPin96ToProcess(transCount) == false)
        return true;    // No pins to process for D96

    UTL_PB_STATUS_FLAGS burstStatusFlag = _burstExecSupport.GetBurstStatus();
    if (burstStatusFlag & UTL_PB_HAS_PER_SITE_EXECUTE) {
        char errMsg[1000];
        sprintf(errMsg, "D96: PerSite Execution feature for burst \"%s\" is not supported by digital type driver D96", (const char *)_burstExecSupport.GetFullName() );
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
        return false;
    }

    _numRowsInBurst = _burstExecSupport.GetNumRows();

    if ( EvaluateBurst() == false ) {
        _needEvaluateOnExecute = true;
        _needExecPrepOnExecute = true;
        return false;
    }
    
    _rtvFlags = _burstExecSupport.GetRTVFlags();
    int stopOnCount = 0;
    if (_rtvFlags & UTL_PB_STPCNT_CHANGE ) {
        // check if stopOnCount changed.
        UTLPatternSupport patSupport = GetPatternFromBurstLoader(0);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for (dsIter.Begin(); !dsIter.End();++dsIter) {
            DMD_PatternLV* patLV = GetPatLV(*dsIter, patSupport); // will be NULL if this slice has no D96 pins
            if (patLV) {
                stopOnCount = _burstExecSupport.GetStopOnCount(*dsIter);
                break;
            }
        }
    }

    // stopOnCount or Pattern Row change will not trigger the transCount
    // change, but rtvFlags will show the change flag. DPIN requires to regenerate the omni hardware loadable
    // image, ExecPrep is required to call. 
    if ( (transCount != _transactionCount) || (transCount != _execPrepTransactionCount) 
        || ((_rtvFlags & UTL_PB_STPCNT_CHANGE) && (_stopOnCount != stopOnCount)) 
        || ((_rtvFlags & UTL_PB_PATROW_CHANGE) && (_patRow != _burstExecSupport.GetPatternRow()) )) {
        _needExecPrepOnExecute = true; // Force execution of ExecPrep() as one or more RTV have changed
        _patRow = _burstExecSupport.GetPatternRow();
        _stopOnCount = stopOnCount;
        if ( ExecPrep() == false ) {
            return false;
        }
    }

    // TODO - if hardware is initialized properly, may not need to set TriggerOnCount
    instrMgr->setTriggerOnCountEnable(false);

    // Always need to set
    instrMgr->setFccRegisterEnable(true);

    switch (UTLBurstExecSupport::GetActiveTask()) {

        case UTL_BURST_START: // Start burst
        case UTL_BURST_TEST: // Test burst
        {

            // Handle the optional Mode parameter which controls stop-on-first-fail behavior.  If the mode is
            // BURST_DEFINED, default to the definition in the PatternSequence activation.  If the mode
            // is EXEC_STOP_ON_FAIL, enable StopOnFail, otherwise, disable it.
            if ( _needInitSetStopOnFailEnable ) {
                instrMgr->setStopOnFailEnable(false);
                _needInitSetStopOnFailEnable = false;
            }

            // Setup and load to hardware
            status &= LoadBurstSetup();

            // Setup for data logging if needed
            int collectSize = UTLBurstExecSupport::GetActiveDatalogSize();
            DIGITAL_COLLECT_MODE collectMode = UTLBurstExecSupport::GetActiveDatalogMode();
 
            if (collectSize > 0) {
                // if a DSP capture has been started and datalogging is enabled, warn the user that no DSP capture
                // will occur since datalogging and DSP capture use the same hardware.  The datalog setup occurs
                // last and will override the DSP capture setup, so datalogging will occur.
                if (DMD_PatExecMgr::Instance()->isDspCaptureActive()) {
                    UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                                    "D96: Attempt made to execute \"TestPattern()\" or \"StartPattern()\", with datalogging enabled, after a DSP Capture has been started.  No DSP capture will occur since both features use the same hardware for different purposes.");
                }
                // Setup hardware for datalog collection
                SetupDatalogging(collectSize, collectMode);
            }
            else if (_rtvFlags & UTL_PB_CAPT_FF_CHANGE) {
                bool captFirstFailCycle = UTLBurstExecSupport::GetCaptFirstFailCycle();
                // Setup hardware for datalog collection
                if (captFirstFailCycle) {
                    SetupDatalogging(1, collectMode);        // only need the first fail
                    // cout << "DMD_PatternExec::CaptFirstFailCycle" << endl;
                }
            }
            
            // Enable DC/FC.  This setup probably belongs in LoadBurstSetup(), but the issue was exposed by SPR159866
            // at very later stage.  To reduce any possible risk, it is placed here.
            CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
            if (DMD_PatExecMgr::Instance()->isDspCaptureActive()) {
                instrMgr->setDCMQualifyMode(2);
            } 
            else {
                instrMgr->setDCMQualifyMode(8);
            }    
            break;
        }

        case UTL_BURST_EXEC:            // Execute burst
        {
            if ( _needInitSetStopOnFailEnable ) {
                instrMgr->setStopOnFailEnable(false);
                _needInitSetStopOnFailEnable = false;
            }

            // Setup and load to hardware
            status &= LoadBurstSetup();

            // Enable DC/FC.  This setup probably belongs in LoadBurstSetup(), but the issue was exposed by SPR159866
            // at very later stage.  To reduce any possible risk, it is placed here.
            CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
            if (DMD_PatExecMgr::Instance()->isDspCaptureActive()) {
                instrMgr->setDCMQualifyMode(2); // DC
            } 
            else {
                instrMgr->setDCMQualifyMode(8); // FC
            }    

            break;
        }
        case UTL_BURST_CAP_FAIL:        // Capture failed cycles
        case UTL_BURST_CAP_ALL:         // Capture all cycles
        {

            if ( _needInitSetStopOnFailEnable ) {
                instrMgr->setStopOnFailEnable(false);
                _needInitSetStopOnFailEnable = false;
            }

            // Setup and load to hardware
            ProcessSetCapture();
            status &= LoadBurstSetup();
            break;
        }
        default:
            break;
    }
    // Update the transaction count, if there there was no error condition detected
    if (status == true) {
        _transactionCount = transCount;
    }

    // clear the DSP capture active flag once the burst setup has finished
    DMD_PatExecMgr::Instance()->setDspCaptureActive(false);

    return status;
} // DMD_PatternExec::Execute

void DMD_PatternExec::ProcessSetCapture()
{
    // All we have to do is make sure the capture mode is setup so LoadburstSetup will do the correct thing
    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    instrMgr->setCaptureMode(CSC::DMD::CAPTURE_FAILS);
}

bool DMD_PatternExec::LoadBurstSetup()
{
    Region_Timer rt( "DMD_PatternExec::LoadBurstSetup()", __FILE__, __LINE__, 0 );

    if (_debugPrint) {
        printf("DMD_PatternExec::LoadBurstSetup - Pattern Burst \"%s\"\n", (const char *)(_burstExecSupport.GetFullName()));
    }

    bool status = true;
    // if executing all rows, a -1 is returned
    int execIdx = _patRow + 1;
    {
        Region_Timer rt( "DMD_PatternExec::LoadBurstSetu_2", __FILE__, __LINE__, 0 );

        // Delay single row setup extraction and validation until the first request for single row
        // execution, then do extraction/validation for all possible rows to avoid the validation
        // overhead between single row executions in a search or shmoo algorithm.  This is an
        // optimization to avoid possibly unnecessary handling of individual patterns at ExecPrep time.
        if (execIdx > 0 && _burstSetups.size() == 1) {
            _burstSetups.resize(_numRowsInBurst+1);
            for (int patRow = 0; patRow < _numRowsInBurst; patRow++) {
                UTLPatternSupport patSupport = GetPatternFromBurstLoader(patRow);
                UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
                for (dsIter.Begin(); !dsIter.End();++dsIter) {
                    DMD_PatternLV* patLV = GetPatLV(*dsIter, patSupport);  // will be NULL if this slice has no D96 pins
                    if (patLV) {
                        if (!createBurstSetupForPatternRange(_burstSetups[patRow+1], *dsIter, patRow, patRow)) {
                           status = false;
                        }
                    }
                }
            }
        }
    }

    {
        Region_Timer rt( "DMD_PatternExec::LoadBurstSetu_3", __FILE__, __LINE__, 0 );

        // We put this function here because DSP send(s) and capture could have been 
        // changed between the executions of the same burst
        int patRow = 0;
        if (execIdx > 0)
            patRow = execIdx -1;
        UTLPatternSupport patSupport = GetPatternFromBurstLoader(patRow);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for (dsIter.Begin(); !dsIter.End();++dsIter) {
            DMD_PatternLV* patLV = GetPatLV(*dsIter, patSupport);  // will be NULL if this slice has no D96 pins
            if (patLV) {
                SliceSetup *sliceSetup = GetBurstSliceSetup(_burstSetups[execIdx].digSliceSetup, patLV->GetPatternLVId());
                if (sliceSetup)
                    status &= updateBurstSetupWithDspControlInfo(sliceSetup);
            }
        }
    }

    if (status == true) {
        if (_debugPrint)
            printf("  setting up hardware for pattern row %d\n", execIdx-1);

        DMD_PatExecMgr* patExecMgr = DMD_PatExecMgr::Instance();
        bool burstChanged = (_burstId != patExecMgr->getActiveBurstId() || execIdx != patExecMgr->getActiveBurstExecId());
        status &= loadSetupToHardware(_burstSetups[execIdx], burstChanged, _burstId, execIdx, false);

        if (burstChanged == true && status == true) {
            patExecMgr->setActiveBurstId(_burstId);
            patExecMgr->setActiveBurstExecId(execIdx);
        }
    }
    return status;
} // DMD_PatternExec::LoadBurstSetup

bool DMD_PatternExec::LoadSlotCalBurstSetup()
{
    Region_Timer rt( "DMD_PatternExec::LoadSlotCalBurstSetup()", __FILE__, __LINE__, 0 );

    if (_debugPrint) {
        printf("DMD_PatternExec::LoadSlotCalBurstSetup - Pattern Burst \"%s\"\n", (const char *)(_burstExecSupport.GetFullName()));
    }

    bool status = true;
    // if executing all rows, a -1 is returned
    int const patRow = 0;
    int const numRowsInBurst = 1;

    int execIdx = patRow + 1;
    {
    Region_Timer rt( "DMD_PatternExec::LoadSlotCalBurstSetup_2", __FILE__, __LINE__, 0 );

    // Delay single row setup extraction and validation until the first request for single row
    // execution, then do extraction/validation for all possible rows to avoid the validation
    // overhead between single row executions in a search or shmoo algorithm.  This is an
    // optimization to avoid possibly unnecessary handling of individual patterns at ExecPrep time.
    if (execIdx > 0) {
        _burstSetups.resize(numRowsInBurst+1);
        for (int patRow = 0; patRow < numRowsInBurst; patRow++) {
            {
                {
                    UTLDigitalSlice dpin96Slice;
                    if (!createBurstSetupForSlotCal(_burstSetups[patRow+1], dpin96Slice)) {
                        status = false;
                    }
                }
            }
    }
    }
    }

    if (status == true) {
        if (_debugPrint)
            printf("  setting up hardware for pattern row %d\n", execIdx-1);

        DMD_PatExecMgr* patExecMgr = DMD_PatExecMgr::Instance();
        bool burstChanged = true;  // always true for slot cal
        status &= loadSetupToHardware(_burstSetups[execIdx], burstChanged, _burstId, execIdx, true);

        if (burstChanged == true && status == true) {
            patExecMgr->setActiveBurstId(_burstId);
            patExecMgr->setActiveBurstExecId(execIdx);
        }
    }
    return status;
} // DMD_PatternExec::LoadSlotCalBurstSetup

// validates and extracts setup data for an entire burst execution into _burstSetups[0]
bool DMD_PatternExec::createSetupForEntireBurst()
{
    if (_debugPrint)
        printf("  createSetupForEntireBurst()\n");

    char errMsg[1000];

    // destroy all BurstSetups from a prior pattern burst setup
    _burstSetups.clear();
    _burstSetups.resize(1);

    // start with patRow zero
    UTLPatternSupport patSupport = GetPatternFromBurstLoader(0);
    UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
    for (dsIter.Begin(); !dsIter.End();++dsIter) {
        DMD_PatternLV* patLV = GetPatLV(*dsIter, patSupport);  // will be NULL if this slice has no D96 pins
        if (patLV) {
            if (!createBurstSetupForPatternRange(_burstSetups[0], *dsIter, 0, _numRowsInBurst-1)) {
                return false;
            }
        }
    }

    return true;
} // createSetupForEntireBurst()

// validates and extracts setup data for a range of pattern rows into a supplied burstSetup
bool DMD_PatternExec::createBurstSetupForPatternRange(BurstSetup& burstSetup, const UTLDigitalSlice& digSlice,
    unsigned int fromPatRow, unsigned int toPatRow)
{
    Region_Timer rt( "DMD_PatternExec::createBurstSetupForPatternRange()", __FILE__, __LINE__, 0 );
    DMD_PatternAllocator* patAlloc = DMD_PatternAllocator::Instance();

    if (_debugPrint) {
        printf("  createBurstSetupForPatternRange(%d, %d), patterns:", fromPatRow, toPatRow);
        for (int patRow = fromPatRow; patRow <= toPatRow; patRow++) {
            printf(" %s", (const char *)(_burstExecSupport.GetPattern(patRow).GetName()));
        }
        printf("\n");
    }

    if (toPatRow < fromPatRow || toPatRow >= _numRowsInBurst)
        return false;

    bool status = true;
    char errMsg[1000];

    // if scan is used, get the scan start address for the burst
    unsigned int scanStartAddr = 0xffffffff;
    unsigned int scanOffset = 0;
    if (_scanConfigId >= 0) {
        for (int patRow = fromPatRow; patRow <= toPatRow; patRow++) {
            UTLPatternSupport patSupport = GetPatternFromBurstLoader(patRow);
            DMD_PatternLV* patLV = GetPatLV(digSlice, patSupport);
            if (patLV) {
                scanStartAddr = patAlloc->GetScanAddr(patLV->GetPatternLVId());
            if (scanStartAddr != 0xffffffff) {
                break;
            }
        }
    }
    }

    // TODO: Who verify that data ratios are the same for each pin
    // across multiple patterns.
    // Assuming they are the same, we can use the same iterator for all rows.
    UTLPatternSupport fromPatSupport = GetPatternFromBurstLoader(fromPatRow);
    UTLPatternSupport toPatSupport = GetPatternFromBurstLoader(toPatRow);
    burstSetup._patRow = fromPatRow;

    DMD_PatternLV* toPatLV = GetPatLV(digSlice, toPatSupport);
    DMD_PatternLV* fromPatLV = GetPatLV(digSlice, fromPatSupport);
    if (toPatLV == NULL || fromPatLV == NULL)
        return false;

    int fromPatternLVId = fromPatLV->GetPatternLVId();
    int toPatternLVId = toPatLV->GetPatternLVId();

    unsigned int startAddr;
    unsigned int stopAddr;
    if (_burstExecSupport.GetFlags(fromPatRow) & UTL_PB_ROW_HAS_ENTRY_LABEL) {
        D96_Plid pLid(digSlice, _burstExecSupport.GetEntryLabel(fromPatRow));
        startAddr = patAlloc->GetVMCAddr(fromPatternLVId) + pLid.GetStartVector();
    }
    else {
        startAddr = patAlloc->GetVMCAddr(fromPatternLVId);
    }

    if (_burstExecSupport.GetFlags(toPatRow) & UTL_PB_ROW_HAS_EXIT_LABEL) {
        D96_Plid pLid(digSlice, _burstExecSupport.GetExitLabel(toPatRow));
        stopAddr =  patAlloc->GetVMCAddr(toPatternLVId) + pLid.GetEndVector();
    }
    else {
        stopAddr = patAlloc->GetVMCAddr(toPatternLVId) + toPatLV->GetPatternSize() - 1;
    }

    int sourceOffset =0;
    std::string microInstr;
    bool stopInstr = false;
    bool LastVecHasMicroInst = toPatLV->AddressContainsMicroInstr(stopAddr, stopInstr, sourceOffset, microInstr);
    if (LastVecHasMicroInst && stopInstr== false) {
        std::stringstream ss;
        std::string burstName = (const char*)_burstExecSupport.GetFullName();
        std::string patName = toPatLV->GetName();
        if (microInstr == std::string("ScanVector")) 
            ss << "D96: Error detected in burst " <<  burstName << ". The burst cannot end on a scan vector. The burst \'" << burstName <<"\' ends on Pattern \'" << patName << "\' at offset " << sourceOffset << " which is a scan vector. Burst \'"<< burstName <<"\' will not be executed.";
        else
            ss << "D96: Error detected in burst " <<  burstName << ". No micro-instructions except Stop_Idle are allowed on the last vector of the burst. The burst \'" << burstName <<"\' ends on Pattern \'" << patName << "\' at offset " << sourceOffset << " which contains the \'" << microInstr << "\' micro-instuction. Burst \'"<< burstName <<"\' will not be executed.";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, ss.str().c_str());
        status = false;
    }

    int stopTiPatId = _burstLoader.GetPattern(toPatRow).GetID();

    // verify stop location is not before start location
    if (stopAddr < startAddr) {
        std::stringstream ss;
        ss << "D96: Stop address (" << stopAddr << ") is before Start address (" << startAddr << ") in Burst \"" << _burstExecSupport.GetFullName() << "\".";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str());
        status = false;
    }

    int stopOnCount = _burstExecSupport.GetStopOnCount(digSlice);

    SliceSetup *sliceSetup = new SliceSetup();
    burstSetup.digSliceSetup.insert(make_pair(fromPatternLVId, sliceSetup));
    sliceSetup->_digSlice = digSlice;
    sliceSetup->_fromPatLVId = fromPatternLVId;
    sliceSetup->_toPatLVId = toPatternLVId;
    sliceSetup->_startAddr = startAddr;
    sliceSetup->_stopAddr = stopAddr;
    sliceSetup->_stopTiPatId = stopTiPatId;
    sliceSetup->_scanStartAddr = scanStartAddr;
    sliceSetup->_scanOffset = scanOffset;
    sliceSetup->_stopOnCount = stopOnCount;

    // Create Omni sequencer instruction list, including those to support match repeats.
    // Also builds a list of match vector addresses which are used to mask fails on match vectors.
    //
    // The processing of match-related instructions proceeds through all patterns in the
    // burst, but terminates as soon as a user STOP instruction is found between the burst
    // start and stop addresses.
    std::vector<OmniSeqInstr *> omniInstrList;
    omniInstrList.push_back(new OmniSeqInstr(OmniFirstIncrement, sliceSetup->_stopOnCount));  // add initial Omni start instruction
    bool terminateMatchHandling = false;
    //bool matchFound = false;

    for (int patRow = fromPatRow; patRow <= toPatRow; patRow++) {  // traverse all burst patterns, handle matches
        UTLPatternSupport patSupport = GetPatternFromBurstLoader(patRow);
        DMD_PatternLV* patLV = GetPatLV(digSlice, patSupport);
        if (patLV) {
            int patLVId = patLV->GetPatternLVId();

            sliceSetup->_maskedMatchVectors.clear();
        // if pattern has match repeats, insert Omni instructions to support them
            unsigned int numMatchVectors = patLV->GetNumMatchVectors();
        if (numMatchVectors > 0) {
                unsigned int loadAddr = patAlloc->GetVMCAddr(patLVId);

            // Find pattern-relative offset of the first STOP instruction within this pattern that
            // is also within the burst start/stop addresses.  Assumes offsets in GlobalData
            // are in ascending order.
            int stopDestOffset = -1;
                unsigned int numStopVectors = patLV->GetNumStopVectors();
            for (int stopIdx = 0; stopIdx < numStopVectors; stopIdx++) {
                    patLV->GetStopVectorInfo(stopIdx, stopDestOffset);
                int stopInstrAddr = stopDestOffset + loadAddr;
                    if (stopInstrAddr >= sliceSetup->_startAddr && stopInstrAddr <= sliceSetup->_stopAddr) {
                    break;
                }
                stopDestOffset = -1;
            }

            int matchDestOffset, matchRepeatCount;
            for (int matchIdx = 0; matchIdx < numMatchVectors; matchIdx++) {
                    patLV->GetMatchVectorInfo(matchIdx, matchDestOffset, matchRepeatCount);

                // Only consider match repeats between the burst start and stop addresses.
                // If the match repeat is exactly on the stop address, it is not executed.
                int matchAddr = matchDestOffset + loadAddr;
                    if (matchAddr >= sliceSetup->_startAddr && matchAddr < sliceSetup->_stopAddr) {
                    // terminate Omni match instruction handling for all patterns in the burst
                    // as soon as a STOP instruction is found before a match repeat in any pattern
                    if (stopDestOffset >= 0 && stopDestOffset < matchDestOffset) {
                        terminateMatchHandling = true;
                        break;
                    }
                    omniInstrList.push_back(new OmniSeqInstr(OmniMatchRepeat, -1, matchRepeatCount));
                    omniInstrList.push_back(new OmniSeqInstr(OmniAfterMatchIncrement));
                        sliceSetup->_maskedMatchVectors.push_back(matchAddr);
                    //matchFound = true;
                }
            }
            if (terminateMatchHandling)
                break;

                if (sliceSetup->_stopOnCount > 0 && sliceSetup->_maskedMatchVectors.size() > 0) {
                    std::stringstream ss;
                    ss << "D96: Can't use StopOnCount for bursts containing match loops in Burst \"" << _burstExecSupport.GetFullName() << "\".";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str());
                    status = false;
                }
            } // if (numMatchVectors > 0) ...
        } // if (patLV) ..
    } // for (int patRow ....

    // add Omni stop instruction
    omniInstrList.push_back(new OmniSeqInstr(OmniUnConditionalIncStop));

    // convert Omni instruction list to a loadable image as required by the Diamond services layer driver
    int numSeqInstr = omniInstrList.size();
    unsigned int* omniSeqImage = new unsigned int[OmniInstrSize * numSeqInstr];
    for (int i = 0; i < OmniInstrSize; i++) {
        for (int j = 0; j < numSeqInstr; j++) {
            omniSeqImage[i * numSeqInstr + j] = omniInstrList[j]->_omniInstruction[i];
        }
    }
    sliceSetup->_omniSeqImage = omniSeqImage;
    sliceSetup->_numSeqInstr = numSeqInstr;

    int jump_slot = FIRST_JMP_SLOT; // available slots for DPIN96 are 4, 5, 6, and 7
    for (int patRow = fromPatRow; patRow <= toPatRow; patRow++) {
        UTLPatternSupport patSupport = GetPatternFromBurstLoader(patRow);
        DMD_PatternLV *patLV = GetPatLV(digSlice, patSupport);
        UTLSrcPatVarSupport patVarSupport = patSupport.GetSourcePatternVar(digSlice);

        if (patLV && patVarSupport.Valid()) {
            int patLVId = patLV->GetPatternLVId();
            int numRefs = patVarSupport.GetNumMicroInstrRefs();
            int phy_addr = patLV->GetPhysicalAddress();
            for (int ii=0; ii<numRefs; ii++) {
                int fromOffset = 0;
                int toOffset = 0;
                const char* refName = NULL;
                UTL_MicroRefType refType;

                UTLSrcPatVarSupport resolvedPat = patVarSupport.GetMicroInstrRef(ii, refName, fromOffset, toOffset,  refType);
                if (resolvedPat.Valid() == true && (refType == UTL_MICRO_REF_JMP || refType == UTL_MICRO_REF_JSR || refType == UTL_MICRO_REF_ENDLOOP_CPU)) {
                    UTLPatternSupport toPatSupport = resolvedPat.GetParent();
                    DMD_PatternLV* toPatLV = GetPatLV(digSlice, toPatSupport);
                    if (toPatLV) {
                        sliceSetup->_jumpTableSlot.push_back (jump_slot);
                        sliceSetup->_jumpTableFromAddr.push_back (phy_addr + fromOffset - 1);
                        sliceSetup->_jumpTableToAddr.push_back (toPatLV->GetPhysicalAddress() + toOffset);
                        jump_slot++;
                    }
                } // if (resolvedPat.Valid() ...
            } // for (int ii=0; ii<numRefs; ii++)
            status &= VerifyJumpSlots(sliceSetup, digSlice, fromPatRow, toPatRow);
            if (_debugPrint)
                BurstSetupDebugPrint(burstSetup, stdout, 0);
        }
    } // for (int patRow = fromPatRow ...

    std::vector<OmniSeqInstr *>::iterator iter;
    for(iter =  omniInstrList.begin(); iter != omniInstrList.end(); ++iter)
    {
        delete *iter;
    }
    omniInstrList.clear();

    return status;
} // createBurstSetupForPatternRange()


// Validates and extracts setup data for a range of pattern rows into a
// supplied burstSetup.  This is a simplified version of
// createBurstSetupForPatternRange for use with Slot Cal.  It does not handle
// scan, match loops, nor DSP send/receive, and there can be only one pattern
// row (i.e. one entry in the segment order table).
bool DMD_PatternExec::createBurstSetupForSlotCal(BurstSetup& burstSetup, const UTLDigitalSlice& digSlice)
{
    const int fromPatRow = 0;
    const int toPatRow = 0;
    const int numRowsInBurst = 1;
    Region_Timer rt( "DMD_PatternExec::createBurstSetupForSlotCal()", __FILE__, __LINE__, 0 );
    DMD_PatternAllocator* patAlloc = DMD_PatternAllocator::Instance();

    if (toPatRow < fromPatRow || toPatRow >= numRowsInBurst)
        return false;

    bool status = true;
    char errMsg[1000];

    // TODO: Who verify that data ratios are the same for each pin
    // across multiple patterns.
    // Assuming they are the same, we can use the same iterator for all rows.
    burstSetup._patRow = fromPatRow;

    int const fromPatternLVId = 0;
    int const toPatternLVId = 0;

    // Always the same pattern for slot cal, and always loaded at the same
    // location in vector memory (0 thru 7).
    unsigned int const startAddr = 0;
    unsigned int const stopAddr = 15;  // LoadSetupToHardware will place an EXIT opcode here.

    // TODO:  Not sure what this is for.  Set to 0 in the meantime.
    int const stopTiPatId = 0;

    // verify stop location is not before start location
    if (stopAddr < startAddr) {
        std::stringstream ss;
        ss << "D96: Stop address (" << stopAddr << ") is before Start address (" << startAddr << ") in Burst \"" << _burstExecSupport.GetFullName() << "\".";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str());
        status = false;
    }

    SliceSetup *sliceSetup = new SliceSetup();
    burstSetup.digSliceSetup.insert(make_pair(fromPatternLVId, sliceSetup));
    sliceSetup->_digSlice = digSlice;
    sliceSetup->_fromPatLVId = fromPatternLVId;
    sliceSetup->_toPatLVId = toPatternLVId;
    sliceSetup->_startAddr = startAddr;
    sliceSetup->_stopAddr = stopAddr;
    sliceSetup->_stopTiPatId = stopTiPatId;
    sliceSetup->_scanStartAddr = 0;
    sliceSetup->_scanOffset = 0;
    sliceSetup->_stopOnCount = 0;

    // Create Omni sequencer instruction list.
    std::vector<OmniSeqInstr *> omniInstrList;
    omniInstrList.push_back(new OmniSeqInstr(OmniFirstIncrement, sliceSetup->_stopOnCount));  // add initial Omni start instruction

    // add Omni stop instruction
    omniInstrList.push_back(new OmniSeqInstr(OmniUnConditionalIncStop));

    // convert Omni instruction list to a loadable image as required by the Diamond services layer driver
    int numSeqInstr = omniInstrList.size();
    unsigned int* omniSeqImage = new unsigned int[OmniInstrSize * numSeqInstr];
    for (int i = 0; i < OmniInstrSize; i++) {
        for (int j = 0; j < numSeqInstr; j++) {
            omniSeqImage[i * numSeqInstr + j] = omniInstrList[j]->_omniInstruction[i];
        }
    }
    sliceSetup->_omniSeqImage = omniSeqImage;
    sliceSetup->_numSeqInstr = numSeqInstr;

#if 0
    int jump_slot = FIRST_JMP_SLOT; // available slots for DPIN96 are 4, 5, 6, and 7
    for (int patRow = fromPatRow; patRow <= toPatRow; patRow++) {
        if (1) {
            int const numRefs = 1;
            // TODO:  phy_addr could be 6, if it refers to the pre-fetch
            // vector address.
            int const fromAddr = 7;   // patLV->GetPhysicalAddress();
            int const toAddr   = 0;   // patLV->GetPhysicalAddress();
            for (int ii=0; ii<numRefs; ii++) {
                int fromOffset = 0;
                int toOffset = 0;
                const char* refName = NULL;
                UTL_MicroRefType refType;
                int refStatus = 0;

                if (1) {
                    sliceSetup->_jumpTableSlot.push_back (jump_slot);
                    sliceSetup->_jumpTableFromAddr.push_back (fromAddr + fromOffset - 1);
                    sliceSetup->_jumpTableToAddr.push_back (toAddr + toOffset);
                    jump_slot++;
                }
            } // for (int ii=0; ii<numRefs; ii++)
            status &= VerifyJumpSlots(sliceSetup, digSlice, fromPatRow, toPatRow);
            if (_debugPrint)
                BurstSetupDebugPrint(burstSetup, stdout, 0);
        }
    } // for (int patRow = fromPatRow ...
#endif

    std::vector<OmniSeqInstr *>::iterator iter;
    for(iter =  omniInstrList.begin(); iter != omniInstrList.end(); ++iter)
    {
        delete *iter;
    }
    omniInstrList.clear();

    return status;
} // createBurstSetupForSlotCal()

void DMD_PatternExec::BurstSetupDebugPrint(BurstSetup& burstSetup, FILE* file, int indent)
{
//    fprintf (fout, "%s******DebugDump of SyncRefUsage****** \n",  EV_NS(ev_Indent(indent)));

    UTLPatternSupport patSupport = GetPatternFromBurstLoader(burstSetup._patRow);
    UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
    for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
        DMD_PatternLV *patLV = GetPatLV(*dsIter, patSupport);  // will be NULL if this slice has no D96 pins
        if (patLV) {
            int patLVId = patLV->GetPatternLVId();

            SliceSetup *sliceSetup = GetBurstSliceSetup(burstSetup.digSliceSetup, patLVId);
            if (sliceSetup == NULL)
                return;

            fprintf( file, "%s    Digital Slice: LVId %d DomainId %d DataRatio %d DomainName - %s\n",  EV_NS(ev_Indent(indent)),
                   patLVId, (*dsIter).GetDomainId(), (*dsIter).GetDataRatio(), (const char *)(*dsIter).GetDomainName());
            fprintf( file, "%s    VMC start address: %d (0x%x)\n",  EV_NS(ev_Indent(indent)),  sliceSetup->_startAddr, sliceSetup->_startAddr);
            fprintf( file, "%s    VMC stop address: %d (0x%x)\n",  EV_NS(ev_Indent(indent)),  sliceSetup->_stopAddr, sliceSetup->_stopAddr);
            fprintf( file, "%s    VMC scan address: %ld (0x%lx)\n",  EV_NS(ev_Indent(indent)),  sliceSetup->_scanStartAddr, sliceSetup->_scanStartAddr);
            fprintf( file, "%s    VMC scan offset: %d (0x%x)\n",  EV_NS(ev_Indent(indent)),  sliceSetup->_scanOffset, sliceSetup->_scanOffset);
            fprintf( file, "%s    stopOnCount: %d\n",  EV_NS(ev_Indent(indent)),  sliceSetup->_stopOnCount);
            fprintf( file, "%s    Omni Instructions:\n", EV_NS(ev_Indent(indent)));

        int ii;
            for (ii = 0; ii < sliceSetup->_numSeqInstr; ii++) {
                fprintf( file, "%s       ", EV_NS(ev_Indent(indent)));
            for (int jj = 0; jj < OmniInstrSize; jj++) {
                    fprintf( file, " %08x", sliceSetup->_omniSeqImage[jj * sliceSetup->_numSeqInstr + ii]);	// 32_to_64_porting
            }
                fprintf( file, "\n");
        }

            fprintf( file, "%s    JumpTableIndex size: %zd\n",  EV_NS(ev_Indent(indent)),  sliceSetup->_jumpTableSlot.size()); // 32_to_64_porting
            for (ii=0; ii<sliceSetup->_jumpTableSlot.size(); ii++)
                fprintf( file, "%s      JumpTableIndex[%d]: %d\n",  EV_NS(ev_Indent(indent)),  ii, sliceSetup->_jumpTableSlot[ii]);

            fprintf( file, "%s    JumpTableFromAddr size: %zd\n",  EV_NS(ev_Indent(indent)),  sliceSetup->_jumpTableFromAddr.size()); // 32_to_64_porting
            for (ii=0; ii<sliceSetup->_jumpTableFromAddr.size(); ii++) {
                int tmp = sliceSetup->_jumpTableFromAddr[ii];
                fprintf( file, "%s      JumpFromAddr[%d]: %d (0x%08x)\n",  EV_NS(ev_Indent(indent)),  ii, tmp, tmp);
            }

            fprintf( file, "%s    JumpTableToAddr size: %zd\n",  EV_NS(ev_Indent(indent)),  sliceSetup->_jumpTableToAddr.size()); // 32_to_64_porting
            for (ii=0; ii<sliceSetup->_jumpTableToAddr.size(); ii++) {
                int tmp = sliceSetup->_jumpTableToAddr[ii];
                fprintf( file, "%s      JumpToAddr[%d]: %d (0x%08x)\n",  EV_NS(ev_Indent(indent)),  ii, tmp, tmp);
            }
        } // if (patLV)
    } // for
}

bool DMD_PatternExec::VerifyJumpSlots(SliceSetup *sliceSetup, const UTLDigitalSlice& digSlice, unsigned int fromPatRow, unsigned int toPatRow)
{
    bool status = true;

    if (sliceSetup->_jumpTableSlot.size() > NUM_JMP_SLOTS) {
        char buff1[2048];
        sprintf(buff1, "\nOnly %d JMP micro-instructions are allowed per pattern burst using Diamond digital. Pattern burst %s contains %zd.", NUM_JMP_SLOTS, (const char *) _burstExecSupport.GetFullName(), sliceSetup->_jumpTableSlot.size()); // 32_to_64_porting

        fprintf(stdout, "%s\n\n", buff1);
        fprintf(stdout, "  Pattern                                             JMP Location  \n");
        fprintf(stdout, "  --------------------------------------------------  ------------  \n");
        for (int patRow = fromPatRow; patRow <= toPatRow; patRow++) {
            UTLPatternSupport patSupport = _burstExecSupport.GetPattern(patRow);
            DMD_PatternLV* patLV = GetPatLV(digSlice, patSupport);
            UTLSrcPatVarSupport patVarSupport = patSupport.GetSourcePatternVar(digSlice);
            int numRefs = 0;

            if (patLV && patVarSupport.Valid()) {
                numRefs = patVarSupport.GetNumMicroInstrRefs();
                int j = 0;
                for (int ii = 0; ii < numRefs; ii++) {
                    // TODO - GetJmpData API needs porting from Model Support to driver
                    unsigned int to_pid; // = pat.GetJmpData (ii, fromOffset, toOffset);
                    int fromOffset = 0;
                    int toOffset = 0;
                    const char* refName = NULL;
                    UTL_MicroRefType refType;

                    UTLSrcPatVarSupport resolvedPat = patVarSupport.GetMicroInstrRef(ii, refName, fromOffset, toOffset,  refType);
                    if (resolvedPat.Valid() == true && (refType == UTL_MICRO_REF_JMP || refType == UTL_MICRO_REF_JSR)) {
                        UTLPatternSupport toPatSupport = resolvedPat.GetParent();
                        DMD_PatternLV* toPatLV = GetPatLV(digSlice, toPatSupport);
                        if (toPatLV) {
                            if (j == 0)
                                fprintf(stdout, "  %-50s  %12d\n", patVarSupport.GetName().c_str(), fromOffset);
                            else
                                fprintf(stdout, "  %-50s  %12d\n", " ", fromOffset);
                            j++;
                        }
                    }
                } // for (int ii=0; ...
            } // if (patLV ...
        }

        char buff2[2048];
        sprintf(buff2, "D96: See transcript for additional details.\n");
        strcat(buff1, buff2);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, buff1);
        status = false;
    }
    return status;
}

unsigned int DMD_PatternExec::
GetJumpTableSizeForSlice(const UTLDigitalSlice& slice)
{
    unsigned int jmpTableSize = 0;
    int patRow = _burstExecSupport.GetPatternRow(); // patRow = -1 if no pattern row selected
    patRow = (patRow < 0) ? 0 : patRow;
    UTLPatternSupport patSupport = GetPatternFromBurstLoader(patRow);
    UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
    for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
        if(*dsIter != slice)
            continue;
        DMD_PatternLV* patLV = GetPatLV(slice, patSupport); // will be NULL if this slice has no D96 pins
        if (patLV) {
            if(_burstSetups.size() >= patRow+1) {
                SliceSetup *sliceSetup = GetBurstSliceSetup(_burstSetups[patRow].digSliceSetup, patLV->GetPatternLVId());
                if(sliceSetup != NULL) {
                    jmpTableSize = sliceSetup->_jumpTableSlot.size();
                    break;
                }
            }
        }
    }
    return jmpTableSize;    
}

// load burst setup to hardware
bool DMD_PatternExec::loadSetupToHardware(const BurstSetup & burstSetup, bool burstChanged, int burstId, int execIdx, bool isSlotCal)
{
    Region_Timer rt( "DMD_PatternExec::loadSetupToHardware()", __FILE__, __LINE__, 0 );
    DMD_PE_ConcurrentCache * pecc = pe_cache();
    if (_debugPrint)
        printf("  DMD_PatternExec::loadSetupToHardware() - burst: \"%s\" burstId: %x\n", (const char *) (_burstExecSupport.GetFullName()), burstId);

    try {
        bool status = true;
        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
        CSCPT_SeqBufDPIN96 seqBuf;
        CSCPT_SeqBufDPIN96* seqBufPtr = NULL;

        // If burst doesn't contain scan, we need to clear last loaded scan setup.
        // In case there are DSP references in the pattern but they have not been started
        std::set<int> lastLoadedScanSetups;
        bool scanOnThisSegmentChanged = instrMgr->hasScanOnThisSegmentChanged(_scanConfigId, lastLoadedScanSetups);
        if (scanOnThisSegmentChanged) {
            for (std::set<int>::const_iterator itr = lastLoadedScanSetups.begin(); itr != lastLoadedScanSetups.end(); ++itr) {
                DMD_ScanSetup *last_scan_setup = DMD_ScanSetup::GetScanSetup(*itr);
                if (last_scan_setup) {
                    last_scan_setup->UnloadScanConfigMap(); // erase last setup from HW
                }
            }
        }

        // if burst is different from the last one executed, perform full hardware setup;
        // OR if old scan setup has been cleared, and this burst has a scan config, it needs to be set up
        // TODO: does this take into account the RTVFlags?
        if (burstChanged || scanOnThisSegmentChanged) {
            // if burst contains scan, load the scan configuration map to hardware
            if (_scanConfigId >= 0) {
                DMD_ScanSetup *scan_setup = DMD_ScanSetup::GetScanSetup(_scanConfigId);
                if (scan_setup != NULL) {
                    if (!scan_setup -> Execute()) {
                        status = false;
                    }
                }
            }

            // Remove all modified VMC instructions and inserted ignore fail or capture regions from a prior execution.
            // Must be done before calling saveMatchLoops() below, so that the previous match loop data is still
            // in effect.
            removeAllVMCModifications();
            // Remove any Stop instructions inserted into the patterns of this thread by another burstId (setup).
            removeBurstPatternChanges(burstId, execIdx);

            DigSliceSetupMap::const_iterator sliceItr(burstSetup.digSliceSetup.begin());
            for (; sliceItr != burstSetup.digSliceSetup.end(); ++sliceItr) {
                SliceSetup* sliceSetup = sliceItr->second;
                if (sliceSetup != NULL) {
                    // insert STOP and optional TRIGGER instructions in VMC memory
                    if (!DMD_PatternChanges::modifyPatternInstruction(sliceSetup->_stopAddr, CSC::DMD::Exit, 1, sliceSetup->_stopTiPatId, burstId, execIdx))
                        status = false;

                    // load JMP instructions in VMC memory
                    for (int ii = 0; ii < sliceSetup->_jumpTableSlot.size(); ii++) {
                        int jumpInstr = (((sliceSetup->_jumpTableSlot[ii] & 0x7) << 28) | (sliceSetup->_jumpTableToAddr[ii] & 0xffffff));
                        if (!modifyVMCInstruction(sliceSetup->_jumpTableFromAddr[ii], CSC::DMD::Jump, jumpInstr))
                            status = false;
                    }

                    // record match vector locations in the Diamond services layer so they are masked during fail capture
                    map<csc::VecMemAddr, csc::UINT32> matchVectors;
                    csc::VecMemAddr matchAddr;
                    int nMatchVectors = sliceSetup->_maskedMatchVectors.size();
                    for (int i = 0; i < nMatchVectors; i++) {
                        matchAddr = sliceSetup->_maskedMatchVectors[i];
                        matchVectors[matchAddr] = 0; // always use 0 for map value; it's unused
                    }
                    instrMgr->saveMatchLoops(matchVectors);

                    // if an Omni sequencer image is provided, create an Omni sequencer buffer
                    if (sliceSetup->_omniSeqImage != NULL && sliceSetup->_numSeqInstr > 0) {
                        seqBuf.init(sliceSetup->_startAddr, sliceSetup->_numSeqInstr);
                        seqBuf.setRawBuf((char *) sliceSetup->_omniSeqImage);
                        seqBufPtr = &seqBuf;
                    }

                } // if (sliceSetup != NULL )
            } // for (int sliceIndex = 0; sliceIndex < maxSliceIndex; sliceIndex++)
        } // if (burstChanged)

        // Remove any previous data capture bits from VMC memory.  This must be done every time since this code
        // is executed by several user APIs that control the capture mode (and possibly insert capture regions),
        // even though the thread setup has not changed.  If no capture regions have been inserted, no writes will
        // be done to VMC memory.
        removeCaptureRegions();

        DigSliceSetupMap::const_iterator sliceItr(burstSetup.digSliceSetup.begin());
        for (; sliceItr != burstSetup.digSliceSetup.end(); ++sliceItr) {
            SliceSetup* sliceSetup = sliceItr->second;
            if (sliceSetup != NULL) {

                instrMgr->setDCMCaptureStartAddress(sliceSetup->_startAddr);

                // set the ignore fail count value if the Pattern Sequence setup contains an Ignore Count
                //   and the burst execution mode specifies defaulting to the value in the Pattern Sequence
                //

                // set the ignore fail count value if the Pattern Sequence setup contains an Ignore Count
                //   and the burst execution mode specifies defaulting to the value in the Pattern Sequence
                if ((_rtvFlags & UTL_PB_IGNCNT_CHANGE) || _needInitSetIgnoreFailCountEnable) {
                    int ignoreFailCount = _burstExecSupport.GetIgnoreCount(sliceSetup->_digSlice);

                    instrMgr->setIgnoreFailCountEnable(ignoreFailCount > 0);
                    if (ignoreFailCount > 0) {
                        instrMgr->setIgnoreFailCount(ignoreFailCount);
                    }
                    _needInitSetIgnoreFailCountEnable = false;
                }

                // load Omni image (if provided) and set start address into hardware
                csc::VecMemAddr captStartAddr = DMD_DigCaptMemMgr::getInstance()->getNextAvailAddr();
                instrMgr->setSeqStartAddress(sliceSetup->_startAddr, seqBufPtr, sliceSetup->_scanStartAddr, sliceSetup->_scanOffset, true, sliceSetup->_jumpTableSlot, sliceSetup->_jumpTableToAddr, captStartAddr);

                if (! isSlotCal) {
                    // call wfc manager to setup sites' resources
                    DMD_WFCManager::Instance()->SyncToActiveSites();
                }

                // record the burst start/stop addresses where they can be globally accessed later
                pecc->_lastBurstStartAddr = sliceSetup->_startAddr;
                pecc->_lastBurstStopAddr = sliceSetup->_stopAddr;
                pecc->_lastBurstScanStartAddr = sliceSetup->_scanStartAddr;
                pecc->_lastBurstJumpTableSlot = sliceSetup->_jumpTableSlot;
                pecc->_lastBurstJumpTableFromAddr = sliceSetup->_jumpTableFromAddr;
                pecc->_lastBurstJumpTableToAddr = sliceSetup->_jumpTableToAddr;

            }
        }

        return status;
    }
    catch (CSCFatalException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage("DMD_PatternExec::loadSetupToHardware", s);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
    }
    catch (CSCErrorException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage("DMD_PatternExec::loadSetupToHardware", s);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
    }
    catch (CSCException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage("DMD_PatternExec::loadSetupToHardware", s);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
    }
    catch (std::exception &e) {
        std::string s(e.what());
        exceptionMessage("DMD_PatternExec::loadSetupToHardware", s);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
    }
    return false;
} // loadSetupToHardware()

// set the VMC sequencer start address; called by CaptureTool
void DMD_PatternExec::setStartAddress(csc::VecMemAddr startAddr, csc::VecMemAddr captStartAddr)
{
    try {
    DMD_PE_ConcurrentCache * pecc = pe_cache();
        DMD_PatExecMgr::Instance()->setActiveBurstId(-1); // mark current burst setup of hardware as dirty
        CSCInstrumentManager::getIMInstance()->setSeqStartAddress(startAddr, NULL, pecc->_lastBurstScanStartAddr, pecc->_lastBurstScanOffset, true, pecc->_lastBurstJumpTableSlot, pecc->_lastBurstJumpTableToAddr, captStartAddr);
}
    UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// For each pattern in this thread, remove recorded VMC opcode/operand changes to the pattern if the
// burst for this burst is different from the burst used to make the VMC changes.  If burstId is -1,
// unconditionally remove all changes for the tread.  The burstId is a combination of the threadId
// and the pattern row number so that it is unique for each burst setup.
void DMD_PatternExec::
removeBurstPatternChanges(int burstId, int execIdx)
{
    // TODO: this may need to iterate through slices
    // printf("removeBurstPatternChanges(burstId = 0x%x)\n", (unsigned) burstId);
    int numRows = _burstLoader.GetNumPatterns();
    for (int row = 0; row < numRows; row++) {
        UTLPatternSupport patSup = _burstLoader.GetPattern(row);
        if (patSup.Valid()) {
            DMD_PatternChanges::removeConflictingPatternInstructions(patSup.GetID(), burstId, execIdx);
        }
    }
}

// ***************************************************************************************
//     DMD_PatternChanges class
// ***************************************************************************************

// singleton vector of pattern changes, indexed by patternId
DMD_PatternChanges::PtrVector<DMD_PatternChanges*> DMD_PatternChanges::_patternChanges;

// perform (and record) an opcode/operand modification at a VMC address
bool DMD_PatternChanges::
modifyPatternInstruction(csc::VecMemAddr addr, CSC::DMD::DPIN96VMCOpCode opcode, unsigned int operand)
{
    // only perform operation if requested change is not already present
    ModifiedPatternInstructionMap::iterator iter = _modifiedPatternInstructionMap.find(addr);
    if (iter == _modifiedPatternInstructionMap.end()) {

        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

        // get the current opcode/operand at the VMC address
        CSC::DMD::DPIN96VMCOpCode currentOpcode = CSC::DMD::Inc;
        csc::UINT32 currentOperand = 0;
        // CpuTickTime time1;
        instrMgr->getDPIN96VMCInstruction(addr, currentOpcode, currentOperand);
        // CpuTickTime time2;
        // std::cout << "    time: modifyPatternInstruction getDPIN96VMCInstruction() = " << SecondsValue(time2.time(time1)) << std::endl;

        // save current opcode/operand, then set the new values
        OpcodeOperand instructionPair(currentOpcode, currentOperand);
        _modifiedPatternInstructionMap[addr] = instructionPair;
        // CpuTickTime time3;
        instrMgr->setDPIN96VMCInstruction(addr, opcode, operand);
        // CpuTickTime time4;
        // std::cout << "    time: modifyPatternInstruction setDPIN96VMCInstruction() = " << SecondsValue(time4.time(time3)) << std::endl;

        if (DMD_PatternExec::_debugPrint)
            printf("  modifyPatternInstruction(): replaced old opcode/operand: %d/%u with new opcode/operand: %d/%u at address 0x%" __PRI64_PREFIX "x\n",
                currentOpcode, currentOperand, opcode, operand, addr);		// 32_to_64_porting

    }
    return true;
}

// Perform (and record) a VMC opcode/operand modification for a given patternId and burstId.  (Static method)
bool DMD_PatternChanges::
modifyPatternInstruction(csc::VecMemAddr addr, CSC::DMD::DPIN96VMCOpCode opcode, unsigned int operand, int patternId, int burstId, int execIdx)
{
    if (patternId >= 0) {
        if (patternId >= _patternChanges.size()) {
            _patternChanges.resize(patternId + 1, NULL);
        }
        DMD_PatternChanges* changes = _patternChanges[patternId];
        if (changes == NULL) {
            changes = new DMD_PatternChanges;
            _patternChanges[patternId] = changes;
        }
        changes->_burstId = burstId;
        changes->_execIdx = execIdx;
        // printf("modifyPatternInstruction() for PatId %d, burstId 0x%x\n", patternId, burstId);
        return changes->modifyPatternInstruction(addr, opcode, operand);
    }
    return false;
}

// Remove all recorded VMC opcode/operand modifications for a given pattern.
void DMD_PatternChanges::
removeModifiedPatternInstructions()
{
    if (! _modifiedPatternInstructionMap.empty()) {

        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
        for (ModifiedPatternInstructionMap::iterator iter = _modifiedPatternInstructionMap.begin(); iter != _modifiedPatternInstructionMap.end(); ++iter) {

            // restore saved opcode/operand in VMC memory
            csc::VecMemAddr addr = iter->first;
            CSC::DMD::DPIN96VMCOpCode opcode = (iter->second).first;
            unsigned int operand = (iter->second).second;
            // CpuTickTime time1;
            instrMgr->setDPIN96VMCInstruction(addr, opcode, operand);
            // CpuTickTime time2;
            // std::cout << "    time: removeModifiedPatternInstructions() setDPIN96VMCInstruction() = " << SecondsValue(time2.time(time1)) << std::endl;

            if (DMD_PatternExec::_debugPrint)
                printf("  removeModifiedPatternInstructions(): restored opcode/operand %d/%u at address 0x%" __PRI64_PREFIX "x\n", opcode, operand, addr);	// 32_to_64_porting
        }
        _modifiedPatternInstructionMap.clear();
    }
}

// Remove all recorded VMC opcode/operand changes for a given patternId if the burstId associated with
// those changes is different from the burstId passed as a parameter.  If the burstId is passed as -1,
// modifications will be removed regardless of the burstId associated with the original modifications.
// (static method)
void DMD_PatternChanges::removeConflictingPatternInstructions(int patternId, int burstId, int execIdx)
{
    if (patternId >= 0 && patternId < _patternChanges.size()) {
        DMD_PatternChanges* changes = _patternChanges[patternId];
        if (changes != NULL) {
            if (burstId != changes->_burstId || execIdx != changes->_execIdx || burstId == -1) {
                changes->_burstId = -1;
                changes->_execIdx = -1;
                // printf("removeConflictingPatternInstructions() for PatId %d, burstId 0x%x\n", patternId, burstId);
                changes->removeModifiedPatternInstructions();
            }
        }
    }
}



// Modify a VMC sequencer instruction.  Returns false if the same address has already been modified.
bool DMD_PatternExec::modifyVMCInstruction(csc::VecMemAddr addr, CSC::DMD::DPIN96VMCOpCode opcode, unsigned int operand)
{
    DMD_PE_ConcurrentCache * pecc = pe_cache();
    // disallow multiple modifications at the same address
    ModifiedVMCInstructionMap::iterator iter = pecc->_modifiedVMCInstructionMap.find(addr);
    if (iter == pecc->_modifiedVMCInstructionMap.end()) {

        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

        // get the current opcode/operand at the VMC address
        CSC::DMD::DPIN96VMCOpCode currentOpcode = CSC::DMD::Inc;
        csc::UINT32 currentOperand = 0;
        instrMgr->getDPIN96VMCInstruction(addr, currentOpcode, currentOperand);

        // save current opcode/operand, then set the new values
        OpcodeOperand instructionPair(currentOpcode, currentOperand);
        pecc->_modifiedVMCInstructionMap[addr] = instructionPair;
        instrMgr->setDPIN96VMCInstruction(addr, opcode, operand);

        if (_debugPrint)
            printf("  modifyVMCInstruction(): replaced old opcode/operand: %d/%d with new opcode/operand: %d/%u at address 0x%" __PRI64_PREFIX "x\n",
                currentOpcode, currentOperand, opcode, operand, addr);	// 32_to_64_porting

        return true;
    }
    else {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                        "D96: Can't modify a VMC instruction more than once");
        return false;
    }
}

// Remove all modified sequencer instructions from VMC memory.
void DMD_PatternExec::removeModifiedVMCInstructions()
{
    DMD_PE_ConcurrentCache * pecc = pe_cache();
    if (! pecc->_modifiedVMCInstructionMap.empty()) {

        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
        for (ModifiedVMCInstructionMap::iterator iter = pecc->_modifiedVMCInstructionMap.begin(); iter != pecc->_modifiedVMCInstructionMap.end(); ++iter) {

            // restore saved opcode/operand in VMC memory
            csc::VecMemAddr addr = iter->first;
            CSC::DMD::DPIN96VMCOpCode opcode = (iter->second).first;
            unsigned int operand = (iter->second).second;
            instrMgr->setDPIN96VMCInstruction(addr, opcode, operand);

            if (_debugPrint)
                printf("  removeModifiedVMCInstructions(): restored opcode/operand %d/%u at address 0x%" __PRI64_PREFIX "x\n", opcode, operand, addr);	// 32_to_64_porting
        }
        pecc->_modifiedVMCInstructionMap.clear();
    }
}




// remove capture enable regions
void DMD_PatternExec::removeCaptureRegions()
{
    DMD_PE_ConcurrentCache * pecc = pe_cache();
    if (! pecc->_insertedCaptureStarts.empty()) {

        CSCSV_DigiCaptureManager* captMgr = CSCSV_DigiCaptureManager::getInstance();

        // Note: This call only has an effect if the CaptureMode is either CAPTURE_FAILS or CAPTURE_ALL.  If
        // the CaptureMode is CAPTURE_TAGGED_AND_FAILS (the default), this function has not effect.
        // The call will remove VMC FC_Start/FC_Stop bit pairs (CAPTURE_FAILS) or DC_Start/DC_Stop bit pairs
        // (CAPTURE_ALL) inserted around recorded capture regions and it will also remove FC_Stop/FC_Start
        // or DC_Stop/DC_Start pairs inserted around any match vectors.
        captMgr->disableCaptureSegments(pecc->_insertedCaptureStarts, pecc->_insertedCaptureStops, pecc->_insertedCaptureModes,
                                        pecc->_insertedMatchCaptureModes);

        pecc->_insertedCaptureStarts.clear();
        pecc->_insertedCaptureStops.clear();
        pecc->_insertedCaptureModes.clear();
        pecc->_insertedMatchCaptureModes.clear();
    }
}

void DMD_PatternExec::removeAllVMCModifications()
{
    try {
    // mark current burst setup of hardware as dirty
        DMD_PatExecMgr::Instance()->setActiveBurstId(-1);
    // remove modified micro-instructions
    removeModifiedVMCInstructions();
    // remove any data capture bits
    removeCaptureRegions();
    // Remove any FC_Start bit and any masking bits around match vectors setup by a previous burst execution.
    // This function uses the match vector set stored into the services layer by last call to saveMatchLoops().
    // It also uses the start address recorded in the services layer by the last call to setDCMCaptureAddress().
    CSCInstrumentManager::getIMInstance()->unsetDCMCaptureStartAddress();
}
    UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

DMD_PatternExec::OmniSeqInstr::OmniSeqInstr(OmniInstrType instrType, int stopOnCount, int matchRepeatCount)
{
    switch (instrType) {
        case OmniFirstIncrement:
        {
            unsigned int omniInstruction[OmniInstrSize] = {
                  0x80000000, /* opc=INCC */    // URAM0
                  0x00000000,                   // URAM1 - counter control; not used
                  0x00000000,                   // URAM2 - counter control; not used
                  0x00000000,                   // URAM3 - counter control; not used
                  0x00000000,                   // URAM4 - counter control; not used
                  0x00000000,                   // URAM5 - counter control; not used
                  0x00000000,                   // URAM6 - load data; not used
                  0x00000000, /* stop=0 */      // URAM7 - TS0
                  0x10000100,                   // URAM8 - LVM_EN + FC_A_EN
                  0x80000000, /* addr=0 */      // URAM9 - MC_BRANCH + vector address (not used)
                  0x00000000, /* cycs=0 */      // URAM10 - cycle count; used for stopOnCount
                  0xa0000000,                   // URAM11 - ECR_EN (error correct) + LVM_CNTR_EN (LVM cycle count)
                  0x01000000, /* brnchEn=1 */   // URAM12 - BRA_DRAM_BZ + matchCnt (unused)
                  0x00800000                    // URAM13 - FS0 + CYC_CNT_EN
            };

            // if Stop Count is given, set the cycle count register and enable "stop on count equal zero"
            if (stopOnCount > 0) {
                omniInstruction[10] = stopOnCount;      // set stop count
                omniInstruction[11] |= 0x04000000;      // enable branch when counter reaches zero
                omniInstruction[8] |= 0x00020000;       // enable stop when branch condition occurs
            }
            memcpy(_omniInstruction, omniInstruction, sizeof(omniInstruction));
            break;
        }
        case OmniAfterMatchIncrement:
        {
            unsigned int omniInstruction[OmniInstrSize] = {
                  0x80000000, /* opc=INCC */    // URAM0
                  0x00000000,                   // URAM1 - counter control; not used
                  0x00000000,                   // URAM2 - counter control; not used
                  0x00000000,                   // URAM3 - counter control; not used
                  0x00000000,                   // URAM4 - counter control; not used
                  0x00000000,                   // URAM5 - counter control; not used
                  0x00000000,                   // URAM6 - load data; not used
                  0x00000000, /* stop=0 */      // URAM7 - TS0
                  0x10000100,                   // URAM8 - LVM_EN + FC_A_EN
                  0x00000000, /* addr=0 */      // URAM9 - vector address (not used)
                  0x00000000, /* cycs=0 */      // URAM10 - cycle count; used for stopOnCount
                  0xa0000000,                   // URAM11 - ECR_EN (error correct) + LVM_CNTR_EN (LVM cycle count)
                  0x01000000, /* brnchEn=1 */   // URAM12 - BRA_DRAM_BZ + matchCnt (unused)
                  0x00800000                    // URAM13 - FS0 + CYC_CNT_EN
            };

            // no StopOnCount supported with Match Repeat

            memcpy(_omniInstruction, omniInstruction, sizeof(omniInstruction));
            break;
        }
        case OmniMatchRepeat:
        {
            unsigned int omniInstruction[OmniInstrSize] = {
                  0x80000000, /* opc=INCC */      // URAM0
                  0x00000000,                     // URAM1 - counter control; not used
                  0x00000000,                     // URAM2 - counter control; not used
                  0x00000000,                     // URAM3 - counter control; not used
                  0x00000000,                     // URAM4 - counter control; not used
                  0x00000000,                     // URAM5 - counter control; not used
                  0x00000000,                     // URAM6 - load data; not used
                  0x00000000, /* stop=0 */        // URAM7 - TS0
                  0x04000116,                     // URAM8
                  0x40000000, /* addr=0 */        // URAM9 - MC_HOLD + vector address (not used)
                  0x00000001, /* cycs=0 */        // URAM10 - cycle count; not used
                  0xa0000000,                     // URAM11
                  0x00000000, /* brnchEn=0 */     // URAM12 - matchCnt
                  0x00800000                      // URAM13 - FS0 + CYC_CNT_EN
            };
            if (matchRepeatCount >= 0) {
                omniInstruction[12] |= (matchRepeatCount & 0xffff);
            }
            memcpy(_omniInstruction, omniInstruction, sizeof(omniInstruction));
            break;
        }
        case OmniUnConditionalIncStop:
        {
            unsigned int omniInstruction[OmniInstrSize] = {
                  0x00000000, /* opc=INC */       // URAM0
                  0x00000000,                     // URAM1 - counter control; not used
                  0x00000000,                     // URAM2 - counter control; not used
                  0x00000000,                     // URAM3 - counter control; not used
                  0x00000000,                     // URAM4 - counter control; not used
                  0x00000000,                     // URAM5 - counter control; not used
                  0x00000000,                     // URAM6 - load data; not used
                  0x00001000, /* stop=1 */        // URAM7 - TS0 + stop
                  0x10000100,                     // URAM8 - LVM_EN + FC_A_EN
                  0x00000000, /* addr=0 */        // URAM9 - vector address; not used
                  0x00000000, /* cycs=0 */        // URAM10 - cycle count; not used
                  0xa0000000,                     // URAM11 - ECR_EN (error correct) + LVM_CNTR_EN (LVM cycle count)
                  0x00000000, /* brnchEn=0 */     // URAM12 - matchCnt (unused)
                  0x00800000                      // URAM13 - FS0 + CYC_CNT_EN
            };
            memcpy(_omniInstruction, omniInstruction, sizeof(omniInstruction));
            break;
        }
        case OmniConditionalIncStop:
        {
            unsigned int omniInstruction[OmniInstrSize] = {
                  0x80000000, /* opc=INCC */      // URAM0
                  0x00000000,                     // URAM1 - counter control; not used
                  0x00000000,                     // URAM2 - counter control; not used
                  0x00000000,                     // URAM3 - counter control; not used
                  0x00000000,                     // URAM4 - counter control; not used
                  0x00000000,                     // URAM5 - counter control; not used
                  0x00000000,                     // URAM6 - load data; not used
                  0x00001000, /* stop=1 */        // URAM7 - TS0 + stop
                  0x10000100,                     // URAM8 - LVM_EN + FC_A_EN
                  0x00000000, /* addr=0 */        // URAM9 - vector address; not used
                  0x00000000, /* cycs=0 */        // URAM10 - cycle count; not used
                  0xa0000000,                     // URAM11 - ECR_EN (error correct) + LVM_CNTR_EN (LVM cycle count)
                  0x01000000, /* brnchEn=1 */     // URAM12 - BRA_DRAM_BZ + matchCnt (unused)
                  0x00800000                      // URAM13 - FS0 + CYC_CNT_EN
            };
            memcpy(_omniInstruction, omniInstruction, sizeof(omniInstruction));
            break;
        }
    }
}


void DMD_PatternExec::SetupDatalogging( const int collectSize, DIGITAL_COLLECT_MODE& collectMode)
{
    Region_Timer rt( "SetupDatalogging", __FILE__, __LINE__, 0 );
    static int32_t MaxDPIN96RestrictedFailLog = 16;   // 15 fails, 16 indicate overflow
    
    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

    // disable deserializers, reset arm/trig controls, and enable FC/DC controls in case a StartCapture()
    // has been performed previously
    CSCSV_DigiCaptureManager::getInstance()->disableDeserializers();
    instrMgr->resetArmTrig();

    // setup to capture only failing cycles
    instrMgr->setCaptureMode(CSC::DMD::CAPTURE_FAILS);

    // setup to never capture data inside a match loop
    instrMgr->setMatchCaptureMode(CSC::DMD::NEVER_CAPTURE);

    // setup to capture the cycle number and vector address with each capture
    //   This mode is not supported on 16M boards.  selectCaptureAttribute() automatically downgrades
    //   the mode to DCM_ATTR_CYC for 16M board types.  The call to VFM retrieveFailMemory()
    //   [in cacheFailCycles() below] will process either kind of DCM capture record, but the
    //   VFM will only record tester memory address for 32M boards.  A software conversion from
    //   failing cycle to failing tester address will be neccessary for 16M boards.
    instrMgr->selectCaptureAttribute(CSC::DMD::DCM_ATTR_VEC_CYC);

    // setup to capture cycles starting at the beginning of the burst
    instrMgr->setArmControl(CSC::DMD::DCM_ARM_ALWAYS);
    instrMgr->setTrigControl(CSC::DMD::DCM_TRIG_ALWAYS);

    // setup the maximum number of cycles to capture
    int maxFailsCapture = collectSize;
    bool maxFailMode = false;
    _checkOverflow = false;
    _collectedDatalogSize = collectSize;
   // restricted 16 fails per site datalog only apply for parrallel pattern burst and when user enable this feature
    if (_sharedVmcSlotSite && !disableFunctionalFailLimitFix() && (collectMode != DIGITAL_COLLECT_SCAN)) {
        if (_burstExecSupport.GetBurstActiveSites().GetNumSites() > 1) {            
            maxFailsCapture = MaxDPIN96RestrictedFailCaptures;
            maxFailMode = true;
            if (collectSize >= MaxDPIN96RestrictedFailLog) {
               _collectedDatalogSize = MaxDPIN96RestrictedFailLog;
               _checkOverflow = true;
            }
        }
    } 
    instrMgr->setMaxFailModeEnable(maxFailMode);    
    instrMgr->setStopCounter(maxFailsCapture);
    instrMgr->enableStopCounter();
}

UTLPatternSupport DMD_PatternExec::GetPatternFromBurstLoader(int patRow)
{
    Region_Timer rt( "DMD_PatternExec::GetPatternFromBurstLoader", __FILE__, __LINE__, 0 );
    UTLPatternSupport patSupport = _burstLoader.GetPattern(patRow);
    if (!patSupport.Valid()) {
        EV_String errorStr;
        errorStr.sprintf ("Internal error in DMD_PatternExec::GetPatternFromBurstLoader(): Cannot retrieve pattern object of row: %d for burst \"%s.\"", patRow, (const char *)_burstExecSupport.GetFullName());
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorStr.getString ());
    }
    return patSupport;
}

// static function used by others.
DMD_PatternLV *DMD_PatternExec::GetPatternLV(const UTLDigitalSlice& digSlice, UTLPatternSupport &patSupport)
{
    unsigned int digitalTypeId = UTLPatternSupport::GetDigitalTypeId("D96");
    UTLPatternType dmdPatType(D96_PAT, digitalTypeId, digSlice.GetDataRatio());

    if (!patSupport.Valid()) {
        EV_String errorStr;
        errorStr.sprintf("Internal error in DMD_PatternExec::GetPatternLV(): Invalid UTLPatternSupport pattern parameter.");
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorStr.getString());
    }

    UTLInstrPatVarSupport transLV = patSupport.GetTranslatedPatternVar(digSlice, dmdPatType);
    if (transLV.Valid()) {
        const UTL::PinML pins = transLV.GetPins();
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.SetFilter(GetDigitalFilter());
        utl_IPinMLIter piter = iPins.Begin(NO_SITES);
        if (!piter.End()) {
            return DMD_PatternLVManager::Instance()->GetPatternLV(transLV.GetID());
        }
    }
    return NULL;
}

// used internal to DMD_PatternExec class
DMD_PatternLV *DMD_PatternExec::GetPatLV(const UTLDigitalSlice& digSlice, UTLPatternSupport &patSupport)
{
    Region_Timer rt( "DMD_PatternExec::GetPatLV", __FILE__, __LINE__, 0 );
    DMD_PatternLV *dmdPatLV = NULL;
    static unsigned int digitalTypeId = UTLPatternSupport::GetDigitalTypeId("D96");
    UTLPatternType dmdPatType(D96_PAT, digitalTypeId, digSlice.GetDataRatio());

    if (!patSupport.Valid()) {
        EV_String errorStr;
        errorStr.sprintf("Internal error in DMD_PatternExec::GetPatLV(): Invalid UTLPatternSupport pattern parameter.");
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorStr.getString());
    }

    UTLInstrPatVarSupport transLV = patSupport.GetTranslatedPatternVar(digSlice, dmdPatType);
    if (transLV.Valid()) {
        const UTL::PinML pins = transLV.GetPins();
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.SetFilter(GetDigitalFilter());
        utl_IPinMLIter piter = iPins.Begin(NO_SITES);
        if (!piter.End()) {
            dmdPatLV =  DMD_PatternLVManager::Instance()->GetPatternLV(transLV.GetID());
        }
    }

    if (dmdPatLV == NULL) {
        const UTL::PinML digSlicePins = patSupport.GetPins(digSlice);
        utl_IPinML iPins = UTL_GetInternalPinML(digSlicePins);
        iPins.SetFilter(GetDigitalFilter());
        utl_IPinMLIter piter = iPins.Begin(NO_SITES);
        if (!piter.End()) {
            char errMsg[1000];
            sprintf(errMsg, "D96: PatternBurst \"%s\" used in PatternSetup \"%s\" failed to evaluate due to missing instrument pattern variation for pattern \"%s\". Check the pattern PinUsage clause to ensure it has digital type D96 usage defined.",
                            (const char *)_burstExecSupport.GetFullName(),
                            (const char *)_burstExecSupport.GetParentName(),(const char *)_burstExecSupport.GetFullName());
            // error, more than one scan pattern in the Burst is not supported on Diamond.
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
        }
    }

    return dmdPatLV;
}

DMD_PatternExec::SliceSetup *DMD_PatternExec::GetBurstSliceSetup(DigSliceSetupMap& digSliceSetup, int patLVId)
{
    Region_Timer rt( "DMD_PatternExec::GetBurstSliceSetup", __FILE__, __LINE__, 0 );
    DigSliceSetupMap::const_iterator sliceItr;
    sliceItr = digSliceSetup.find(patLVId);
    if (sliceItr == digSliceSetup.end()) {
        char buff1[2048];
        sprintf(buff1, "Internal error in DMD_PatternExec::GetBurstSliceSetup(): Unable to find burst SliceSetup for burst: \"%s\" id: %d.", (const char *) _burstExecSupport.GetFullName(), patLVId);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, buff1);
    }

    SliceSetup *sliceSetup = sliceItr->second;

    if (sliceSetup == NULL) {
        char buff1[2048];
        sprintf(buff1, "Internal error in DMD_PatternExec::GetBurstSliceSetup(): Invalid digital SliceSetup pointer for burst: \"%s\" id: %d", (const char *) _burstExecSupport.GetFullName(), patLVId);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, buff1);
    }

    return sliceSetup;
}

void DMD_PatternExec::DebugDump(FILE* file, int indent)
{
  fprintf (file, "%s **** DebugDump of DMD_PatternEXEC **** \n", EV_NS(ev_Indent(indent)));

  fprintf( file, "%s _burstExecSupport name: %s number of rows: %d\n", EV_NS(ev_Indent(indent)), (const char *)_burstExecSupport.GetFullName(), _burstExecSupport.GetNumRows()); //SPR 161389 
  fprintf( file, "%s _burstLoader name: %s, number of patterns: %d\n", EV_NS(ev_Indent(indent)), (const char *)_burstLoader.GetName(), _burstLoader.GetNumPatterns());
  fprintf( file, "%s _burstId: %d\n", EV_NS(ev_Indent(indent)), _burstId);
  fprintf( file, "%s _scanConfigId: %d\n", EV_NS(ev_Indent(indent)), _scanConfigId);
  fprintf( file, "%s _hasDspSendRefs: %d\n", EV_NS(ev_Indent(indent)), _hasDspSendRefs);
  fprintf( file, "%s _hasDspCaptureRefs: %d\n", EV_NS(ev_Indent(indent)), _hasDspCaptureRefs);
  fprintf( file, "%s _needEvaluateOnExecute: %d, _needExecPrepOnExecute: %d\n", EV_NS(ev_Indent(indent)), _needEvaluateOnExecute, _needExecPrepOnExecute);
  fprintf( file, "%s _needInitSetStopOnFailEnable: %d\n", EV_NS(ev_Indent(indent)), _needInitSetStopOnFailEnable);
  fprintf( file, "%s _needInitSetIgnoreFailCountEnable: %d\n", EV_NS(ev_Indent(indent)), _needInitSetIgnoreFailCountEnable);
  fprintf( file, "%s _transactionCount: %d\n", EV_NS(ev_Indent(indent)), _transactionCount);
  fprintf( file, "%s _evaluateTransactionCount: %d,  _execPrepTransactionCount: %d\n", EV_NS(ev_Indent(indent)), _evaluateTransactionCount, _execPrepTransactionCount);
  fprintf( file, "%s _stopOnCount: %d\n", EV_NS(ev_Indent(indent)), _stopOnCount);

  fprintf( file, "\n%s Dump of _burstSetups - %zd entries\n", EV_NS(ev_Indent(indent)), _burstSetups.size());
  for (int i = 0; i < _burstSetups.size(); i++) {
      fprintf( file, "\n%s _burstSetups[%d]:\n", EV_NS(ev_Indent(indent)), i);
      BurstSetupDebugPrint(_burstSetups[i], file, indent);
  }
//
  fprintf (file, "%s **** End DMD_PatternEXEC Dump ****\n", EV_NS(ev_Indent(indent)));
  fprintf (file, "\n");
}

// ***************************************************************************** 

PtrVector<DMD_ScanSetup *> DMD_ScanSetup::ScanSetups;

DMD_ScanSetup::DMD_ScanSetup(int id) : _ConfigID(id), 
				       _PinMLArray(), 
				       _IsDirty(true),
				       _PerSite(false),  
                                       _name(""),
				       _MaxScanBusCount(-1), 
				       _MaxScanChainCount(-1), 
				       _NumScanChainsUsed(-1),
                                       _PinDirectionMap()
{
}

DMD_ScanSetup::DMD_ScanSetup(int id, const ArrayOfPinML &pinMLArray, int hw_type, bool perSite, UTL::StringS name, const std::map<int, DMD_WFCellType>& pinDirectionMap) : 
    _ConfigID(id), 
    _PinMLArray(pinMLArray), 
    _HwType(hw_type), 
    _IsDirty(true), 
    _PerSite(perSite), 
    _name(name),
    _MaxScanBusCount(-1), 
    _MaxScanChainCount(-1), 
    _NumScanChainsUsed(-1),
    _PinDirectionMap(pinDirectionMap)
{
}

DMD_ScanSetup::~DMD_ScanSetup()
{
    Clear();
}

void DMD_ScanSetup::Clear()
{
    _resChanToChainBitMap.clear();
    _MapScanChains.clear();
    _ScanMode = 0;
    std::map<csc::ResID, CSCRM_ScanChainMapImpl*>::iterator it;
    for (it = _ScanMapPerRes.begin(); it != _ScanMapPerRes.end(); ++it) {
            if (it->second)
                delete it->second;
     }
     _ScanMapPerRes.clear();
     VmcToDspScanBusAllocatorMap::iterator itr;
     for (itr = _vmcToDspScanBusAllocatorMap.begin(); itr != _vmcToDspScanBusAllocatorMap.end(); itr++) {
         delete itr->second;
     }
     _vmcToDspScanBusAllocatorMap.clear();
    if (!_PerSite) {
        int sectionNum = UTLRuntimeSupport::GetActiveSection();

        try {
        CSCInstrumentManager* pInstMgr = CSCInstrumentManager::getIMInstance();    
        pInstMgr->clearScanConfig();
     }
        UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
     }

     // get rid of the pin pair PinML objects, we are recreating the lookup.
     for (std::map<unsigned int, UTL::PinML*>::iterator pair_it = _PinPairsMap.begin(); pair_it != _PinPairsMap.end(); pair_it++)
       delete pair_it->second;
     _PinPairsMap.clear();
     scanConfigData.clear();

     _IsDirty = true;
}

bool DMD_ScanSetup::IsPerSite() const
{
    return _PerSite;
}



const ArrayOfPinML &DMD_ScanSetup::GetScanPins() const
{
    return _PinMLArray;
}


int DMD_ScanSetup::GetScanMode() 
{
    if (_IsDirty)
        Resolve();
    return _ScanMode;
}

std::map<int, int>& DMD_ScanSetup::GetScanChainMap() 
{
    if (_IsDirty)
        Resolve();
    return _MapScanChains;
}
bool DMD_ScanSetup::Valid() const
{   
    PinML pins(_PinMLArray);
    return (pins.Valid() && (pins.GetNumPins() > 0)) ? true : false;
}

int DMD_ScanSetup::GetChannelScanBus(int resID, int channel)
{
    csc::UINT32 ret = -1;
    if (_IsDirty)
        Resolve();
    if (_PerSite)
    {
        bool sIn, sOut;
        CSCRM_ScanChainMapImpl* scanMap = _ScanMapPerRes[resID];
        if (scanMap)
            if (scanMap->getChannelScanBus((csc::Channel)channel, ret, sIn, sOut))
                return ret;
    }
    return -1;
}



void DMD_VmcSetup::AddPin(int pgid, DMD_WFCellType pin_type)

{
    if (pin_type == DMD_INPUTCELL)  {
        // only add the pin if it does not already exist
        std::vector<int>::iterator pgid_it = find(_InputPins.begin(), _InputPins.end(), pgid);
        if (pgid_it == _InputPins.end())
            _InputPins.push_back(pgid);
        
    }
    else if (pin_type == DMD_OUTPUTCELL) {
        // only add the pin if it does not already exist
        std::vector<int>::iterator pgid_it = find(_OutputPins.begin(), _OutputPins.end(), pgid);
        if (pgid_it == _OutputPins.end())
          _OutputPins.push_back(pgid);
    }
}


void DMD_ScanSetup::
GetChainChannelData (DMD_ScanChainData& ChainData, 
		     const UTL::PinML& pinml, 
		     const UTL::SITE* Sites, 
		     int nsites,
		     std::map<int, DMD_WFCellType>* pgidToPinType)
{
  ChainData.ScanPins = pinml;
  const utl_IPinML ipins = UTL_GetInternalPinML(pinml);
  int NumPins = ipins.GetNumPins();
  std::vector<DMD_VmcSetup> vmc_pgidLU(10);
  CSCRM_ResMap* pResMap = CSCRM_ResMap::getInterface();    

  // create a list of channels per vmc for both the input and output channels
  for (int i = 0; i < nsites; i++) {

      // if the pgid has 2 pins, the first pin is the input pin
      utl_PinSRec pinRec1 = ipins.GetPinRec(Sites[i], 0);
      utl_HWAttr pinhwtype1(pinRec1.GetHardwareType());
      if (pinhwtype1.Contains(GetDigitalFilter())) {

          int pgid1     = pinRec1.GetPgid();
	  int tchan1 =    pinRec1.GetInstance(); 
          int channel1 =  pinRec1.GetBoardChannel();
          int slot =      pinRec1.GetBoardSlot();
          
          csc::ResID res;
          if (slot != -1)
	      res = (csc::ResID) (pResMap->getResourceInfoAtLoc(slot)->getID());
          int vmc_num = tchan1/48;
          if (vmc_num >= vmc_pgidLU.size())
              vmc_pgidLU.resize(vmc_num +10);

	  DMD_WFCellType pin_type = DMD_INPUTCELL;
	  if (_PerSite == false && NumPins == 1 && pgidToPinType != NULL)
	      if ((*pgidToPinType)[pgid1] == DMD_OUTPUTCELL)
		  pin_type = (*pgidToPinType)[pgid1];
	  
          vmc_pgidLU[vmc_num].AddPin(tchan1, pin_type);
          vmc_pgidLU[vmc_num].SetResource(res);
          vmc_pgidLU[vmc_num].SetSlot(slot);
      }

      if (NumPins == 2) {
          utl_PinSRec pinRec2 = ipins.GetPinRec(Sites[i], 1);
          utl_HWAttr pinhwtype2(pinRec2.GetHardwareType());
          if (pinhwtype2.Contains(GetDigitalFilter())) {
              int pgid2     = pinRec2.GetPgid();
	      int tchan2 =    pinRec2.GetInstance(); 
              int channel2 =  pinRec2.GetBoardChannel();
              int slot2 =      pinRec2.GetBoardSlot();
              csc::ResID res2;
              if (slot2 != -1)
                  res2 = (csc::ResID) (pResMap->getResourceInfoAtLoc(slot2)->getID());
          
              int vmc_num2 = tchan2/48;
              if (vmc_num2 >= vmc_pgidLU.size())
                  vmc_pgidLU.resize(vmc_num2 +10);
              vmc_pgidLU[vmc_num2].AddPin(tchan2, DMD_OUTPUTCELL);
              vmc_pgidLU[vmc_num2].SetResource(res2);
              vmc_pgidLU[vmc_num2].SetSlot(slot2);
          }
      }
  }

  // now add the channel information to ChainData object
  std::vector<DMD_VmcSetup>::iterator vmc_pgidLU_it;

  // loop through the vmcs and pair the input and output tester channels and add the channels to the
  // ChainData.ChannelData list
  for (vmc_pgidLU_it = vmc_pgidLU.begin(); vmc_pgidLU_it != vmc_pgidLU.end(); vmc_pgidLU_it++) {
      int num_input_pins = (*vmc_pgidLU_it).GetNumInputPins();
      int num_output_pins = (*vmc_pgidLU_it).GetNumOutputPins();

      if (num_input_pins > 0 || num_output_pins > 0) {

          csc::ResID rsc = (*vmc_pgidLU_it).GetResource();
          int slot = (*vmc_pgidLU_it).GetSlot();

          std::vector<int>& input_chs = (*vmc_pgidLU_it).GetInputPins();
          std::vector<int>& output_chs = (*vmc_pgidLU_it).GetOutputPins();
          std::vector<int>::iterator in_ch_iterator = input_chs.begin();
          std::vector<int>::iterator out_ch_iterator = output_chs.begin();
          
          // iterate through the list that has the least number of pins, in this case the input_pins
          for (;(in_ch_iterator != input_chs.end() && out_ch_iterator != output_chs.end());
               in_ch_iterator++, out_ch_iterator++ ) {
            
              int input_ch = (*in_ch_iterator);
              int output_ch = (*out_ch_iterator);
              
              DMD_ChannelData channel_data;
              channel_data.channel1 = input_ch;
              channel_data.channel2 = output_ch;
              channel_data.rsc = rsc;
              channel_data.slot = slot;
              ChainData.ChannelData.push_back(channel_data);
              
          }
          
          if (num_input_pins != num_output_pins) {
              if (in_ch_iterator != input_chs.end()) {
                  // still have input channels to added, add the rest of the input channels to the list
                  for (; in_ch_iterator != input_chs.end(); in_ch_iterator++) {
                      int input_ch = (*in_ch_iterator);
                      DMD_ChannelData channel_data;
                      channel_data.channel1 = input_ch;
                      channel_data.rsc = rsc;
                      channel_data.slot = slot;
                      ChainData.ChannelData.push_back(channel_data);
                  }
              }
              else {
                  // still have output channels to added, add the rest of the output channels to the list
                  for (; out_ch_iterator != output_chs.end(); out_ch_iterator++) {
                      int output_ch = (*out_ch_iterator);
                      DMD_ChannelData channel_data;
                      channel_data.channel2 = output_ch;
                      channel_data.rsc = rsc;
                      channel_data.slot = slot;
                      ChainData.ChannelData.push_back(channel_data);
                  }
              }
          }
      }
  }
}


//------------------------------------------------------------------------
// This method creates a vector of utl_IPinML for all the scan pins used.
// If the scan pins have input and output pins being used on the same vmc
// the pins will be grouped into a utl_IPinML with two pins. If the pins
// do not have matching inputs/ouputs, the utl_IPinML will only contain 
// a single pin.   This vector will be used in the resolve method to 
// cause the input and output channels to use the same ChainId and the
// same bus.
//------------------------------------------------------------------------
void DMD_ScanSetup::
GetScanChainData (std::vector<DMD_ScanChainData> & scan_chain_data)
{

  PinML scan_pins(_PinMLArray); // this should not be DSP scan setup, so, _PerSite should be false, _PinMLArray size should be 1
  int nsites = 0;
  const SITE *Sites = UTL_SiteInfo::GetLoadedSites(nsites);

  int print_ok = 0;
  if (_PerSite == false) {

      // The data is scan pattern data try and group the input and output channels
      // that are on the same vmc into pin pairs.

      std::map<int, DMD_WFCellType>::iterator pgidToPinType_it;
      std::map<int, std::set<int> > pgidToVmcMap;                // key = pgid, second is the set of vmc's the pgid is seen on.
      std::map<int, std::set<int> >::iterator pgidToVmcMap_it;   // iterator for input pgid
      std::map<int, std::set<int> >::iterator pgidToVmcMap_it2;  // iterator for output pgid

      // first get a list of all the input only/ output only pins per vmc
      std::vector<DMD_VmcSetup> vmc_pgidLU(10);

      const utl_IPinML ipins = UTL_GetInternalPinML(scan_pins);
      int numPins = ipins.GetNumPins();
      for ( int pin = 0; pin < numPins; pin++) {
          for (int i = 0; i < nsites; i++) {
              utl_PinSRec pinRec = ipins.GetPinRec(Sites[i], pin);
              utl_HWAttr pinhwtype(pinRec.GetHardwareType());
              if (pinhwtype.Contains(GetDigitalFilter())) {

                  //if somehow this is an invalid pin - error out
                  int pgid     = pinRec.GetPgid();
		  int tchan =    pinRec.GetInstance(); 
              
                  int vmc_num;
                  // update the vmc_pgigLU if the pgid is an input only or an output only pin
                  
                  pgidToPinType_it  = _PinDirectionMap.find(pgid);
                  if (pgidToPinType_it != _PinDirectionMap.end()) {
                      DMD_WFCellType pin_type = pgidToPinType_it->second;
                      if (pin_type == DMD_INPUTCELL || pin_type == DMD_OUTPUTCELL) {
                          vmc_num = tchan/48;
                          if (vmc_num >= vmc_pgidLU.size())
                              vmc_pgidLU.resize(vmc_num +10);
                          vmc_pgidLU[vmc_num].AddPin(pgid, pin_type);
                          // fprintf (stdout, "site = %d, vmc_num = %d, pgid = %d, tchan = %d \n", i, vmc_num, pgid, tchan);
                      }
                  }
                  // Build the pgid map with the VMC sets to use during input/output matching.
                  pgidToVmcMap_it  = pgidToVmcMap.find(pgid);
                  if (pgidToVmcMap_it == pgidToVmcMap.end()) {
                     std::set<int> vmc_set;
                     vmc_set.insert(vmc_num);
                     pgidToVmcMap.insert(pair<int,std::set<int> > (pgid, vmc_set) );
                  }
                  else {
                     pgidToVmcMap_it->second.insert(vmc_num);
                  }

              }
          }
      }

      //  Print the map out so we can see it.  Only print it once, i.e. 1 site will 
      //  show all vmc's in the map.

      if (print_ok) {
      cout << "Start of new Map:" << std::endl;
      for ( int pin = 0; pin < numPins; pin++) {
          for (int i = 0; i < 1; i++) {
              utl_PinSRec pinRec = ipins.GetPinRec(Sites[i], pin);
              utl_HWAttr pinhwtype(pinRec.GetHardwareType());
              if (pinhwtype.Contains(GetDigitalFilter())) {

                  //if somehow this is an invalid pin - error out
                  int pgid     = pinRec.GetPgid();
                  pgidToPinType_it  = _PinDirectionMap.find(pgid);
                  if (pgidToPinType_it != _PinDirectionMap.end()) {
                     pgidToVmcMap_it = pgidToVmcMap.find(pgid);
                     if (pgidToVmcMap_it == pgidToVmcMap.end())
                        cout << " didn't find pgid " << pgid << std::endl;
                     else {
                        std::set<int> vmc_set = pgidToVmcMap_it->second;
                        std::set<int>::iterator it;
                        cout <<  " VMC set for pgid = " << pgid << "<" ;
                        for (it = vmc_set.begin(); it != vmc_set.end() ; it++) {
                           cout << " " << *it;
                        }
                        cout << " > " << std::endl;
                     }
                  }
              }
         }
     }
     }


      // iterate over the vmcs and group the input and output pgids that are on the
      // same vmc. These pins can be grouped together to use as one scan chain.

      std::vector<DMD_VmcSetup>::iterator vmc_pgidLU_it;

      int input_pgid;
      int output_pgid;
      int scan_pins_to_resolve = scan_pins.GetNumPins();
      int vmc_num = 0;
      for (vmc_pgidLU_it = vmc_pgidLU.begin(); scan_pins_to_resolve > 0 && vmc_pgidLU_it != vmc_pgidLU.end(); vmc_pgidLU_it++, vmc_num++) {
          int num_input_pins = (*vmc_pgidLU_it).GetNumInputPins();
          int num_output_pins = (*vmc_pgidLU_it).GetNumOutputPins();
          if (num_input_pins > 0 && num_output_pins > 0) {
              // this vmc contains input and output pins which can be grouped together
              std::vector<int>::iterator in_pgid_iterator;
              std::vector<int>::iterator out_pgid_iterator;

              std::vector<int>& input_pins = (*vmc_pgidLU_it).GetInputPins();

              // Print vmc info
              if (print_ok) {
                 cout << "\nVmc[" << vmc_num << "]  in pgids  = < ";
                 for (in_pgid_iterator = input_pins.begin(); (in_pgid_iterator != input_pins.end()); in_pgid_iterator++) {
                      cout << (*in_pgid_iterator)  << " ";
                 }
                 cout << " > " << std::endl;
              }

              std::vector<int>& output_pins = (*vmc_pgidLU_it).GetOutputPins();

              if (print_ok) {
                 cout << "Vmc[" << vmc_num << "] out pgids  = < ";
                 for (out_pgid_iterator = output_pins.begin(); (out_pgid_iterator != output_pins.end()); out_pgid_iterator++) {
                      cout << (*out_pgid_iterator)  << " ";
                 }
                 cout << " > " << std::endl;
              }

              // iterate through the the input_pins first
              for (in_pgid_iterator = input_pins.begin(); (scan_pins_to_resolve > 0) 
                   && (in_pgid_iterator != input_pins.end()); in_pgid_iterator++) {
                
                  input_pgid = (*in_pgid_iterator);
                  pgidToVmcMap_it = pgidToVmcMap.find(input_pgid);
                  if (pgidToVmcMap_it == pgidToVmcMap.end() || pgidToVmcMap_it->second.empty())
                     continue;

                  for (out_pgid_iterator = output_pins.begin(); (scan_pins_to_resolve > 0) 
                       && (out_pgid_iterator != output_pins.end()); out_pgid_iterator++ ) {

                      output_pgid = (*out_pgid_iterator);
                      pgidToVmcMap_it2 = pgidToVmcMap.find(output_pgid);
                      if (pgidToVmcMap_it2 == pgidToVmcMap.end() || pgidToVmcMap_it2->second.empty())
                          continue;

                      // Compare sets and find two that match.  If we find a match then we clear the
                      // vmc sets for both pgids so they are no longer considered for matching.
                      if (pgidToVmcMap_it->second == pgidToVmcMap_it2->second) {
                          pgidToVmcMap_it->second.clear();
                          pgidToVmcMap_it2->second.clear();
                          if (print_ok) cout << "Vmc[" << vmc_num << "]  Matching (" << input_pgid << ", " << output_pgid << ")" << std::endl;

                          // Found a match across all vmc's so remove the in/out pgids from the other 
                          // vmc's so we don't waste time.
                          std::vector<DMD_VmcSetup>::iterator vmc_pgidLU_it2 = vmc_pgidLU_it;
                          int num = vmc_num;
                          for (vmc_pgidLU_it2++; vmc_pgidLU_it2 != vmc_pgidLU.end(); vmc_pgidLU_it2++, num++) {
                             std::vector<int>& input_pins2 = (*vmc_pgidLU_it2).GetInputPins();
                             std::vector<int>& output_pins2 = (*vmc_pgidLU_it2).GetOutputPins();
                             std::vector<int>::iterator in_pgid_iterator2 = find (input_pins2.begin(), input_pins2.end(), input_pgid);
                             if (in_pgid_iterator2 != input_pins2.end())
                                 input_pins2.erase(in_pgid_iterator2);
    
                             std::vector<int>::iterator out_pgid_iterator2 = find (output_pins2.begin(), output_pins2.end(), output_pgid);
                             if (out_pgid_iterator2 != output_pins2.end())
                                 output_pins2.erase(out_pgid_iterator2);
                          }

                          unsigned int pairid = ((input_pgid & 0xFFFF) | ((output_pgid & 0xFFFF) << 16));
                          std::map<unsigned int, UTL::PinML*>::iterator pair_it = _PinPairsMap.find(pairid);

                          PinML* pinml_pair = NULL;
                          if (pair_it == _PinPairsMap.end()) {
                              PinML input_pinml = UTL_GetPinMLFromPgid(input_pgid);
                              PinML output_pinml = UTL_GetPinMLFromPgid(output_pgid);
                              PinML pin_pair = input_pinml + output_pinml;
                              pinml_pair = new PinML(pin_pair);
                              _PinPairsMap[pairid] = pinml_pair;
                          }
                          else
                            pinml_pair = pair_it->second;
    
                          DMD_ScanChainData ChainData;
                          GetChainChannelData (ChainData, *pinml_pair, Sites, nsites, NULL);

                          scan_chain_data.push_back(ChainData);
                          // remove scan pins already accounted paired.
                          scan_pins -= (*pinml_pair);
                          scan_pins_to_resolve = scan_pins.GetNumPins();
                      }
                  }  // for output_pgid
              }   // for input_pgid
          }  // for input pins and output pins available for matching
      }  // for loop through vmcs

      // Now iterate over the vmcs and remove all those that were used to make scan pairs.
      // If their vmc set is empty then remove them from the input or output vector for the vmc.
      for (vmc_pgidLU_it = vmc_pgidLU.begin();  vmc_pgidLU_it != vmc_pgidLU.end(); vmc_pgidLU_it++) {
          int num_input_pins = (*vmc_pgidLU_it).GetNumInputPins();
          int num_output_pins = (*vmc_pgidLU_it).GetNumOutputPins();
          if (num_input_pins > 0 ) {
              std::vector<int>::iterator in_pgid_iterator;
              std::vector<int>& input_pins = (*vmc_pgidLU_it).GetInputPins();
              in_pgid_iterator = input_pins.begin(); 
              while (in_pgid_iterator != input_pins.end()) {
                  input_pgid = (*in_pgid_iterator);
                  pgidToVmcMap_it = pgidToVmcMap.find(input_pgid);
                  if (pgidToVmcMap_it != pgidToVmcMap.end()&& (pgidToVmcMap_it->second.empty())) 
                     in_pgid_iterator = input_pins.erase(in_pgid_iterator); 
                  else 
                     ++in_pgid_iterator;
              }
          }
                  
          if (num_output_pins > 0 ) {
              std::vector<int>::iterator out_pgid_iterator;
              std::vector<int>& output_pins = (*vmc_pgidLU_it).GetOutputPins();
              out_pgid_iterator = output_pins.begin(); 
              while (out_pgid_iterator != output_pins.end()) {
                  output_pgid = (*out_pgid_iterator);
                  pgidToVmcMap_it = pgidToVmcMap.find(output_pgid);
                  if (pgidToVmcMap_it != pgidToVmcMap.end()&& (pgidToVmcMap_it->second.empty())) 
                     out_pgid_iterator = output_pins.erase(out_pgid_iterator); 
                  else 
                     ++out_pgid_iterator;
              }
          }
      }
      // Now deal with the leftovers that didn't contribute to pairs.  This is the original part of 
      // the algorithm.   Walking through a vmc pair up the first input and the first output and continue 
      // through the list of input and outputs that are left to pair up.
      for (vmc_pgidLU_it = vmc_pgidLU.begin(); scan_pins_to_resolve > 0 && vmc_pgidLU_it != vmc_pgidLU.end(); vmc_pgidLU_it++) {
          int num_input_pins = (*vmc_pgidLU_it).GetNumInputPins();
          int num_output_pins = (*vmc_pgidLU_it).GetNumOutputPins();
          if (num_input_pins > 0 && num_output_pins > 0) {
              // this vmc contains input and output pins which can be grouped together
              std::vector<int>& input_pins = (*vmc_pgidLU_it).GetInputPins();
              std::vector<int>& output_pins = (*vmc_pgidLU_it).GetOutputPins();
              std::vector<int>::iterator in_pgid_iterator;
              std::vector<int>::iterator out_pgid_iterator;
              
              // iterate through the list 
              for (in_pgid_iterator = input_pins.begin(), out_pgid_iterator = output_pins.begin(); 
                   (scan_pins_to_resolve > 0 && (in_pgid_iterator != input_pins.end() && out_pgid_iterator != output_pins.end()));
                   in_pgid_iterator++, out_pgid_iterator++ ) {
                
                  int input_pgid = (*in_pgid_iterator);
                  int output_pgid = (*out_pgid_iterator);

                  // There is an input pin and an output pin that can be combined. Need to remove these pins from the
                  // remaining vmcs in the vmc_pgidLU array so these pins are not mapped elsewhere.
                  std::vector<DMD_VmcSetup>::iterator vmc_pgidLU_it2 = vmc_pgidLU_it;
                  
                  for (vmc_pgidLU_it2++; vmc_pgidLU_it2 != vmc_pgidLU.end(); vmc_pgidLU_it2++) {
                    
                      std::vector<int>& input_pins2 = (*vmc_pgidLU_it2).GetInputPins();
                      std::vector<int>& output_pins2 = (*vmc_pgidLU_it2).GetOutputPins();
                      std::vector<int>::iterator in_pgid_iterator2 = find (input_pins2.begin(), input_pins2.end(), input_pgid);
                      if (in_pgid_iterator2 != input_pins2.end())
                        input_pins2.erase(in_pgid_iterator2);

                      std::vector<int>::iterator out_pgid_iterator2 = find (output_pins2.begin(), output_pins2.end(), output_pgid);
                      if (out_pgid_iterator2 != output_pins2.end())
                        output_pins2.erase(out_pgid_iterator2);
                  }


                  // This codes purpose is to make sure the pair pinml persits because it is required
                  // during the pattern load. It also makes sure there is only one pair pinml created
                  // for each input output pair. Note: the map will have to be changed if there are
                  // ever more than 64K pins.

                  unsigned int pairid = ((input_pgid & 0xFFFF) | ((output_pgid & 0xFFFF) << 16));
                  std::map<unsigned int, UTL::PinML*>::iterator pair_it = _PinPairsMap.find(pairid);
                  
                  PinML* pinml_pair = NULL;
                  if (pair_it == _PinPairsMap.end()) {
                      PinML input_pinml = UTL_GetPinMLFromPgid(input_pgid);
                      PinML output_pinml = UTL_GetPinMLFromPgid(output_pgid);
                      PinML pin_pair = input_pinml + output_pinml;
                      pinml_pair = new PinML(pin_pair);
                      _PinPairsMap[pairid] = pinml_pair;
                  }
                  else
                    pinml_pair = pair_it->second;

                  DMD_ScanChainData ChainData;
                  GetChainChannelData (ChainData, *pinml_pair, Sites, nsites, NULL);
                  

                  scan_chain_data.push_back(ChainData);
                  // remove scan pins already accounted paired.
                  scan_pins -= (*pinml_pair);  
                  scan_pins_to_resolve = scan_pins.GetNumPins();
              }
          }
      }
  }

  // Add the remaing pins in the pinml to the scan_pin_list as single pins.
  PinMLIter pinml_it;
  for (pinml_it = scan_pins.Begin(); !pinml_it.End(); ++pinml_it) {

    DMD_ScanChainData ChainData;
    GetChainChannelData (ChainData, *pinml_it, Sites, nsites, &_PinDirectionMap);
    if (ChainData.ChannelData.size() > 0) {
      scan_chain_data.push_back(ChainData);
    }
  }
}

int DMD_VmcDspScanBusAllocator::_maxScanChain = -1;
int DMD_VmcDspScanBusAllocator::_maxScanBus = -1;

void DMD_VmcDspScanBusAllocator::
initAllocator()
{
    _maxScanChain = -1;
    _maxScanBus = -1;
}

void DMD_VmcDspScanBusAllocator::
addChannel(int boardChannel, int& scanChainUsed, int& scanBitUsed)
{
    if (++_scanBit > 2) {
        _scanBit = 0;
        _scanBus++;
        _scanChain = ++_maxScanChain;
    }
    if (_scanBus > _maxScanBus)
        _maxScanBus = _scanBus;
    scanChainUsed = _scanChain;
    scanBitUsed = _scanBit;
}

void DMD_VmcDspScanBusAllocator::
forceNextScanBus()
{
    _scanBit = 3;
}

bool DMD_ScanSetup::
addDspScanChannel(const utl_PinSRec& pinRec)
{
    int testerChannel = pinRec.GetInstance(); 
    int boardChannel = testerChannel % 96;
    int slot = pinRec.GetBoardSlot();
    CSCRM_ResMap* pResMap = CSCRM_ResMap::getInterface();    
    csc::ResID res = (csc::ResID) (pResMap->getResourceInfoAtLoc(slot)->getID());

    // find the ScanChainMap instance for this channel
    CSCRM_ScanChainMapImpl* scanMap;
    map<csc::ResID, CSCRM_ScanChainMapImpl*>::iterator scanMapIter = _ScanMapPerRes.find(res);
    if (scanMapIter == _ScanMapPerRes.end()) {
        scanMap = new CSCRM_ScanChainMapImpl();
        _ScanMapPerRes[res] = scanMap;
    }
    else {
        scanMap = scanMapIter->second;
    } 

    // find the Vmc ScanBusAllocator for this channel
    int vmcIdx = testerChannel / 48;
    DMD_VmcDspScanBusAllocator* vmcAllocator;
    VmcToDspScanBusAllocatorMap::iterator vmcIter = _vmcToDspScanBusAllocatorMap.find(vmcIdx);
    if (vmcIter == _vmcToDspScanBusAllocatorMap.end()) {
        vmcAllocator = new DMD_VmcDspScanBusAllocator();
        _vmcToDspScanBusAllocatorMap[vmcIdx] = vmcAllocator;
    }
    else {
        vmcAllocator = vmcIter->second;
    }

    if (vmcAllocator && scanMap) {

        // allocate a scan bus bit for the channel and load the result into the ScanChainMap
        int scanChain;
        int scanBit;
        csc::UINT32 dummyScanBus;
        vmcAllocator->addChannel(boardChannel, scanChain, scanBit);
        scanMap->addDspScanChannel(boardChannel, scanBit, scanChain, dummyScanBus);
        _resChanToChainBitMap[std::make_pair(res, boardChannel)] = std::make_pair(scanChain, scanBit);

        // check for too many scan chains used across the system
        int scanChains = vmcAllocator->getNumScanChains();
        if (scanChains > _MaxScanChainCount) {
            char errMsg[1000];
            sprintf(errMsg, "D96: The total maximum number of DSP pins for this system is %d."
                            "The following pins violate that restriction.", _MaxScanChainCount);
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, _PinMLArray, __FILE__, __LINE__);
            return  false;                      
        }

        //  check for too many scan buses used on this VMC
        int scanBuses = vmcAllocator->getNumScanBuses();
        if (scanBuses > _MaxScanBusCount) {
            csc::UINT32 uiVmcNo = boardChannel / 48;
            int rngStart = uiVmcNo*48 ;
            int rngEnd   = uiVmcNo*48 + 47;
            char errMsg[1000];
            sprintf(errMsg, "D96: The board in slot (%d), supports only (%d) Scan/DSPSend channels per group of 48 tester channels (%d-%d)."
                            "The following pins violate that restriction for tester channel (%d).",
                            slot, _MaxScanBusCount, rngStart, rngEnd, testerChannel);
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, _PinMLArray, __FILE__, __LINE__);
            return  false;
        }
        return true;
    }
    return false;
}

void DMD_ScanSetup::
forceNextScanBus()
{
    VmcToDspScanBusAllocatorMap::iterator vmcItr;
    for (vmcItr = _vmcToDspScanBusAllocatorMap.begin(); vmcItr != _vmcToDspScanBusAllocatorMap.end(); vmcItr++) {
        DMD_VmcDspScanBusAllocator* vmcAllocator = vmcItr->second;
        if (vmcAllocator != NULL)
            vmcAllocator->forceNextScanBus();
    }
}

bool DMD_ScanSetup::
getDspScanChainData(csc::ResID resource, int boardChannel, int& scanChain, int& scanBit) const
{
    ResChanToChainBitMap::const_iterator chanItr = _resChanToChainBitMap.find(std::make_pair(resource, boardChannel));
    if (chanItr != _resChanToChainBitMap.end()) {
        scanChain = chanItr->second.first;
        scanBit = chanItr->second.second;
        return true;
    }
    return false;
}

// For Parallel DSPSend, assign channels to ScanBus bits on a per-VMC basis, packing the channel to scan-bit
// assignment for minimum ScanBus usage per VMC.  Packing will be either pin-wise or site-wise, whichever
// will yield the tightest packing. 
//
// For Serial DSPSend, assign channels to ScanBus bits on a per-VMC basis, always packing site-wise.

bool DMD_ScanSetup::
Resolve3bitDspSendForPins(const PinML &pins)
{
    bool packByPins = true;

    int numPins = pins.GetNumPins();
    if (numPins == 0) return true;

    const utl_IPinML ipins = UTL_GetInternalPinML(pins);

    int numLoadedSites = 0;
    (void) UTL_SiteInfo::GetLoadedSites(numLoadedSites);

    if (numPins == 1) {
        packByPins = false;    // packs site-wise
    }
    else if ( numPins>16 ) { // packs bit-wise
        packByPins = true;    
    }
    else {
        // find maximum number of DSP channels used on any VMC
        int maxChannelsPerVmc = 0;
        int maxUtilVmc = 0;
        std::vector<int /*channelCnt*/> channelsPerVmc;
        std::map<int, DMD_VmcDspInfo*> mapVmc_to_VmcDspInfo;
        std::map<int, DMD_VmcDspInfo*>::iterator iterVmc;
        set<int> setResourceIds;   // keep track of resources to avoid shared pins being counted mored than once
        for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr) {
            for (int pinIdx = 0; pinIdx < numPins; pinIdx++) {
                utl_PinSRec pinRec = ipins.GetPinRec(*siteItr, pinIdx);
                int slot = pinRec.GetBoardSlot();
                int boardChannel = pinRec.GetBoardChannel();
                int rscId = pinRec.GetResource(); 
                if (setResourceIds.find(rscId) == setResourceIds.end()) {
                    int systemVmc = (boardChannel<48) ? ( (slot+1)*2 - 1 ) : ( (slot+1)*2 ); // slot:8 ch:26 systemVmc=17    slot:9 ch:48 systemVmc=20
                    if (systemVmc >= channelsPerVmc.size()) {
                        channelsPerVmc.resize(systemVmc + 1, 0);
                    }
                    channelsPerVmc[systemVmc]++;
                    if (channelsPerVmc[systemVmc] > maxChannelsPerVmc) {
                        maxChannelsPerVmc = channelsPerVmc[systemVmc];
                        maxUtilVmc = systemVmc;
                    }

                    iterVmc = mapVmc_to_VmcDspInfo.find(systemVmc);
                    if (iterVmc != mapVmc_to_VmcDspInfo.end()) {
                        iterVmc->second->addChannel(pinIdx, *siteItr, pins[pinIdx]);
                    } else {
                        csc::UINT32 uiVmcNo = boardChannel / 48;
                        int rngStart = uiVmcNo*48 ;
                        int rngEnd   = uiVmcNo*48 + 47;
                        DMD_VmcDspInfo* pVmcDspInfo = new DMD_VmcDspInfo(systemVmc, slot, rngStart, rngEnd);
                        pVmcDspInfo->addChannel(pinIdx, *siteItr, pins[pinIdx]);
                        mapVmc_to_VmcDspInfo.insert(std::pair<int, DMD_VmcDspInfo*>(systemVmc, pVmcDspInfo));
                    }
                    setResourceIds.insert(rscId);
                }
            }
        }
        // 1: let max utilized vmc choose algorithm for all Vmcs
        iterVmc = mapVmc_to_VmcDspInfo.find(maxUtilVmc);
        if (iterVmc == mapVmc_to_VmcDspInfo.end()) {
            // error
            UTL_ReportError(UTL_ERR_INTERNAL, 
                            "DMD_ScanSetup::Resolve3bitDspSend()  mapVmc_to_VmcDspInfo() corrupted...",
                            NO_SITES, 
                            UTL_VOID,
                            __FILE__, 
                            __LINE__);

        }
        packByPins = iterVmc->second->getPackAlgorithm();

        // 2: First pass, apply selected algorithm to all Vmcs and verify
        bool result = true;    
        for (iterVmc = mapVmc_to_VmcDspInfo.begin(); iterVmc != mapVmc_to_VmcDspInfo.end(); ++iterVmc) {
            result = iterVmc->second->resolveVmc(packByPins, _MaxScanBusCount);
            if (!result) {
                break;
            }
        }

        // 3: Second pass, config cannot be accommodated by first algorithm, try alternative
        if (!result) {

            result = true;
            packByPins = (packByPins) ? 0 : 1;
            for (iterVmc = mapVmc_to_VmcDspInfo.begin();  iterVmc != mapVmc_to_VmcDspInfo.end(); ++iterVmc) {
                result = iterVmc->second->resolveVmc(packByPins, _MaxScanBusCount);

                if (!result) {
                    break;
                }
            }
        }

        // 4: config cannot be accommodated by SW
        if (!result) {
            std::map<int, DMD_VmcDspInfo*>::iterator failedVmc = iterVmc;

            // 5: print Config for user reference
            std::cout << "==========================================================" << std::endl;
            std::cout << "DSP Waveform Name \"" << _name << "\", Pins \"" << pins.GetText() << "\"" << std::endl;
            std::cout << "Unable to configure DSP Send buses for DPIN96 in Slot ";
            std::cout << failedVmc->second->getSlot() << ". The DPIN96 instrument supports " << _MaxScanBusCount;
            std::cout << " DSP Send buses per 48 channels.  The given waveform requires " << failedVmc->second->getNumScanBus(packByPins);
            std::cout << " DSP Send buses.  The current DSP Send bus assignement is listed below:" << std::endl;
            std::cout << "==========================================================" << std::endl;   

            for (iterVmc = mapVmc_to_VmcDspInfo.begin(); iterVmc != mapVmc_to_VmcDspInfo.end(); ++iterVmc) {
                iterVmc->second->printConfig(packByPins, _MaxScanBusCount);
            }

            char errMsg[1000];
            sprintf(errMsg, "DSP Waveform name \"%s\", Pins \"%s\": "
                            "\nUnable to configure DSP Send buses for DPIN96 in Slot %d.  "
                            "The DPIN96 instrument supports %d DSP Send buses per 48 channels.  The given Waveform requires %d DSP Send buses.  "
                            "Refer to transcript output for additional details.", 
                            (const char*)_name, (const char*)pins.GetText(), failedVmc->second->getSlot(), _MaxScanBusCount, failedVmc->second->getNumScanBus(packByPins));

           UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);

		   for (iterVmc = mapVmc_to_VmcDspInfo.begin();  iterVmc != mapVmc_to_VmcDspInfo.end(); ++iterVmc)
			   delete iterVmc->second;
           return false;
        }
        for (iterVmc = mapVmc_to_VmcDspInfo.begin();  iterVmc != mapVmc_to_VmcDspInfo.end(); ++iterVmc)
            delete iterVmc->second;
    }

    if (packByPins) {

        // pinwise algorithm - pin channels within a site packed together on a ScanBus
        set<int> setResourceIds;   // keep track of resources to avoid shared pins being counted mored than once
        for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr) {
            for (int pinIdx = 0; pinIdx < numPins; pinIdx++) {
                utl_PinSRec pinRec = ipins.GetPinRec(*siteItr, pinIdx);
                int testerChannel = pinRec.GetResource(); 
                if (setResourceIds.find(testerChannel) == setResourceIds.end()) {
                    if (!addDspScanChannel(pinRec))
                        return false;
                    setResourceIds.insert(testerChannel);
                }
            }
            forceNextScanBus();
        }
    }
    else {

        // sitewise algorithm - site channels for a pin packed together on a ScanBus
        set<int> setResourceIds;   // keep track of resources to avoid shared pins being counted mored than once
        for (int pinIdx = 0; pinIdx < numPins; pinIdx++) {
            for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr) {
                utl_PinSRec pinRec = ipins.GetPinRec(*siteItr, pinIdx);
                int testerChannel = pinRec.GetResource(); 
                if (setResourceIds.find(testerChannel) == setResourceIds.end()) {
                    if (!addDspScanChannel(pinRec))
                        return false;
                    setResourceIds.insert(testerChannel);
                }
            }
            forceNextScanBus();
        }
    }
    return true;
}

bool DMD_ScanSetup::
Resolve3bitDspSend()
{
    bool status = true;
    // determine maximum scan buses available per VMC, across all boards in the tester
    _MaxScanBusCount = 8;
    _MaxScanChainCount = 256;
    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    if (instrMgr) {
        CSCInstrumentType* instrType = instrMgr->getInstrumentTypePtr(csc::keInstrumentType_DPin96);
        if (instrType) {
            _MaxScanBusCount = instrType->getMaxScanBusCount();
            _MaxScanChainCount = instrType->getMaxScanChains();
        }
    }

    DMD_VmcDspScanBusAllocator::initAllocator();

    for(int i = 0; i< _PinMLArray.GetSize(); i++) {
	if (! Resolve3bitDspSendForPins(_PinMLArray[i]) ) {
            status = false;
        }
    }
    if (status) {
        _NumScanChainsUsed = DMD_VmcDspScanBusAllocator::getNumScanChains();

        // determine scan mode based on the maximum number of ScanBuses used on any VMC.
        int maxScanBusesUsed = DMD_VmcDspScanBusAllocator::getMaxScanBusesUsed();
        _ScanMode = 0;
        if (maxScanBusesUsed > 1) _ScanMode++;
        if (maxScanBusesUsed > 2) _ScanMode++;
        if (maxScanBusesUsed > 4) _ScanMode++;
        if (maxScanBusesUsed > 8) _ScanMode++;

        _IsDirty = false;
    }
    return true;
}

void DMD_ScanSetup::
dumpDspSendAllocation() const
{
    printf("DSPSend channel allocation:\n");
    printf("  Max Scan Buses Supported per VMC: %d\n", _MaxScanBusCount);
    printf("  Max Scan Chains Supported: %d\n", _MaxScanChainCount);
    printf("  Scan Chains Used: %d\n", getNumScanChains());
    printf("  Max ScanBuses Used on any VMC: %d\n", DMD_VmcDspScanBusAllocator::getMaxScanBusesUsed());
    printf("  Scan Mode: %d\n", _ScanMode);

    PinML scan_pins(_PinMLArray);
    int numPins = scan_pins.GetNumPins();
    const utl_IPinML ipins = UTL_GetInternalPinML(scan_pins);

    for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr) {
        for (int pinIdx = 0; pinIdx < numPins; pinIdx++) {
            utl_PinSRec pinRec = ipins.GetPinRec(*siteItr, pinIdx);
            int testerChannel = pinRec.GetInstance(); 
            int boardChannel = testerChannel % 96;
            int slot = pinRec.GetBoardSlot();
            CSCRM_ResMap* pResMap = CSCRM_ResMap::getInterface();    
            csc::ResID res = (csc::ResID) (pResMap->getResourceInfoAtLoc(slot)->getID());
            
            int scanChain = -1;
            int scanBit = -1;
            getDspScanChainData(res, boardChannel, scanChain, scanBit);

            CSCRM_ScanChainMapImpl* scanMap = NULL;
            map<csc::ResID, CSCRM_ScanChainMapImpl*>::const_iterator scanMapIter = _ScanMapPerRes.find(res);
            if (scanMapIter != _ScanMapPerRes.end())
                scanMap = scanMapIter->second;

            csc::UINT32 scanBus = -1;
            bool scanIn;
            bool scanOut;
            if (scanMap != NULL) {
                scanMap->getChannelScanBus((csc::Channel) boardChannel, scanBus, scanIn, scanOut);
                printf("    Tester channel %3d: scanChain %3d, scanBit %d, vmc %2d, scanBus %2d\n",
                       testerChannel, scanChain, scanBit, testerChannel / 48, scanBus);
            }
        }
    }
}
bool DMD_ScanSetup::Resolve()
{
    try {
	CSCRM_ResMap* pResMap = CSCRM_ResMap::getInterface();    	
	SitesContext sitesContext(LOADED_SITES_TYPE);

        if (Valid()) {
	    // clear existing scan setup from CSCRM_ResMap
	    if (_IsDirty == false && _PerSite == false) {
		// update the dmd data-structures with the resolved information
		
		// clear the Scan Config data structures in the InstrumentManager
		CSCInstrumentManager* pInstMgr = CSCInstrumentManager::getIMInstance();    
		pInstMgr->clearScanConfig();
		
		// update the contents of the ScanConfig with the resolved data from the ScanSetup object.
		std::vector<DMD_ScanConfigMapData>::iterator cIter;
		for (cIter = scanConfigData.begin(); cIter != scanConfigData.end(); cIter++) {
		    
		    if (cIter->m_oneChannel) 
			pResMap->addScanChannel(cIter->m_res, cIter->m_channel, cIter->m_uiSignal, cIter->m_inputPin, cIter->m_uiScanBusUsed);
		    else
			
			pResMap->addScanChannels(cIter->m_res, cIter->m_channel, cIter->m_uiSignal,
						 cIter->m_other_channel, cIter->m_other_uiSignal, 
						 cIter->m_uiScanBusUsed);
		}
		pResMap->setScanMode(_ScanMode); 
	    }
	    else {

		
		// clear existing scan setup from CSCRM_ResMap
		Clear();
		
		// if resolving 3-bit DSPSend, do it here and skip the rest
		if (_PerSite) {
		    bool has3bitDspScanBus = CSCInstrumentManager::getIMInstance()->getDPIN96ExtendedDSPStatus();
		    if (has3bitDspScanBus)
			return Resolve3bitDspSend();
		}
		
		
		CSCRM_ResMap* pResMap = CSCRM_ResMap::getInterface();    
		csc::UINT32 maxScanBusCount= 8;
		CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
		if (instrMgr)
		    {
			CSCInstrumentType* instrType = instrMgr->getInstrumentTypePtr(csc::keInstrumentType_DPin96);
			if ( instrType) 
			    maxScanBusCount = instrType->getMaxScanBusCount();
		    }
		csc::UINT32 maxVmcScanUsed=0;
		UTL_DMDHelpers *dmdHelper = UTL_DMDHelpers::Instance();
		csc::UINT32 scanChain=0;
		
		vector <DMD_ScanChainData> scan_chain_data;
		vector <DMD_ScanChainData>::iterator scan_chain_data_it;
		
		GetScanChainData(scan_chain_data);
		for (scan_chain_data_it = scan_chain_data.begin(); scan_chain_data_it != scan_chain_data.end(); scan_chain_data_it++) {
		    int num_pins = scan_chain_data_it->GetNumPins();
		    const utl_IPinML ipins = UTL_GetInternalPinML(scan_chain_data_it->ScanPins);
		    
		    vector <DMD_ChannelData>::iterator vmc_channel_data_it;
		    for (vmc_channel_data_it = scan_chain_data_it->ChannelData.begin(); vmc_channel_data_it != scan_chain_data_it->ChannelData.end(); vmc_channel_data_it++) {
			bool scan_in_pin =true;
			int tchan = vmc_channel_data_it->channel1;
			if (num_pins == 1 && _PerSite == false && tchan == -1) {
			    // single pin is an output pin
			    tchan = vmc_channel_data_it->channel2;
			    scan_in_pin = false;
			}
			
			int channel = tchan % 96;
			csc::ResID res = vmc_channel_data_it->rsc;
			int slot = vmc_channel_data_it->slot;
			int pgid = ipins.GetPinRec(SITE_1, 0).GetPgid();
			unsigned int uiSignal = dmdHelper->GetSignalIDbyPgid(pgid , _HwType);  
			
			if (pgid == -1 || (num_pins == 1 && (channel == -1 )))  {
			    PinML error_pin = UTL_GetPinMLFromPgid(pgid);
			    UTL_ReportError(UTL_ERR_INTERNAL, "D96: Scan/DSPSend resolve error: Invalid pins" , NO_SITES, error_pin , __FILE__, __LINE__);
			    return  false;                      
			    
			}
			
			csc::UINT32 uiScanBusUsed = 0;
			if (num_pins == 1) {
			    // pin is a dsp pin or a scan pin without a matching input/output
			    
			    if (_PerSite) {
				if (scanChain > 256) {
				    char errMsg[1000];
				    sprintf(errMsg, "The total maximum number of DSP pins  per system is 256."
					    "The following pins violate that  restriction for tester channel.");
				    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, _PinMLArray , __FILE__, __LINE__);
				    return  false;                      
				}
				map<csc::ResID, CSCRM_ScanChainMapImpl*>::iterator iterScanMap;
				CSCRM_ScanChainMapImpl* scanMap;
				iterScanMap = _ScanMapPerRes.find(res);
				if (iterScanMap == _ScanMapPerRes.end()) {
				    scanMap = new CSCRM_ScanChainMapImpl();
				    _ScanMapPerRes[res] = scanMap;
				}
				else {
				    scanMap = iterScanMap->second;
				}
				scanMap->addScanChannel(channel, true, true, scanChain, uiScanBusUsed);
				//_MapScanChains[pgid] = scanChain;
				scanChain++;
			    }
			    else { //sites share the data in the HW.
				pResMap->addScanChannel(res, (csc::Channel) channel, (csc::UINT32) uiSignal, scan_in_pin ,uiScanBusUsed);
				DMD_ScanConfigMapData configData(res, (csc::Channel) channel, scan_in_pin, (csc::UINT32) uiSignal, uiScanBusUsed);
				scanConfigData.push_back(configData);


				pResMap->getScanChain( uiSignal, scanChain);
				_MapScanChains[pgid] = scanChain;
			    }
			}
			else {
			    if (num_pins == 2) {
				//  This is a shared input/output pin group, get the other pin of the group
				int pin_pair_pgid = ipins.GetPgid();       
				int other_tchan = vmc_channel_data_it->channel2;
				int other_channel = other_tchan % 96;
				
				int other_pgid = ipins.GetPinRec(SITE_1, 1).GetPgid();
				unsigned int other_uiSignal = dmdHelper->GetSignalIDbyPgid(other_pgid , _HwType);  
				if (other_pgid == -1)  {
				    PinML error_pin = UTL_GetPinMLFromPgid(pgid);
				    UTL_ReportError(UTL_ERR_INTERNAL, "D96: Scan/DSPSend resolve error: Invalid pins" , NO_SITES, error_pin , __FILE__, __LINE__);
				    return  false;                      
				    
				}
				
				pResMap->addScanChannels(res, (csc::Channel) channel, (csc::UINT32) uiSignal,
							 (csc::Channel) other_channel, (csc::UINT32) other_uiSignal, 
							 uiScanBusUsed);

				DMD_ScanConfigMapData configData(res, (csc::Channel) channel, (csc::UINT32) uiSignal, 
								 (csc::Channel) other_channel, (csc::UINT32) other_uiSignal, uiScanBusUsed);
				scanConfigData.push_back(configData);

				
				
				int vmc_num = tchan/48;
				int vmc_num2 = other_tchan/48;
				int print_ok = 0;
				if (print_ok) fprintf (stdout, "scanBus= %d, vmc_num = %d, vmc_ch = %d, tchan = %d, pgid = %d, vmc_num = %d, vmc_ch = %d, tchan = %d, pgid = %d\n", uiScanBusUsed, vmc_num, channel, tchan, pgid, vmc_num2, other_channel, other_tchan, other_pgid);
				
				pResMap->getScanChain( uiSignal, scanChain);
				_MapScanChains[pin_pair_pgid] = scanChain;
			    }
			    else {
				UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Internal error in DMD_ScanSetup::Resolve(): invalid pins", NO_SITES, _PinMLArray , __FILE__, __LINE__);
				return  false;                      
			    }
			}
			
			if (uiScanBusUsed > maxScanBusCount) {
			    //  more than 8 scan buses are used
			    csc::UINT32 uiVmcNo = channel / 48;
			    int rngStart = uiVmcNo*48 ;
			    int rngEnd   = uiVmcNo*48 + 47;
			    char errMsg[1000];
			    sprintf(errMsg, "D96: The board in slot (%d), supports only (%d) Scan/DSPSend channels per group of 48 tester channels (%d-%d)."
				    "The following pins violate that restriction for tester channel (%d).",
				    slot, maxScanBusCount, rngStart, rngEnd,  tchan);
			    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, _PinMLArray , __FILE__, __LINE__);
			    return  false;
			    
			    //THROW and EXCEPTION : Max Scan Chain count per board exceeded
			}
			else  {
			    if (uiScanBusUsed > maxVmcScanUsed)  {
				maxVmcScanUsed = uiScanBusUsed;
			    }
			}
		    }
		}
		
	    //NOW calculate the SCAN mode
		
		_ScanMode = 0;
		unsigned int tmp = maxVmcScanUsed-1; //the number is 1 based
		while (tmp)
		    {
			_ScanMode++;
			tmp = tmp >> 1;
		    }
		if (!_PerSite)
		    pResMap->setScanMode(_ScanMode); 
		_IsDirty = false;
	    }
	    return true;
	}
	return false;
    }
    catch (CSCFatalException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage("DMD_ScanSetup::Resolve", s);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
    }
    catch (CSCErrorException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage("DMD_ScanSetup::Resolve", s);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
    }
    catch (CSCException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage("DMD_ScanSetup::Resolve", s);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
    }
    catch (std::exception &e) {
        std::string s(e.what());
        exceptionMessage("DMD_ScanSetup::Resolve", s);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
    }
    return false;
}

bool DMD_ScanSetup::Execute()
{
    try {
    // call UnloadScanConfigMap() before Resolve() because, if _Persite is not true, information about 
    // last setup will be cleared from the global CSCRM_ResMap once Resolve() is called
    CSCInstrumentManager* instMgr = CSCInstrumentManager::getIMInstance();

    std::set<int> lastLoadedScanSetups;

    bool scanSetupChanged = (ScanSetups.size() == 0 || instMgr->hasScanOnThisSegmentChanged( this->_ConfigID , lastLoadedScanSetups ));
    if ( !scanSetupChanged ) {
        return true;
    }

    //-----------------------------------
    // unload the last loaded scan setups
    //-----------------------------------

    for(std::set<int>::const_iterator itr = lastLoadedScanSetups.begin(); itr != lastLoadedScanSetups.end(); ++itr)
    {
        if ( GetScanSetup( *itr) ) {
            GetScanSetup(*itr)->UnloadScanConfigMap(); // erase last setup from HW
        }
    }

    // instMgr->setLastLoadedScanSetup( -1 ) has already been called in the unload functions

    //----------------------------------
    // load this scan setup
    //----------------------------------
    bool Good = Resolve();
    if (Good) {
        if (scanSetupChanged) {
            // Execute setup to hardware
            //If we call the function below, incremental edits  reset something in site map and sites 2...n don't work.
            //instMgr->reloadScanConfigMap();

            bool useLegacyScanDspBits = ! DMD_WFCManager::Instance()->UsesScanCompression();
	    instMgr->setUseLegacyScanDspBits(useLegacyScanDspBits);
            if (_PerSite)
            {
                //dumpDspSendAllocation();  // BT: remove after debugging

                map<csc::ResID, CSCRM_ScanChainMapImpl*>::iterator it;
                for ( it = _ScanMapPerRes.begin(); it != _ScanMapPerRes.end();++it)
                {
                    instMgr->loadScanConfigMap(false,it->first,it->second,_ScanMode);
                    instMgr->setLastLoadedScanSetup( this->_ConfigID );
                }
            }
            else
            {
                instMgr->loadResource( this->_ConfigID );
                // instMgr->setLastLoadedScanSetup( this->_ConfigID ) is done as part of instMgr->loadResource( this->_ConfigID )
            }
        }
        return true;
    }
    return false;
    }
    catch (CSCFatalException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage("DMD_ScanSetup::Execute", s);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
    }
    catch (CSCErrorException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage("DMD_ScanSetup::Execute", s);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
    }
    catch (CSCException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage("DMD_ScanSetup::Execute", s);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
    }
    catch (std::exception &e) {
        std::string s(e.what());
        exceptionMessage("DMD_ScanSetup::Execute", s);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
    }
    return false;
}

void DMD_ScanSetup::UnloadScanConfigMap()
{
    try {
    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

    // _PerSite is always true for DSP send
    if (_PerSite)
    {
        //for DSP send, scan map is stored in DMD_ScanSetup, not in CSCRM_ResMap
        map<csc::ResID, CSCRM_ScanChainMapImpl*>::iterator it;
        for ( it = _ScanMapPerRes.begin(); it != _ScanMapPerRes.end();++it)
            instrMgr->loadScanConfigMap(false,it->first,it->second,_ScanMode, true /* unload */);
    }
    else
    {
        // restore scan mode (may have been changed by a different segment)
        CSCRM_ResMap* pResMap = CSCRM_ResMap::getInterface();
        pResMap->setScanMode(0);
        // unload scan maps for all resources in CSCRM_ResMap
        instrMgr->reloadScanConfigMap(true /* unload */);
    }
}
    UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

DMD_ScanSetup *DMD_ScanSetup::GetScanSetup(int id)
{
    if ((id >= 0) && (id < ScanSetups.size()))
        return ScanSetups[id];
    return NULL;
}

int DMD_ScanSetup::SubmitScanSetup(const ArrayOfPinML &arrayPinML, 
				   int ldrid, 
				   bool perSite, 
                                   StringS name)
{

    DMD_ScanSupport* scanSupport = DMD_ScanSupportManager::Instance()->GetDMDScanSuppot(ldrid);
    std::map<int, DMD_WFCellType> newPinDirectionMap = scanSupport->GetScanPinTypeLookup();

    // filter out the pins to get only pins that are dpins.
    int num_dpin_scan_pins = 0;
    ArrayOfPinML filteredScanPins;
    // HWType can be set to UTL_DMD_HWTYPE_DD1096_32 0r UTL_DMD_HWTYPE_DD1096_64 it is converted
    // to UTL_DMD_HWTYPE_DD1096_16 in the GetSignalIDbyPgid where it is used.
    UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
    int hwtype = 0;
    if (PM != NULL) hwtype = PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_32); 

    int num_elements = arrayPinML.GetSize();
    filteredScanPins.Resize(num_elements);
    for(int index = 0; index < num_elements; index++) {
	PinML allPins = arrayPinML[index];
	PinML dpinPins;
	int nsites = 0;
	const SITE *Sites = UTL_SiteInfo::GetLoadedSites(nsites);
	std::set<unsigned int> scan_unique_pgids;
	utl_IPinML d96ScaniPins = UTL_GetInternalPinML(allPins);
        d96ScaniPins.SetFilter(GetDigitalFilter());
        for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr) {
            for (utl_IPinMLIter pinItr = d96ScaniPins.Begin(*siteItr); !pinItr.End(); pinItr++ /* , scanId++ */) {
                int pgid = (*pinItr).GetPgid();
                scan_unique_pgids.insert(pgid);
		num_dpin_scan_pins++;
	    }
	}
	
	std::set<unsigned int>::iterator pgid_iter;
	for (pgid_iter = scan_unique_pgids.begin(); pgid_iter != scan_unique_pgids.end(); pgid_iter++) {
	    int pgid = *pgid_iter;
	    PinML dpin_pinml = UTL_GetPinMLFromPgid(pgid);
	    dpinPins += dpin_pinml;
	}
	filteredScanPins[index] = dpinPins;
    }
    // If there are no scan pins for DPIN, return invalid ScanSetupId (-1).
    // This could happen for mixed-digital pattern where ScanPins to load are on other digital type.
    if (num_dpin_scan_pins == 0)
	return -1;

    for (int ii = 0; ii < ScanSetups.size(); ii++) {
        DMD_ScanSetup *conf = ScanSetups[ii];
        if ((conf != NULL) && (conf->GetPinDirectionMap() == newPinDirectionMap) && (conf -> IsPerSite() == perSite)) {
	    const ArrayOfPinML confArrayPinML = conf -> GetScanPins();
	    int arraySize = confArrayPinML.GetSize();
	    if ((arraySize == filteredScanPins.GetSize()) && (filteredScanPins == confArrayPinML) )
	    {
		bool found_match_for_PinML_jj;
		for(int jj = 0; jj < arraySize; jj++) {
		    found_match_for_PinML_jj = false;
		    for(int kk = 0; kk < arraySize; kk++) {
			if(filteredScanPins[jj] == confArrayPinML[kk]) {
			    found_match_for_PinML_jj = true;
			    break;
			}
		    }
		    // if no match is found for PinML at index jj, give up
		    if(!found_match_for_PinML_jj) {
			break;
		    }
		}
		// now, we've gone through all the PinMLs from the arrayPinML parameter, and match had been found for all the PinMLs
		if(found_match_for_PinML_jj) {
		    return ii; // re=use this scan setup
		}
	    }
	}
    }

    int id = ScanSetups.size();
    DMD_ScanSetup *new_conf = new DMD_ScanSetup(id, filteredScanPins, hwtype, perSite, name, newPinDirectionMap);
    ScanSetups.push_back(new_conf);
    return id;
}

void DMD_ScanSetup::clearScanSetups()
{

    for (int ii = 0; ii < ScanSetups.size(); ii++) {
        DMD_ScanSetup *conf = ScanSetups[ii];
        delete conf;
    }

    ScanSetups.clear();
}


////////////////////////////
//   class DMD_VmcDspInfo
////////////////////////////
DMD_VmcDspInfo::~DMD_VmcDspInfo()
{
    _pinId_to_numSites.clear();
    _site_to_numPins.clear();
}

// keeps track of vmc utilization
void DMD_VmcDspInfo::addChannel(int pinId, int site, PinM pin)
{
    std::map<int, int>::iterator iter;
    iter = _pinId_to_numSites.find(pinId);
    if (iter != _pinId_to_numSites.end()) {
        _pinId_to_numSites[pinId]++;
    }
    else {    
        _pinId_to_numSites.insert(std::pair<int, int>(pinId, 1));
    }

    iter = _site_to_numPins.find(site);
    if (iter != _site_to_numPins.end()) {
        _site_to_numPins[site]++;
    }
    else {    
        _site_to_numPins.insert(std::pair<int, int>(site, 1));
    }
    _numCh++;
}

// calculates number of Scan buses needed to pack by given algorithm
int DMD_VmcDspInfo::getNumScanBus(bool packByPins)
{
    int numBus = 0;
    std::map <int, int>::iterator iter;
    if (packByPins) {
        for (iter = _site_to_numPins.begin(); iter != _site_to_numPins.end(); ++iter) {
            numBus += (iter->second + 2) / 3;
        }
    } else {
        for (iter = _pinId_to_numSites.begin(); iter != _pinId_to_numSites.end(); ++iter) {
            numBus += (iter->second + 2) / 3;
        }
    }
    return numBus;
}

// determine packing algorithm based on vmc utilization
bool DMD_VmcDspInfo::getPackAlgorithm()
{
    int numBusSite = getNumScanBus(false);
    int numBusPin = getNumScanBus(true);

    return ( (numBusPin <= numBusSite) ? true : false);
}       

// checks if vmc config will resolve for a given algorithm & maxScanBusCount
bool DMD_VmcDspInfo::resolveVmc(bool packByPins, int maxScanBusCount)
{
    int numBus = getNumScanBus(packByPins);
    return ( (numBus <= maxScanBusCount) ? true : false);
} 

void DMD_VmcDspInfo::printConfig(bool packByPins, int maxScanBusCount)
{
    std::cout << "\n----------------------------------------------------------" << std::endl;
    std::cout << "Slot: " << _slot << ", Channels: " << _rngStart << " to " << _rngEnd << ", Number of Channels used: " << _numCh 
              << ", Resolve Status: " << (this->resolveVmc(packByPins, maxScanBusCount) ? "Pass" : "Fail") << std::endl;
    std::cout << "Number of DSP Send buses required for PackBySites algorithm: " << getNumScanBus(false) << std::endl;
    std::cout << "Number of DSP Send buses required for PackByPins algorithm: " << getNumScanBus(true) << std::endl;
    std::cout << "----------------------------------------------------------" << std::endl;

    std::map <int, int>::iterator iter;
    for (iter = _site_to_numPins.begin(); iter != _site_to_numPins.end(); ++iter) {
        std::cout << "\tSite: " << iter->first << ", Num of Pins: " << iter->second << std::endl;
    }

}
