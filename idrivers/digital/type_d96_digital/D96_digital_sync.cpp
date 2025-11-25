// ***************************************************************************** 
// D96_digital_sync.cpp
// This is the physical driver for the SyncRef syntax of the Phoenix digital. 
// ***************************************************************************** 

#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "D96_digital.h"
#include "DMD_SyncRefCache.h"
#include <dev/UTLBurstSupport.h>
#include <CInstrumentManager.h>
#include <map>

static UTL_PROPERTY_MANAGER *pMan = NULL;

static bool _debug = false;

// ***************************************************************************** 
// general service

namespace {

void debugDumpDigitalSyncConnects()
{
    fprintf(stdout, "  Digital Sync Connections:\n");
    DMD_SyncRefCache::Instance().DebugDump();
}

bool hasDMDPin(const PinM& pin)
{
    utl_IPinML iPins = UTL_GetInternalPinML(pin);
    iPins.SetFilter(DIGITAL_D96_DRIVER::GetHwAttrFilter());
    utl_IPinMLIter iPinIter = iPins.Begin();
    if (!iPinIter.End())
        return true;
    return false;
}

bool GetSyncRefPatternTriggerAndSyncLine(std::vector<UTL_PatternTrigger> &triggers, std::vector<int> &lines, bool debug)
{
    utl_HWAttr hwTypes(DIGITAL_D96_DRIVER::GetHwAttrFilter()); 

    std::vector<std::string> dummy;
    if(!UTL_GetSyncRefPatternTriggerAndSyncLine(hwTypes, triggers, lines, dummy)) {
        char errMsg[256];
        sprintf(errMsg, "D96_SB_EXEC::Write SBTask_ConSyncRefs: UTL_GetSyncRefPatternTriggerAndSyncLine failed");
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);
        return false;
    }

    // Verify that all lines are between 0 and 7.
    std::vector<UTL_PatternTrigger> badTriggers;
    std::vector<int> badLines;
    int numLines(lines.size());
    for(int i=0; i < numLines; ++i) {
        UTL_PatternTrigger trigger(triggers[i]);
        int line(lines[i]);
        if((line < 0) || (line > 7)) {
            badTriggers.push_back(trigger);
            badLines.push_back(line);
        }
    }
    if(badLines.size() > 0) {
        std::stringstream msg;
        msg << "D96_SB_EXEC::Write SBTask_ConSyncRefs: UTL_GetSyncRefPatternTriggerAndSyncLine returned invalid lines (must be between 0 and 7)" << std::endl;

        for(int i=0; i < badLines.size(); ++i) {
            UTL_PatternTrigger trigger(badTriggers[i]);
            int line(badLines[i]);
            msg << " trigger.slotId = " << trigger.slotId
                << " trigger.segmentId = " << trigger.segmentId
                << " trigger.instance = " << trigger.instance
                << " line = " << line << std::endl;
        }
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
        return false;
    }

    if(debug) {
        for(int i=0; i < numLines; ++i) {
            UTL_PatternTrigger trigger(triggers[i]);
            int line(lines[i]);

            std::cout << " UTL_GetSyncRefPatternTriggerAndSyncLine"
                      << " trigger.slotId = " << trigger.slotId
                      << " trigger.segmentId = " << trigger.segmentId
                      << " trigger.instance = " << trigger.instance
                      << " line = " << line << std::endl;
        }
    }
    return true;
}

}  // end namespace

// ***************************************************************************** 
// Properties classes
// ***************************************************************************** 

class D96_SB_EXEC : public UTL_PROPERTY_STRUCT
{
public:
    D96_SB_EXEC () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_SB_EXEC, 
                        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                    UTL_PROPERTY_WITHOUT_CACHE |
                                                    UTL_PROPERTY_WITHOUT_READ))
    {
        _debug = (getenv("D96_SB_EXEC_DEBUG") != NULL);
    }

    void Write(const UTL_GENERIC_STRUCT & value);
    bool Validate(const UTL_GENERIC_STRUCT & value) const;
};

