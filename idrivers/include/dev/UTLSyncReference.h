#pragma once
#include <set>
#include <map>
#include <vector>
#include <iostream>
#include "dev/UTLSyncReferenceSupport.h"
#include "dev/UTLBurstSupport.h"
#include "cosmlib/string_util/PooledString.h"
#include "testerbus/hwaccess/HWContext.h"
//#include "UTL_ModelInterface.h" 

namespace LTXC {
  namespace Core {
    class EventFolder;
    class EventMessage;
    class Resource;
  }
}

namespace UTL {
  class IntM1D;
  class PinML;
  class StringS;
}

class utl_PinSRec;

class GlobalPatternSyncResolver
{
public:
    class SyncId
    {
    public:
        int m_patternId; // pattern in which this syncId is found
        int m_syncRefId; // the global sync ID
        int m_site;      // the site number (or UTL::NO_SITE)
        int m_crate;     // only for FX1 TMU triggers where we might need a trigger in each crate
        int m_sharedPatternId;
        int m_sharedSyncRefId;
        int m_sharedSite;
        int m_sharedCrate;
        SyncId ();
        SyncId (std::pair<int, int> patternSyncPair, int site = UTL::NO_SITES);
        SyncId (int patternId, int syncId, int site = UTL::NO_SITES, int crate = -1);
        SyncId(const SyncId &other);
        ~SyncId();
        bool operator< (const SyncId& other) const;
        bool operator== (const SyncId& other) const;

        // is same in everthing except the pattern

        bool IsShared() const;
        SyncId GetSharedId() const;
        void SetSharedId(const SyncId syncId);
    };
    // A "PatternTrigger" is really just a set of the pin resources associated with
    // a PatternTrigger resource. We don't have ids specifically for pattern trigger
    // resources, so the list of pins is a proxy for the trigger resource.
    class PatternTrigger : public LTXC::Core::Resource
    {
    private:
        int instance;  // which instance of the pattern trigger for this segment
        int userEvent; // >= 0 means that this trigger requires a specific user event
                       // -1 means just use UserX
    public:
        int GetSlotId() const;
        int GetSegmentId() const;
        int GetInstance() const;
        int GetUserEvent() const;


        bool operator< (const PatternTrigger& other) const;
        PatternTrigger() {}
        PatternTrigger(LTXC::Core::Resource rsrc, int instance_arg, int userEvent_arg) : 
            LTXC::Core::Resource(rsrc), instance(instance_arg), userEvent(userEvent_arg) {}
    };
    typedef std::set<PatternTrigger> TriggerSet; // a set of pattern trigger resources.

    //
    // Requirements for a pattern based syncref.
    class TriggerRequirements
    {
    public:
        LTXC::Cosmos::BitMask loadersMask;  // mask of loaders which include this pattern sync
        unsigned int crates;                // mask of crates which are destinations for the trigger
        TriggerSet availableTriggers;       // trigger resources which satisfy the requirements for this sync

        TriggerRequirements();
        ~TriggerRequirements();
        bool operator==(const TriggerRequirements& other) const;
        bool operator!=(const TriggerRequirements& other) const;
        void setAvailableTriggers(const TriggerSet &triggers, bool replace);
        bool isValidTrigger(const PatternTrigger& trigger) const;
        bool GetBestTrigger(const std::map<PatternTrigger, LTXC::Cosmos::BitMask>& usageMap, PatternTrigger& patternTrigger) const;
        bool HasCommonRequirements(const TriggerRequirements& other) { return loadersMask.hasIntersect(other.loadersMask); }
        TriggerRequirements &CombineRequirements(const TriggerRequirements& other);
    };
    static GlobalPatternSyncResolver *Instance();    // returns singleton instance

    ~GlobalPatternSyncResolver();
    //
    // The API called by the properties
    // 
    // Get triggers from the pinML that match the site and domain.
    TriggerSet GetAvailablePatternTriggers(const UTLBurstLoaderSupport &loader, int syncId, const UTL::PinML &pinML, UTL::SITE site = UTL::NO_SITES, int domainId = 0, int crateMask = 0);
    bool PinMLIsOnlyDigitalPins (const UTL::PinML& pins);
    LTXC::Core::Resource GetResourceFromPinML(const UTL::PinML &pinML, UTL::SITE site = UTL::NO_SITES);
    bool ChangeNotifySyncRefs(int loaderId);                    // flag the global resolve dirty
    bool SubmitThreadSyncRefs(int syncRefId, int threadId);     // Add the syncRef / loader combo to the trigger requirements
    bool UnsubmitThreadSyncRefs(int loaderId);                  // Remove the syncRef / loader combo from the trigger requirements
    bool GlobalResolveSyncRefs();                               // Assign the pattern triggers to the syncrefs
    bool PatternTriggerReport(const UTL::StringS& onStartSubFlowName); // Pattern Trigger report