bool D96_SB_EXEC::Validate(const UTL_GENERIC_STRUCT & value) const
{
    UTL_DigitalSyncRefStruct* pValue((UTL_DigitalSyncRefStruct*) &value);
    bool status = true;
    IntM1D syncLines(1);

    switch(pValue->Task) {

       case SBTask_ConPinRefTrg:               // ConnectSyncRefTrigger(SyncRef, Pin, CmpPath, EdgeType, TrigMode)
        {
            if(hasDMDPin(pValue->Pin)) {

                if(DMD_SyncRefCache::Instance().HasPatBasedConnection()) {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "ConnectSyncRefTrigger() cannot be used at the same time as a pattern based trigger.");
                    status = false;
                }
                if (!UTL_GetSyncRefSourceLine(pValue->SyncRef, pValue->Pin, syncLines)) {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Invalid SyncRef or Pin passed to ConnectSyncRefTrigger().");
                    status = false;
                }
                if (pValue->CmpPath != DIGITAL_CMP_VOH) {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                                    "Only a CmpPath of DIGITAL_CMP_VOH is allowed on ConnectSyncRefTrigger().");
                    status = false;
                }
                if (pValue->TriggerMode != DIGITAL_TRIGGER_PULSE) {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                                    "Only a TriggerMode of DIGITAL_TRIGGER_PULSE is allowed on ConnectSyncRefTrigger().");
                    status = false;
                }
            }
            break;
        }
        case SBTask_ConSyncRefs: // ConnectSyncRefs(Burst) and ConnectSyncRefs(Pattern)
        {
            if(DMD_SyncRefCache::Instance().HasPinBasedConnection()) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "ConnectSyncRefs() cannot be used at the same time as a pin based trigger.");
                status = false;
            }
            break;
        }
    }
    if(!status)
        pValue->SetStatus(SB_STATE_STATUS_ERROR_STATE);
    return status;
}