    bool HasSyncRefPatternTriggerAssignment (SyncId syncId);
    GlobalPatternSyncResolver::TriggerSet GetSyncRefPatternTriggerAssignment (SyncId syncId);
    utl_PinSRec getPinRecForTrigger (PatternTrigger trigger);   // Lookup the pinRec of the first pin associated with the TriggerResource

private:
    bool triggerRefResolveDirty; // flag that a resolve needs doing

    typedef std::map <SyncId, TriggerRequirements> TriggerRequirementsMap;

    std::map <int, utl_PinSRec> resourceToPinSRecMap;      // map from a testerbus resource item to the corresponding pin record.
    std::map <int, std::set<int> > syncTableIdsByLoaderId; // map from a syncID to the loaders that have it
    std::map <int, std::set<int> > oldSyncTableIdsByLoaderId; // map from a syncID to the loaders that have it
    std::map <SyncId, PatternTrigger> syncIdToPatternTriggerMap; // map of assigned pattern triggers for each syncId
    TriggerRequirementsMap triggerRequirementsMap;         // map from syncId to its requirements
    static GlobalPatternSyncResolver *instance;            // singleton instance pointer

    // disallow any copy
    GlobalPatternSyncResolver();
    GlobalPatternSyncResolver(GlobalPatternSyncResolver const &);
    GlobalPatternSyncResolver &operator=(GlobalPatternSyncResolver const &);

    std::vector<int> GetHWSlotsForPinML(const UTLBurstLoaderSupport &loader);
    void BuildTriggerRequirementsMap(); 
    void GroupSharedSyncIds(TriggerRequirementsMap &newTriggerRequirementsMap);


    bool AllocatePatternTriggers();
    void DumpPatternTriggerAllocations(std::ostream& out, const std::map <SyncId, PatternTrigger> &patternTriggerAllocations);
    bool NotifyPatternSystem(bool reset = false);
    friend std::ostream& operator<< (std::ostream& out, const GlobalPatternSyncResolver::TriggerRequirements &triggerRequirements);
    friend std::ostream& operator<< (std::ostream& out, const GlobalPatternSyncResolver::TriggerRequirementsMap &triggerRequirements);
};


typedef std::set<LTXC::Cosmos::PooledString, LTXC::Cosmos::PooledString::CaselessCompare> AttributeSet;
typedef std::map<LTXC::Cosmos::PooledString, AttributeSet, LTXC::Cosmos::PooledString::CaselessCompare> AttributeMap;
typedef std::map<LTXC::Core::Resource, int> RsrcToSiteMap;

class SysSyncReference
{
public:
  SysSyncReference(unsigned int syncRefId);
  virtual ~SysSyncReference();

  static bool ValidateSyncTable(int syncRefId);
  static bool ValidateSyncAllocation(const UTL::StringS& SyncName, const UTL::PinML& Pins, bool isSource);
  // EVO_SyncReference standard operations
  bool execPrep(int contextId=0); // for internal use only: contextId=0 == not RF context
  bool execute(int contextId=0);
  bool ConnectPatternBaseSyncRef(int loaderId);
  void DisconnectPatternBasedSyncRef();
  void release();
  void releaseEventFolder(LTXC::Core::HWContext&);
  void releaseRFFolder(LTXC::Core::HWContext&);
  void releasePatternFolder(LTXC::Core::HWContext&);
  bool getSyncLine(const UTL::StringS& syncName, UTL::PinML const &pins, UTL::IntM1D &syncLine, bool isSource);
  bool getBackplaneSyncLine(const UTL::StringS& syncName, UTL::IntM& syncLines);
  bool getSyncLineForPatternTrigger(const UTL::StringS& syncName, UTL::SITE site, int& patTrigLine);
  bool getSyncLineForGDT(const UTL::StringS& syncName, UTL::PinML const &pins, UTL::IntM1D &crates, UTL::IntM1D &syncLine);
  bool getSyncLineForPatternTriggerGDT(const UTL::StringS& syncName, UTL::IntM1D &crates, UTL::IntM1D &syncLine);
  // Get the allocated pattern triggers which match the hwTypes filter and their associated sync lines.
  bool getPatternTriggerAndSyncLines(utl_HWAttr hwTypes, std::vector<int>& slotId, std::vector<int>& segmentId, std::vector<int>& instanceId, std::vector<int>& syncLinesVal, std::vector<std::string> &syncRefs);
  bool LineAllocationReport(); // Trigger Line Allocations report