void D96_SB_EXEC::Write(const UTL_GENERIC_STRUCT & value)
{
    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    UTL_DigitalSyncRefStruct* pValue((UTL_DigitalSyncRefStruct*) &value);

    try {

        CSCInstrumentType* instType = instrMgr->getInstrumentTypePtr(csc::keInstrumentType_DPin96);
        if (instType == NULL)
            return;

        DMD_SyncRefCache &syncRefCache(DMD_SyncRefCache::Instance());
        switch(pValue->Task) {
    
            case SBTask_ConPinRefTrg:               // ConnectSyncRefTrigger(SyncRef, Pin, CmpPath, EdgeType, TrigMode)
            {
                if(_debug) {
                    std::cout << "D96_SB_EXEC::Write case SBTask_ConPinRefTrg pValue->SyncRef = " 
                              << pValue->SyncRef << " pValue->Pin = " << pValue->Pin << std::endl;
                }

                if(!hasDMDPin(pValue->Pin))
                    return;

                // Check for an existing connection on this SyncRef.  If one is found and the parameters
                // match the previous connection, ignore this request entirely.
                if(syncRefCache.HasExistingConnection(pValue))
                    return;

                CSC::DMD::CSCEventType eventType =
                    CSC::DMD::EVTTYPE_DPIN96_COMP_HI;  // the only supported DPIN96 event
                CSC::DMD::CSCPolarity polarity =
                    (pValue->EdgeType == EDGE_RISING) ? CSC::DMD::POSITIVE : CSC::DMD::NEGATIVE;

                IntM1D syncLines(1);
                UTL_GetSyncRefSourceLine(pValue->SyncRef, pValue->Pin, syncLines);

                const utl_IPinML iPins = UTL_GetInternalPinML(pValue->Pin);
                utl_IPinMLIter pinItr;
                utl_IRIntM1DIter syncItr(syncLines, pinItr);
                bool saveParams(false);
                for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
                    saveParams = true;
                    csc::SignalID sigId(UTL_DMDGetSignalID(*pinItr));
                    int syncLine = *syncItr;
                    // Handle a sync line that's shared across sites.
                    int dmdSite = UTL_DMDSites::getDMDSite((*pinItr).GetSite());

                    // connect the digital pin event to the assigned sync line
                    instType->connectSyncEvent(sigId, dmdSite, eventType, syncLine);
                    instType->tmsIcSetStartSlope(sigId, polarity);

                    // disconnect master digital board after first connecting the desired instrument to the sync line
                    instrMgr->setMasterBoardTriggerLinesDriven(1 << syncLine, false);
                }

                // record connection parameters locally for later
                if(saveParams)
                    syncRefCache.SaveConnectionParameters(pValue);
                break;
            }
            case SBTask_ConSyncRefs: // ConnectSyncRefs(Burst) and ConnectSyncRefs(Pattern)
            {
                if(_debug) {
                    std::cout << "D96_SB_EXEC::Write case SBTask_ConSyncRefs pValue->BurstLoaderID = " 
                              << pValue->BurstLoaderID << std::endl;
                }

                int loaderId(pValue->BurstLoaderID);

                UTLBurstLoaderSupport loaderAccess(loaderId);
                std::vector<UTLBurstLoaderSupport::PatSyncRefIdPair> triggerRefs = loaderAccess.GetSyncReferences ();                
                if (triggerRefs.empty())
                    return; // no syncrefs in burst

                // Check for an existing connection on this Burst.  
                // If one is found then ignore this request entirely.
                int syncBurstLoaderID(syncRefCache.GetSyncBurstLoaderID());
                if(loaderId == syncBurstLoaderID)
                    return;

                // Get the current sync ref pattern triggers and lines.
                std::vector<UTL_PatternTrigger> triggers;
                std::vector<int> lines;
                if(!GetSyncRefPatternTriggerAndSyncLine(triggers, lines, _debug)) {
                    pValue->SetStatus(SB_STATE_STATUS_ERROR_STATE);
                    return;
                }

                // Get the PGMaster slot
                unsigned int pgMasterSlot(instrMgr->getPGMasterSlot());

                // vector sizes are guaranteed to be the same
                for(int i=0; i < lines.size(); ++i) {
                    UTL_PatternTrigger trigger(triggers[i]);
                    int line(lines[i]);
                    bool isPGMaster(pgMasterSlot == trigger.slotId);
                    instrMgr->connectPatternTrigger(trigger.slotId, 0, line, isPGMaster);
                    if(!isPGMaster)
                        instrMgr->setMasterBoardTriggerLinesDriven(1 << line, false);
                }

                if(lines.size() > 0)
                    syncRefCache.SetSyncBurstLoaderID(loaderId); // save for disconnect
                break;
            }
            case SBTask_DiscSyncRef:                // DisconnectSyncRef(SyncRef)
            {
                if(_debug) {
                    std::cout << "D96_SB_EXEC::Write case SBTask_DiscSyncRef pValue->SyncRef = " 
                              << pValue->SyncRef << std::endl;
                }

                CSC::DMD::CSCEventType eventType =
                    CSC::DMD::EVTTYPE_DPIN96_COMP_HI;  // the only supported DPIN96 event

                SyncSrcEvent* syncSrcEvent(syncRefCache.GetConnectionParameters(pValue->SyncRef));
                if (syncSrcEvent != NULL) {
                    IntM1D syncLines(1);
                    UTL_GetSyncRefSourceLine(pValue->SyncRef, syncSrcEvent->getPin(), syncLines);

                    const utl_IPinML iPins = UTL_GetInternalPinML(syncSrcEvent->getPin());
                    utl_IPinMLIter pinItr;
                    utl_IRIntM1DIter syncItr(syncLines, pinItr);
                    for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
                        csc::SignalID sigId(UTL_DMDGetSignalID(*pinItr));
                        int syncLine = *syncItr;
                        // Handle a sync line that's shared across sites.
                        int dmdSite = UTL_DMDSites::getDMDSite((*pinItr).GetSite());

                        // connect master digital board before disconnecting the desired instrument from the sync line
                        instrMgr->setMasterBoardTriggerLinesDriven(1 << syncLine, true);

                        instType->disconnectSyncEvent(sigId, dmdSite, eventType, syncLine);
                    }

                    // remove connection parameters from the local connection map
                    syncRefCache.DeleteConnectionParameters(pValue->SyncRef);
                }
                break;
            }
            case SBTask_DisconnectAll:              // DisconnectSyncRefs()
            {
                if(_debug) {
                    std::cout << "D96_SB_EXEC::Write case SBTask_DisconnectAll" << std::endl;
                }

                // connect master digital board before disconnecting all instruments
                instrMgr->setMasterBoardTriggerLinesDriven(0xff, true);

                // clear hardware connections
                instType->disconnectAllSyncEvents();

                // walk list of active connections and mark them disconnected
                syncRefCache.DeleteAllConnectionParameters();

                int syncBurstLoaderID(syncRefCache.GetSyncBurstLoaderID());
                if(syncBurstLoaderID != -1) {
                    // Get the current sync ref pattern triggers and lines.
                    std::vector<UTL_PatternTrigger> triggers;
                    std::vector<int> lines;
                    if(!GetSyncRefPatternTriggerAndSyncLine(triggers, lines, _debug)) {
                        pValue->SetStatus(SB_STATE_STATUS_ERROR_STATE);
                        return;
                    }

                    // vector sizes are guaranteed to be the same
                    for(int i=0; i < lines.size(); ++i) {
                        UTL_PatternTrigger trigger(triggers[i]);
                        int line(lines[i]);
                        instrMgr->disconnectPatternTrigger(trigger.slotId, 0, line);
                    }
                    syncRefCache.SetSyncBurstLoaderID(-1);
                }
                break;
            }
        }

        if(_debug) {
            debugDumpDigitalSyncConnects();
        }
    }
    catch (CSCFatalException &e) {
        pValue->SetStatus(SB_STATE_STATUS_ERROR_STATE);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    catch (CSCErrorException &e) {
        pValue->SetStatus(SB_STATE_STATUS_ERROR_STATE);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    catch (CSCException &e) {
        pValue->SetStatus(SB_STATE_STATUS_ERROR_STATE);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
}

// ***************************************************************************** 

void DIGITAL_D96_DRIVER::InitializeSync()
{
    pMan = GetPropertyManager();

    RegisterProperty (new D96_SB_EXEC ());
}