  void generateEvent(utl_PinSRec const &sourcePinSRec, UTL::StringS const &syncRefName);
  void waitForTrigger(std::string const &pinName);
  void clearHistory(utl_PinSRec const &destinationPinSRec, UTL::StringS const &syncRefName);
  bool hasOccured(utl_PinSRec const &destinationPinSRec, UTL::StringS const &syncRefName);
  bool isGenerator(std::string const &pinName);
  UTL::StringS getName() const { return syncAccess.GetSyncTableName(); }
  int getSyncRefId() const { return syncAccess.GetID(); }
  const RsrcToSiteMap &getRsrcToSiteMap() const { return rsrcToSiteMap; }

  // RF pin operations
  bool reportRFTriggerPins(UTL::StringS const &syncRowName,
                           const UTL::PinML &rfPinML, 
                           const UTL::PinML &substPinML,
                           bool isSource,
                           int contextID, 
                           int transactionCount);

  void reportDeletedRFSetup(int contextID);
  bool resolveRFTriggerPins();

protected:
  virtual AttributeMap MakeAttributesFromSyncRow (UTLSyncReferenceSupport &syncAccess, int row, int eventNum = -1);
private:
  UTLSyncReferenceSupport syncAccess;
  int currentLoaderId; // id of the currently connected loader
  LTXC::Core::EventFolder *eventFolder;
  LTXC::Core::EventFolder *patternEventFolder;
  LTXC::Core::EventFolder *rfEventFolder;
  RsrcToSiteMap rsrcToSiteMap;

  // helper to clear members
  void clear();
  LTXC::Core::Resource GetResourceFromPinML(const UTL::PinML &pinML, UTL::SITE site, const UTL::StringS &syncName, bool isSrc);
  std::string buildEventMessageName(int row, UTL::SITE site);
  LTXC::Core::EventMessage* const getEventMessageByResourceName(std::string const& resourceName) const;
  LTXC::Core::EventMessage *const findEventMessage(LTXC::Core::ResourceItem const &destinationRsrcItem, UTL::StringS const &syncRefName) const;
  LTXC::Core::EventMessage *const findEventMessage(utl_PinSRec const &sourcePinSRec, UTL::StringS const &syncRefName) const;
  bool addSourceIntent(LTXC::Core::EventMessage *eventMsg , int row, UTL::SITE site);
  bool addPatternTriggerSourceIntent(LTXC::Core::EventMessage *eventMsg, int row, GlobalPatternSyncResolver::SyncId syncId);
  bool addDestinationIntent(LTXC::Core::EventMessage *eventMsg, int row, UTL::SITE site);
  // allocate all pin-based sync lines for the current SyncTable
  void allocateSyncLines(int contextId);
  bool ConnectSyncLinesRF();

  // disallow any copy
  SysSyncReference(SysSyncReference const &);
  SysSyncReference &operator=(SysSyncReference const &);
};

class SysSyncReferenceMgr
{
public:
public:
  ~SysSyncReferenceMgr();

  // returns singleton instance
  static SysSyncReferenceMgr *Instance();

  // get SysSyncReference instance for syncRefId, or create one if necessary
  SysSyncReference *GetSyncReference(int syncRefId);
  bool currentSyncReference(SysSyncReference *syncRef);
  void clearAllSyncRefBySectionNum();

private:
    typedef std::vector<SysSyncReference *> SysSyncReferenceList;
    typedef std::vector<UTL::Sites> SysSyncReferenceSitesList;
    SysSyncReferenceList syncRefBySyncRefId;
    SysSyncReferenceList syncRefBySectionNum;
    SysSyncReferenceSitesList syncRefActSitesBySectionNum;
    static SysSyncReferenceMgr *instance;
    
    SysSyncReferenceMgr() {}
    
    // disallow any copy
    SysSyncReferenceMgr(SysSyncReferenceMgr const &);
    SysSyncReferenceMgr &operator=(SysSyncReferenceMgr const &);
};

