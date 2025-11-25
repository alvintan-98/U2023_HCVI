#include "dev/UTLSyncReference.h"
#include <UnisonDriver.h> // required as system_phx.h is intentionally not self contained
// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SiteHelper.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/InstanceTable.h"
// lc-comp/cosmos/cosmlib
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"
// idrivers/include/dev
#include <UTL_ModelInterface.h>
#include "Profiler/Region_Timer.hxx"
//#define SYS_SYNC_DEBUG
#undef TC
#include "vector"
#include "UTLErrorHandlerSA.hxx"
#include "primitives.h" // for TR_DEBUG_PROD
#include <boost/lexical_cast.hpp>
#include <sstream>
#include <algorithm>
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "dev/UTL_LevelsSupport.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "TriggerRefId.hxx"

//
// TR Debug bit usage word: sync_reference
// BIT_2 - the pattern sync ref resolve process
// BIT_3 - main folder creation
// BIT_4 - rf folder creation
// BIT_5 - folder registration
// BIT_6 - folder allocation
// BIT_7 - pattern sync ref results
// BIT_8 - available pattern triggers
// BIT_9 - allocation reports

using namespace LTXC;
using namespace std;
using boost::lexical_cast;

std::ostream& operator<< (std::ostream& out, const GlobalPatternSyncResolver::PatternTrigger &trig)
{
    out << "(SLOT_" << trig.GetSlotId() << ", Segment:" << trig.GetSegmentId() << ", Trigger:" << trig.GetInstance() << ")";
    return out;
}

ostream& operator<< (ostream& out, const GlobalPatternSyncResolver::TriggerSet &arr)
{
    if (arr.empty())
        out << "<No pattern trigger resources found>";

    std::map < int, std::set<int> > slotToTriggerSetMap;
    for (GlobalPatternSyncResolver::TriggerSet::const_iterator arrIter = arr.begin(); arrIter != arr.end(); arrIter++)
        slotToTriggerSetMap[arrIter->getSlotId()].insert(arrIter->GetInstance());

    for (std::map < int, std::set<int> >::iterator slotToTriggerSetMapIter = slotToTriggerSetMap.begin(); slotToTriggerSetMapIter != slotToTriggerSetMap.end(); slotToTriggerSetMapIter++)
    {
        int slotId = slotToTriggerSetMapIter->first;
        std::set<int> triggerSet = slotToTriggerSetMapIter->second;
        if (slotToTriggerSetMapIter != slotToTriggerSetMap.begin())
            out << ", ";
        out << "SLOT_" << slotId << "(";
        for (std::set<int>::iterator triggerSetIter = triggerSet.begin(); triggerSetIter != triggerSet.end(); triggerSetIter++)
        {
            if (triggerSetIter != triggerSet.begin())
                out << ", ";
            out << *triggerSetIter;
        }
        out << ")";
    }
    return out;
}

namespace {
    const char *USER("User");
    const char *MSG_SEP("|");
    const char *RF_SEP("_RF_CTXT_");
    const int UNDEFINED_CONTEXT_ID(-1);

    int _debugFlags(Cosmos::EnvAccess::getInt("UTL_SyncReferenceDebug",0));

    //----------------------------------------------------------------------------------------------------------------
    //----------------------------------------------------------------------------------------------------------------
    class EvPin { // Helper class for RF pin substituion.
        // RF pins use AWG for source / DSP for measure.  The AWG/DSP have trigger (event) capability.
        //  This object maps the EvPin to the associated AWG/DSP pin for EventFolder definition.
        friend std::ostream &operator<<(std::ostream &str, const EvPin &rhs) {
            str<<"EvPin:row["<<rhs._rowName<<"] pinML="<<rhs._pinML<<", bldId="<<rhs._buildId
               <<", substPinML="<<rhs._substPinML<<", "<<rhs._subTbRsrc;
            return str;
        }
        const std::string _rowName; // Set at instantiation time.
        const PinML _pinML;
        PinML _substPinML;  // Set by UTL_ReportRFTriggerPins.
        Core::Resource _subTbRsrc; // Used to help optimize when needs rebuilding.
        unsigned _buildId;
    public:
        EvPin(const std::string &rowName, const PinML &pinML, const Core::Resource &rsrc=Core::Resource()) :
            _rowName(rowName), _pinML(pinML), _substPinML(UTL_VOID), _subTbRsrc(rsrc), _buildId(0) {
            if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_4, 0) || _debugFlags&0x10)
                std::cout<<"EvPin::"<<*this<<std::endl;
        }
        EvPin(const EvPin &rhs) : 
            _rowName(rhs._rowName), _pinML(rhs._pinML), _substPinML(rhs._substPinML), 
            _subTbRsrc(rhs._subTbRsrc), _buildId(rhs._buildId) { 
        }
        ~EvPin() { }
        
        const std::string      &rowName() const { return _rowName; }
        const PinML              &pinML() const { return _pinML; } 
        const PinML           &subPinML() const { return _substPinML; } 
        const Core::Resource &subTbRsrc() const { return _subTbRsrc; } 

        bool matches(const EvPin *rhs) const {
            return (rhs != 0) && (_rowName == rhs->_rowName) && (_pinML == rhs->_pinML) && (_subTbRsrc == rhs->_subTbRsrc);
        }
        bool contains(const EvPin *rhs) const { // Contains only looks at name and testerBus resource group.
            return (rhs != 0) && (_rowName == rhs->_rowName) && _subTbRsrc.fullyContains(rhs->_subTbRsrc);
        }
        const PinML *getSubstitutePinML(const std::string &rowName, const PinML &pinML) const {
            return (rowName == _rowName) && (pinML == _pinML) ? &_substPinML : 0;
        }
        bool update(const std::string &rowName, const PinML &pinML, const PinML &substPinML,
                    const Core::Resource &subTbRsrc, bool isGen, unsigned buildId);

        EvPin& operator=(const EvPin&) = delete; // No assignment.
    };
    typedef std::vector<EvPin*> EvPinVector;
    //--------------------------------------
    class RfFolderContext {
        friend std::ostream &operator<<(std::ostream &str, const RfFolderContext &rhs) {
            str<<"Uid:"<<rhs._bldId<<", Cid:"<<std::hex<<rhs._cxtId<<std::dec<<", Rows:";
            for(auto const &row : rhs._rows) str<<" "<<row;
            return str;
        }
        unsigned _bldId; // Build UID established in RF.Prepare.
        unsigned _cxtId; // RfSetup-ContextId and SyncRows currently active.
        std::set<std::string> _rows;
    public:
        RfFolderContext(): _bldId(0), _cxtId(0) { } 
        RfFolderContext(const RfFolderContext &rhs): _bldId(rhs._bldId), _cxtId(rhs._cxtId), _rows(rhs._rows) { } 
        ~RfFolderContext() { }
        unsigned getBuildId()   const { return _bldId; }
        unsigned getContextId() const { return _cxtId; }
        const std::set<std::string> &getRows() const { return _rows; }
        bool operator<(const RfFolderContext &rhs) const {
            if (_cxtId < rhs._cxtId) return true;
            if (_cxtId != rhs._cxtId) return false;
            return _rows < rhs._rows;
        }
        bool addEntry(unsigned uid, unsigned cid, const std::string &row) {
            bool reset((uid != _bldId) || (cid != _cxtId));
            if (reset) {
                _bldId = uid;
                _cxtId = cid;
                _rows.clear();
            }
            if (!row.empty()) _rows.insert(row);
            return reset;
        }
        void clear() {
            _bldId = _cxtId = 0;
            _rows.clear();
        }
        RfFolderContext &operator=(const RfFolderContext&) = delete; // No assignment
    };
    struct RfFolderData {
        const RfFolderContext *context; // contextId and SyncRows currently being built.
        EvPinVector genPins;
        EvPinVector destPins;
        Core::EventFolder *evFolder;
        RfFolderData(): context(0), evFolder(0) { }
    };
    //--------------------------------------
    //--------------------------------------
    class RfEventManager { 
        // Rf Event manager, manages the the rfEventFolders for each Unison SyncTable (1 per table).
        // When the syncTable is first processes, all syncRows are scanned and rfPins are added:
        //  _rfGenPins  = contains all syncRows with rfPins identified as sync Generators.
        //  _rfDestPins = contains all syncRows with rfPins identified as sync Destination.
        // Then during RF.Prepare, the active RfPins are updated and the rfEventFolder is created / registered.
        const Core::Resource _nullRsrc;
        EvPinVector _rfGenPins;  // Event Generator pin(s), if more than 1 only first pin is used.
        EvPinVector _rfDestPins; // Event Destination pins.
        std::set<std::string> _unResolvedRows; // SyncRows that are not resolved.

        std::map<RfFolderContext, RfFolderData> _knownFolders;

        RfFolderContext _buildContext; // contextId and SyncRows currently being built.
        EvPinVector _cxtGenPins;  // pointer to current context gen pins.
        EvPinVector _cxtDestPins; // pointer to current context dest pins.


        //--------------------------------------
        unsigned _updateUid;
        void setUpdateUid() {
            static unsigned updCounter(0);
            _updateUid = ++updCounter;
        }
        //--------------------------------------
        RfEventManager(): _updateUid(0) { }
        ~RfEventManager() { deleteAll(); }
        //---------------------------------------------------------------------
    public:
        static RfEventManager &get(int syncTableId) { // Every UNO syncTable object is assigned an RfEventManager.
            typedef std::map<int,RfEventManager*> ManagerMap;
            static ManagerMap *mgrMap(new ManagerMap); // Compiler assures one time thread-safe instiantiation.
            auto itr(mgrMap->emplace(syncTableId, (RfEventManager*)0).first);
            if (!itr->second) itr->second = new RfEventManager;
            return *itr->second;
        }

        unsigned getUpdateUid() const { return _updateUid; }

        const EvPinVector &getRfGenPins()  const { return _rfGenPins; }
        const EvPinVector &getRfDestPins() const { return _rfDestPins; }

        void deleteAll(); // Reprocess SyncTable starts from scratch then stores all EvPins
        void storeRfPin(bool isGen, const std::string &rowName, const PinML &pinML);

        // RF.Prepare calls updatePins for all active RF related sync pins
        void updatePins(const std::string &rowName, const PinML &rfPinML, const PinML &subPinML, 
                        const Core::Resource &subTbRsrc, bool isGen, int contextId, unsigned buildUid);
        // RF.Prepare calls getBuildFolderData after all pins are updated.
        RfFolderData &getBuildContextFolderData(bool &rebuild);

        // RF.DeleteSetup calls into area to have associated eventFolders deleted.
        bool clear(int contextId, Core::EventFolder*);

        // Search gen or dest list for matching RF pin and sync row name for substitute PinML. Empty PinML returned if no match.
        const PinML &getSubstitutePinML(bool isGen, const UTL::StringS &rowName,const PinML &rfPinML) const;

        void removeUnresolvedRow(const std::string &rowName) { _unResolvedRows.erase(rowName); }
        bool hasUnresolvedRow(const std::string &rowName) const { return _unResolvedRows.count(rowName); }

        const RfFolderContext &getBuildContext() const { return _buildContext; }
        void clearBuildContext() { _buildContext.clear(); }

        //--------------------------------------
        // Debug
        void display() const;

        static bool isRFPin(const utl_PinSRec &pinRec) {
            UTLPinType pinType(pinRec.GetPinTypeID());
            return (pinType.GetBasicType() == UTL::PINTYPE_RF_PIN);
        }

        RfEventManager(const RfEventManager&) = delete; // No copies
        RfEventManager& operator=(const RfEventManager&) = delete; // No assignment.
    };

    //--------------------------------------
    void RfEventManager::storeRfPin(bool isGen, const std::string &syncRowName, const PinML &pinML)
    {
        if (pinML != UTL::UTL_VOID) {
            PinML rfPinML; // Extract the RF component of the pin.
            utl_IPinML pinIPinML(UTL_GetInternalPinML(pinML));
            int const numPins(pinIPinML.GetNumPins()); // Must use direct site iteration to access loaded sites.
            for (SiteIter str(LoadedSites.Begin()); !str.End(); ++str) {
                for (int idx(0); idx < numPins; ++idx) {
                    utl_PinSRec const& pinRec(pinIPinML.GetPinRec(*str, idx));
                    unsigned int pinTypeId(pinRec.GetPinTypeID());
                    UTLPinType pinType(pinTypeId);
                    if (pinType.GetBasicType() == UTL::PINTYPE_RF_PIN)
                        rfPinML += PinM(pinRec.GetPinName());
                }
            }
            if (rfPinML.GetNumPins() > 0) {
                _unResolvedRows.insert(syncRowName); // This is a rfPin, add to the pinTable.
                EvPinVector &pVec(isGen ? _rfGenPins : _rfDestPins);                
                for(PinMLIter pinItr(rfPinML.Begin()); !pinItr.End(); ++pinItr)
                    pVec.push_back(new EvPin(syncRowName, *pinItr, _nullRsrc));
                setUpdateUid();
            }
        }
    }

    //--------------------------------------
    RfFolderData &RfEventManager::getBuildContextFolderData(bool &rebuild)
    {
        auto evItr(_knownFolders.emplace(_buildContext, RfFolderData()).first);
        RfFolderData &data(evItr->second);
        if (data.context == 0) {
            data.context = &evItr->first;
            rebuild = true;
        }
        if (!rebuild) {
            rebuild |= (_cxtGenPins.size() != data.genPins.size());  // Generator must match.
            rebuild |= (_cxtDestPins.size() > data.destPins.size()); // If existing folder has more destination this may be ok.
            if (!rebuild) 
                for(int i(_cxtGenPins.size()); --i >= 0 && !rebuild; )
                    rebuild |= !_cxtGenPins[i]->matches(data.genPins[i]); // Generators must match.
            if (!rebuild) // Walk dest in order from from cxtDestPins matching to existing folder pins.
                for(unsigned i(0), j(0), csz(_cxtDestPins.size()), fsz(data.destPins.size()); (i < csz) && !rebuild; ++i) {
                    for(; j < fsz; ++j)
                        if (data.destPins[j] && data.destPins[j]->contains(_cxtDestPins[i]))
                            break;
                    if (j >= fsz) rebuild = true;
                }
        }
        if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_4, 0) || _debugFlags&0x10) {
            std::cout <<"RFEventManager:getContextFolder:"<<_buildContext
                      <<"\n*  cxtPins:"<<_cxtGenPins.size()<<","<<_cxtDestPins.size()
                      <<" fldPins:"<<data.genPins.size()<<","<<data.destPins.size()
                      <<(rebuild?" == NeedRebuild":" == Reusing")
                      <<std::endl;
            if (rebuild && (data.evFolder != 0)) {
                std::cout<<"*  Folder["<<data.evFolder->getUid()
                         <<"]:"<<data.evFolder->getName()
                         <<", #Msgs="<<data.evFolder->getMessages().size()
                         <<std::endl;
                for(auto pin : data.genPins)
                    std::cout<<"*  FldGen:"<<*pin<<std::endl;
                for(auto pin : _cxtGenPins)
                    std::cout<<"*  CxtGen:"<<*pin<<std::endl;
                for(auto pin : data.destPins)
                    std::cout<<"*  FldDst:"<<*pin<<std::endl;
                for(auto pin : _cxtDestPins)
                    std::cout<<"*  CxtDst:"<<*pin<<std::endl;
            }
        }
        if (rebuild) {
            // Rebuild needed, Need to cleanout and repopulate pinlist.
            while(!data.genPins.empty()) { 
                delete data.genPins.back();
                data.genPins.pop_back();
            }
            while(!data.destPins.empty()) {
                delete data.destPins.back();
                data.destPins.pop_back();
            }
            // Pins must be stuffed in order of main table build so reuse checking works properly.
            for(unsigned i(0), sz(_cxtGenPins.size()); i < sz; ++i)
                data.genPins.push_back(new EvPin(*_cxtGenPins[i])); 
            for(unsigned i(0), sz(_cxtDestPins.size()); i < sz; ++i) 
                data.destPins.push_back(new EvPin(*_cxtDestPins[i])); 
            setUpdateUid();
        }
        return data;
    }

    //--------------------------------------
    void RfEventManager::updatePins(const std::string &syncRowName, const PinML &rfPinML, const PinML &substPinML,
                                    const Core::Resource &subTbRsrc, bool isGen, int contextId, unsigned buildUid)
    {
        bool newBld(_buildContext.addEntry(buildUid, contextId, syncRowName));
        if (newBld) {
            while(!_cxtGenPins.empty())  _cxtGenPins.pop_back(); // Remove all current pins without memory release.
            while(!_cxtDestPins.empty()) _cxtDestPins.pop_back();
            setUpdateUid();
        }

        if (isGen) {
            for(auto pin : _rfGenPins)
                if (pin->update(syncRowName, rfPinML, substPinML, subTbRsrc, true, buildUid))
                    _cxtGenPins.push_back(pin); // Pin used in buildContext.
        }
        else {
            for(auto pin : _rfDestPins)
                if (pin->update(syncRowName, rfPinML, substPinML, subTbRsrc, false, buildUid))
                    _cxtDestPins.push_back(pin); // Pin used in buildContext.
        }
    }

    //--------------------------------------
    const PinML &RfEventManager::getSubstitutePinML(bool isGen, const UTL::StringS &syncRowName, 
                                                  const PinML &rfPinML) const
    {
        std::string rowName(syncRowName);
        const EvPinVector &pVec(isGen ? _rfGenPins : _rfDestPins);
        for(auto itr(pVec.begin()), etr(pVec.end()); itr!=etr; ++itr) {
            const PinML *substPinML((*itr)->getSubstitutePinML(rowName, rfPinML));
            if (substPinML != 0)
                return *substPinML;
        }
        static PinML nullPinML(UTL_VOID);
        return nullPinML;
    }

    //--------------------------------------
    void RfEventManager::deleteAll()
    {
        for(auto &rfPin : _rfGenPins)
            delete rfPin;
        _rfGenPins.clear();

        for(auto &rfPin : _rfDestPins)
            delete rfPin;
        _rfDestPins.clear();
        
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        for(auto const &mItem : _knownFolders) {
            for(auto pin : mItem.second.genPins)
                delete pin;
            for(auto pin : mItem.second.destPins)
                delete pin;
            if (mItem.second.evFolder) {
                mItem.second.evFolder->releaseFolder(hwc);
                delete mItem.second.evFolder;
            }
        }
        _knownFolders.clear();
        
        clearBuildContext();
        setUpdateUid();
    }

    //--------------------------------------
    bool RfEventManager::clear(int contextId, Core::EventFolder *currFolder)
    {
        bool didMatch(false);
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        for(auto itr(_knownFolders.begin()); itr != _knownFolders.end(); )
            if (itr->first.getContextId() == contextId) {
                for(auto pin : itr->second.genPins)
                    delete pin;
                for(auto pin : itr->second.destPins)
                    delete pin;
                if (itr->second.evFolder) {
                    if (itr->second.evFolder == currFolder) didMatch = true;
                    itr->second.evFolder->releaseFolder(hwc);
                    delete (itr->second.evFolder);
                }
                itr = _knownFolders.erase(itr);
                setUpdateUid();
            }
            else ++itr;

        return didMatch;
    }

    //--------------------------------------
    void RfEventManager::display() const
    {
        std::cout <<"RfEventManager:: GenPins="<<_rfGenPins.size()
                  <<" DestPins="<<_rfDestPins.size()
                  <<" KnownFolders="<<_knownFolders.size()
                  <<" UnresolvedRows="<<_unResolvedRows.size()
                  <<" UpdateUid="<<_updateUid
                  << "\n* CurrentBuildContext: "<<_buildContext
                  << ", Pins:"<<_cxtGenPins.size()<<"/"<<_cxtDestPins.size()
                  << std::endl;

        for(auto const &rfPin : _rfGenPins)
            std::cout<<"* Gen:"<<*rfPin<<std::endl;

        for(auto const &rfPin : _rfDestPins)
            std::cout<<"* Dest:"<<*rfPin<<std::endl;

        if (!_unResolvedRows.empty()) {
            std::cout<<"* UnresolvedRows:";
            for(auto const &row : _unResolvedRows)
                std::cout<<" "<<row;
            std::cout<< std::endl;
        }

        for(auto const &fldr : _knownFolders) {
            std::cout<<"* Folder-Idx:"<<fldr.first
                     <<", Pins:"<<fldr.second.genPins.size()<<"/"<<fldr.second.destPins.size()
                     <<std::endl;
            if (fldr.second.evFolder) {
                std::cout<<"*  == EventFolder["<<fldr.second.evFolder->getUid()
                         <<"]:"<<fldr.second.evFolder->getName()
                         <<", #Msgs="<<fldr.second.evFolder->getMessages().size();
                if (fldr.second.evFolder->isRegistered()) std::cout<<", isRegistered";
                std::cout<<std::endl;
            }
        }
    }

    //--------------------------------------
    //--------------------------------------
    bool EvPin::update(const std::string &rowName, const PinML &pinML, const PinML &substPinML,
                       const Core::Resource &subTbRsrc, bool isGen, unsigned buildId)
    {
        bool firstUsageInContext(false);
        if ((rowName == _rowName) && (pinML == _pinML)) {
            if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_4, 0) || _debugFlags&0x10) {
                std::cout << "EvPin::update("<<rowName<<", pinML="<<pinML
                          <<(isGen?", GenPin= ":", DestPin= ")<<substPinML
                          <<", "<<subTbRsrc
                          <<"\n contents Before="<<*this<<std::endl;
            }
            if (_buildId != buildId) {
                firstUsageInContext = true;
                _buildId = buildId;
                _substPinML = substPinML;
                _subTbRsrc  = subTbRsrc;
            }
            else { // Multiple calls or pins together.
                _substPinML += substPinML;
                _subTbRsrc  |= subTbRsrc;
            }
            if ((TR_DEBUG_PROD(SYNC_REFERENCE, BIT_4, 0) || _debugFlags&0x10))
                std::cout << " contents After==" << *this << std::endl;
        }
        return firstUsageInContext;
    }

    //--------------------------------------
    //--------------------------------------
    bool hasRFPins(const PinML &pins)
    {
        int numPins = pins.GetNumPins();
        if ((numPins == 0) || (pins == UTL::UTL_VOID))
            return false;
        // get the name of the resource for the source pin/site
        utl_IPinML ipins(UTL_GetInternalPinML(pins));
        utl_PinSRec pinRec;
        for (SiteIter str(LoadedSites.Begin()); !str.End(); ++str) {
            for (int idx = 0; idx < numPins; ++idx) {
                pinRec = ipins.GetPinRec(*str, idx);
                if (RfEventManager::isRFPin(pinRec)) {
                    return true;
                }
            }
        }
        return false;
    }
    //----------------------------------------------------------------------------------------------------------------
    //----------------------------------------------------------------------------------------------------------------
    struct DigFolderData {
        unsigned int buildId;
        EvPinVector destPins; // DestPins can be remapped and need to be tracked for mapping within the given folder.
        Core::EventFolder *evFolder;
        DigFolderData(): buildId(0), evFolder(0) { }
    };
    class DigEventManager {
        // Digital PatternEventFolder is registered with the SyncBlock+PatternLoaderID defining unique setups.
        std::map<std::string, DigFolderData> _evMap;
        std::string _contextName;
        EvPinVector _cxtDestPins;
        unsigned int _buildCnt;
        //--------------------------------------
        DigEventManager(): _buildCnt(0) { }
        ~DigEventManager() { 
            for(auto &edat : _evMap) 
                delete edat.second.evFolder;
            _evMap.clear();
        }
        //---------------------------------------------------------------------
    public:
        static DigEventManager &get() {
            static DigEventManager *self(new DigEventManager());
            return *self;
        }

        void setContextName(const std::string &cxtName) {
            _contextName = cxtName;
            while(!_cxtDestPins.empty()) { // Cleanout dest pinlist for rebuild
                delete _cxtDestPins.back();
                _cxtDestPins.pop_back();
            }
        }
        void addContextDestPin(const std::string &rowName, const PinML &destPins, const Core::Resource &destRsrc) {
            _cxtDestPins.push_back(new EvPin(rowName, destPins, destRsrc));
        }

        Core::EventFolder *getContextFolder() {
            auto evItr(_evMap.emplace(_contextName, DigFolderData()).first);
            DigFolderData &data(evItr->second);
            bool rebuild(!data.evFolder);
            if (!rebuild) {
                rebuild |= (_cxtDestPins.size() > data.destPins.size()); // If existing folder has more destination this may be ok.
                if (!rebuild) // Walk dest in order from from cxtDestPins matching to existing folder pins.
                    for(unsigned i(0), j(0), csz(_cxtDestPins.size()), fsz(data.destPins.size()); (i < csz) && !rebuild; ++i) {
                        for(; j < fsz; ++j)
                            if (data.destPins[j] && data.destPins[j]->contains(_cxtDestPins[i]))
                                break;
                        if (j >= fsz) rebuild = true;
                    }
            }
            if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_4, 0) || _debugFlags&0x10) {
                std::cout <<"DigEventManager:getEventFolder:"<<_contextName
                          <<"\n*  cxtDestPins:"<<_cxtDestPins.size()
                          <<" fldDestPins:"<<data.destPins.size()
                          <<(rebuild?" == NeedRebuild":" == Reusing")
                          <<std::endl;
                if (rebuild && (data.evFolder != 0)) {
                    std::cout<<"*  Folder["<<data.evFolder->getUid()
                             <<"]:"<<data.buildId
                             <<":"<<data.evFolder->getName()
                             <<", #Msgs="<<data.evFolder->getMessages().size()
                             <<std::endl;
                    for(auto pin : data.destPins)
                        std::cout<<"*  FldDst:"<<*pin<<std::endl;
                    for(auto pin : _cxtDestPins)
                        std::cout<<"*  CxtDst:"<<*pin<<std::endl;
                }
            }
            return rebuild ? 0 : data.evFolder;
        }
        void setContextFolder(Core::EventFolder *fldr) {
            auto evItr(_evMap.emplace(_contextName, DigFolderData()).first);
            DigFolderData &data(evItr->second);
            if (data.evFolder != fldr) {
                if (data.evFolder != 0)
                    delete data.evFolder;
                data.evFolder = fldr;
                data.buildId = ++_buildCnt;

                while(!data.destPins.empty()) { // Cleanout and repopulate pinlist.
                    delete data.destPins.back();
                    data.destPins.pop_back();
                }
                // Pins must be stuffed in order of main table build so reuse checking works properly.
                for(unsigned i(0), sz(_cxtDestPins.size()); i < sz; ++i) 
                    data.destPins.push_back(_cxtDestPins[i]); 
                while(!_cxtDestPins.empty()) _cxtDestPins.pop_back(); // data object owns EvPins.
            }
        }
        void display() const {
            std::cout<<"DigitalEventFolders: num="<<_evMap.size()<<std::endl;
            for(auto &edat : _evMap) 
                if (edat.second.evFolder != 0) 
                    edat.second.evFolder->displayConfig(std::cout);
                else 
                    std::cout<<"**NoFolder:"<<edat.first<<std::endl;
        }

        DigEventManager(const DigEventManager&) = delete; // No copies
        DigEventManager& operator=(const DigEventManager&) = delete; // No assignment.
    };

} // end namespace
//----------------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------------

static bool syncRefDebug = (getenv("UTL_SYNCREFERENCE_DEBUG") != NULL);

// get pointer to singleton
SysSyncReferenceMgr *SysSyncReferenceMgr::Instance()
{
    static SysSyncReferenceMgr *instance = new SysSyncReferenceMgr();
    return instance;
}

SysSyncReferenceMgr::~SysSyncReferenceMgr()
{
    for (SysSyncReferenceList::iterator str(syncRefBySyncRefId.begin()), sEnd(syncRefBySyncRefId.end()); str != sEnd; ++str)
    {
        if (*str)
            delete *str;
    }
}

bool SysSyncReferenceMgr::currentSyncReference(SysSyncReference *syncRef)
{
    // get active section number, which is an index of sections within the current CTest
    int sectionNum = UTLRuntimeSupport::GetActiveSection();
    if (sectionNum < 0) sectionNum = 0;

    if (syncRefDebug)
        printf("SyncMgr: Registering SysSyncReference \"%s\" for active sectionNum = %d\n", (syncRef == NULL) ? "NULL" : (const char *)(syncRef->getName()), UTLRuntimeSupport::GetActiveSection());

    // check for attempting to activate a syncRef that is already active on another section
    int size = syncRefBySectionNum.size();
    if (syncRef != NULL)
    {
        for (int i = 0; i < size; i++)
        {
            if (i != sectionNum && syncRefBySectionNum[i] == syncRef)
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "SyncTable is already active for another concurrent section.", UTL_VOID, NO_SITES,
                                "SyncTable", syncRef->getName(),
                                __FILE__, __LINE__);
                return false;
            }
        }
    }

    if (sectionNum >= size) {
        syncRefBySectionNum.resize(sectionNum + 1);
        syncRefActSitesBySectionNum.resize(sectionNum + 1);
    }

    Sites savedEnabledSites = EnabledSites;

    Sites prevEnabledSites = syncRefActSitesBySectionNum[sectionNum];
    SysSyncReference* prevSyncRef = syncRefBySectionNum[sectionNum];
    syncRefBySectionNum[sectionNum] = syncRef;
    syncRefActSitesBySectionNum[sectionNum] = savedEnabledSites;

    if (syncRef != prevSyncRef || prevEnabledSites != savedEnabledSites)
    {
        if (prevSyncRef != NULL)
            prevSyncRef->release();
        if (syncRef != NULL)
            return syncRef->execute();
    }
    return true;
}

void SysSyncReferenceMgr::clearAllSyncRefBySectionNum()
{
    if (syncRefDebug)
        printf("SyncMgr: Clearing syncRefBySectionNum array\n");

    int size = syncRefBySectionNum.size();
    for (int i = 0; i < size; i++)
    {
        SysSyncReference* syncRef = syncRefBySectionNum[i];
        if (syncRef != NULL)
        {
            syncRef->release();
            syncRefBySectionNum[i] = NULL;
        }
        Sites newSites;
        syncRefActSitesBySectionNum[i] = newSites;
    }
}

// get pointer to SyncReference instance, or create one if missing
SysSyncReference *SysSyncReferenceMgr::GetSyncReference(int syncRefId)
{
    // if syncRefId < 0, return the SysSyncReference for the active section number
    if (syncRefId < 0)
    {
        // get active section number, which is an index of sections within the current CTest
        int sectionNum = UTLRuntimeSupport::GetActiveSection();
        if (sectionNum < 0) sectionNum = 0;

        SysSyncReference* syncRef = NULL;
        if (sectionNum >= 0 && sectionNum < syncRefBySectionNum.size())
            syncRef = syncRefBySectionNum[sectionNum];
        if (syncRefDebug)
            printf("SyncMgr: Retrieving SysSyncReference \"%s\" for active sectionNum = %d\n", (syncRef == NULL) ? "NULL" : (const char *)(syncRef->getName()), UTLRuntimeSupport::GetActiveSection());
        return syncRef;
    }

    // if syncRefId is beyond the array bounds, resize the array
    if (syncRefId >= syncRefBySyncRefId.size())
        syncRefBySyncRefId.resize(syncRefId + 1);

    // if needed, create an instance of SysSyncReference
    if (!syncRefBySyncRefId[syncRefId])
        syncRefBySyncRefId[syncRefId] = new SysSyncReference(syncRefId);
    if (syncRefDebug)
        printf("SyncMgr: Retrieving SysSyncReference \"%s\" for syncRefId = %d\n", (syncRefBySyncRefId[syncRefId] == NULL) ? "NULL" : (const char *)(syncRefBySyncRefId[syncRefId]->getName()), syncRefId);
    return syncRefBySyncRefId[syncRefId];
}

GlobalPatternSyncResolver::SyncId::SyncId () : 
    m_patternId(-1), 
    m_syncRefId(-1), 
    m_site(UTL::NO_SITES), 
    m_crate(-1), 
    m_sharedPatternId(-1), 
    m_sharedSyncRefId(-1), 
    m_sharedSite(UTL::NO_SITES), 
    m_sharedCrate(-1) 
{
}
GlobalPatternSyncResolver::SyncId::SyncId (std::pair<int, int> patternSyncPair, int site) : 
    m_patternId(patternSyncPair.first), 
    m_syncRefId(patternSyncPair.second), 
    m_site(site), 
    m_crate(-1), 
    m_sharedPatternId(-1), 
    m_sharedSyncRefId(-1), 
    m_sharedSite(UTL::NO_SITES), 
    m_sharedCrate(-1) 
{
}
GlobalPatternSyncResolver::SyncId::SyncId (int patternId, int syncId, int site, int crate) : 
    m_patternId(patternId), 
    m_syncRefId(syncId), 
    m_site(site), 
    m_crate(crate), 
    m_sharedPatternId(-1), 
    m_sharedSyncRefId(-1), 
    m_sharedSite(UTL::NO_SITES), 
    m_sharedCrate(-1) 
{
}
GlobalPatternSyncResolver::SyncId::SyncId(const SyncId &other)  : 
    m_patternId(other.m_patternId), 
    m_syncRefId(other.m_syncRefId), 
    m_site(other.m_site), 
    m_crate(other.m_crate), 
    m_sharedPatternId(other.m_sharedPatternId), 
    m_sharedSyncRefId(other.m_sharedSyncRefId), 
    m_sharedSite(other.m_sharedSite), 
    m_sharedCrate(other.m_sharedCrate) 
{
}

GlobalPatternSyncResolver::SyncId::~SyncId() 
{
}

bool GlobalPatternSyncResolver::SyncId::operator< (const SyncId& other) const 
{
    return ((m_patternId != other.m_patternId) ? (m_patternId < other.m_patternId) : 
            (m_syncRefId != other.m_syncRefId) ? (m_syncRefId < other.m_syncRefId) : 
            (m_site != other.m_site) ? (m_site < other.m_site) : 
            (m_crate < other.m_crate)); 
}
bool GlobalPatternSyncResolver::SyncId::operator== (const SyncId& other) const 
{
    return (m_patternId == other.m_patternId && 
            m_syncRefId == other.m_syncRefId && 
            m_site == other.m_site && 
            m_crate == other.m_crate); 
}



bool GlobalPatternSyncResolver::SyncId::IsShared() const 
{ 
    return (m_sharedPatternId != -1); 
}

GlobalPatternSyncResolver::SyncId GlobalPatternSyncResolver::SyncId::GetSharedId() const 
{
    return (IsShared() ? GlobalPatternSyncResolver::SyncId(m_sharedPatternId, m_sharedSyncRefId, m_sharedSite, m_sharedCrate) : *this); 
}

void GlobalPatternSyncResolver::SyncId::SetSharedId(const SyncId syncId) 
{
    m_sharedPatternId = syncId.m_patternId; 
    m_sharedSyncRefId = syncId.m_syncRefId; 
    m_sharedSite = syncId.m_site; 
    m_sharedCrate = syncId.m_crate;
}

int GlobalPatternSyncResolver::PatternTrigger::GetSlotId() const
{
    return (getSlotId());
}

int GlobalPatternSyncResolver::PatternTrigger::GetSegmentId() const
{
    LTXC::Core::RegisterBus *bus = currRegisterBus();
    return (bus ? bus->getUid() : 0);
}

int GlobalPatternSyncResolver::PatternTrigger::GetInstance() const
{
    return instance;
}

int GlobalPatternSyncResolver::PatternTrigger::GetUserEvent() const
{
    return userEvent;
}



bool GlobalPatternSyncResolver::PatternTrigger::operator< (const PatternTrigger& other) const
{
    bool lt(false);
    if(LTXC::Core::Resource::operator<(other))
        lt = true;
    else if(LTXC::Core::Resource::operator==(other) && instance < other.instance)
        lt = true;
    return lt;
}

// get pointer to singleton
GlobalPatternSyncResolver *GlobalPatternSyncResolver::Instance()
{
    static GlobalPatternSyncResolver *instance = new GlobalPatternSyncResolver();
    return instance;
}

GlobalPatternSyncResolver::GlobalPatternSyncResolver() : triggerRefResolveDirty(true) 
{
}

GlobalPatternSyncResolver::~GlobalPatternSyncResolver()
{
}

GlobalPatternSyncResolver::TriggerRequirements::TriggerRequirements() : crates(0) { };
GlobalPatternSyncResolver::TriggerRequirements::~TriggerRequirements() {}

bool GlobalPatternSyncResolver::TriggerRequirements::operator==(const TriggerRequirements& other) const
{
    return (loadersMask == other.loadersMask && crates == other.crates && availableTriggers == other.availableTriggers);
}

bool GlobalPatternSyncResolver::TriggerRequirements::operator!=(const TriggerRequirements& other) const
{
    return (!operator==(other));
}

void GlobalPatternSyncResolver::TriggerRequirements::setAvailableTriggers(const TriggerSet &triggers, bool replace)
{
    if (replace)
        availableTriggers = triggers;
    else
    {
        // and together the existing triggers list with the passed in triggers list
        for (TriggerSet::iterator itr = availableTriggers.begin(); itr != availableTriggers.end(); )
        {
            TriggerSet::iterator save_itr(itr);
            ++itr;
            if (triggers.count(*save_itr) == 0)
                availableTriggers.erase(save_itr);
        }
    }
}

bool GlobalPatternSyncResolver::TriggerRequirements::isValidTrigger(const PatternTrigger& trigger) const
{
    // return true if the passed in trigger is in the available triggers list
    return (availableTriggers.count(trigger) != 0);
}

bool GlobalPatternSyncResolver::TriggerRequirements::GetBestTrigger(const std::map<PatternTrigger, LTXC::Cosmos::BitMask>& usageMap, PatternTrigger& patternTrigger) const
{
    bool foundTrigger = false;
    TriggerSet usableTriggers;
    // first weed out the triggers that are already used in this burst
    for(const PatternTrigger & trigger : availableTriggers)
    {
        map<PatternTrigger, LTXC::Cosmos::BitMask>::const_iterator usageMapIter = usageMap.find(trigger);
        // if trigger is not yet used in this burst or the trigger is used but doesn't share any loaders with the existing usage.
        if (usageMapIter == usageMap.end() || !loadersMask.hasIntersect(usageMapIter->second))
            usableTriggers.insert(PatternTrigger(trigger));

    }
    TriggerSet usableCrateTriggers;
    // look for a trigger that shares a cage with at least one destination crate
    for(const PatternTrigger & trigger : usableTriggers)
    {
        int slot = trigger.getSlotId();
        int cage = -1;
        LTXC::Core::TesterBusIf().getUserSystemTranslator().systemSlot2physicalCageSlot(slot, cage);
        if (cage >= 0 && (crates & (0x1 << cage)))
            usableCrateTriggers.insert(PatternTrigger(trigger));
    }
    //
    // if we turned up triggers in the same crate, use that sub-list
    if (!usableCrateTriggers.empty())
        usableTriggers = usableCrateTriggers;

    //
    // Now pick the trigger with the largest instance. In this way we will be allocating pattern triggers
    // from the highest instance downward. Pin triggers will be allocated from the lower sync lines upward.
    // This is important for Stinger where the pattern and pin triggers share the same set of events leaving
    // each segment.
    int maxInstance = -1;
    for(const PatternTrigger & trigger : usableTriggers)
    {
        if (trigger.GetInstance() > maxInstance)
        {
            patternTrigger = trigger;
            maxInstance = trigger.GetInstance();
            foundTrigger = true;
        }
    }
    return (foundTrigger);
}

//
// Merge the other triggerRequirements into this one.
GlobalPatternSyncResolver::TriggerRequirements &GlobalPatternSyncResolver::TriggerRequirements::CombineRequirements(const TriggerRequirements& other)
{
    loadersMask |= other.loadersMask;   // this syncId now resides in the superset of bursts
    crates |= other.crates;             // this syncId now has destinations in the superset of crates
    TriggerSet newTriggerSet;           // the available triggers are now the intersection of the two
    for(const PatternTrigger & trigger :availableTriggers)
        if (other.availableTriggers.count(trigger) > 0)
            newTriggerSet.insert(trigger);
    availableTriggers = newTriggerSet;    
    return *this;
}

ostream& operator<< (ostream& out, const GlobalPatternSyncResolver::SyncId &sync)
{
    out << UTLPatternSupport(sync.m_patternId).GetName()
        << "." << UTLPatternSupport::GetSyncRefName(sync.m_syncRefId)
        << ", Site:" << sync.m_site << ", crate:" << sync.m_crate;
    if (sync.IsShared())
        cout << " sharedFrom:" << sync.GetSharedId();

    return out;
}

ostream& operator<< (ostream& out, const GlobalPatternSyncResolver::TriggerRequirements &triggerRequirements)
{
    cout << " Loaders: (" << triggerRequirements.loadersMask << "), Crates:0x" << hex << triggerRequirements.crates << dec << ", Triggers:" << triggerRequirements.availableTriggers;
    return out;
}

ostream& operator<< (ostream& out, const GlobalPatternSyncResolver::TriggerRequirementsMap &triggerRequirements)
{
    for (GlobalPatternSyncResolver::TriggerRequirementsMap::const_iterator triggerRequirementsIter = triggerRequirements.begin();
          triggerRequirementsIter != triggerRequirements.end(); triggerRequirementsIter++)
    {
        out << triggerRequirementsIter->first << " " << triggerRequirementsIter->second << endl;
    }
    return out;
}

static unsigned int GetCrateForPinSRec (const utl_PinSRec &pinRec)
{
    LTXC::Core::TesterBus::UserSystemTranslator const& translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int cage = -1;
    //
    // skip RF pins and pins without tester resources
    if (!RfEventManager::isRFPin(pinRec)) {
        int slot = pinRec.GetBoardSlot();
        if (slot >= 0)
            translator.systemSlot2physicalCageSlot(slot, cage); 
    }
    return cage;
}

//
// Given a PinML, get a mask of crates in which those pins reside
static unsigned int GetCrateMaskForPinML (const PinML& pins, int site = UTL::NO_SITES)
{
    int crates = 0;
    if (!pins.Valid())
        return crates;
    //
    // must allocate messages by loaded sites, not active sites, thus cannot use pinIter
    for (SiteIter str(LoadedSites.Begin()); !str.End(); ++str)
    {
        // only process if the site is the same as the given site, or no site was specified
        if (site != UTL::NO_SITES && site != *str)
            continue;

        utl_IPinML iPins(UTL_GetInternalPinML(pins));
        iPins.DisableInvalidPins();            // Filters out NULL pin types
        int const numPins(iPins.GetNumPins());

        // Cannot use pinIter here because it does not iterate through inactive sites
        for (int idx(0); idx < numPins; ++idx)
        {
            utl_PinSRec pinRec(iPins.GetPinRec(*str, idx));
            int crate = GetCrateForPinSRec(pinRec);
            if (crate >= 0)
                crates |= (0x1 << crate);

        }
    }
    return crates;
}

// Get mask of crates with installed fxtmu boards 
static unsigned int GetFXTMUCrateMask ()
{
    static int crateMask = -1;
    if (crateMask == -1)
    {
        crateMask = 0;
        Core::Resource fxtmu = Core::Resource("FXTMU"); 
        for (Core::RsrcItemIter rItr(fxtmu); !rItr.atEnd(); ++rItr)
        {
            int crate = rItr->getSlotId() / 32;
            crateMask |= 0x1 << crate;
        }
    }
    return crateMask;
}

// figure out what tmu triggers need to be allocated based on the
// crates used by this pattern setup and also by what tmu boards are
// installed
static vector<int> GetFXTMUTriggerRequirements(const PinML &loaderPins)
{
    vector<int> trTriggerCrate; // vector of crate masks for tmu triggers to be allocated

    // mask of crates used in this pattern setup
    unsigned int crateMask = GetCrateMaskForPinML(loaderPins);
    //
    // tmus should be installed in crate 0, crate 0/2 or crate 0/1/2/3
    // it's also possibe to install tmus in crates 0/1 in a two crate system
    unsigned int tmuCrates = GetFXTMUCrateMask ();
    switch (tmuCrates)
    {
    case 1: 
    case 9:  // shouldn't happen 
    case 11: // shouldn't happen
        // 1 master tmu for all crates (MASTER0 mode)
        trTriggerCrate.push_back (crateMask);
        break;
        
    case 5:  
    case 13: // shouldn't happen 
        // 2 tmus for 2 crates each (MASTER2 mode)
        if (crateMask & 3) trTriggerCrate.push_back (crateMask & 3);
        if (crateMask & 0xc) trTriggerCrate.push_back (crateMask & 0xc);
        break;

    case 15: // tmu per crate (MASTER4 or MASTER2MX mode)
        if (crateMask & 8) trTriggerCrate.push_back (crateMask & 8);
    case 7:  // shouldn't happen
        if (crateMask & 4) trTriggerCrate.push_back (crateMask & 4);
    case 3:  // MASTER2MX mode if there are only 2 crates
        if (crateMask & 1) trTriggerCrate.push_back (crateMask & 1);
        if (crateMask & 2) trTriggerCrate.push_back (crateMask & 2);
        break;
    }
    return trTriggerCrate;
}

namespace LTXC {
const Core::Resource& GetDigitalResources()
{
    static Core::Resource fxdigital;
    static bool initialized = false;
    if (!initialized)
    {
        vector<string> digitalTypes = { "FX1", "TH_FACFX", "FX2", "TH_PECHS", "FXHV", "FXTMU", "FXTMP" };
        for (vector<string>::const_iterator digitalTypesIter = digitalTypes.begin(); 
              digitalTypesIter != digitalTypes.end(); digitalTypesIter++)
            fxdigital |= Core::Resource(*digitalTypesIter);
        initialized = true;
    }
    return fxdigital;
}
}

// return true if the pinlist contains nothing but FX digital pins
bool GlobalPatternSyncResolver::PinMLIsOnlyDigitalPins (const PinML& pins)
{
    Core::Resource pinsRsrc = GetResourceFromPinML(pins);
    return (pinsRsrc.any() && GetDigitalResources().isInclusive(pinsRsrc));
}

//---------------------------------------------------------------------------
// Static version that does not handle RF pin substitution
//
Core::Resource GlobalPatternSyncResolver::GetResourceFromPinML(const PinML& pinML, UTL::SITE site)
{
    Core::Resource pinResourceList;

    if (pinML.Valid())
    {
        utl_IPinML pinIPinML(UTL_GetInternalPinML(pinML));
        pinIPinML.DisableInvalidPins();
        int numPins = pinIPinML.GetNumPins();

        // must allocatemessages by loaded sites, not active sites, thus cannot use pinIter
        for (SiteIter str(LoadedSites.Begin()); !str.End(); ++str)
        {
            if (site != UTL::NO_SITES && site != *str)
                continue;

            // Cannot use pinIter here because it does not iterate through inactive sites
            for (int idx(0); idx < numPins; ++idx)
            {
                utl_PinSRec pinRec(pinIPinML.GetPinRec(*str, idx));
                const Core::ResourceItem& rItem(pinRec.GetTesterBusResourceItem());
                if (rItem.getMask().any())
                {
                    resourceToPinSRecMap[rItem.getRsrcNum()] = pinRec;
                    pinResourceList |= rItem;
                }
            }
        }
    }
    return (pinResourceList);
}

utl_PinSRec GlobalPatternSyncResolver::getPinRecForTrigger (PatternTrigger trigger)
{
    return resourceToPinSRecMap[trigger.getFirstResourceItem().getRsrcNum()];
}

// ---------------------------------------------------------------------------
// This version handles RF pin substitutions
Core::Resource SysSyncReference::GetResourceFromPinML(const PinML &pinML, UTL::SITE site, const StringS &syncName, bool isGen)
{
    Core::Resource pinResourceList;

    utl_IPinML pinIPinML(UTL_GetInternalPinML(pinML));
    pinIPinML.DisableInvalidPins();
    int numPins = pinIPinML.GetNumPins();

    for (SiteIter str(LoadedSites.Begin()); !str.End(); ++str)
    {
        if (site != UTL::NO_SITES && site != *str)
            continue;

        for (int idx(0); idx < numPins; ++idx)
        {
            utl_PinSRec pinRec(pinIPinML.GetPinRec(*str, idx));
            if (RfEventManager::isRFPin(pinRec)) {
                RfEventManager& rfEventMgr(RfEventManager::get(syncAccess.GetID()));
                // FIXME.  the rfEventMgr has a Core::Resource directly available.  Need to see if it is always the same as the builtup mapping.
                const PinML &substitutePinML(rfEventMgr.getSubstitutePinML(isGen, syncName, PinML(pinRec.GetPinName())));
                pinResourceList |= GetResourceFromPinML(substitutePinML, *str, syncName, isGen);
            } else if (!RfEventManager::isRFPin(pinRec))
                pinResourceList |= pinRec.GetTesterBusResourceItem();
        }
    }
    return (pinResourceList);
}

//
// Search the capabilities for this instrument to find the field named PatternTriggersPerSegment. This field
// identifies the number of pattern triggers available in each segment. For MPT/Stinger there will be 8. 
// For dd1096/fx1/fx2/fxhs/fxhv there will be 1.
static int GetPatternTriggersPerSegment (Core::EventLink &instrELink)
{
    int numInstanceThisSegment = 0;
    const Core::EventLink::CapabilitySet& instrCapabilities(instrELink.getCapabilities());
    for(const Core::EventLink::Capability & cap : instrCapabilities)
    {
        if (cap.getKey() == "Pattern")
        {
            for(const Core::EventLink::Capability::AttributeMap & att : cap.getAttributes())
            {
                Core::EventLink::Capability::AttributeMap::const_iterator attIter = att.find(Cosmos::KeyToken::Index("PatternTriggersPerSegment"));
                if (attIter != att.end())
                {
                    const char *numInstanceStr = attIter->second.begin()->get().c_str();
                    sscanf (numInstanceStr, "Trig%d", &numInstanceThisSegment);
                }
            }
        }
    }
    return (numInstanceThisSegment);
}

//
// Each resource segment provides a pattern trigger. Convert the pinML for the current
// pattern setups to its corresponding resource mask and iterate over the segments
// The return value is the vector of resource masks which respresent the channels associated
// with each available pattern trigger. These resource masks can be queried for the
// site number, the slot, etc.
GlobalPatternSyncResolver::TriggerSet GlobalPatternSyncResolver::
GetAvailablePatternTriggers(const UTLBurstLoaderSupport &loader, int syncId, const UTL::PinML &pinML, UTL::SITE site, int domainId, int crateMask)
{
    TriggerSet rval;
    Core::Resource pinResourceList = GetResourceFromPinML (pinML, site);
    //
    for (Core::SlotRsrcIter slotIter(pinResourceList); !slotIter.atEnd(); ++slotIter)
    {
        int numPatternTriggersThisSegment = GetPatternTriggersPerSegment (slotIter.getInstrument().getBus().getEventLink());

        // iterate over pattern trigger instances within each instrument segment.
        //  Iterate on segment within instrument to work ortogonally on both Xseries (system wide Bus) and DiamondX Multi-Segment on instrument.
        for (Core::SegmentRsrcIter segIter(*slotIter); !segIter.atEnd(); ++segIter)  
            for (int instance = 0; instance < numPatternTriggersThisSegment; instance++)
            {   // for MPT and Stinger, the user event should match the instance number
                // for D96, we can just use UserX. It's kind of a hack, but I'm using the 
                // fact that MPT/Stinger have 8 triggers and D96 has only 1 as a proxy to 
                // decide whether to specify the user event.
                int userEvent = (numPatternTriggersThisSegment > 1) ? instance : -1;
                PatternTrigger trigger(*segIter, instance, userEvent); 
                utl_PinSRec pinRec = getPinRecForTrigger(trigger);
                UTLDigitalSlice slice = loader.GetPinContext(pinRec.GetPgid());
                int triggerDomain = slice.GetDomainId();
                // filter by site if site was passed in, filter by domain
                if (domainId == triggerDomain && 
                    (site == UTL::NO_SITES || segIter->getSiteId() == site) &&
                    ((crateMask == 0) || (crateMask & (0x1 << GetCrateForPinSRec(pinRec))))
                    )
                {
                    rval.insert(trigger);
                }
            }
    }
    if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_8, 0)) {
	GlobalTriggerRefId GlobalSyncRefId (syncId);
	const char* syncRefName = GlobalSyncRefId.GetTriggerRefName();
        cout << "Available pattern triggers for " << loader.GetName() << ":" <<syncRefName << " site=" << site << " domain=" << domainId << " ";
        cout << rval << endl;
    }
    return (rval);
}

vector<int> GlobalPatternSyncResolver::GetHWSlotsForPinML(const UTLBurstLoaderSupport &loader)
{
    std::vector<int> slots;
    UTL::PinML pins = loader.GetPins();
    Core::Resource pinResourceList = GetResourceFromPinML (pins, UTL::NO_SITES);
    for (Core::SlotRsrcIter slotIter(pinResourceList); !slotIter.atEnd(); ++slotIter)
    {   
        slots.push_back(slotIter.getSlotId());
    }
    return slots;
}

void GlobalPatternSyncResolver::BuildTriggerRequirementsMap()
{
    TriggerRequirementsMap newTriggerRequirementsMap;
    for (std::map <int, std::set<int> >::iterator syncTableIdsByLoaderIdIter = syncTableIdsByLoaderId.begin();
          syncTableIdsByLoaderIdIter != syncTableIdsByLoaderId.end(); syncTableIdsByLoaderIdIter++)
    {
        int loaderId = syncTableIdsByLoaderIdIter->first;
        std::set<int> syncTableIdSet = syncTableIdsByLoaderIdIter->second;

        UTLBurstLoaderSupport loaderAccess(loaderId);
        std::vector<UTLBurstLoaderSupport::PatSyncRefIdPair> triggerRefs = loaderAccess.GetSyncReferences ();
        UTL::PinML pins = loaderAccess.GetPins();

        for(const UTLBurstLoaderSupport::PatSyncRefIdPair & syncRef : triggerRefs)
        {
            PinML destPins;
            bool validSync = false;
            UTLPatternSupport pat(syncRef.first);
            int domainId = pat.GetSyncRefDomainId(syncRef.second);
            //
            // iterate over all syncRef ids that were paired with this loader.
            // (multiple different synctables could have been used with the same burst).
            for (std::set<int>::iterator syncTableIdSetIter = syncTableIdSet.begin(); 
                  syncTableIdSetIter != syncTableIdSet.end(); syncTableIdSetIter++)
            {
                UTLSyncReferenceSupport syncAccess(*syncTableIdSetIter);

                int syncRefRowIdx = syncAccess.GetSyncRefRowIndex(syncRef.second);
                UTLSyncReferenceSupport::SyncType syncType = (syncRefRowIdx != -1) ? 
                                                             syncAccess.GetSyncType(syncRefRowIdx) : UTLSyncReferenceSupport::InvalidSyncType;

                if (syncType == UTLSyncReferenceSupport::PatSyncType)
                {
                    destPins += syncAccess.GetDestinationPins(syncRefRowIdx);
                    validSync = true;
                }
                else if (syncType != UTLSyncReferenceSupport::NoConnectType)
                {
                    std::ostringstream err;
                    err << "The pattern SyncRef " << UTLPatternSupport::GetSyncRefName(syncRef.second)
                       << " was used in: " << loaderAccess.GetFullName()
                       << " but is not defined in SyncTable:" << syncAccess.GetSyncTableName();
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, err.str().c_str(), NULL, __FILE__, __LINE__);
                }
                if (!validSync)
                    continue;

                bool hwmsFlag = (loaderAccess.GetBurstStatus() & UTL_PB_HAS_PER_SITE_EXECUTE);

                // Allocate pattern triggers for fxtmu usage (TR microinstruction replacement)
                // This is all XSeries specific
                bool trFlag = PinMLIsOnlyDigitalPins(destPins); // destination includes only FX digital pins
                if (trFlag)
                {
                    vector<int> trTriggerCrate = GetFXTMUTriggerRequirements(loaderAccess.GetPins());
                    
                    for (vector<int>::iterator trTriggerCrateIter = trTriggerCrate.begin(); 
                          trTriggerCrateIter != trTriggerCrate.end(); trTriggerCrateIter++)
                    {
                        SyncId syncId(syncRef);
                        syncId.m_crate = *trTriggerCrateIter;
                        // see if this syncId is already in the map
                        bool newEntry = true;
                        TriggerRequirementsMap::iterator newTriggerRequirementsMapIter = newTriggerRequirementsMap.lower_bound(syncId);
                        if (newTriggerRequirementsMapIter != newTriggerRequirementsMap.end()) 
                            newEntry = !(newTriggerRequirementsMapIter->first == syncId);
                        if (newEntry)
                        {
                            newTriggerRequirementsMapIter = 
                                newTriggerRequirementsMap.insert (newTriggerRequirementsMapIter, 
                                                              make_pair (syncId, TriggerRequirements()));
                        }
                        newTriggerRequirementsMapIter->second.setAvailableTriggers(GetAvailablePatternTriggers(loaderAccess, syncRef.second, pins, UTL::NO_SITES, domainId, syncId.m_crate), newEntry);
                        newTriggerRequirementsMapIter->second.loadersMask += loaderId;
                    }
                }
                else // Not a TMU trigger
                {
                    // iterate over sites
                    //
                    // must allocate messages by loaded sites, not active sites, thus cannot use pinIter
                    for (SiteIter str(LoadedSites.Begin()); !str.End(); ++str)
                    {
                        UTL::SITE site = (hwmsFlag) ? *str : UTL::NO_SITES;
                        unsigned int crateMask = GetCrateMaskForPinML(destPins, site);
                        SyncId syncId(syncRef, site);
                        // see if this syncId is already in the map
                        bool newEntry = true;
                        TriggerRequirementsMap::iterator newTriggerRequirementsMapIter = newTriggerRequirementsMap.lower_bound(syncId);
                        if (newTriggerRequirementsMapIter != newTriggerRequirementsMap.end()) 
                            newEntry = !(newTriggerRequirementsMapIter->first == syncId);
                        if (newEntry)
                        {
                            newTriggerRequirementsMapIter = 
                                newTriggerRequirementsMap.insert (newTriggerRequirementsMapIter, 
                                                              make_pair (syncId, TriggerRequirements()));
                        }                            
                        newTriggerRequirementsMapIter->second.setAvailableTriggers(GetAvailablePatternTriggers(loaderAccess, syncRef.second, pins, site, domainId), newEntry);
                        newTriggerRequirementsMapIter->second.loadersMask += loaderId;
                        newTriggerRequirementsMapIter->second.crates |= crateMask;
                        if (!hwmsFlag)
                            break; // not doing per-site, we only need to go through the loop once
                    }
                }
            }
        }
    }
    if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_2, 0)) {
        cout << "Trigger Requirements before shared syncId grouping:" << endl;
        cout << newTriggerRequirementsMap << endl;
    }
    //
    // Right now we have a map of syncIds that need to be assigned pattern trigger resources. However,
    // if the same syncRefId (which is just the label) shows up in two different patterns within
    // the same burst, they need to be assigned a common pattern trigger resource. The following
    // algorithm detects that condition. We are going to refer to these syncIds as shared because
    // they share the same pattern trigger allocation.
    GroupSharedSyncIds(newTriggerRequirementsMap);

    if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_2, 0)) {
        cout << "Trigger Requirements after shared syncId grouping:" << endl;
        cout << newTriggerRequirementsMap << endl;
    }
    if (newTriggerRequirementsMap != triggerRequirementsMap)
    {
       triggerRequirementsMap =  newTriggerRequirementsMap;
       triggerRefResolveDirty = true;
    }
}
//
// Helper class. This will contain the list of syncIds that share a common allocation.
class SharedSyncId
{
public:
    GlobalPatternSyncResolver::SyncId m_syncId;                           // master syncId
    GlobalPatternSyncResolver::TriggerRequirements m_triggerRequirements; // master requirements
    list<GlobalPatternSyncResolver::SyncId> m_sharedSyncIdsList;          // syncIds that share the allocation,
                                               //does not include the master

    SharedSyncId() { };
    SharedSyncId(GlobalPatternSyncResolver::SyncId syncId, GlobalPatternSyncResolver::TriggerRequirements triggerRequirements) :
       m_syncId(syncId), m_triggerRequirements(triggerRequirements) { };
    bool HasCommonRequirements(const SharedSyncId& other)
    {
        return m_triggerRequirements.HasCommonRequirements(other.m_triggerRequirements);
    }
    void MergeSharedSyncId(const SharedSyncId& other)
    {
        m_triggerRequirements.CombineRequirements(other.m_triggerRequirements);
        m_sharedSyncIdsList.push_back(other.m_syncId);
        for(const GlobalPatternSyncResolver::SyncId & syncId : other.m_sharedSyncIdsList)
        m_sharedSyncIdsList.push_back(syncId);
    }
}; 

template <class T>
ostream& operator<< (ostream &ost, const list<T>& myList)
{
    ost << "{";
    for(T item : myList)
        ost << item << ", ";
    ost << "}";
    return ost;
}

ostream& operator<< (ostream &out, const SharedSyncId& sharedSyncId)
{
    out << "Master (" << sharedSyncId.m_syncId << "," << sharedSyncId.m_triggerRequirements << ") -> SharedIds: ";
    for(const GlobalPatternSyncResolver::SyncId & syncId : sharedSyncId.m_sharedSyncIdsList)
        out << syncId << ", ";
    return out;
}

//
// Right now we have a bunch of unrelated SyncIds. However, some of those SyncIds will need the
// same pattern trigger. For example, if the same SyncRefId (same name) shows up in two different 
// patterns within the same burst, those SyncRefs will need to be assigned the same resource.
// This function finds these cases and marks one of the SyncRefs as "shared" with the other.
// The "main" SyncRef will have a trigger resource allocated and that allocation will be copied to
// the "shared" SyncRef.
void GlobalPatternSyncResolver::GroupSharedSyncIds(TriggerRequirementsMap &newTriggerRequirementsMap)
{
    //
    // first group the entries in the triggerRequirements map by syncId reference. The key to this
    // map is the SyncId minus the patternId because the same syncRefId in two different patterns 
    // could be shared.
    typedef pair<SyncId, TriggerRequirements> SyncIdTriggerReqPair;
    map<SyncId, vector<SyncIdTriggerReqPair> > sharedSyncIdsMap;
    for(const auto & syncIdTriggerReqPair : newTriggerRequirementsMap)
    {
        SyncId syncId = syncIdTriggerReqPair.first;
        syncId.m_patternId = -1; // disregard the pattern Id
        sharedSyncIdsMap[syncId].push_back (syncIdTriggerReqPair);
    }
    //
    // Now that they are grouped by SyncRefId, figure out which SyncIds are in the
    // same burst. 
    newTriggerRequirementsMap.clear(); // rebuild this map with shared syncIds
    for(const auto &sharedSyncIdsPair : sharedSyncIdsMap)
    {
        //
        // we start out by assuming that no syncIds are shared, build a list where each
        // SyncId is its own instance of the SharedSyncId class
        list<SharedSyncId> sharedSyncIdList;
        for(const SyncIdTriggerReqPair & syncIdTriggerReq : sharedSyncIdsPair.second)
            sharedSyncIdList.push_back(SharedSyncId(syncIdTriggerReq.first, syncIdTriggerReq.second));

        //
        // Now iterate through the list of shared sync ids. We are going to compare
        // each entry in the list to all further entries and if any common bursts are found, 
        // we will combine the two entries.
        for (list<SharedSyncId>::iterator sharedSyncIdListIter = sharedSyncIdList.begin(); 
              sharedSyncIdListIter != sharedSyncIdList.end(); )
        {
            //
            // iterate from our current point to the start of the list, looking for
            // another entry that has loaders in common with this one. If one is found, then
            // merge the current syncId into it.
            bool sharedSyncIdMerged = false;
            list<SharedSyncId>::iterator sharedSyncIdListCompareIter = sharedSyncIdListIter;
            for ( sharedSyncIdListCompareIter++;
                  sharedSyncIdListCompareIter != sharedSyncIdList.end(); sharedSyncIdListCompareIter++)
            {
                //
                // These two sharedSyncIds have bursts in common. The SyncIds must be made common.
                // So merge this one into the other and delete this one from the list.
                if (sharedSyncIdListCompareIter->HasCommonRequirements(*sharedSyncIdListIter))
                {
                    if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_2, 0)) {
                        cout << "Merging: " << sharedSyncIdListCompareIter->m_syncId << "-" << sharedSyncIdListCompareIter->m_triggerRequirements << " and " << sharedSyncIdListIter->m_syncId << "-" << sharedSyncIdListIter->m_triggerRequirements << endl;
                    }
                    sharedSyncIdListCompareIter->MergeSharedSyncId(*sharedSyncIdListIter);
                    sharedSyncIdMerged = true;
                    break;
                }
            }
            list<SharedSyncId>::iterator savedSyncIdIter = sharedSyncIdListIter;
            ++sharedSyncIdListIter;
            if (sharedSyncIdMerged)
                sharedSyncIdList.erase(savedSyncIdIter);
        }
        //
        // Now that we have grouped all of the common syncIds as shared, we are going to add them
        // back to the trigger requirements map.
        for(const SharedSyncId & sharedSyncId : sharedSyncIdList)
        {
            SyncId masterSyncId = sharedSyncId.m_syncId;
            TriggerRequirements masterTriggerRequirements = sharedSyncId.m_triggerRequirements;
            newTriggerRequirementsMap[masterSyncId] = masterTriggerRequirements;
            for(SyncId syncId : sharedSyncId.m_sharedSyncIdsList)
            {
                syncId.SetSharedId(masterSyncId); // flag this syncId as shared with the master
                newTriggerRequirementsMap[syncId] = masterTriggerRequirements;
            }
        }
    }

    // Special case: If the user used the same pattern in a burst but with and without per-site
    // execute, we will merge the all-sites Sync with one of the per-site Syncs so that they are 
    // assigned the same trigger resource.
    //
    // Note: it's a tricky business modifying the contents of a container over which you are iterating
    // espcecially when you are modifying the key of the map. We must be cautious.
    TriggerRequirementsMap hwmsMergedNodesMap;
    for (TriggerRequirementsMap::iterator triggerRequirementsIter = newTriggerRequirementsMap.begin();
         triggerRequirementsIter != newTriggerRequirementsMap.end(); ) // not incrementing the loop here, we will do it below
    {
        TriggerRequirementsMap::iterator saveIter = triggerRequirementsIter; // save this iterator here so that we can use it to delete the node safely
        bool merged = false;
        SyncId hwmsSyncIdToBeMerged =  triggerRequirementsIter->first;       // this is a copy because we can't modify the key in a map
        TriggerRequirements requirementsToMerge = triggerRequirementsIter->second;

        //
        // we are looking for a SyncId with no sites that has the same Id as a SyncId that has sites. This indicates that
        // a pattern with a SyncId was used in both a HWMS and a non-HWMS context.
        if (triggerRequirementsIter->first.m_site == UTL::NO_SITES)
        {
            // This SyncId has no sites, look for a matching SyncId with sites.
            for (TriggerRequirementsMap::iterator compareIter = newTriggerRequirementsMap.begin();
                 compareIter != newTriggerRequirementsMap.end(); compareIter++)
            {
                const SyncId &hwmsSyncIdMergeTarget = compareIter->first;
                TriggerRequirements& requirementsMergeTarget = compareIter->second;
                if ((hwmsSyncIdToBeMerged.m_patternId == hwmsSyncIdMergeTarget.m_patternId) &&
                    (hwmsSyncIdToBeMerged.m_syncRefId == hwmsSyncIdMergeTarget.m_syncRefId) &&
                    (hwmsSyncIdToBeMerged.m_crate == hwmsSyncIdMergeTarget.m_crate) &&
                    (hwmsSyncIdMergeTarget.m_site != UTL::NO_SITES)) // per-site execute
                {
                    // found a matching SyncId with sites, now merged the nodes together
                    merged = true;
                    // we cannot modify the key in the map, so we need to create a new node
                    hwmsSyncIdToBeMerged.SetSharedId(hwmsSyncIdMergeTarget);          // flag the shared node as a child of the master node
                    requirementsMergeTarget.CombineRequirements(requirementsToMerge); // add shared nodes requirements to the master node
                    break;
                }
            }
        }

        triggerRequirementsIter++; // iterate past the node we need to delete
        if (merged)
        {
            newTriggerRequirementsMap.erase (saveIter); // delete the modified node using the saved iterator
            // we're going to have to insert this modified node back into the newTriggerRequirementsMap, but it's not safe to do it now.
            hwmsMergedNodesMap.insert (make_pair(hwmsSyncIdToBeMerged, requirementsToMerge));
        }
    }
    // insert the modified hwms nodes back into the map
    for (TriggerRequirementsMap::iterator hwmsMergedNodesMapIter = hwmsMergedNodesMap.begin();
         hwmsMergedNodesMapIter != hwmsMergedNodesMap.end(); hwmsMergedNodesMapIter++ )
        newTriggerRequirementsMap.insert(*hwmsMergedNodesMapIter);
    
}



ostream& operator<< (ostream& out, const std::map <GlobalPatternSyncResolver::SyncId, GlobalPatternSyncResolver::PatternTrigger> &data)
{
    for(const auto & iter : data)
    {
        out << iter.first << " Trig:" << iter.second.getSlotId() << "), ";
    }
    return out;
}

//
// Rules for allocating pattern triggers.
//    - favor previous assignments, we don't want to change them if at all possible
//    - trigger can only be used once per burst/loader.
//    - favor triggers in the same crates as their destination (FX1 specific)
//    - if a system line must be used, favor triggers in the crates with the 
//      fewest crate lines used (FX1 specific, don't have the info to do this)
bool GlobalPatternSyncResolver::AllocatePatternTriggers()
{
    Region_Timer rt( __PRETTY_FUNCTION__, __FILE__, __LINE__, 0 );
    bool rval = true;
    // the new map we are building: pattern trigger allocations for each sync Id
    std::map <SyncId, PatternTrigger> newSyncIdToPatternTriggerMap;
    // map to keep track of which loaders (bursts) are using each pattern trigger
    std::map <PatternTrigger, LTXC::Cosmos::BitMask> patternTriggerToLoaderUsageMap;
    //
    // First, duplicate existing allocations:
    for (TriggerRequirementsMap::const_iterator triggerRequirementsIter = triggerRequirementsMap.begin();
          triggerRequirementsIter != triggerRequirementsMap.end(); triggerRequirementsIter++)
    {
        SyncId syncId = triggerRequirementsIter->first;
        if (syncId.IsShared()) // do not allocate to shared syncIds
            continue;
        TriggerRequirements triggerReq = triggerRequirementsIter->second;
        map <SyncId, PatternTrigger>::const_iterator syncIdToPatternTriggerMapIter = syncIdToPatternTriggerMap.find(syncId);
        if (syncIdToPatternTriggerMapIter != syncIdToPatternTriggerMap.end())
        {
            // there was a previous assignment, see if it is in the valid list for
            // pattern triggers.
            PatternTrigger patternTrigger = syncIdToPatternTriggerMapIter->second;
            if (triggerReq.isValidTrigger(patternTrigger))
            {
                // assign the same trigger to this requirement
                newSyncIdToPatternTriggerMap[syncId] = patternTrigger;
                // mark the trigger as in use by the loaders
                patternTriggerToLoaderUsageMap[patternTrigger] |= triggerReq.loadersMask;
            }
        }
    }
    //
    // now assign remaining pattern triggers
    for (TriggerRequirementsMap::const_iterator triggerRequirementsIter = triggerRequirementsMap.begin();
         triggerRequirementsIter != triggerRequirementsMap.end(); triggerRequirementsIter++)
    {
        SyncId syncId = triggerRequirementsIter->first;
        TriggerRequirements triggerReq = triggerRequirementsIter->second;

        if (syncId.IsShared())
            continue; // don't assign shared syncIds

        if (newSyncIdToPatternTriggerMap.count(syncId))
            continue; // we did this one already

        PatternTrigger patternTrigger;
        if (triggerReq.GetBestTrigger(patternTriggerToLoaderUsageMap, patternTrigger))
        {
            // assign the trigger to this requirement
            newSyncIdToPatternTriggerMap[syncId] = patternTrigger;
            // mark the trigger as in use by the loaders
            patternTriggerToLoaderUsageMap[patternTrigger] |= triggerReq.loadersMask;
        } else
        {
            // Uh Oh, there was no available pattern trigger
            std::ostringstream err;
            err << "Insufficient pattern trigger resources for:" << endl;
            err << UTLPatternSupport(syncId.m_patternId).GetName()
                << "." << UTLPatternSupport::GetSyncRefName(syncId.m_syncRefId);
            if (syncId.m_site != UTL::NO_SITES)
                err << " on Site:" << syncId.m_site;
            err << endl << endl;
            err << "This sync is in " << (triggerReq.loadersMask.numBits() > 1 ? "these bursts:" : "this burst:") << endl;
            LTXC::Cosmos::BitMask loadersMask = triggerReq.loadersMask;
            std::vector<int> combinedSlots;
            for (LTXC::Cosmos::BitMask::iterator loaderIter = loadersMask.begin(); loaderIter != loadersMask.end(); loaderIter++)
            {
                vector<int> hwSlots = GetHWSlotsForPinML(*loaderIter);
                if (loaderIter == loadersMask.begin())
                    combinedSlots = hwSlots;
                else
                {
                    vector<int> temp(min(combinedSlots.size(),hwSlots.size()));
                    set_intersection (combinedSlots.begin(), combinedSlots.end(), hwSlots.begin(), hwSlots.end(), temp.begin());
                    combinedSlots = temp;
                    err << ", ";
                }
                UTLBurstLoaderSupport burst(*loaderIter);
                err << burst.GetParentName() << "." << burst.GetName();
            }
            err << endl << endl;
//             err << "The bursts run on these boards which can provide pattern trigger resources:" << endl;
//             for (vector<int>::iterator slotIter = combinedSlots.begin(); slotIter != combinedSlots.end(); slotIter++)
//             {
//                 if (slotIter != combinedSlots.begin())
//                     err << ", ";
//                 err << "SLOT_" << *slotIter;
//             }
//             err << endl << endl;
            err << "Legal pattern trigger resources for this sync: " << endl;
            err << triggerReq.availableTriggers << endl << endl;
            DumpPatternTriggerAllocations(err, newSyncIdToPatternTriggerMap);
            err << endl;
            UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, err.str().c_str(), NULL, __FILE__, __LINE__);
            rval = false; // error
        }
    }
    //
    // Now copy allocations to the shared syncIds
    for (TriggerRequirementsMap::const_iterator triggerRequirementsIter = triggerRequirementsMap.begin();
         triggerRequirementsIter != triggerRequirementsMap.end(); triggerRequirementsIter++)
    {
        SyncId syncId = triggerRequirementsIter->first;
        TriggerRequirements triggerReq = triggerRequirementsIter->second;

        if (!syncId.IsShared())
            continue;

        const SyncId &otherSyncId = syncId.GetSharedId(); // this is the Id that should already be allocated
        map <SyncId, PatternTrigger>::const_iterator syncIdToPatternTriggerMapIter = 
            newSyncIdToPatternTriggerMap.find(otherSyncId);
        if (syncIdToPatternTriggerMapIter != newSyncIdToPatternTriggerMap.end())
            newSyncIdToPatternTriggerMap[syncId] = syncIdToPatternTriggerMapIter->second;
        else
            UTL_ReportError (UTL_ERR_INTERNAL, "A shared syncId was not allocated.", 0, __FILE__, __LINE__);
    }

    //
    // look for new and changed pattern trigger allocations and notify the pattern subsystem
    if (newSyncIdToPatternTriggerMap != syncIdToPatternTriggerMap)
    {
        NotifyPatternSystem(true); // Notify with reset true to clear out old allocations
        syncIdToPatternTriggerMap = newSyncIdToPatternTriggerMap;
        if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_7, 0)) {
            DumpPatternTriggerAllocations(std::cout, newSyncIdToPatternTriggerMap); // debug info for now.
        }
        NotifyPatternSystem();
    }
    triggerRefResolveDirty = false;
    return rval;
}

void GlobalPatternSyncResolver::DumpPatternTriggerAllocations(ostream& out, const std::map <SyncId, PatternTrigger> &patternTriggerAllocations)
{
    out << "Pattern Trigger Allocations:" << endl;
    if (patternTriggerAllocations.empty())
        out << "<No pattern triggers are allocated>" << endl;

    for(const auto & syncIdPatternTriggerPair  : patternTriggerAllocations)
    {
        const SyncId &sync = syncIdPatternTriggerPair.first;
        const PatternTrigger &trigger = syncIdPatternTriggerPair.second;
        out << UTLPatternSupport(sync.m_patternId).GetName()
            << "." << UTLPatternSupport::GetSyncRefName(sync.m_syncRefId);
        if (sync.m_site != UTL::NO_SITES)
            out << ",Site:" << sync.m_site;
        out << " is allocated to hardware trigger:" << trigger << endl;
    }
}

//
// Tell the pattern system what the pattern trigger allocations are
// If reset is true, we are going to notify the patterns with no triggers
// for each syncId to clear out previous allocations before we set the new ones.
bool GlobalPatternSyncResolver::NotifyPatternSystem(bool reset)
{
    Region_Timer rt( __PRETTY_FUNCTION__, __FILE__, __LINE__, 0 );
    //
    // build map of patterns -> syncIds -> assignments
    map<int, map<int, set<PatternTrigger> > > patternsToSyncIdsMap;

    for(const auto &patternTriggerAssignment : syncIdToPatternTriggerMap)
    {
        const SyncId &syncId = patternTriggerAssignment.first;
        const PatternTrigger &trigger = patternTriggerAssignment.second;
        patternsToSyncIdsMap[syncId.m_patternId][syncId.m_syncRefId].insert(trigger);
    }    
    //
    // Now that our data structure is built, iterate over it and notify the patterns
    for(const auto & patternsToSyncIdsPair : patternsToSyncIdsMap)
    {
        int patId = patternsToSyncIdsPair.first;
        for(const auto & syncIdPatternTriggerSetPair : patternsToSyncIdsPair.second)
        {
            int syncId = syncIdPatternTriggerSetPair.first;
            const set<PatternTrigger>& triggerSet = syncIdPatternTriggerSetPair.second;
            vector<UTL_PatternTrigger> triggers;
            if (reset == false)
            {
                for(const PatternTrigger & trigger : triggerSet)
                    triggers.push_back(UTL_PatternTrigger(trigger.GetSlotId(), trigger.GetSegmentId(), trigger.GetInstance()));
            }
            UTL_NotifySyncRefMapping(patId, syncId, triggers);
        }
    }
    return (true); 
}

//
// Submit a new burst to the trigger requirements
bool GlobalPatternSyncResolver::SubmitThreadSyncRefs(int syncId, int loaderId)
{
    syncTableIdsByLoaderId[loaderId].insert(syncId);
    return true;
}

//
// I made some design changes that obsoleted this
bool GlobalPatternSyncResolver::UnsubmitThreadSyncRefs(int loaderId)
{
    return true;
}

//
// Allocate pattern triggers to syncRefs
bool GlobalPatternSyncResolver::GlobalResolveSyncRefs()
{
    Region_Timer rt( __PRETTY_FUNCTION__, __FILE__, __LINE__, 0 );
    if (triggerRefResolveDirty || syncTableIdsByLoaderId != oldSyncTableIdsByLoaderId)
    {
        syncIdToPatternTriggerMap.clear();
        // Get the trigger requirements
        BuildTriggerRequirementsMap();
        AllocatePatternTriggers();
        triggerRefResolveDirty = false;
        oldSyncTableIdsByLoaderId = syncTableIdsByLoaderId;
        syncTableIdsByLoaderId.clear();
    }
    return true;
}

namespace {

    //------------------------------------------------------
    // Helpers for AllocationReports and EventAllocationError exceptions
    //------------------------------------------------------

    const unsigned int IndentWidth = 4;
    const unsigned int ColSepWidth = 2;
    const unsigned int SyncRefMaxWidth = 40;
    const unsigned int ConnMaxWidth = 50;
    const unsigned int SrcDestMaxWidth = 13;
    const unsigned int PinMaxWidth = ConnMaxWidth - SrcDestMaxWidth;
    const unsigned int BrdMaxWidth = 10;
    const unsigned int CrateMaxWidth = 10;
    const unsigned int SysMaxWidth = 11;
    const unsigned int UsageMaxWidth = 19;
    const unsigned int SlotUsageMaxWidth = 9; // includes a trailing space
    const unsigned int CrateUsageMaxWidth = SlotUsageMaxWidth;
    const unsigned int LineUsageMaxWidth = UsageMaxWidth - SlotUsageMaxWidth;
    const unsigned int SyncRefsMaxWidth = 98;
    const unsigned int UsageNumLeadingSpaces = IndentWidth+SlotUsageMaxWidth+LineUsageMaxWidth+ColSepWidth;

    const int NO_SYSTEM_LINE = -1;

    class SitePusher
    {
    public:
        SitePusher()
        {
            savedSites = ActiveSites;
            RunTime.SetActiveSites(LoadedSites);
        }

        ~SitePusher()
        {
            RunTime.SetActiveSites(savedSites);
        }

    private:
        Sites savedSites;
    };

    // example "StringLongerThanMaxLeng...xxxxxxLast12"
    std::string getConstrainedLengthString(const std::string &str, int maxLen)
    {
        std::string strCopy(str);
        if (str.length() > maxLen ) {
            std::string s1(str.substr(0, maxLen-15));
            std::string s2("...");
            std::string s3(str.substr(str.length()-12, 12));
            strCopy = s1 + s2 + s3;
        }
        else {
            strCopy.resize((size_t)maxLen, ' ');
        }
        return strCopy;
    }

    std::string getLineWrappedString(const std::set<std::string> &strings, int maxLen, int numLeadingSpaces)
    {
        int numStrings(strings.size());

        // Zero strings
        if(numStrings == 0)
            return "";

        // One string
        if(numStrings == 1)
            return getConstrainedLengthString(*strings.begin(), maxLen);

        // More than one string.
        // The strings need to be split into one or more lines 
        // with leading spaces on second and subsequent lines.
        // If any string is greater than maxLen then it will be constrained to maxLen and will be the only string on that line.

        // Phase 1
        // Collect them into individual entries with separation characters.
        int stringCount(0);
        std::vector<std::string> constrainedStrings;

        for (auto itr(strings.begin()), etr(strings.end()); itr != etr; ++itr, ++stringCount) {
            std::string thisString(*itr);
            int maxLenForThisString((stringCount < numStrings-1) ? maxLen-2 : maxLen); // last one does not need ", "

            if(thisString.size() > maxLenForThisString)
                thisString = getConstrainedLengthString(thisString, maxLen);

            if(stringCount < numStrings-1)
                thisString += ", ";

            constrainedStrings.push_back(thisString);
        }

        // Phase 2
        // Collect the constrained strings into individual strings no longer than maxLen
        std::string currString;
        std::vector<std::string> collectedStrings;

        int collectedStringIndex(0);
        for (auto itr(constrainedStrings.begin()), etr(constrainedStrings.end()); itr != etr; ++itr) {

            std::string thisString(*itr);
            int thisStringLen = thisString.size();
            int currStringLen = currString.size();
            int remainingLen = (maxLen-currStringLen);

            if(thisStringLen <= remainingLen) {
                currString += thisString;
                collectedStrings.resize(collectedStringIndex+1);
                collectedStrings[collectedStringIndex] = currString;
            }
            else {
                ++collectedStringIndex;
                collectedStrings.resize(collectedStringIndex+1);
                collectedStrings[collectedStringIndex] = thisString;
                currString = "";
            }
        }

        // Phase 3
        // Save the cllected strings into a single string with leading spaces 
        // on second and subsequent lines.
        std::string retStr;
        std::ostringstream leadingSpaces;
        leadingSpaces << setfill(' ') << setw(numLeadingSpaces) << " ";
        bool firstLine(true);

        for(auto itr(collectedStrings.begin()), etr(collectedStrings.end()); itr != etr; ++itr) {
            std::string thisString(*itr);
            if(firstLine) {
                retStr += thisString;
                firstLine = false;
                continue;
            }
            retStr += "\n";
            retStr += leadingSpaces.str();
            retStr += thisString;
        }

        return retStr;
    }

    // example str = "StringShorterThanMaxLen" c = ' ' -> "      StringShorterThanMaxLen"
    std::string Prepend(const std::string &str, int maxLen, char c)
    {
        std::string strCopy(str);
        while (strCopy.length() < maxLen )
            strCopy.insert(strCopy.begin(), c);
        return strCopy;
    }

    // example: "SyncRowGX1Pin5|Slot7.DP_0" return "SyncRowGX1Pin5"
    std::string GetSyncRefNameFromEvent(const std::string &eventMessage)
    {
        std::string syncRefName(eventMessage);
        size_t sepLocation = syncRefName.rfind(MSG_SEP);
        if (sepLocation != std::string::npos)
            syncRefName.resize(sepLocation);
        return syncRefName;
    }

    std::map<std::string, int> partNameToMaxLinesMap;
    int GetMaxNumBoardLines(int slotId)
    {
        static bool firstTime(true);
        if(firstTime) {

            // The instruments that do not provide 8 lines per slot
            partNameToMaxLinesMap["PHX_SDU"]   = 2;
            partNameToMaxLinesMap["PHX_THCTL"] = 64;
            partNameToMaxLinesMap["PHX_DD1096_32"] = 1;
            partNameToMaxLinesMap["PHX_DD1096_64"] = 1;
            firstTime = false;
        }

        ostringstream slotStr;
        slotStr << "Slot" << slotId;
        bool rsrcValid;
        Core::Resource slotRsrc(slotStr.str(), &rsrcValid);
        if(!rsrcValid)
            return 0;

        const Core::InstrumentInfo &instrumentInfo(slotRsrc.getInstrInfo());
        const Core::InstrumentId &instrumentId(instrumentInfo.getId());
        const std::string &partName(instrumentId.partName());
        auto itr(partNameToMaxLinesMap.find(partName));
        if(itr != partNameToMaxLinesMap.end())
            return itr->second;
        return 8;
    }

    // For debug
    void DisplayAction(Core::EventMessage::Action const *const action)
    {
        int actionHwId(action->getHwId());
        const Core::Resource actionResource(action->getResource());
        for (Core::RsrcItemIter rsrcItemIter(actionResource); !rsrcItemIter.atEnd(); ++rsrcItemIter)  {
            const Core::Resource rsrc(*rsrcItemIter);
            int rsrcSlotId(rsrc.getSlotId());
            int rsrcSiteId(rsrc.getSiteId());
            int rsrcNum(rsrc.getFirstResourceItem().getRsrcNum());
            std::string rsrcName(rsrc.getName());
            utl_PinSRec pinSRec(utl_PinSRec::Lookup(rsrc.getFirstResourceItem()));
            StringS pinName(pinSRec.GetPinName());
            unsigned int crate(GetCrateForPinSRec (pinSRec));
            std::cout << "SLOT_" << setfill('0') << setw(2) << rsrcSlotId 
                      << "[SITE_" << rsrcSiteId << "]"
                      << " rsrcName " << rsrcName 
                      << " actionHwId " << actionHwId 
                      << " rsrcNum " << rsrcNum
                      << " pinName " << pinName
                      << " crate " << crate
                      << std::endl;
        }
        std::cout << std::endl;
    }

    // struct LineAllocation
    //
    // Holds data used by DisplayConnections
    //
    // Instantiated by: AddAllocation 
    // Saved into generatorAllocations and actorAllocations
    //
    // Used by: CollectAllocationData
    // Saved into sortedAllocations
    //
    struct LineAllocation
    {
    public:
        LineAllocation(const std::string &syncRefName, 
                       const std::string &pinName,
                       bool isGenerator, 
                       bool usesSystemLine,
                       int slotId, 
                       int crateId, 
                       int site)
            : SyncRefName(syncRefName), 
              PinName(pinName),
              IsGenerator(isGenerator), 
              UsesSystemLine(usesSystemLine),
              SlotId(slotId), 
              CrateId(crateId), 
              Site(site)
        {}

        ~LineAllocation() {}

        std::string SyncRefName;
        std::string PinName;
        bool IsGenerator;
        bool UsesSystemLine;
        int SlotId;
        int CrateId;
        int Site;
    };

    typedef std::vector<LineAllocation> LineAllocations;

    // class TriggerLineAllocations
    //
    // Instantiated with hadException == false by:
    //   SysSyncReference::LineAllocationReport
    //   SysSyncReference::getSyncLineForPatternTrigger if virtualLine == true
    //   SysSyncReference::getSyncLine if virtualLine == true
    //
    // Instantiated with hadException == true by:
    //   SysSyncReference::execute                   catch Action and EventAllocationError
    //   SysSyncReference::ConnectPatternBaseSyncRef catch ActionAllocationError
    //   SysSyncReference::ConnectSyncLinesRF        catch ActionAllocationError
    //
    class TriggerLineAllocations
    {
    public:
        //----------------------------------------------------------------------
        // Constructor/Destructor
        //----------------------------------------------------------------------
        TriggerLineAllocations(const SysSyncReference &sysSyncRef,
                               const UTLSyncReferenceSupport &support, 
                               int currentLoaderId, 
                               LTXC::Core::EventFolder *eventFolder, 
                               LTXC::Core::EventFolder *rfEventFolder, 
                               LTXC::Core::EventFolder *patternEventFolder,
                               bool hadException);

        ~TriggerLineAllocations();

        //----------------------------------------------------------------------
        // Does this tester support this object? true for DMDx and Xseries, false for DMD
        //----------------------------------------------------------------------
        bool ObjectIsSupported();

        //----------------------------------------------------------------------
        // Display virtual trigger line allocations
        // Called by: SysSyncReference::LineAllocationReport()
        //----------------------------------------------------------------------
        void DisplayTriggerLineAllocations(int maxLines);

        //----------------------------------------------------------------------
        // Get virtual sync lines
        // Called by SysSyncReference::getSyncLine
        //----------------------------------------------------------------------
        bool GetVirtualSyncLines(StringS const& syncRefName, PinML const& pins, IntM1D& crates, IntM1D& syncLines);

        //----------------------------------------------------------------------
        // Get virtual sync line for pattern trigger
        // Called by SysSyncReference::getSyncLineForPatternTrigger
        //----------------------------------------------------------------------
        bool GetVirtualSyncLineForPatternTrigger(const StringS& syncRefName, IntM1D& crates, IntM1D& syncLines);

        //----------------------------------------------------------------------
        // Called by 
        // SysSyncReference::execute
        // SysSyncReference::ConnectPatternBaseSyncRef
        // SysSyncReference::ConnectSyncLinesRF
        //----------------------------------------------------------------------
        void HandleActionException(const Core::ActionAllocationError &actionException, int lineNum);

        //----------------------------------------------------------------------
        // Called by: SysSyncReference::execute
        //----------------------------------------------------------------------
        void HandleEventException(const Core::EventAllocationError &eventException, int lineNum);

    private:

        //----------------------------------------------------------------------
        // External object support
        //----------------------------------------------------------------------
        const SysSyncReference &sysSyncReference;
        const UTLSyncReferenceSupport &syncReferenceSupport;
        const RfEventManager& rfEventMgr;

        //----------------------------------------------------------------------
        // Misc. logic control
        //----------------------------------------------------------------------
        bool objectIsSupported;
        bool calledFromException;
        bool printUsageErrorMsg;
        bool hasAllocations;
        bool perSiteFlag;

        //----------------------------------------------------------------------
        // Tester specific values
        //----------------------------------------------------------------------
        bool hasMultipleCrates;
        bool usesEventSwitch;
        int maxNumSystemLines;
        int maxNumCrateLines;

        //----------------------------------------------------------------------
        // Set  by: GetTriggerLineAllocations
        // Used by: DisplayUnAvailableMessages
        //----------------------------------------------------------------------
        std::set<std::string> syncRefsWithPatTypeAllocatedSet;
        std::set<std::string> syncRefsWithRfAllocatedSet;

        //----------------------------------------------------------------------
        // Virtual line allocation helpers
        // Set  by: GetTriggerLineAllocations
        // Used by: DisplaySystemLineUsage
        // Used by: GetVirtualSyncLines
        // Used by: GetVirtualSyncLineForPatternTrigger
        // Used by: GetVirtualSystemLine
        // Used by: DisplayBoardLineUsage()
        // Used by: DisplayCrateLineUsage
        //----------------------------------------------------------------------
        int systemLineUsage;

        typedef std::map<int, int> IdToAllocatedLineMap;
        struct VirtualSyncLineAllocations
        {
            int allocatedSystemLine;
            IdToAllocatedLineMap slotIdToAllocatedLineMap;
            IdToAllocatedLineMap srcCrateIdToAllocatedLineMap;
            IdToAllocatedLineMap dstCrateIdToAllocatedLineMap;
        };

        typedef std::pair<std::string, int> SyncRefSitePair;
        typedef std::map<SyncRefSitePair, VirtualSyncLineAllocations> SyncRefSitePairToVirtualSyncLineAllocationsMap;
        SyncRefSitePairToVirtualSyncLineAllocationsMap syncRefSitePairToVirtualSyncLineAllocationsMap;
        
        typedef std::map<SyncRefSitePair, int> SyncRefSitePairToSlotIdMap;
        SyncRefSitePairToSlotIdMap syncRefSitePairToSlotIdMap;

        std::map<int,int> slotIdToLineUsageMap;
        std::map<int,int> crateIdToLineUsageMap;

        //----------------------------------------------------------------------
        // Container for SyncRefUsage as lookup for HandleActionException
        //----------------------------------------------------------------------
        struct SyncRefUsage
        {
            std::string SyncRefName;
            int Usage;

            SyncRefUsage(const std::string &syncRefName, int usage)
                : SyncRefName(syncRefName), Usage(usage) {}

        };
        typedef std::vector<SyncRefUsage> SyncRefUsages;
        typedef std::map<int, SyncRefUsages> SlotToSyncRefUsagesMap;

        //----------------------------------------------------------------------
        // Called by HandleActionException for "Insufficient board lines" message
        //----------------------------------------------------------------------
        const SlotToSyncRefUsagesMap &GetSlotToSyncRefUsagesMap() const;

        //----------------------------------------------------------------------
        // Called by HandleEventException
        //----------------------------------------------------------------------
        int GetMaxNumSystemLines() const;

        //----------------------------------------------------------------------
        // Called by HandleEventException
        //----------------------------------------------------------------------
        int GetNumSystemLinesUsingThisSyncRef(const std::string &syncRefName) const;

        //----------------------------------------------------------------------
        // Set  by: GetTriggerLineAllocations
        // Used by: GetNumSystemLinesUsingThisSyncRef
        //----------------------------------------------------------------------
        SlotToSyncRefUsagesMap slotToSyncRefUsagesMap;

        //----------------------------------------------------------------------
        // A map indexed by SyncRef that returns the 
        // set of system lines that use that SyncRef
        // Set  by: GetTriggerLineAllocations
        // Used by: GetNumSystemLinesUsingThisSyncRef
        //----------------------------------------------------------------------
        typedef std::map<std::string, std::set<int> > SyncRefToSystemLinesMap;
        SyncRefToSystemLinesMap syncRefToSystemLinesMap;

        //----------------------------------------------------------------------
        // The set of SyncRefs used by all of the system lines
        // Set  by: CollectAllocationData()
        // Used by: DisplaySystemLineUsage()
        //----------------------------------------------------------------------
        typedef std::set<std::string> SystemLineSyncRefSet;
        SystemLineSyncRefSet systemLineSyncRefSet;
        
        //----------------------------------------------------------------------
        // The set if SyncRefs associated with an Id
        // Set  by: CollectAllocationData()
        //----------------------------------------------------------------------
        typedef std::map<int, std::set<std::string> > IdToSyncRefsMap;
        IdToSyncRefsMap notSystrigIdToSyncRefsMap; // Used by: DisplayBoardLine
        IdToSyncRefsMap isSystrigIdToSyncRefsMap;  // Used by: DisplayBoardLine
        IdToSyncRefsMap crateIdToSyncRefsMap;      // Used by: DisplayCrateLineUsage()

        //----------------------------------------------------------------------
        // The set of SysTrig Slots
        // Set  by: CollectAllocationData()
        // Used by: DisplayBoardLineUsage()
        //----------------------------------------------------------------------
        std::set<int> systrigSlotSet;

        //----------------------------------------------------------------------
        // Cache of SysTrig and not-SysTrig pins
        // Set  by: IsSystrig
        // Used by: IsSystrig
        //----------------------------------------------------------------------
        std::set<std::string> systrigPins;
        std::set<std::string> notSystrigPins;

        //----------------------------------------------------------------------
        // Get the virtual sync line for a given SyncRef and site
        // Called by: CollectAllocationData
        //----------------------------------------------------------------------
        int GetVirtualSystemLine(SyncRefSitePair mySyncRefSitePair) const;

        //----------------------------------------------------------------------
        // Get the virtual sync line for a given SyncRef, slotId, and site
        // Called by: CollectAllocationData
        //----------------------------------------------------------------------
        int GetVirtualSlotLine(SyncRefSitePair mySyncRefSitePair, int slotId) const;

        //----------------------------------------------------------------------
        // Get the virtual crate line for a given SyncRef, crateId, and site
        // Called by: CollectAllocationData
        //----------------------------------------------------------------------
        int GetVirtualCrateLine(SyncRefSitePair mySyncRefSitePair, int crateId, bool isGenerator) const;

        //----------------------------------------------------------------------
        // Get the number of SyncRefs with RF
        // Called by: GetTriggerLineAllocations
        //----------------------------------------------------------------------
        int GetNumSyncRefsWithRf() const;

        //----------------------------------------------------------------------
        // Get the number of SyncRefs with SyncType Pattern
        // Called by: GetTriggerLineAllocations
        //----------------------------------------------------------------------
        int GetNumSyncRefsWithPatType() const;

        //----------------------------------------------------------------------
        // Get trigger line allocation data from the event folder
        // Called by: TriggerLineAllocations constructor
        //----------------------------------------------------------------------
        void GetTriggerLineAllocations(LTXC::Core::EventFolder *eventFolder, bool getVirtualSyncLineForPatternTrigger);

        //----------------------------------------------------------------------
        // Organize and prepare the data for display
        // Called by: TriggerLineAllocations constructor
        //----------------------------------------------------------------------
        void CollectAllocationData();

        //----------------------------------------------------------------------
        // Display the "Connections" information
        // Called by: DisplayTriggerLineAllocations
        //----------------------------------------------------------------------
        void DisplayConnections() const;
        void DisplayConnectionsHeader() const; // helper

        //----------------------------------------------------------------------
        // Display the "Board Line Usage" information
        // Called by: DisplayTriggerLineAllocations
        //----------------------------------------------------------------------
        void DisplayBoardLineUsage(int maxLines);
        void DisplayBoardLineUsageHeader() const; // helper
        void DisplayBoardLine(int slotId, int usage, int maxLines, bool isSystrig); // helper

        //----------------------------------------------------------------------
        // Display the "Crate Line Usage" information
        // Called by: DisplayTriggerLineAllocations
        //----------------------------------------------------------------------
        void DisplayCrateLineUsage();
        void DisplayCrateLineUsageHeader() const; // helper

        //----------------------------------------------------------------------
        // Display the "System Line Usage" information
        // Called by: DisplayTriggerLineAllocations
        //----------------------------------------------------------------------
        void DisplaySystemLineUsage();
        void DisplaySystemLineUsageHeader() const; // helper

        //----------------------------------------------------------------------
        // Helper to compute crate from slot
        // Called by: GetTriggerLineAllocations
        //----------------------------------------------------------------------
        int GetCrateFromSlotId(int slotId);

        //----------------------------------------------------------------------
        // Helper to determine if a pin is strig
        // Called by: CollectAllocationData
        //----------------------------------------------------------------------
        bool IsSystrig(const std::string &pinNameWithSite);

        //----------------------------------------------------------------------
        // Helper to display clarification messages
        // Called by: DisplayTriggerLineAllocations
        //----------------------------------------------------------------------
        void DisplayUnAvailableMessages() const;

        //----------------------------------------------------------------------
        // Ordered list of connection row strings
        // Set  by: CollectAllocationData
        // Used by: DisplayConnections
        //----------------------------------------------------------------------
        std::vector<std::string> connectionRowStrings;

        //----------------------------------------------------------------------
        // Containers of allocation information
        //
        // object               Set by:                Used by:
        // -------------------- ---------------------- ---------------------------------
        // generatorAllocations AddAllocation          CollectAllocationData
        // actorAllocations     AddAllocation          CollectAllocationData
        // sortedAllocations    CollectAllocationData  CollectAllocationData
        //----------------------------------------------------------------------
        LineAllocations generatorAllocations, actorAllocations, sortedAllocations;

        //----------------------------------------------------------------------
        // Container of crate line usage
        // Set  by: CollectAllocationData
        // Used by: DisplayCrateLineUsage
        //----------------------------------------------------------------------
        typedef std::map<int, std::set<int> > LineUsage;
        LineUsage crateLineUsage;

        //----------------------------------------------------------------------
        // Called by: GetTriggerLineAllocations
        //----------------------------------------------------------------------
        void IncrementSlotSyncRefUsage(int slotId, const std::string &syncRefName);

        //----------------------------------------------------------------------
        // Called by: GetTriggerLineAllocations
        //----------------------------------------------------------------------
        void AddAllocation(const std::string &syncRefName,
                           const std::string &pinName,
                           bool isPatSyncType,
                           bool isGenerator, 
                           bool usesSystemLine,
                           int slotId,
                           int crateId,
                           int site);

        //----------------------------------------------------------------------
        // Get the RF pin name and site
        // if isGenerator is true then the site value is ignored because it gets the site from rsrcToSiteMap
        // Called by: GetTriggerLineAllocations
        // Used   by: GetTriggerLineAllocations
        //----------------------------------------------------------------------
        void GetRFPinName(const Core::ResourceItem &actionRItem, const std::string &syncRefName, bool isGenerator, int &site, std::string &pinName) const;

    };

    TriggerLineAllocations::TriggerLineAllocations(const SysSyncReference &sysSyncRef,
                                                   const UTLSyncReferenceSupport &support, 
                                                   int currentLoaderId, 
                                                   LTXC::Core::EventFolder *eventFolder, 
                                                   LTXC::Core::EventFolder *rfEventFolder, 
                                                   LTXC::Core::EventFolder *patternEventFolder,
                                                   bool hadException)

        : sysSyncReference(sysSyncRef), syncReferenceSupport(support), rfEventMgr(RfEventManager::get(support.GetID())), 
          calledFromException(hadException), objectIsSupported(false), printUsageErrorMsg(false), hasAllocations(false), 
          perSiteFlag(false), systemLineUsage(0),
          hasMultipleCrates(false), usesEventSwitch(false), 
          maxNumSystemLines(-1), maxNumCrateLines(-1)
    {

        if((Core::TesterBusIf().getSystemConfiguratorName().compare("PHX") == false)) {
            objectIsSupported = true;
            hasMultipleCrates = false;
            usesEventSwitch = true;
            maxNumSystemLines = 64;
            maxNumCrateLines = -1;
        }
        else if((Core::TesterBusIf().getSystemConfiguratorName().compare("Xseries") == false)) {
            objectIsSupported = true;
            hasMultipleCrates = true;
            usesEventSwitch = false;
            maxNumSystemLines = 8;
            maxNumCrateLines = 8;
        }
        else if((Core::TesterBusIf().getSystemConfiguratorName().compare("DMD") == false)) {
            objectIsSupported = false;
        }
        
        if(objectIsSupported) {

            if (currentLoaderId != -1) {
                UTLBurstLoaderSupport loaderAccess(currentLoaderId);
                perSiteFlag = (loaderAccess.GetBurstStatus() & UTL_PB_HAS_PER_SITE_EXECUTE);
            }

            if((eventFolder != NULL) || (rfEventFolder != NULL) || (patternEventFolder != NULL)) {
                hasAllocations = true;
                GetTriggerLineAllocations(       eventFolder, false);
                GetTriggerLineAllocations(     rfEventFolder, false);
                GetTriggerLineAllocations(patternEventFolder, true); // getVirtualSyncLineForPatternTrigger = true
                CollectAllocationData();
            }
        }
    }

    TriggerLineAllocations::~TriggerLineAllocations()
    {}

    bool TriggerLineAllocations::ObjectIsSupported()
    {
        return objectIsSupported;
    }

    void TriggerLineAllocations::AddAllocation(const std::string &syncRefName,
                                               const std::string &pinNameOrig,
                                               bool isPatSyncType,
                                               bool isGenerator, 
                                               bool usesSystemLine,
                                               int slotId,
                                               int crateId,
                                               int site)
    {
        std::string pinName(pinNameOrig);
        ostringstream siteStr;
        if(site > 0) {
            siteStr << site;
            pinName += " (Site ";
            pinName += siteStr.str();
            pinName += ")";
        }

        if(isGenerator && isPatSyncType) {
            pinName = "Pattern trigger";
            if(perSiteFlag && (site > 0)) {
                pinName += " (Site ";
                pinName += siteStr.str();
                pinName += ")";
            }
        }

        // Add allocation
        LineAllocation myLineAllocation(syncRefName, pinName, isGenerator, usesSystemLine, slotId, crateId, site);
        if(isGenerator)
            generatorAllocations.push_back(myLineAllocation);
        else
            actorAllocations.push_back(myLineAllocation);
    }

    int TriggerLineAllocations::GetNumSyncRefsWithRf() const
    {
        int numSyncRefsWithRf = 0;
        for (int row(0), nRows(syncReferenceSupport.GetNumSyncRefRows()); row < nRows; ++row)
        {
            PinML genPins  = syncReferenceSupport.GetSourcePins(row);
            PinML destPins = syncReferenceSupport.GetDestinationPins(row);
            if (hasRFPins(genPins) || hasRFPins(destPins))
                ++numSyncRefsWithRf;
        }
        return numSyncRefsWithRf;
    }

    int TriggerLineAllocations::GetNumSyncRefsWithPatType() const
    {
        int numSyncRefsWithPatType = 0;
        for (int row(0), nRows(syncReferenceSupport.GetNumSyncRefRows()); row < nRows; ++row)
        {
            if (syncReferenceSupport.GetSyncType(row) == UTLSyncReferenceSupport::PatSyncType)
                ++numSyncRefsWithPatType;
        }
        return numSyncRefsWithPatType;
    }

    void TriggerLineAllocations::GetTriggerLineAllocations(LTXC::Core::EventFolder *eventFolder, bool getVirtualSyncLineForPatternTrigger)
    {
        if(eventFolder == NULL) {
            return;
        }

        const RsrcToSiteMap &rsrcToSiteMap(sysSyncReference.getRsrcToSiteMap());

        Core::EventFolder::MessageList messageList(eventFolder->getMessages());
        for(auto itr1(messageList.begin()), etr1(messageList.end()); itr1 != etr1; ++itr1) {

            Core::EventMessage *eventMessage(*itr1);
            std::string eventMessageName(eventMessage->getName().cString());

            std::string syncRefName(GetSyncRefNameFromEvent(eventMessageName));
            StringS syncRefNameS(syncRefName.c_str());
            bool isPatSyncType(syncReferenceSupport.GetSyncType(syncRefNameS) == UTLSyncReferenceSupport::PatSyncType);

            bool usesSystemLine(true); // Always true for DMDx

            bool XseriesSystemLine(false);
            int  XseriesGeneratorCageMask(0);
            int  XseriesActorCageMask(0);

            if(hasMultipleCrates) {
                bool isXseries(eventMessage->GetEventLineUsage(XseriesSystemLine, XseriesGeneratorCageMask, XseriesActorCageMask));
                if(isXseries) {
                    // std::cout << "syncRefName              = " << syncRefName << std::endl;
                    // std::cout << "eventMessageName         = " << eventMessageName << std::endl;
                    // std::cout << "XseriesSystemLine        = " << XseriesSystemLine << std::endl;
                    // std::cout << "XseriesGeneratorCageMask = " << XseriesGeneratorCageMask << std::endl;
                    // std::cout << "XseriesActorCageMask     = " << XseriesActorCageMask << std::endl;
                    usesSystemLine = XseriesSystemLine;
                }
            }

            std::set<int> slotsForThisSyncRef;
            std::set<int> cratesForThisSyncRef;
            int generatorCrateId(0);

            //--------------------------------------------
            // Get generator allocation
            //--------------------------------------------
            bool isGenerator(true);

            Core::EventMessage::ActionList const& generatorActions(eventMessage->getGeneratorActions());
            auto itr2(generatorActions.begin()); // There will only be one generator action
            Core::EventMessage::Action *action(*itr2);
            Core::Resource actionResource(action->getResource());

            // rsrcToSiteMap only used by generator
            // site will be UTL::NO_SITES for __SyncRow with:
            //   SyncType:Pattern 
            //   SyncType:Pin __SourcePin = Shared pin
            //
            auto itr3 = rsrcToSiteMap.find(actionResource);
            if(itr3 == rsrcToSiteMap.end()) {
                UTL_ReportError (UTL_ERR_INTERNAL, "TriggerLineAllocations::GetTriggerLineAllocations() rsrcToSiteMap failed", 0, __FILE__, __LINE__);
                return;
            }

            int generatorSite = itr3->second;
            int slotId(actionResource.getFirstResourceItem().getSlotId());
            int crateId(GetCrateFromSlotId(slotId));
            generatorCrateId = crateId;

            const Core::ResourceItem &actionRItem(actionResource.getFirstResourceItem());
            utl_PinSRec pinSRecFromRsrsc(utl_PinSRec::Lookup(actionRItem));
            std::string pinNameFromPinSRec(pinSRecFromRsrsc.GetPinName());
            std::string pinName(pinNameFromPinSRec);
 
            bool isRfAllocation(false);
            if(pinName.empty()) {
                int dummySite;
                GetRFPinName(actionRItem, syncRefName, isGenerator, dummySite, pinName);
                isRfAllocation = true;
            }
            
            if(pinName.empty()) {
                UTL_ReportError (UTL_ERR_INTERNAL, "TriggerLineAllocations::GetTriggerLineAllocations() found empty generator pin", 0, __FILE__, __LINE__);
                return;
            }
                
            IncrementSlotSyncRefUsage(slotId, syncRefName);
            slotsForThisSyncRef.insert(slotId);
            cratesForThisSyncRef.insert(crateId);

            SyncRefSitePair syncRefSitePair(syncRefName, generatorSite);
            syncRefSitePairToVirtualSyncLineAllocationsMap[syncRefSitePair].slotIdToAllocatedLineMap[slotId]   = slotIdToLineUsageMap[slotId];
            syncRefSitePairToVirtualSyncLineAllocationsMap[syncRefSitePair].srcCrateIdToAllocatedLineMap[crateId] = crateIdToLineUsageMap[crateId];

            if(usesSystemLine) {
                syncRefSitePairToVirtualSyncLineAllocationsMap[syncRefSitePair].allocatedSystemLine = systemLineUsage;
                syncRefToSystemLinesMap[syncRefName].insert(systemLineUsage);
            }

            // only required by generator
            if(getVirtualSyncLineForPatternTrigger)
                syncRefSitePairToSlotIdMap[syncRefSitePair] = slotId;

            AddAllocation(syncRefName, pinName, isPatSyncType, isGenerator, usesSystemLine, slotId, crateId, generatorSite);

            if(isPatSyncType) {
                syncRefsWithPatTypeAllocatedSet.insert(syncRefName);
            }
            if(isRfAllocation) {
                syncRefsWithRfAllocatedSet.insert(syncRefName);
            }

            // In X-Series, it's possible for a SyncRef to use 2 crates lines, one for the generator and one for the actor.
            // This is used to support the Group ID feature.
            if(hasMultipleCrates && usesSystemLine && (XseriesActorCageMask & (0x1 << generatorCrateId)))
                crateIdToLineUsageMap[generatorCrateId]++;

            //--------------------------------------------
            // Get actor allocation
            //--------------------------------------------
            isGenerator = false;

            Core::EventMessage::ActionList const& actorActions(eventMessage->getActorActions());
            for (auto itr2(actorActions.begin()), etr2(actorActions.end()); itr2 != etr2; ++itr2) {
                Core::EventMessage::Action *action(*itr2);
                Core::Resource actionResource(action->getResource());

                for (Core::RsrcItemIter rsrcItemIter(actionResource); !rsrcItemIter.atEnd(); ++rsrcItemIter)  {

                    int slotId(rsrcItemIter->getFirstResourceItem().getSlotId());
                    int crateId(GetCrateFromSlotId(slotId));

                    const Core::ResourceItem &actionRItem(rsrcItemIter.getResourceItem());
                    utl_PinSRec pinSRecFromRsrsc(utl_PinSRec::Lookup(actionRItem));
                    std::string pinName(pinSRecFromRsrsc.GetPinName());
                    int site(pinSRecFromRsrsc.GetSite());

                    bool isRfAllocation(false);
                    if(pinName.empty()) {
                        GetRFPinName(actionRItem, syncRefName, isGenerator, site, pinName);
                        isRfAllocation = true;
                    }
            
                    if(pinName.empty()) {
                        UTL_ReportError (UTL_ERR_INTERNAL, "TriggerLineAllocations::GetTriggerLineAllocations() found empty actor pin", 0, __FILE__, __LINE__);
                        return;
                    }

                    IncrementSlotSyncRefUsage(slotId, syncRefName);
                    slotsForThisSyncRef.insert(slotId);
                    cratesForThisSyncRef.insert(crateId);

                    SyncRefSitePair syncRefSitePair(syncRefName, site);
                    syncRefSitePairToVirtualSyncLineAllocationsMap[syncRefSitePair].slotIdToAllocatedLineMap[slotId] = slotIdToLineUsageMap[slotId];
                    syncRefSitePairToVirtualSyncLineAllocationsMap[syncRefSitePair].dstCrateIdToAllocatedLineMap[crateId] = crateIdToLineUsageMap[crateId];

                    if(usesSystemLine) {
                        syncRefSitePairToVirtualSyncLineAllocationsMap[syncRefSitePair].allocatedSystemLine = systemLineUsage;
                        syncRefToSystemLinesMap[syncRefName].insert(systemLineUsage);
                    }

                    AddAllocation(syncRefName, pinName, isPatSyncType, isGenerator, usesSystemLine, slotId, crateId, site);
                    if(isRfAllocation) {
                        syncRefsWithRfAllocatedSet.insert(syncRefName);
                    }
                }
            }

            if(usesSystemLine)
                ++systemLineUsage;

            for(auto itr2(slotsForThisSyncRef.begin()), etr2(slotsForThisSyncRef.end()); itr2 != etr2; ++itr2) {
                int slotId(*itr2);
                slotIdToLineUsageMap[slotId]++;
            }

            for(auto itr2(cratesForThisSyncRef.begin()), etr2(cratesForThisSyncRef.end()); itr2 != etr2; ++itr2) {
                int slotId(*itr2);
                crateIdToLineUsageMap[slotId]++;
            }

            if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_9, 0)) {

                std::cout << std::endl;
                std::cout << "---------------------- Generator for SyncRef " << syncRefName << std::endl;
                std::cout << std::endl;

                Core::EventMessage::ActionList const& generatorActions(eventMessage->getGeneratorActions());
                for (auto itr2(generatorActions.begin()), etr2(generatorActions.end()); itr2 != etr2; ++itr2) {
                    DisplayAction(*itr2);
                }

                std::cout << std::endl;
                std::cout << "---------------------- Actors for SyncRef " << syncRefName << std::endl;
                std::cout << std::endl;

                Core::EventMessage::ActionList const& actorActions(eventMessage->getActorActions());
                for (auto itr2(actorActions.begin()), etr2(actorActions.end()); itr2 != etr2; ++itr2) {
                    DisplayAction(*itr2);
                }

                std::cout << std::endl;
            }
        }

        if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_9, 0)) {

            std::cout << std::endl << "systemLineUsage=" << systemLineUsage << std::endl;

            std::cout << "-- slotIdToLineUsageMap -------------------" << std::endl;
            for(auto itr(slotIdToLineUsageMap.begin()), etr(slotIdToLineUsageMap.end()); itr!=etr; ++itr) {
                std::cout << "slotIdToLineUsageMap->first =" << itr->first << std::endl;
                std::cout << "slotIdToLineUsageMap->second=" << itr->second << std::endl;
            }

            std::cout << "-- crateIdToLineUsageMap -------------------" << std::endl;
            for(auto itr(crateIdToLineUsageMap.begin()), etr(crateIdToLineUsageMap.end()); itr!=etr; ++itr) {
                std::cout << "  crateIdToLineUsageMap->first =" << itr->first << std::endl;
                std::cout << "  crateIdToLineUsageMap->second=" << itr->second << std::endl;
            }

            std::cout << "-- syncRefSitePairToVirtualSyncLineAllocationsMap -------------------" << std::endl;
            for(auto itr1(syncRefSitePairToVirtualSyncLineAllocationsMap.begin()), 
                     etr1(syncRefSitePairToVirtualSyncLineAllocationsMap.end()); itr1 != etr1; ++itr1) 
            {
                std::cout << "syncReName=" << itr1->first.first << std::endl;
                std::cout << "site      =" << itr1->first.second << std::endl;

                VirtualSyncLineAllocations virtualSyncLineAllocations(itr1->second);
                std::cout << "  allocatedSystemLine=" << virtualSyncLineAllocations.allocatedSystemLine << std::endl;

                std::cout << "---- virtualSyncLineAllocations.slotIdToAllocatedLineMap -------------------" << std::endl;
                for(auto itr2(virtualSyncLineAllocations.slotIdToAllocatedLineMap.begin()), 
                         etr2(virtualSyncLineAllocations.slotIdToAllocatedLineMap.end()); itr2!=etr2; ++itr2) 
                {
                    std::cout << "    slotId       =" << itr2->first << std::endl;
                    std::cout << "    allocatedLine=" << itr2->second << std::endl;
                }

                std::cout << "---- virtualSyncLineAllocations.srcCrateIdToAllocatedLineMap -------------------" << std::endl;
                for(auto itr2(virtualSyncLineAllocations.srcCrateIdToAllocatedLineMap.begin()), 
                         etr2(virtualSyncLineAllocations.srcCrateIdToAllocatedLineMap.end()); itr2!=etr2; ++itr2) 
                {
                    std::cout << "  crateId      =" << itr2->first << std::endl;
                    std::cout << "  allocatedLine=" << itr2->second << std::endl;
                }

                std::cout << "---- virtualSyncLineAllocations.dstCrateIdToAllocatedLineMap -------------------" << std::endl;
                for(auto itr2(virtualSyncLineAllocations.dstCrateIdToAllocatedLineMap.begin()), 
                         etr2(virtualSyncLineAllocations.dstCrateIdToAllocatedLineMap.end()); itr2!=etr2; ++itr2) 
                {
                    std::cout << "  crateId      =" << itr2->first << std::endl;
                    std::cout << "  allocatedLine=" << itr2->second << std::endl;
                }
            }            

            std::cout << "-- SyncRefSitePairToSlotIdMap -------------------" << std::endl;
            for(auto itr(syncRefSitePairToSlotIdMap.begin()), etr(syncRefSitePairToSlotIdMap.end()); itr!=etr; ++itr) {
                std::pair<std::string, int> SyncRefSitePair(itr->first);
                int slotId(itr->second);
                std::cout << "syncReName=" << SyncRefSitePair.first << std::endl;
                std::cout << "site      =" << SyncRefSitePair.second << std::endl;
                std::cout << "slot      =" << slotId << std::endl;
            }
        }
    }

    void TriggerLineAllocations::DisplayConnectionsHeader() const
    {
        ostringstream headerStr;
        
        //-----------------------------------------------------
        // example with multiple crates
        //
        //     SyncRef Name                              Connections                                         Board Line  Crate Line  System Line
        //     ----------------------------------------  --------------------------------------------------  ----------  ----------  -----------
        //     SyncRowFXPinToOvi1                        Source:      PinFXShared_Slot14_0                   SLOT_14.1   CRATE_0.1             1
        //                                               Destination: PinOVI_Slot2_5_Slot34_2 (Site 1)       SLOT_2.1    CRATE_0.2             1
        //                                                            PinOVI_Slot2_5_Slot34_2 (Site 2)       SLOT_34.1   CRATE_1.1             1
        //     SyncRowFXPinToOvi2                        Source:      PinFX_Slot115_0_Slot78_0 (Site 1)      SLOT_115.1  CRATE_3.1             2
        //                                                            PinFX_Slot115_0_Slot78_0 (Site 2)      SLOT_78.1   CRATE_2.1             3
        //                                               Destination: PinOVI_Slot2_3_Slot34_4 (Site 1)       SLOT_2.2    CRATE_0.3             2
        //                                                            PinOVI_Slot2_3_Slot34_4 (Site 2)       SLOT_34.2   CRATE_1.2             3
        //
        //-----------------------------------------------------

        //-----------------------------------------------------
        // example without multiple crates
        //
        //     SyncRef Name                              Connections                                         Board Line  System Line
        //     ----------------------------------------  --------------------------------------------------  ----------  -----------
        //     SyncRowGX1Pin1                            Source:      PinGX1_Slot0_0_Slot0_64 (Site 1)       SLOT_7.1              1
        //                                                            PinGX1_Slot0_0_Slot0_64 (Site 2)       SLOT_7.2              2
        //                                               Destination: SysTrgIn_1_2 (Site 1)                  SYSTRIG.1             1
        //                                                            SysTrgIn_1_2 (Site 2)                  SYSTRIG.2             2
        //     SyncRowGX1Pin2                            Source:      PinGX1_Slot0_1_Slot0_65 (Site 1)       SLOT_7.3              3
        //                                                            PinGX1_Slot0_1_Slot0_65 (Site 2)       SLOT_7.4              4
        //                                               Destination: SysTrgIn_3_4 (Site 1)                  SYSTRIG.3             3
        //                                                            SysTrgIn_3_4 (Site 2)                  SYSTRIG.4             4
        //
        //-----------------------------------------------------

        headerStr << setfill(' ')
                  << left
                  << setw(IndentWidth) << " "
                  << setw(SyncRefMaxWidth) << "SyncRef Name"
                  << setw(ColSepWidth) << " "
                  << setw(ConnMaxWidth) << "Connections"
                  << setw(ColSepWidth) << " "
                  << setw(BrdMaxWidth) << "Board Line"
                  << setw(ColSepWidth) << " ";

        if(hasMultipleCrates) {
            headerStr << setw(CrateMaxWidth) << "Crate Line"
                      << setw(ColSepWidth) << " ";
        }

        headerStr << setw(SysMaxWidth) << "System Line"
                  << std::endl
                  << left
                  << setfill(' ') << setw(IndentWidth) << " "
                  << setfill('-') << setw(SyncRefMaxWidth) << "-"
                  << setfill(' ') << setw(ColSepWidth) << " "
                  << setfill('-') << setw(ConnMaxWidth) << "-"
                  << setfill(' ') << setw(ColSepWidth) << " "
                  << setfill('-') << setw(BrdMaxWidth) << "-"
                  << setfill(' ') << setw(ColSepWidth) << " ";

        if(hasMultipleCrates) {
            headerStr << setfill('-') << setw(CrateMaxWidth) << "-"
                      << setfill(' ') << setw(ColSepWidth) << " ";
        }

        headerStr << setfill('-') << setw(SysMaxWidth) << "-"
                  << std::endl;

        std::cout << headerStr.str().c_str();
    }

    void TriggerLineAllocations::DisplayConnections() const
    {
        DisplayConnectionsHeader();

        for(auto itr(connectionRowStrings.begin()), etr(connectionRowStrings.end()); itr != etr; ++itr) {
            std::cout << itr->c_str();
        }
        std::cout << std::endl;
    }

    void TriggerLineAllocations::DisplayUnAvailableMessages() const
    {
        // If SyncTable has pattern triggers and any of them do not have an allocation then add this line:
        if(syncRefsWithPatTypeAllocatedSet.size() < GetNumSyncRefsWithPatType())
            std::cout << "    Note: Pattern trigger allocations are only available while a burst is connected using DIGITAL.ConnectSyncRefs()" << std::endl << std::endl;

        // If SyncTable has RF triggers and any of them do not have an allocation then add this line
        if(syncRefsWithRfAllocatedSet.size() < GetNumSyncRefsWithRf())
            std::cout << "    Note: RF trigger allocations are only available after RF.Prepare() has been called" << std::endl << std::endl;
    }

    void TriggerLineAllocations::DisplayBoardLineUsageHeader() const
    {
        ostringstream headerStr;

        //-----------------------------------------------------
        // example
        //
        //     Board Line Usage     SyncRef Name(s)                                                                                   
        //     -------------------  --------------------------------------------------------------------------------------------------
        //     SLOT_7    10 of  8*  SyncRowGX1Pin1, SyncRowGX1Pin2, SyncRowGX1Pin3, SyncRowGX1Pin4, SyncRowGX1Pin5                    
        //     SYSTRIG   10 of 64   SyncRowGX1Pin1, SyncRowGX1Pin2, SyncRowGX1Pin3, SyncRowGX1Pin4, SyncRowGX1Pin5                    
        //
        //-----------------------------------------------------
        headerStr << setfill(' ')
                  << left
                  << setw(IndentWidth) << " "
                  << setw(UsageMaxWidth) << "Board Line Usage"
                  << setw(ColSepWidth) << " "
                  << setw(SyncRefsMaxWidth) << "SyncRef Name(s)"
                  << std::endl
                  << left
                  << setfill(' ') << setw(IndentWidth) << " "
                  << setfill('-') << setw(UsageMaxWidth) << "-"
                  << setfill(' ') << setw(ColSepWidth) << " "
                  << setfill('-') << setw(SyncRefsMaxWidth) << "-"
                  << std::endl;
        std::cout << headerStr.str().c_str();
    }

    void TriggerLineAllocations::DisplayBoardLine(int slotId, int usage, int maxLines, bool isSystrig)
    {
        int maxNumBoardLines(GetMaxNumBoardLines(slotId));

        std::ostringstream slotOStr;
        if(isSystrig)
            slotOStr << "SYSTRIG ";
        else {
            slotOStr << "SLOT_" << slotId << " ";
	    if (maxLines > 0)
		maxNumBoardLines = maxLines;
	}
        std::string slotStr(slotOStr.str());
        slotStr.resize((size_t)SlotUsageMaxWidth, ' ');

        std::ostringstream usageOStr;
        usageOStr << usage << " of " << setfill(' ') << setw(2) << maxNumBoardLines;
        if(usage > maxNumBoardLines) {
            usageOStr << "*";
            printUsageErrorMsg = true;
        }
        else
            usageOStr << " ";
        std::string usageStr(usageOStr.str());
        usageStr = Prepend(usageStr, LineUsageMaxWidth, ' ');

        std::set<std::string> syncRefsForThisSlot;
        if(isSystrig) {
            auto itr (isSystrigIdToSyncRefsMap.find(slotId));
            if(itr != isSystrigIdToSyncRefsMap.end())
                syncRefsForThisSlot = itr->second;
        }
        else {
            auto itr (notSystrigIdToSyncRefsMap.find(slotId));
            if(itr != notSystrigIdToSyncRefsMap.end())
                syncRefsForThisSlot = itr->second;
        }

        ostringstream syncRefs;
        std::string syncRefsConstrained(getLineWrappedString(syncRefsForThisSlot, SyncRefsMaxWidth, UsageNumLeadingSpaces));

        ostringstream brdLineUsage;
        brdLineUsage << left 
                     << setfill(' ')
                     << setw(IndentWidth) << " "
                     << slotStr 
                     << usageStr 
                     << setw(ColSepWidth) << " "
                     << syncRefsConstrained;

        std::cout << brdLineUsage.str() << std::endl;
    }

    void TriggerLineAllocations::DisplayBoardLineUsage(int maxLines)
    {
        DisplayBoardLineUsageHeader();

        // Display SysTrig last
        std::map<int, int> isSysTrigUsageMap;
        std::map<int, int> notSysTrigUsageMap;

        for(auto itr(slotIdToLineUsageMap.begin()), etr(slotIdToLineUsageMap.end()); itr != etr; ++itr) {
            int slotId(itr->first);
            int usage (itr->second);
            if(systrigSlotSet.find(slotId) != systrigSlotSet.end())
                isSysTrigUsageMap[slotId] = usage;
            else
                notSysTrigUsageMap[slotId] = usage;
        }

        for(auto itr(notSysTrigUsageMap.begin()), etr(notSysTrigUsageMap.end()); itr != etr; ++itr) {
            DisplayBoardLine(itr->first, itr->second, maxLines, false);
        }

        for(auto itr(isSysTrigUsageMap.begin()), etr(isSysTrigUsageMap.end()); itr != etr; ++itr) {
            DisplayBoardLine(itr->first, itr->second, maxLines, true);
        }

        std::cout << std::endl;
    }

    void TriggerLineAllocations::DisplayCrateLineUsageHeader() const
    {
        ostringstream headerStr;
        if(hasMultipleCrates == false)
            return;

        //-----------------------------------------------------
        // example
        //
        //     Crate Line Usage     SyncRef Name(s)                                                                                   
        //     -------------------  --------------------------------------------------------------------------------------------------
        //     CRATE_0    3 of  8   SyncRowFXPinToOvi1, SyncRowFXPinToOvi2                                                            
        //     CRATE_1    2 of  8   SyncRowFXPinToOvi1, SyncRowFXPinToOvi2                                                            
        //     CRATE_2    1 of  8   SyncRowFXPinToOvi2                                                                                
        //     CRATE_3    1 of  8   SyncRowFXPinToOvi2                                                                                
        //
        //-----------------------------------------------------

        headerStr << setfill(' ')
                  << left
                  << setw(IndentWidth) << " "
                  << setw(UsageMaxWidth) << "Crate Line Usage"
                  << setw(ColSepWidth) << " "
                  << setw(SyncRefsMaxWidth) << "SyncRef Name(s)"
                  << std::endl
                  << left
                  << setfill(' ') << setw(IndentWidth) << " "
                  << setfill('-') << setw(UsageMaxWidth) << "-"
                  << setfill(' ') << setw(ColSepWidth) << " "
                  << setfill('-') << setw(SyncRefsMaxWidth) << "-"
                  << std::endl;
        std::cout << headerStr.str().c_str();
    }

    void TriggerLineAllocations::DisplayCrateLineUsage()
    {
        if(hasMultipleCrates == false)
            return;

        DisplayCrateLineUsageHeader();

        for(auto itr1(crateLineUsage.begin()), etr1(crateLineUsage.end()); itr1 != etr1; ++itr1) {

            int crate(itr1->first);
            int usage(itr1->second.size());

            std::ostringstream crateOStr;
            crateOStr << "CRATE_" << crate << " ";
            std::string crateStr(crateOStr.str());
            crateStr.resize((size_t)CrateUsageMaxWidth, ' ');

            std::ostringstream usageOStr;
            usageOStr << usage << " of " << setfill(' ') << setw(2) << maxNumCrateLines;
            if(usage > maxNumCrateLines) {
                usageOStr << "*";
                printUsageErrorMsg = true;
            }
            else
                usageOStr << " ";
            std::string usageStr(usageOStr.str());
            usageStr = Prepend(usageStr, LineUsageMaxWidth, ' ');

            ostringstream syncRefs;
            std::string syncRefsConstrained(getLineWrappedString(crateIdToSyncRefsMap.find(crate)->second, SyncRefsMaxWidth, UsageNumLeadingSpaces));

            ostringstream crateLineUsage;
            crateLineUsage << left 
                           << setfill(' ')
                           << setw(IndentWidth) << " "
                           << crateStr 
                           << usageStr 
                           << setw(ColSepWidth) << " "
                           << syncRefsConstrained;

            std::cout << crateLineUsage.str() << std::endl;
        }
        std::cout << std::endl;
    }

    void TriggerLineAllocations::DisplaySystemLineUsageHeader() const
    {
        //-----------------------------------------------------
        // example
        //
        //     System Line Usage    SyncRef Name(s)                                                                                   
        //     -------------------  --------------------------------------------------------------------------------------------------
        //               10 of 64   SyncRowGX1Pin1, SyncRowGX1Pin2, SyncRowGX1Pin3, SyncRowGX1Pin4, SyncRowGX1Pin5                    
        //
        //-----------------------------------------------------

        ostringstream headerStr;
        headerStr << setfill(' ')
                  << left
                  << setw(IndentWidth) << " "
                  << setw(UsageMaxWidth) << "System Line Usage"
                  << setw(ColSepWidth) << " "
                  << setw(SyncRefsMaxWidth) << "SyncRef Name(s)"
                  << std::endl
                  << left
                  << setfill(' ') << setw(IndentWidth) << " "
                  << setfill('-') << setw(UsageMaxWidth) << "-"
                  << setfill(' ') << setw(ColSepWidth) << " "
                  << setfill('-') << setw(SyncRefsMaxWidth) << "-"
                  << std::endl;
        std::cout << headerStr.str().c_str();
    }

    void TriggerLineAllocations::DisplaySystemLineUsage()
    {
        DisplaySystemLineUsageHeader();

        int numSystemLines(systemLineUsage);
        std::ostringstream usageOStr;
        usageOStr << systemLineUsage << " of " << setfill(' ') << setw(2) << maxNumSystemLines;
        if(systemLineUsage > maxNumSystemLines) {
            usageOStr << "*";
            printUsageErrorMsg = true;
        }
        else
            usageOStr << " ";
        std::string usageStr(usageOStr.str());
        usageStr = Prepend(usageStr, UsageMaxWidth, ' ');
        
        std::ostringstream syncRefs;
        std::string syncRefsConstrained(getLineWrappedString(systemLineSyncRefSet, SyncRefsMaxWidth, UsageNumLeadingSpaces)); 

        ostringstream sysLineUsage;
        sysLineUsage << left 
                     << setfill(' ')
                     << setw(IndentWidth) << " "
                     << usageStr 
                     << setw(ColSepWidth) << " "
                     << syncRefsConstrained;

        std::cout << sysLineUsage.str() << std::endl << std::endl;
    }

    void TriggerLineAllocations::DisplayTriggerLineAllocations(int maxLines)
    {
        std::ostringstream title;
        title << "Trigger Line Allocation Requirements for SyncTable: " << syncReferenceSupport.GetSyncTableName();
        int titleLength(title.str().length());
        title << std::endl << setfill('-') << setw(titleLength) << "-";
        std::cout << std::endl << title.str() << std::endl << std::endl;

        if(hasAllocations == false) {
            ostringstream ss;
            ss << setfill(' ')
               << left
               << setw(IndentWidth) << " "
               << "<no trigger lines have been allocated>";
            std::cout << ss.str().c_str();
            std::cout << std::endl << std::endl;
            DisplayUnAvailableMessages();
            return;
        }

        if(calledFromException) {
            // Display usage summaries first
            DisplayBoardLineUsage(maxLines);
            DisplayCrateLineUsage();
            DisplaySystemLineUsage();
            std::cout << "    * denotes line usage error" << std::endl << std::endl;
            DisplayConnections();
            DisplayUnAvailableMessages();
        }
        else {
            // Display usage summaries last
            DisplayConnections();
            DisplayUnAvailableMessages();
            DisplayBoardLineUsage(maxLines);
            DisplayCrateLineUsage();
            DisplaySystemLineUsage();
            if(printUsageErrorMsg)
                std::cout << "    * denotes line usage error" << std::endl << std::endl;
        }
    }

    const TriggerLineAllocations::SlotToSyncRefUsagesMap &TriggerLineAllocations::GetSlotToSyncRefUsagesMap() const
    {
        return slotToSyncRefUsagesMap;
    }

    int TriggerLineAllocations::GetCrateFromSlotId(int slotId)
    {
        if(hasMultipleCrates)
            return slotId/32;
        return 0;
    }

    int TriggerLineAllocations::GetNumSystemLinesUsingThisSyncRef(const std::string &syncRefName) const
    {
        auto itr (syncRefToSystemLinesMap.find(syncRefName));
        if(itr != syncRefToSystemLinesMap.end())
            return itr->second.size();
        return 0;
    }

    int TriggerLineAllocations::GetMaxNumSystemLines() const
    {
        return maxNumSystemLines;
    }

    bool TriggerLineAllocations::GetVirtualSyncLines(StringS const& syncRefNameS, PinML const& pins, IntM1D& crates, IntM1D& syncLines)
    {
        SitePusher sp; // Ctor sets ActiveSites to Loaded sites. Dtor restores
        bool rval = true;
        syncLines = -1; // initialize to no sync lines

        if (syncRefNameS.Length() < 1 )
            return false;

        std::string syncRefName((const char *)syncRefNameS);
        utl_IPinMLIter pinItr;
        utl_IRWIntM1DIter syncItr(syncLines, pinItr);
        utl_IRWIntM1DIter cratesItr(crates, pinItr);
        utl_IPinML ipins(UTL_GetInternalPinML(pins));
        ipins.DisableInvalidPins();

        bool foundAtLeastOne = false; // previous behavior of this function requires that empty pinlist returns false
        for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr)
        {
            bool foundSyncLine = false;
            Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
            if (rsrc.empty())
                continue;

            int slotId(rsrc.getSlotId());
            int site  (rsrc.getSiteId());
            int crateId((hasMultipleCrates) ? GetCrateFromSlotId(slotId) : -1);

            int syncLine(-1);
            SyncRefSitePair syncRefSitePair(syncRefName, site);
            auto itr1 (syncRefSitePairToVirtualSyncLineAllocationsMap.find(syncRefSitePair));
            if(itr1 != syncRefSitePairToVirtualSyncLineAllocationsMap.end()) {
                //
                // XSeries, return crate id and crate line
                if (crateId != -1)
                {
                    // first try the src
                    const IdToAllocatedLineMap &srcCrateIdToAllocatedLineMap(itr1->second.srcCrateIdToAllocatedLineMap);
                    auto itr2 (srcCrateIdToAllocatedLineMap.find(crateId));
                    if(itr2 != srcCrateIdToAllocatedLineMap.end())
                        *syncItr = itr2->second;
                    else
                    {
                        // now the dst
                        const IdToAllocatedLineMap &dstCrateIdToAllocatedLineMap(itr1->second.dstCrateIdToAllocatedLineMap);
                        auto itr2 (dstCrateIdToAllocatedLineMap.find(crateId));
                        if(itr2 != dstCrateIdToAllocatedLineMap.end())
                            *syncItr = itr2->second;
                    }
                }
                //
                // Dmdx, return -1 for crate and system line
                else
                    *syncItr = itr1->second.allocatedSystemLine;
                *cratesItr = crateId; 
                foundSyncLine = true; 
                foundAtLeastOne = true;
            }
            if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_9, 0)) {
                std::cout << "GetVirtualSyncLines() syncRefName=" << syncRefName
                          << ", slotId=" << slotId
                          << ", site=" << site
                          << ", crate=" << crateId
                          << ", syncLine=" << *syncItr
                          << std::endl;
            }
            if (!foundSyncLine)
                rval = false;
        }
        if (!foundAtLeastOne)
            rval = false;
        return rval;
    }

    bool TriggerLineAllocations::GetVirtualSyncLineForPatternTrigger(const StringS& syncRefName, IntM1D& crates, IntM1D& syncLines)
    {
        SitePusher sp; // Ctor sets ActiveSites to Loaded sites. Dtor restores
        bool rval(false);

        if (syncRefName.Length() < 1 )
            return false;

        for (auto syncRefSitePairToVirtualSyncLineAllocationsMapIter = syncRefSitePairToVirtualSyncLineAllocationsMap.begin();
              syncRefSitePairToVirtualSyncLineAllocationsMapIter != syncRefSitePairToVirtualSyncLineAllocationsMap.end();
              syncRefSitePairToVirtualSyncLineAllocationsMapIter++)
        {
            SyncRefSitePair syncRefSitePair(syncRefSitePairToVirtualSyncLineAllocationsMapIter->first);
            if (syncRefSitePair.first != (const char *)syncRefName)
                continue;

            auto itr2 (syncRefSitePairToSlotIdMap.find(syncRefSitePair));
            if(itr2 == syncRefSitePairToSlotIdMap.end())
                continue;

            UTL::SITE site = UTL::SITE(syncRefSitePair.second); 
            const VirtualSyncLineAllocations& virtualSyncLineAllocations(syncRefSitePairToVirtualSyncLineAllocationsMapIter->second);

            int slotId(itr2->second);
            int crateId((hasMultipleCrates) ? GetCrateFromSlotId(slotId) : -1);
            //
            // XSeries, return crate id and crate line
            int syncLine = -1;
            if (crateId != -1)
            {
                const IdToAllocatedLineMap &crateIdToAllocatedLineMap(virtualSyncLineAllocations.srcCrateIdToAllocatedLineMap);
                auto itr2 (crateIdToAllocatedLineMap.find(crateId));
                if(itr2 != crateIdToAllocatedLineMap.end())
                    syncLine = itr2->second;
            }
            //
            // Dmdx, return -1 for crate and system line
            else
                syncLine = virtualSyncLineAllocations.allocatedSystemLine;

            rval = true; // found at least one

            if (site == UTL::NO_SITES)
            {
                syncLines = syncLine;
                crates = crateId;
            }
            else
            {
                syncLines[site] = syncLine;
                crates[site] = crateId;
            }
        }
        return rval;
    }

    void TriggerLineAllocations::IncrementSlotSyncRefUsage(int slotId, const std::string &syncRefName)
    {
        bool foundUsage(false);
        auto itr1 (slotToSyncRefUsagesMap.find(slotId));
        if(itr1 != slotToSyncRefUsagesMap.end()) {
            SyncRefUsages &syncRefUsages(itr1->second);
            for(auto itr2(syncRefUsages.begin()), etr2(syncRefUsages.end()); !foundUsage && itr2 != etr2; ++itr2) {
                SyncRefUsage &syncRefUsage(*itr2);
                if(syncRefUsage.SyncRefName == syncRefName) {
                    syncRefUsage.Usage++;
                    foundUsage = true;
                }
            }
        }
        if(foundUsage == false) {
            slotToSyncRefUsagesMap[slotId].push_back(SyncRefUsage(syncRefName, 1));
        }
    }

    int TriggerLineAllocations::GetVirtualSystemLine(SyncRefSitePair mySyncRefSitePair) const
    {
        auto itr (syncRefSitePairToVirtualSyncLineAllocationsMap.find(mySyncRefSitePair));
        if(itr != syncRefSitePairToVirtualSyncLineAllocationsMap.end())
            return itr->second.allocatedSystemLine;

        if(usesEventSwitch) {
            // We always use a system line
            std::ostringstream err;
            err << "TriggerLineAllocations::GetVirtualSystemLine(syncRefName=" << mySyncRefSitePair.first
                << "site=" << mySyncRefSitePair.second
                << ") not found in lookup";
            UTL_ReportError (UTL_ERR_INTERNAL, err.str().c_str(), 0, __FILE__, __LINE__);
            return -1;
        }
        else {
            // Xseries allows no system lines
            return NO_SYSTEM_LINE;
        }
    }

    int TriggerLineAllocations::GetVirtualSlotLine(SyncRefSitePair mySyncRefSitePair, int slotId) const
    {
        auto itr1 (syncRefSitePairToVirtualSyncLineAllocationsMap.find(mySyncRefSitePair));
        if(itr1 != syncRefSitePairToVirtualSyncLineAllocationsMap.end()) {

            VirtualSyncLineAllocations virtualSyncLineAllocations(itr1->second);
            auto itr2 (virtualSyncLineAllocations.slotIdToAllocatedLineMap.find(slotId));
            if(itr2 != virtualSyncLineAllocations.slotIdToAllocatedLineMap.end())
                return itr2->second;
        }

        std::ostringstream err;
        err << "TriggerLineAllocations::GetVirtualSlotLine(syncRefName=" << mySyncRefSitePair.first
            << ", site=" << mySyncRefSitePair.second
            << ", slotId=" << slotId
            << ") not found in lookup";
        UTL_ReportError (UTL_ERR_INTERNAL, err.str().c_str(), 0, __FILE__, __LINE__);
        return -1;
    }

    int TriggerLineAllocations::GetVirtualCrateLine(SyncRefSitePair mySyncRefSitePair, int crateId, bool isGenerator) const
    {
        auto itr1 (syncRefSitePairToVirtualSyncLineAllocationsMap.find(mySyncRefSitePair));
        if(itr1 != syncRefSitePairToVirtualSyncLineAllocationsMap.end()) {

            VirtualSyncLineAllocations virtualSyncLineAllocations(itr1->second);
            if (isGenerator)
            {
                auto itr2(virtualSyncLineAllocations.srcCrateIdToAllocatedLineMap.find(crateId)); 
                if(itr2 != virtualSyncLineAllocations.srcCrateIdToAllocatedLineMap.end())
                    return itr2->second;
            }
            else
            {
                auto itr2(virtualSyncLineAllocations.dstCrateIdToAllocatedLineMap.find(crateId)); 
                if(itr2 != virtualSyncLineAllocations.dstCrateIdToAllocatedLineMap.end())
                    return itr2->second;
            }
        }

        std::ostringstream err;
        err << "TriggerLineAllocations::GetVirtualSlotLine(syncRefName=" << mySyncRefSitePair.first
            << "site=" << mySyncRefSitePair.second
            << "crateId=" << crateId
            << ") not found in lookup";
        UTL_ReportError (UTL_ERR_INTERNAL, err.str().c_str(), 0, __FILE__, __LINE__);
        return -1;
    }

    void TriggerLineAllocations::GetRFPinName(const Core::ResourceItem &actionRItem, 
                                              const std::string &syncRefName, 
                                              bool isGenerator,
                                              int &site,
                                              std::string &pinName) const
    {
        // Clear the return arguments
        pinName = "";
        site = UTL::NO_SITES;

        RfEventManager& rfEventMgr(RfEventManager::get(syncReferenceSupport.GetID()));
        const EvPinVector &rfPins(isGenerator ? rfEventMgr.getRfGenPins() : rfEventMgr.getRfDestPins());
        for(auto const rfPin : rfPins) 
            if ((rfPin->rowName() == syncRefName) && (rfPin->subTbRsrc().contains(actionRItem))) {
                utl_IPinML iPinML(UTL_GetInternalPinML(rfPin->pinML()));
                for(utl_IPinMLIter pItr(iPinML.Begin()); !pItr.atEnd(); ++pItr) {
                    pinName = pItr->GetPinName();
                    break;
                }
                utl_IPinML subiPinML(UTL_GetInternalPinML(rfPin->subPinML()));
                for(utl_IPinMLIter pItr(subiPinML.Begin()); !pItr.atEnd(); ++pItr) 
                    if (pItr->GetTesterBusResourceItem().getRsrcNum() == actionRItem.getRsrcNum()) {
                        site = pItr->GetSite();
                        break;
                    }
                break;
            }
    }

    bool TriggerLineAllocations::IsSystrig(const std::string &pinNameWithSite)
    {
        // Strip " (Site n)" from pin if it exists
        std::string pinName(pinNameWithSite);
        size_t spaceLoc = pinNameWithSite.find('(');
        if (spaceLoc != std::string::npos)
            pinName.resize(spaceLoc-1);

        if(pinName == "Pattern trigger")
            return false;            

        // Lookup for already found pins
        auto itr1(systrigPins.find(pinName));
        if(itr1 != systrigPins.end())
            return true;

        auto itr2(notSystrigPins.find(pinName));
        if(itr2 != notSystrigPins.end())
            return false;

        PinML pinML(pinName.c_str());
        utl_IPinML iPinML = UTL_GetInternalPinML(pinML);
        int numPins(iPinML.GetNumPins());
        if(numPins < 1) {
            notSystrigPins.insert(pinName);
            return false;
        }

        // Just get the first pin of the first loaded site
        SiteIter siteIter(LoadedSites.Begin()); 
        utl_PinSRec pinSRec(iPinML.GetPinRec(*siteIter, 0));
        const Core::Resource &rsrc = pinSRec.GetTesterBusResourceItem();
        const Core::Resource systrigResources("SYSTRIG");
        bool isSysTrig = systrigResources.hasIntersect(rsrc);

        if(!isSysTrig) {
            notSystrigPins.insert(pinName);
            return false;
        }
        systrigPins.insert(pinName);
        return true;
    }

    void TriggerLineAllocations::CollectAllocationData()
    {
        // Put SyncRefs in the order that they appear in the SyncTable
        // Put Generators before Actors
        // Slot numbers are in the order that they appeared in the eventfolder
        // Pins are in the order that they appeared in the eventfolder

        sortedAllocations.clear();
        int numSyncRefRows(syncReferenceSupport.GetNumSyncRefRows());
        for (int row(0); row < numSyncRefRows; ++row) {
            std::string syncRefName(syncReferenceSupport.GetSyncRefName(row));

            for(auto itr(generatorAllocations.begin()), etr(generatorAllocations.end()); itr != etr; ++itr) {
                LineAllocation lineAllocation(*itr);
                if(lineAllocation.SyncRefName == syncRefName)
                    sortedAllocations.push_back(lineAllocation);
            }

            for(auto itr(actorAllocations.begin()), etr(actorAllocations.end()); itr != etr; ++itr) {
                LineAllocation lineAllocation(*itr);
                if(lineAllocation.SyncRefName == syncRefName)
                    sortedAllocations.push_back(lineAllocation);
            }
        }

        // Collect the summary data and the connection output strings

        std::string lastSyncRefName("");
        bool syncRefPrinted(false);

        std::string lastSrcDestStr("");
        bool srcDestPrinted(false);

        for(auto itr1(sortedAllocations.begin()), etr1(sortedAllocations.end()); itr1 != etr1; ++itr1) {

            LineAllocation slotLineAllocation(*itr1);

            std::string syncRefName(slotLineAllocation.SyncRefName);
            std::string syncRefNameConstrained(getConstrainedLengthString(syncRefName, SyncRefMaxWidth));

            std::string pinName(slotLineAllocation.PinName);
            std::string pinNameConstrained(getConstrainedLengthString(pinName, PinMaxWidth));

            std::string srcDestStr (slotLineAllocation.IsGenerator ? "Source:      " : "Destination: ");

            bool usesSystemLine (slotLineAllocation.UsesSystemLine);
            int slotId          (slotLineAllocation.SlotId);
            int crateId         (slotLineAllocation.CrateId);
            int site            (slotLineAllocation.Site);

            SyncRefSitePair syncRefSitePair(syncRefName, site);
            int virtualSlotLine(GetVirtualSlotLine(syncRefSitePair, slotId));

            bool isSystrig(IsSystrig(pinName));
            if(isSystrig) {
                systrigSlotSet.insert(slotId);
                isSystrigIdToSyncRefsMap[slotId].insert(syncRefName);
            }
            else {
                notSystrigIdToSyncRefsMap[slotId].insert(syncRefName);
            }

            ostringstream brdLine;
            if(isSystrig)
                brdLine << "SYSTRIG." << virtualSlotLine;
            else
                brdLine << "SLOT_" << slotId << "." << virtualSlotLine;

            ostringstream crateLine;
            if(hasMultipleCrates && !isSystrig) {

                int virtualCrateLine(GetVirtualCrateLine(syncRefSitePair, crateId, slotLineAllocation.IsGenerator));
                crateLineUsage[crateId].insert(virtualCrateLine);
                crateIdToSyncRefsMap[crateId].insert(syncRefName);

                crateLine << "CRATE_"
                          << crateId
                          << "."
                          << virtualCrateLine;
            }

            int virtualSystemLine(usesSystemLine ? GetVirtualSystemLine(syncRefSitePair) : NO_SYSTEM_LINE);
            ostringstream sysLineStr;
            if(virtualSystemLine != NO_SYSTEM_LINE) {

                systemLineSyncRefSet.insert(syncRefName);

                sysLineStr << setfill(' ')
                           << right
                           << virtualSystemLine;
            }
                        
            syncRefPrinted = (lastSyncRefName == syncRefNameConstrained);
            lastSyncRefName = syncRefNameConstrained;

            srcDestPrinted = ((lastSrcDestStr == srcDestStr) && (syncRefPrinted == true));
            lastSrcDestStr = srcDestStr;

            ostringstream rowStr;
            rowStr << setfill(' ')
                   << left
                   << setw(IndentWidth) << " "
                   << setw(SyncRefMaxWidth) << (syncRefPrinted ? " " : syncRefNameConstrained)
                   << setw(ColSepWidth) << " "
                   << setw(SrcDestMaxWidth) << (srcDestPrinted ? " " : srcDestStr)
                   << setw(PinMaxWidth) << pinNameConstrained
                   << setw(ColSepWidth) << " "
                   << setw(BrdMaxWidth) << brdLine.str()
                   << setw(ColSepWidth) << " ";

            if(hasMultipleCrates) {
                rowStr << setw(CrateMaxWidth) << crateLine.str()
                       << setw(ColSepWidth) << " ";
            }

            rowStr << right
                   << setw(SysMaxWidth) << sysLineStr.str()
                   << std::endl;

            connectionRowStrings.push_back(rowStr.str());


            if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_9, 0)) {
                std::cout << rowStr.str();
            }
        }
    }

    void parseExceptionInfo(const Core::EventAllocationError &exc, std::string &excType, std::string &eventName, int &slotId, int& maxLines)
    {
        int pos(exc.getErrorData().getType().find_last_of(':'));
        if (pos == std::string::npos) pos = 0; // Use whole type value.
        excType = exc.getErrorData().getType().substr(pos);

        const std::string &detail(exc.getErrorData().getDetail());
        slotId = -1;
        pos = detail.find("Slot=");
        if ((pos >= 0) && ((pos + 5) < detail.size())) {
            slotId = 0;
            for(int i(pos+5); i<detail.size(); ++i) {
                char c(detail[i]);
                if (!isdigit(c)) break;
                slotId *= 10;
                slotId += c-'0';
            }
        }

        eventName = "";
        pos = detail.find("Event[");
        if ((pos >= 0) && ((pos + 8) < detail.size())) {
            pos = detail.find("]:", pos+6);
            if ((pos+2) < detail.size())
                for(int i(pos+2); i<detail.size(); ++i) {
                    char c(detail[i]);
                    if (c == ',' || isspace(c) || !isprint(c)) break;
                    eventName += c;
                }
        }

        maxLines = -1;
	pos = detail.find("MaxLines=");
        if ((pos >= 0) && ((pos + 9) < detail.size())) {
            maxLines = 0;
            for(int i(pos+9); i<detail.size(); ++i) {
                char c(detail[i]);
                if (!isdigit(c)) break;
                maxLines *= 10;
                maxLines += c-'0';
            }
        }
    }

    void TriggerLineAllocations::HandleActionException(const Core::ActionAllocationError &actionException, int lineNum)
    {
        std::string exceptionType;
        std::string eventName;
        int slotId;
	int maxLines;
	
        parseExceptionInfo(actionException, exceptionType, eventName, slotId, maxLines);
        int maxNumBoardLines(GetMaxNumBoardLines(slotId));	

	int instanceId = -1;
	Core::TesterBus::InstanceTable& it = Core::TesterBus::InstanceTable::Reference();
	bool instancing = it.isActive();
	if (instancing) {
	    instanceId = it.getInstanceId();
	    if (maxLines > 0)
		maxNumBoardLines = maxLines;
	}

        std::string syncTableName(syncReferenceSupport.GetSyncTableName());
        std::string syncRefName(GetSyncRefNameFromEvent(eventName));

        if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_6, 0)) {
            std::cout << std::endl
                      << "catch ActionException" << std::endl
                      << "- actionException.what() \"" << actionException.what() << "\"" << std::endl
                      << "- exceptionType " << exceptionType << std::endl
                      << "- eventName " << eventName << std::endl
                      << "- syncRefName " << syncRefName << std::endl
                      << "- slotId " << slotId << std::endl
                      << "- numBoardLinesMax " << maxNumBoardLines << std::endl
                      << std::endl;
        }

        //------------------------------------------------------------------
        // Example error message
        //
        // Warning: Insufficient board sync lines on board SLOT_7 for SyncTable "SyncTableBad1"
        //
        // The following SyncRows require a total of 10 board lines but only 8 per slot are available.
        //
        //   SyncRowGX1Pin1 (2 board lines)
        //   SyncRowGX1Pin2 (2 board lines)
        //   SyncRowGX1Pin3 (2 board lines)
        //   SyncRowGX1Pin4 (2 board lines)
        //   SyncRowGX1Pin5 (2 board lines)
        //
        // See the Dataviewer Trigger Line Allocation Report for more details.
        //
        //------------------------------------------------------------------

        const TriggerLineAllocations::SlotToSyncRefUsagesMap &slotToSyncRefUsagesMap(GetSlotToSyncRefUsagesMap());

        // Compute total used and get the summaries
        int totalUsed(0);
        ostringstream summaryStr;
        auto itr1(slotToSyncRefUsagesMap.find(slotId));
        if(itr1 != slotToSyncRefUsagesMap.end()) {
            const TriggerLineAllocations::SyncRefUsages &syncRefUsages(itr1->second);
            for(auto itr2(syncRefUsages.begin()), etr2(syncRefUsages.end()); itr2 != etr2; ++itr2) {
                TriggerLineAllocations::SyncRefUsage syncRefUsage(*itr2);
                totalUsed += syncRefUsage.Usage;
                summaryStr << "  " << syncRefUsage.SyncRefName << " (" << syncRefUsage.Usage << " board lines)" << std::endl;
            }
        }

        ostringstream errMsg;
	if (instanceId >= 0)
	    errMsg << "Insufficient board sync lines for Instance " << instanceId << " on board SLOT_" << slotId << " for SyncTable \"" << syncTableName << "\"" << std::endl;
	else
	    errMsg << "Insufficient board sync lines on board SLOT_" << slotId << " for SyncTable \"" << syncTableName << "\"" << std::endl;
        errMsg << std::endl
               << "The following SyncRows require a total of " << totalUsed 
               << " board lines but only " << maxNumBoardLines
               << " are available."
               << std::endl << std::endl
               << summaryStr.str()
               << std::endl
               << "See the Dataviewer Trigger Line Allocation Report for more details."
               << std::endl;
	
        DisplayTriggerLineAllocations(maxLines);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), NULL, __FILE__, lineNum);
    }

    void TriggerLineAllocations::HandleEventException(const Core::EventAllocationError &eventException, int lineNum)
    {
        std::string exceptionType;
        std::string eventName;
        int slotId;
	int maxLines;
	
        parseExceptionInfo(eventException, exceptionType, eventName, slotId, maxLines);
        std::string syncTableName(syncReferenceSupport.GetSyncTableName());

        //------------------------------------------------------------------
        // Example error message
        //
        // Warning: Insufficient system sync lines for SyncTable "MySyncTable"
        //
        // The following SyncRows requires a total of 66 system lines but only 64 are available.
        //
        //   SyncRow01 (2 system lines)
        //   SyncRow02 (2 system lines)
        //   SyncRow03 (2 system lines)
        //   ...
        //   SyncRow35 (2 system lines)
        //   SyncRow36 (2 system lines)
        //   SyncRow37 (2 system lines)
        //
        // See the Dataviewer Trigger Line Allocation Report for more details.
        //
        //------------------------------------------------------------------

        int totalNumSystemLines(0);
        std::vector<std::string> syncRowSystemLineUsages;
        int numSyncRefRows(syncReferenceSupport.GetNumSyncRefRows());
        for (int row(0); row < numSyncRefRows; ++row) {
            std::string syncRefName(syncReferenceSupport.GetSyncRefName(row));
            int numSystemLines(GetNumSystemLinesUsingThisSyncRef(syncRefName));
            ostringstream str;
            str << syncRefName
                << " (" << numSystemLines << " system lines)";
            syncRowSystemLineUsages.push_back(str.str());
            totalNumSystemLines += numSystemLines;
        }

        if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_6, 0)) {
            std::cout << std::endl
                      << "catch eventException" << std::endl
                      << "- eventException.what() \"" << eventException.what() << "\"" << std::endl
                      << "- exceptionType " << exceptionType << std::endl
                      << "- eventName " << eventName << std::endl
                      << "- totalNumSystemLines " << totalNumSystemLines << std::endl
                      << std::endl;
        }

        ostringstream errMsg;
        errMsg << "Insufficient system sync lines for SyncTable \"" << syncTableName << "\"" << std::endl
               << std::endl
               << "The following SyncRows require a total of " << totalNumSystemLines
               << " system lines but only " << GetMaxNumSystemLines() << " are available."
               << std::endl << std::endl;

        for(auto itr(syncRowSystemLineUsages.begin()), etr(syncRowSystemLineUsages.end()); itr != etr; ++itr) {
            errMsg << "  " << *itr << std::endl;
        }

        errMsg << std::endl
               << "See the Dataviewer Trigger Line Allocation Report for more details."
               << std::endl;

        DisplayTriggerLineAllocations(maxLines);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), NULL, __FILE__, lineNum);
    }

    struct PatternAllocation
    {
        PatternAllocation(const std::string &patternName, const std::string &syncRefName, int slotId) :
            PatternName(patternName), SyncRefName(syncRefName), SlotId(slotId), InUse(1)
        {}

        std::string PatternName;
        std::string SyncRefName;
        int SlotId;
        int InUse;
    };

    std::ostream& operator<< (std::ostream& out, const PatternAllocation &patternAllocation)
    {
        out << "  PatternName " << patternAllocation.PatternName
            << ", SyncRefName " << patternAllocation.SyncRefName
            << ", SlotId " << patternAllocation.SlotId
            << ", InUse " << patternAllocation.InUse;
        return out;
    }

    typedef std::vector<PatternAllocation> PatternAllocationVector;

    class PatternAllocations
    {
    public:
        PatternAllocations() {}
        ~PatternAllocations() {}

        // Sums the uses per slotId
        void Add(std::string &PatternName, std::string &SyncRefName, int SlotId)
        {
            bool found (false);
            for(auto itr(patternAllocationVector.begin()), etr(patternAllocationVector.end()); itr != etr; ++itr) 
            {
                if((itr->PatternName == PatternName) && 
                   (itr->SyncRefName == SyncRefName) && 
                   (itr->SlotId      == SlotId)) 
                    {
                        itr->InUse++;
                        found = true;
                        break;
                    }
            }
            if(!found)
                patternAllocationVector.push_back(PatternAllocation(PatternName, SyncRefName, SlotId));
        }

        void DebugDisplay()
        {
            std::cout << std::endl;
            std::cout << "PatternAllocations DebugDisplay" << std::endl;
            std::cout << std::endl;
            
            for(auto itr(patternAllocationVector.begin()), etr(patternAllocationVector.end()); itr != etr; ++itr) {
                std::cout << *itr << std::endl;
            }
            std::cout << std::endl;
        }

        PatternAllocationVector patternAllocationVector;
    };
        
}; // namespace

//-------------------------------------------------------------------
// Example output 
//
// Pattern Trigger Source(s)
// -------------------------
//
//     Pattern                                   SyncRef                                   Hardware Resource      
//     ----------------------------------------  ----------------------------------------  -----------------------
//     PatternGX1_1_HWMS                         SyncRowGX1Pat1                             2 on SLOT_7           
//                                               SyncRowGX1Pat2                             2 on SLOT_7           
//                                               SyncRowGX1Pat3                             2 on SLOT_7           
//                                               SyncRowGX1Pat4                             2 on SLOT_7           
//                                                
//-------------------------------------------------------------------

bool GlobalPatternSyncResolver::PatternTriggerReport(const StringS& onStartSubFlowName)
{
    if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_9, 0)) {
        DumpPatternTriggerAllocations(std::cout, syncIdToPatternTriggerMap);
    }

    const unsigned int PatternNameMaxWidth = 40;
    const unsigned int SyncRefMaxWidth = 40;
    const unsigned int HwRsrcMaxWidth = 23;

    if(onStartSubFlowName.Length() != 0) {
        std::cout << "Pattern Trigger Source(s) for SubFlow: " << onStartSubFlowName << std::endl;
        std::cout << "---------------------------------------";
        std::cout << setfill('-') << setw(onStartSubFlowName.Length()) << "-" << std::endl;
    }
    else {
        std::cout << "Pattern Trigger Source(s)" << std::endl;
        std::cout << "-------------------------" << std::endl;
    }
    std::cout << std::endl;

    if(syncIdToPatternTriggerMap.empty()) {
        ostringstream rowStr;
        rowStr << setfill(' ')
               << left
               << setw(IndentWidth) << " "
               << "<no pattern triggers have been allocated>"
               << std::endl;
        std::cout << rowStr.str().c_str();
        std::cout << std::endl;
        return true;
    }

    ostringstream headerStr;
    headerStr << setfill(' ')
              << left
              << setw(IndentWidth) << " "
              << setw(PatternNameMaxWidth) << "Pattern"
              << setw(ColSepWidth) << " "
              << setw(SyncRefMaxWidth) << "SyncRef"
              << setw(ColSepWidth) << " "
              << setw(HwRsrcMaxWidth) << "Hardware Resource"
              << std::endl
              << left
              << setfill(' ') << setw(IndentWidth) << " "
              << setfill('-') << setw(PatternNameMaxWidth) << "-"
              << setfill(' ') << setw(ColSepWidth) << " "
              << setfill('-') << setw(SyncRefMaxWidth) << "-"
              << setfill(' ') << setw(ColSepWidth) << " "
              << setfill('-') << setw(HwRsrcMaxWidth) << "-"
              << std::endl;
    std::cout << headerStr.str().c_str();

    PatternAllocations patternAllocations;

    for(const auto & syncIdPatternTriggerPair  : syncIdToPatternTriggerMap)
    {
        const SyncId &sync = syncIdPatternTriggerPair.first;
        const PatternTrigger &trigger = syncIdPatternTriggerPair.second;

        std::string patternName((const char*)UTLPatternSupport(sync.m_patternId).GetName());
        std::string syncRefName((const char *)UTLPatternSupport::GetSyncRefName(sync.m_syncRefId));
        int slotId(trigger.GetSlotId());

        patternAllocations.Add(patternName, syncRefName, slotId); // Sums the uses per slotId
    }

    if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_9, 0)) {
        patternAllocations.DebugDisplay();
    }

    std::string lastPatternName(""), lastSyncRefName("");
    bool patternNamePrinted(false), syncRefNamePrinted(false);

    for(auto itr(patternAllocations.patternAllocationVector.begin()), etr(patternAllocations.patternAllocationVector.end()); itr != etr; ++itr) {

        PatternAllocation patternAllocation(*itr);

        std::string patternNameConstrained(getConstrainedLengthString(patternAllocation.PatternName, PatternNameMaxWidth));
        std::string syncRefNameConstrained(getConstrainedLengthString(patternAllocation.SyncRefName, SyncRefMaxWidth));
        int slotId(patternAllocation.SlotId);
        int inUse(patternAllocation.InUse);

        patternNamePrinted = (lastPatternName == patternNameConstrained);
        syncRefNamePrinted = (lastSyncRefName == syncRefNameConstrained);
        syncRefNamePrinted = (patternNamePrinted ? syncRefNamePrinted : false);

        lastPatternName = patternNameConstrained;
        lastSyncRefName = syncRefNameConstrained;

        ostringstream inUseStr;
        inUseStr << setfill(' ')
                 << right
                 << setw(2) << inUse
                 << left
                 << " on "
                 << setw(2) << "SLOT_" << slotId;

        ostringstream rowStr;
        rowStr << setfill(' ')
               << left
               << setw(IndentWidth) << " "
               << setw(PatternNameMaxWidth) << (patternNamePrinted ?  " " : patternNameConstrained)
               << setw(ColSepWidth) << " "
               << setw(SyncRefMaxWidth) << (syncRefNamePrinted ? " " : syncRefNameConstrained)
               << setw(ColSepWidth) << " "
               << setw(HwRsrcMaxWidth) << inUseStr.str()
               << std::endl;
       
        std::cout << rowStr.str().c_str();
    }
    std::cout << std::endl;
    return true;
}


//
// Mark the resolve dirty, happens if an existing thread has changes to
// its requirements.
bool GlobalPatternSyncResolver::ChangeNotifySyncRefs(int loaderId)
{
    triggerRefResolveDirty = true;
    return true;
}

//
// Return true if the given syncRef is known and has a trigger assigned (site = NO_SITES for non-site specific)
bool GlobalPatternSyncResolver::HasSyncRefPatternTriggerAssignment (SyncId syncId)
{
    // If this is a TMU trigger, there could be one assignment per crate. Return all of them
    for (std::map <SyncId, PatternTrigger>::const_iterator syncIdToPatternTriggerIter = syncIdToPatternTriggerMap.begin(); syncIdToPatternTriggerIter != syncIdToPatternTriggerMap.end(); syncIdToPatternTriggerIter++)
    {
        const SyncId& other = syncIdToPatternTriggerIter->first;
        if (syncId.m_patternId == other.m_patternId && 
            syncId.m_syncRefId == other.m_syncRefId && 
            syncId.m_site == other.m_site)
            return true;
    }
    return false;
}

//
// Get the pattern trigger assignment for the given syncRef and site (site = NO_SITES for non-site specific)
GlobalPatternSyncResolver::TriggerSet GlobalPatternSyncResolver::GetSyncRefPatternTriggerAssignment (SyncId syncId)
{
    // If this is a TMU trigger, there could be one assignment per crate. Return all of them
    GlobalPatternSyncResolver::TriggerSet rval;
    for (std::map <SyncId, PatternTrigger>::const_iterator syncIdToPatternTriggerIter = syncIdToPatternTriggerMap.begin(); syncIdToPatternTriggerIter != syncIdToPatternTriggerMap.end(); syncIdToPatternTriggerIter++)
    {
        const SyncId& other = syncIdToPatternTriggerIter->first;
        if (syncId.m_patternId == other.m_patternId && 
            syncId.m_syncRefId == other.m_syncRefId && 
            syncId.m_site == other.m_site)
            rval.insert(syncIdToPatternTriggerIter->second);
    }
    return rval;
}

SysSyncReference::SysSyncReference(unsigned int syncRefId) :
syncAccess(syncRefId), eventFolder(0), rfEventFolder(0), patternEventFolder(0), currentLoaderId(-1)
{
}

SysSyncReference::~SysSyncReference()
{
    clear();
}

void SysSyncReference::clear()
{
    RfEventManager::get(syncAccess.GetID()).deleteAll(); // Start from scratch.
    rfEventFolder = NULL; // RfEventManager owns the folder.
    delete eventFolder;
    eventFolder = NULL;
    patternEventFolder = NULL;
    rsrcToSiteMap.clear();
}

//
// Process the sync ref definition and generate an attributes map
AttributeMap SysSyncReference::MakeAttributesFromSyncRow (UTLSyncReferenceSupport &syncAccess, int row, int eventNum)
{
    static Cosmos::PooledString key(USER);
    std::stringstream str;
    str << "User";
    if(eventNum == -1) // pin triggers get userX
        str << "X";
    else
        str << eventNum; // pattern triggers get User1-8 where the number is the pattern trigger allocation
    Cosmos::PooledString defaultValue(str.str().c_str());
    Core::EventMessage::Intent::AttributeMap rval;
    UTL::StringS groupName = syncAccess.GetGroupName(row);
    bool globalFlag = syncAccess.GetGlobalFlag(row);
    rval[key].insert(defaultValue);
    if (groupName.Length() > 0 && groupName[0] != ' ')
    {
        std::string group = "Group:";
        group += (const char *)groupName;
        rval[key].insert (Cosmos::PooledString(group.c_str()));
    }
    if (globalFlag)
    {
        rval[key].insert(Cosmos::PooledString("GlobalFlag"));
    }
    return rval;
}

//
// Non-system specific validation of the sync table
bool SysSyncReference::ValidateSyncTable(int syncRefId)
{
    bool isPass(true);
    UTLSyncReferenceSupport localSyncAccess(syncRefId);


    // validate all rows in the sync table
    for (int row(0), nRows(localSyncAccess.GetNumSyncRefRows()); row < nRows; ++row)
    {
        // if sync is pattern-based or pin-based, validate the source and destination pins
        if (localSyncAccess.GetSyncType(row) == UTLSyncReferenceSupport::PinSyncType)
        {
            PinML const &genPins(localSyncAccess.GetSourcePins(row));
            if (!genPins.Valid())
            {
                UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                                "Invalid or missing Source Pin", UTL_VOID, NO_SITES,
                                "SyncTable", localSyncAccess.GetSyncTableName(),
                                "SyncRef", localSyncAccess.GetSyncRefName(row),
                                __FILE__, __LINE__);
                isPass = false;
            }
            else if (genPins.GetNumPins() > 1)
            {
                UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                                "Too many Source Pins", genPins, NO_SITES,
                                "SyncTable", localSyncAccess.GetSyncTableName(),
                                "SyncRef", localSyncAccess.GetSyncRefName(row),
                                __FILE__, __LINE__);
                isPass = false;
            }
        }
    }

    //
    // Validate that groups are not shared across RF / Pattern / Pin based triggers

    return isPass;
}

//
// Non-system specific validation of the sync allocation
bool SysSyncReference::ValidateSyncAllocation(const StringS& syncName, const UTL::PinML& pins, bool isGen)
{
    bool isPass(true);

    SysSyncReference *const curSyncRef(SysSyncReferenceMgr::Instance()->GetSyncReference(-1));
    if(curSyncRef == NULL)
        return true; // Allow negative tests to proceed

    int syncRefId(curSyncRef->getSyncRefId());
    UTLSyncReferenceSupport localSyncAccess(syncRefId);

    // Verify that all RF pins have been resolved.
    RfEventManager &rfEventMgr(RfEventManager::get(syncRefId));

    if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_4, 0) || _debugFlags&0x10) {
        static unsigned lastUid(0);
        if (lastUid != rfEventMgr.getUpdateUid()) {
            rfEventMgr.display();
            lastUid = rfEventMgr.getUpdateUid();
        }
    }
    std::string rowName(syncName);
    if (rfEventMgr.hasUnresolvedRow(rowName)) {
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("SyncTable", localSyncAccess.GetSyncTableName()));
        errors.push_back(UTL_ErrorValueInfo("SyncRef", syncName));
        UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "A sync line was not allocated "
                        "because the sync reference includes RF pins and UTL_RF::Prepare() has not been called.",
                        UTL_VOID, NO_SITES,
                        errors, __FILE__, __LINE__);

        isPass = false;
    }
    return isPass;
}

// validate SyncTable table and allocate sync lines
bool SysSyncReference::execPrep(int contextId)
{
    if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_3, 0)) {
        std::cout << "\nSysSyncReference::execPrep(): contextId " << contextId << " SyncTable \"" << syncAccess.GetSyncTableName() << "\"" << std::endl;
    }
    allocateSyncLines(contextId);
    return true;
}

std::string SysSyncReference::buildEventMessageName(int row, UTL::SITE site)
{
    ostringstream evtMsgName;
        evtMsgName << (syncAccess.GetSyncRefName(row)); // start with the row name
    if (syncAccess.GetSyncType(row) == UTLSyncReferenceSupport::PatSyncType)
    {
        if (site != UTL::NO_SITES)
            evtMsgName << MSG_SEP << site; // for pattern based, per-site message, add the site number
    }
    else if (syncAccess.GetSyncType(row) == UTLSyncReferenceSupport::PinSyncType)
    {
        utl_IPinML srcIPinML(UTL_GetInternalPinML(syncAccess.GetSourcePins(row)));
        utl_PinSRec srcPinSRec(srcIPinML.GetPinRec(site, 0));
        if(RfEventManager::isRFPin(srcPinSRec)) {
            // get the name of the resource for the substitute source pin/site
            RfEventManager& rfEventMgr(RfEventManager::get(syncAccess.GetID()));
            const PinML &substPinML(rfEventMgr.getSubstitutePinML(true, syncAccess.GetSyncRefName(row), syncAccess.GetSourcePins(row)));
            utl_IPinML substIPinML(UTL_GetInternalPinML(substPinML));
            srcPinSRec = substIPinML.GetPinRec(site, 0);
        }
        // get the name of the resource for the source pin/site
        evtMsgName << MSG_SEP << (const char *)(srcPinSRec.GetResourceName());
    }
    return evtMsgName.str();
}

bool SysSyncReference::addSourceIntent(Core::EventMessage *eventMsg , int row, UTL::SITE site)
{
    Core::Resource rsrc;
    bool rval = false;

    PinML srcPins = syncAccess.GetSourcePins(row);
    if (syncAccess.GetSyncType(row) == UTLSyncReferenceSupport::PinSyncType)
    {
        rsrc = GetResourceFromPinML(srcPins, site, syncAccess.GetSyncRefName(row), true);
    }
    if (rsrc.any())
    {
        // check the message for existing intents
        Core::EventMessage::IntentList const &srcIntents(eventMsg->getGenerationIntent());
        if (srcIntents.size() != 0) { // there can only be one gen intent
            // We're ok if the existing intent matches the new one.
            Core::EventMessage::Intent const *srcIntent = srcIntents.front();
            if (srcIntent && srcIntent->getResource().isExclusive(rsrc))
            {   // not good, the new resource is different than the existing resource
                ostringstream errMsg;
                errMsg << "Error in SyncTable: " << syncAccess.GetSyncTableName() << " SyncRef:" << syncAccess.GetSyncRefName(row) << ", more than one source is specified.";
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), 0, __FILE__, __LINE__);
                return rval;
            }
            else {
                // Found this rsrc associated with more than one site so it must be a shared pin.
                rsrcToSiteMap[rsrc]=UTL::NO_SITES;
            }
            rval = true;
        }
        else
        {
            rsrcToSiteMap[rsrc]=site; // save site associated with this rsrc for class TriggerLineAllocations
            eventMsg->addIntent(new Core::EventMessage::Intent(Cosmos::PooledString(USER), rsrc, MakeAttributesFromSyncRow(syncAccess, row)), false);
            rval = true;
        }
    }
    return rval;
}

bool SysSyncReference::addPatternTriggerSourceIntent(Core::EventMessage *eventMsg, int row, GlobalPatternSyncResolver::SyncId syncId)
{
    Core::Resource rsrc;
    bool rval = false;

    GlobalPatternSyncResolver *patternResolver = GlobalPatternSyncResolver::Instance();
    GlobalPatternSyncResolver::TriggerSet triggerSet = patternResolver->GetSyncRefPatternTriggerAssignment(syncId);
    GlobalPatternSyncResolver::PatternTrigger trigger;
    if (!triggerSet.empty())
        trigger = *(triggerSet.begin());
    rsrc = trigger;
    if (rsrc.any()) { // check the message for existing intents
        Core::EventMessage::IntentList const &srcIntents(eventMsg->getGenerationIntent());
        if (srcIntents.size() != 0) { // there can only be one gen intent
            // We're ok if the existing intent matches the new one.
            Core::EventMessage::Intent const *srcIntent = srcIntents.front();
            if (srcIntent && srcIntent->getResource().isExclusive(rsrc))
            {   // not good, the new resource is different than the existing resource
                ostringstream errMsg;
                errMsg << "Error in SyncTable: " << syncAccess.GetSyncTableName() << " SyncRef:" << UTLPatternSupport::GetSyncRefName(syncId.m_syncRefId) << ", more than one source is specified.";
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), 0, __FILE__, __LINE__);
                return rval;
            }
            else {
                // Found this rsrc associated with more than one site so it must be a shared pin.
                rsrcToSiteMap[rsrc]=UTL::NO_SITES;
            }
        }
        else
        {
            rsrcToSiteMap[rsrc]=syncId.m_site;  // save site associated with this rsrc for TriggerLineAllocations
            eventMsg->addIntent(new Core::EventMessage::Intent(Cosmos::PooledString(USER), rsrc, MakeAttributesFromSyncRow(syncAccess, row, trigger.GetUserEvent())), false);
            rval = true;
        }
    }
    return rval;
}

bool SysSyncReference::addDestinationIntent(Core::EventMessage *eventMsg , int row, UTL::SITE site)
{
    bool rval = true;
    PinML destPins = syncAccess.GetDestinationPins(row);
    if (destPins.Valid()) {
        Core::Resource rsrc (GetResourceFromPinML(destPins, site,  syncAccess.GetSyncRefName(row), false));
        if (rsrc.any())
        {
            // check the message for existing intents
            Core::EventMessage::IntentList const &destIntents(eventMsg->getActionIntent());
            // If this message already contains a destination intent, merge this one into it.
            if (destIntents.size() != 0) 
            {
                const Core::EventMessage::Intent *destIntent = destIntents.front();
                rsrc |= destIntent->getResource();
                const Core::EventMessage::Intent  *newIntent = new Core::EventMessage::Intent(Cosmos::PooledString(USER), rsrc, MakeAttributesFromSyncRow(syncAccess, row));
                eventMsg->replaceIntent(destIntent, newIntent); // dest
            }
            else // add a destination intent
                eventMsg->addIntent(new Core::EventMessage::Intent(Cosmos::PooledString(USER), rsrc, MakeAttributesFromSyncRow(syncAccess, row)), true); // dest
            rval = true;
        }
    }
    return rval;
}

void SysSyncReference::allocateSyncLines(int contextId)
{
    Region_Timer rt( __PRETTY_FUNCTION__, __FILE__, __LINE__, 0 );
    LTXC::Core::SiteHelper siteHelper;
    siteHelper.changeSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());
    bool isPass(true);

    // clear out previous pattern and pin-based sync line allocation data from SyncManager
    release();

    if (contextId == 0) {
        clear(); // wipe out existing event folders.

        // Walk the SyncTable and allocate event lines for each site of each pin-based SyncRef.
        // If the trigger source pin is shared across sites (same tester channel for multiple sites),
        // then only one trigger line is allocated for that table entry and is assigned to each site.
        // A syncRoute record is still added to the SyncManager for each site,
        // even though multiple sites share a sync line.
        RfEventManager& rfEventMgr(RfEventManager::get(syncAccess.GetID()));
        //
        // loop over SyncRef rows
        for (int row(0), nRows(syncAccess.GetNumSyncRefRows()); row < nRows; ++row) {
            PinML genPins  = syncAccess.GetSourcePins(row); // Pins to generate the trigger.
            PinML destPins = syncAccess.GetDestinationPins(row);
            std::string syncRowName(syncAccess.GetSyncRefName(row));

            // Check if RF pins and store for later substitution
            if (genPins != UTL::UTL_VOID)
                rfEventMgr.storeRfPin(true, syncRowName, genPins);
            if (destPins != UTL::UTL_VOID)
                rfEventMgr.storeRfPin(false, syncRowName, destPins);

            if (syncAccess.GetSyncType(row) != UTLSyncReferenceSupport::PinSyncType)
                continue;

            // Create a message in the event folder. It's possible this returns a pre-existing message (most likely cause of a shared pin)
            Core::EventMessage *evtMsg = NULL;
            if (syncAccess.GetSyncType(row) == UTLSyncReferenceSupport::PinSyncType) {
                //
                // Rows with RF pins will be allocated in allocateSyncLinesRF
                if (hasRFPins(genPins) || hasRFPins(destPins))
                    continue;

                // Iterate over loaded sites
                for (SiteIter str(LoadedSites.Begin()); !str.End(); ++str) {
                    std::string evtMsgName(buildEventMessageName(row, *str));
                    if (eventFolder == NULL)
                        eventFolder = new Core::EventFolder((char const *)syncAccess.GetSyncTableName());
                    Core::EventMessage *evtMsg = &(eventFolder->createMessage(Cosmos::PooledString(evtMsgName.c_str())));
                    addDestinationIntent(evtMsg, row, *str);
                    if (!addSourceIntent(evtMsg, row, *str)) { // source failed to add intent, remove this message
                        eventFolder->deleteMessage (evtMsg);
                    }
                }
            }
        }
        if (!isPass)
            return;
        
        if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_3, 0)) {
            std::cout << "main event folder before allocation" << std::endl;
            if (eventFolder)
                eventFolder->displayConfig(std::cout);
        }
    }
    // All defined, have the folder allocate/validate the setup.
    if (eventFolder && !eventFolder->getMessages().empty())
        eventFolder->allocateEvents();

    if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_3, 0)) {
        std::cout << "after allocation" << std::endl;
        if (eventFolder)
            eventFolder->displayConfig(std::cout);
        if (contextId != 0 && rfEventFolder)
            rfEventFolder->displayConfig(std::cout);
    }
}

bool SysSyncReference::ConnectSyncLinesRF()
{
    Region_Timer rt( __PRETTY_FUNCTION__, __FILE__, __LINE__, 0 );

    RfEventManager& rfEventMgr(RfEventManager::get(syncAccess.GetID()));
    // Internal call from resolveRFTriggerPins with all loaded sites enabled.

    std::stringstream rfEventFolderName;
    rfEventFolderName << syncAccess.GetSyncTableName() << RF_SEP << rfEventMgr.getBuildContext().getBuildId();
    rfEventFolder = new Core::EventFolder(rfEventFolderName.str());

    int rfSyncRows = 0;
    // Walk the SyncTable and allocate event lines for each site of each RF pin-based SyncRef.
    for (int row(0), nRows(syncAccess.GetNumSyncRefRows()); row < nRows; ++row) {
        std::string syncRowName(syncAccess.GetSyncRefName(row));
        PinML srcPins = syncAccess.GetSourcePins(row);
        PinML destPins = syncAccess.GetDestinationPins(row);
        //
        // See if this row is in our list to be resolved
        if (!rfEventMgr.getBuildContext().getRows().count(syncRowName))
            continue;

        if (syncAccess.GetSyncType(row) == UTLSyncReferenceSupport::PinSyncType) {
            if (!hasRFPins(srcPins) && !hasRFPins(destPins))
                continue;

            bool resolved = true; // Iterate over loaded sites
            for (SiteIter str(LoadedSites.Begin()); !str.End(); ++str) {
                std::string evtMsgName(buildEventMessageName(row, *str));
                Core::EventMessage *evtMsgRf = &(rfEventFolder->createMessage(Cosmos::PooledString(evtMsgName.c_str())));
                addDestinationIntent(evtMsgRf, row, *str);
                if (!addSourceIntent(evtMsgRf, row, *str)) {
                    // the source failed to add intent, most likely because RF substitutions
                    // have not yet been defined for the RF pins in this row. Remove the incomplete message.
                    rfEventFolder->deleteMessage(evtMsgRf);
                    if (ActiveSites.IsSiteEnabled(*str))
                        resolved = false;
                }
                else 
                    ++rfSyncRows;
            }
            if (resolved)
                rfEventMgr.removeUnresolvedRow(syncRowName);
        }
    }
    if (rfSyncRows == 0) {
        delete rfEventFolder; // Delete the RF EventFolder we created it does not have any valid content.
        rfEventFolder = 0;
        return false; 
    }

    if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_4, 0) || _debugFlags&0x10) {
        std::cout << "RF before allocation:" << rfEventMgr.getBuildContext()<< std::endl;
        if (rfEventFolder)
            rfEventFolder->displayConfig(std::cout);
    }

    if (rfEventFolder) // All defined, have the folder allocate/validate the setup.
        rfEventFolder->allocateEvents();

    if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_4, 0) || _debugFlags&0x10) {
        std::cout << "RF after allocation:" << rfEventMgr.getBuildContext()<< std::endl;
        if (rfEventFolder)
            rfEventFolder->displayConfig(std::cout);
    }
    return true;
}

bool SysSyncReference::execute(int contextId)
{
    Region_Timer rt( __PRETTY_FUNCTION__, __FILE__, __LINE__, 0 );
    if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_5, 0)) {
        std::cout << "\nSysSyncReference::execute(): contextId " << contextId << "  SyncTable \"" << syncAccess.GetSyncTableName() << "\"" << std::endl;
    } 

    try
    {
        // this effectively clears any resource filtering so that none is applied to the resources in the EventFolder
        Core::Resource allRsrcs("AllSystemResources");

        // clear out any previous instrument connections to the backplane sync bus lines
        if (eventFolder && !eventFolder->getMessages().empty() && contextId == 0)
        {
            release();
            Core::HWContext& hwc(eventFolder->getThreadInfo().getHWContext());
            Core::HWContext::ResourcePusher pusher(hwc, allRsrcs);
            eventFolder->registerFolder(hwc);
        }

    }
    catch (Core::ActionAllocationError &e)
    {
        TriggerLineAllocations triggerLineAllocations(*this, syncAccess, currentLoaderId, eventFolder, rfEventFolder, patternEventFolder, true); // true = print summaries first
        if(triggerLineAllocations.ObjectIsSupported() == false) {
            ostringstream errMsg;
            errMsg << "Error in SysSyncReference::execute():SyncTable: "<< syncAccess.GetSyncTableName()<<" "<<e.what();
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        }
        else {
            triggerLineAllocations.HandleActionException(e, __LINE__);
        }
    }
    catch (Core::EventAllocationError &e)
    {
        TriggerLineAllocations triggerLineAllocations(*this, syncAccess, currentLoaderId, eventFolder, rfEventFolder, patternEventFolder, true); // true = print summaries first
        if(triggerLineAllocations.ObjectIsSupported() == false) {
            ostringstream errMsg;
            errMsg << "Error in SysSyncReference::execute():SyncTable: "<< syncAccess.GetSyncTableName()<<" "<<e.what();
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        }
        else {
            triggerLineAllocations.HandleEventException(e, __LINE__);
        }
    }
    catch (const exception &e)
    {
        // the main error that will show up here is running out of sync lines
        ostringstream errMsg;
        errMsg << "Error in SysSyncReference::execute():SyncTable: "<< syncAccess.GetSyncTableName()<<" "<<e.what();
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_5, 0)) {
        std::cout << "-- eventFolder Register" << std::endl;
        if (eventFolder)
            eventFolder->displayConfig(std::cout);
    }
    return true;
}

bool SysSyncReference::ConnectPatternBaseSyncRef(int loaderId)
{
    Region_Timer rt( __PRETTY_FUNCTION__, __FILE__, __LINE__, 0 );
    LTXC::Core::SiteHelper siteHelper;
    siteHelper.changeSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());
    bool isPass(true);

    // build set of masks for this loader
    currentLoaderId = loaderId; // remember loader id
    UTLBurstLoaderSupport loaderAccess(loaderId);
    std::vector<UTLBurstLoaderSupport::PatSyncRefIdPair> triggerRefs = loaderAccess.GetSyncReferences ();
    RfEventManager& rfEventMgr(RfEventManager::get(syncAccess.GetID()));

    if (triggerRefs.empty())
        return (isPass); // no syncrefs in thread
    //
    // clear out previous pattern sync line allocation data from SyncManager
    if (patternEventFolder) {
        if (patternEventFolder->isRegistered()) {
            Core::HWContext& hwc(patternEventFolder->getThreadInfo().getHWContext());
            patternEventFolder->releaseFolder(hwc);
        }
        patternEventFolder = NULL;
    }
    // PatternEvents are unique for each syncTable and patternLoaderId
    ostringstream patEvContext;
    patEvContext<<syncAccess.GetSyncTableName()<<MSG_SEP<<loaderAccess.GetParentName()<<" "<<loaderAccess.GetName()<<"."<<loaderId;
    DigEventManager &dMgr(DigEventManager::get());
    dMgr.setContextName(patEvContext.str());

    //Build digContext.
    GlobalPatternSyncResolver *patSyncResolver = GlobalPatternSyncResolver::Instance();
    bool perSiteFlag = (loaderAccess.GetBurstStatus() & UTL_PB_HAS_PER_SITE_EXECUTE);
    for(const UTLBurstLoaderSupport::PatSyncRefIdPair & patternSyncPair : triggerRefs) {
        int row = syncAccess.GetSyncRefRowIndex(patternSyncPair.second);
        if (row >= 0 && syncAccess.GetSyncType(row) == UTLSyncReferenceSupport::PatSyncType) {
            std::string syncName(syncAccess.GetSyncRefName(row));
            bool resolved = false; // check for site-based sync allocations
            for (SiteIter str(LoadedSites.Begin()); !str.End(); ++str) {
                UTL::SITE site = (perSiteFlag) ? *str : UTL::NO_SITES;
                GlobalPatternSyncResolver::SyncId syncId(patternSyncPair.first, patternSyncPair.second, site);
                if (patSyncResolver->HasSyncRefPatternTriggerAssignment(syncId)) {
                    auto triggerSet = patSyncResolver->GetSyncRefPatternTriggerAssignment(syncId);
                    if (!triggerSet.empty()) {
                        auto trigger = *(triggerSet.begin());
                        Core::Resource trigRsrc = trigger;
                        if (trigRsrc.any()) { // Has a real source resource, update the destination for this row.
                            resolved = true;
                            PinML destPins = syncAccess.GetDestinationPins(row);
                            if (destPins.Valid()) {
                                Core::Resource destRsrc(GetResourceFromPinML(destPins, site, syncAccess.GetSyncRefName(row), false));
                                if (destRsrc.any())
                                    dMgr.addContextDestPin(syncName, destPins, destRsrc);
                            }
                        }
                    }
                }
                if (!perSiteFlag)
                    break;
            }
            if (resolved)
                rfEventMgr.removeUnresolvedRow(syncName);
        }
    }
    patternEventFolder = dMgr.getContextFolder(); // GetContext folder, returns null if no re-usable match.
    if (!patternEventFolder) {
        // loop over trigger refs from burst
        patternEventFolder = new Core::EventFolder(patEvContext.str());
        for(const UTLBurstLoaderSupport::PatSyncRefIdPair & patternSyncPair : triggerRefs) {
            int row = syncAccess.GetSyncRefRowIndex (patternSyncPair.second);
            if (row >= 0 && syncAccess.GetSyncType(row) == UTLSyncReferenceSupport::PatSyncType) {
                // Create a message in the event folder. It's possible this returns a pre-existing message (most likely cause of a shared pin)
                Core::EventMessage *evtMsg = NULL;
                for (SiteIter str(LoadedSites.Begin()); !str.End(); ++str) {
                    UTL::SITE site = (perSiteFlag) ? *str : UTL::NO_SITES;
                    GlobalPatternSyncResolver::SyncId syncId(patternSyncPair.first, patternSyncPair.second, site);

                    if (patSyncResolver->HasSyncRefPatternTriggerAssignment(syncId))
                    {   // create an eventMessage per pattern sync, so we can instantiate them individually
                        std::string evtMsgName(buildEventMessageName(row, site));
                        evtMsg = &patternEventFolder->createMessage(Cosmos::PooledString(evtMsgName.c_str()));
                        addDestinationIntent(evtMsg, row, site);
                        if (!addPatternTriggerSourceIntent(evtMsg, row, syncId))
                        {   // the source failed to add intent, remove this message
                            patternEventFolder->deleteMessage(evtMsg);
                            if (ActiveSites.IsSiteEnabled(*str))
                                isPass = false;
                        }
                    }
                    else {
                        isPass = false;
                        ostringstream errMsg;
                        errMsg << "Error in ConnectPatternBaseSyncRef: No pattern sync assignment found for: " 
                               << syncAccess.GetSyncRefName(row);
                        if (site != UTL::NO_SITES)
                            errMsg << " on site: " << site;
                        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), 0, __FILE__, __LINE__);
                    }
                    // if not per site, abort after first time through
                    if (!perSiteFlag || !isPass)
                        break;
                }
            }
            else {
                isPass = false;
                ostringstream errMsg;
                errMsg << "Error in ConnectPatternBaseSyncRef: SyncRef table: " << syncAccess.GetSyncTableName() 
                       << " did not contain a definition for syncRef: " << UTLPatternSupport::GetSyncRefName(patternSyncPair.second);
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), 0, __FILE__, __LINE__);
                ; // syncref not found error
            }
        }

        if (!isPass) {
            DisconnectPatternBasedSyncRef();
            delete patternEventFolder; // Folder is not usable, delete it.
            patternEventFolder = NULL;
            return isPass;
        }
        if (patternEventFolder->getMessages().empty()) {
            delete patternEventFolder; // No messages, no viable folder.
            patternEventFolder = NULL;
            return isPass;
        }

        // All defined, have the folder allocate/validate the setup.
        try {
            if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_6, 0)) {
                std::cout << "ConnectPatternBaseSyncRef patternEventFolder before allocateEvents()" << std::endl;
                patternEventFolder->displayConfig(std::cout);
            }

            patternEventFolder->allocateEvents();

            if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_6, 0)) {
                std::cout << "ConnectPatternBaseSyncRef patternEventFolder after allocateEvents()" << std::endl;
                patternEventFolder->displayConfig(std::cout);
            }
        }
        catch (Core::ActionAllocationError &e) {
            isPass = false;
            TriggerLineAllocations triggerLineAllocations(*this, syncAccess, currentLoaderId, eventFolder, rfEventFolder, patternEventFolder, true); // true = print summaries first
            delete patternEventFolder; // Bad allocation, no viable folder.
            patternEventFolder = NULL;
            if(triggerLineAllocations.ObjectIsSupported() == false) {
                ostringstream errMsg;
                errMsg << "Error in ConnectPatternBaseSyncRef:SyncTable: "<< syncAccess.GetSyncTableName()<<" "<<e.what();
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), 0, __FILE__, __LINE__);
            }
            else {
                triggerLineAllocations.HandleActionException(e, __LINE__);
            }
        }
        catch (const exception &e) {
            // the main error that will show up here is running out of sync lines
            isPass = false;
            delete patternEventFolder; // Bad allocation, no viable folder.
            patternEventFolder = NULL;
            ostringstream errMsg;
            errMsg << "Error in ConnectPatternBaseSyncRef:SyncTable: "<< syncAccess.GetSyncTableName()<<" "<<e.what();
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        }

        // Folder is ready for usage, save for re-use across matching context.
        dMgr.setContextFolder(patternEventFolder);            
    }

    try {
        // this effectively clears any resource filtering so that none is applied to the resources in the EventFolder
        Core::Resource allRsrcs("AllSystemResources");
        Core::HWContext &hwc(eventFolder->getThreadInfo().getHWContext());
        Core::HWContext::ResourcePusher pusher(hwc, allRsrcs);
        patternEventFolder->registerFolder(hwc);
    }
    catch (Core::ActionAllocationError &e) {
        isPass = false;
        TriggerLineAllocations triggerLineAllocations(*this, syncAccess, currentLoaderId, eventFolder, rfEventFolder, patternEventFolder, true); // true = print summaries first
        if(triggerLineAllocations.ObjectIsSupported() == false) {
            ostringstream errMsg;
            errMsg << "Error in ConnectPatternBaseSyncRef:SyncTable: "<< syncAccess.GetSyncTableName()<<" "<<e.what();
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        }
        else {
            triggerLineAllocations.HandleActionException(e, __LINE__);
        }
    }
    catch (const exception &e) {
        // the main error that will show up here is running out of sync lines
        isPass = false;
        ostringstream errMsg;
        errMsg << "Error in ConnectPatternBaseSyncRef:SyncTable: "<< syncAccess.GetSyncTableName()<<" "<<e.what();
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return isPass;
}

void SysSyncReference::DisconnectPatternBasedSyncRef()
{
    Region_Timer rt( __PRETTY_FUNCTION__, __FILE__, __LINE__, 0 );
    if (patternEventFolder && patternEventFolder->isRegistered())
    {
        Core::HWContext &hwc(patternEventFolder->getThreadInfo().getHWContext());
        patternEventFolder->releaseFolder(hwc);
    }
    currentLoaderId = -1;
    patternEventFolder = NULL;
}

void SysSyncReference::release()
{
    Region_Timer rt( __PRETTY_FUNCTION__, __FILE__, __LINE__, 0 );

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    releaseEventFolder(hwc);
    releaseRFFolder(hwc);
    releasePatternFolder(hwc);
}

void SysSyncReference::releaseEventFolder(Core::HWContext &hwc)
{
    Region_Timer rt( __PRETTY_FUNCTION__, __FILE__, __LINE__, 0 );
#ifdef SYS_SYNC_DEBUG
    std::cout << "SysSyncReference::release(): SyncTable \"" << syncAccess.GetSyncTableName() << "\"" << std::endl;
#endif

    if (eventFolder && eventFolder->isRegistered())
        eventFolder->releaseFolder(hwc);
}

void SysSyncReference::releaseRFFolder(Core::HWContext &hwc)
{
    Region_Timer rt( __PRETTY_FUNCTION__, __FILE__, __LINE__, 0 );
    
    if (rfEventFolder && rfEventFolder->isRegistered())
        rfEventFolder->releaseFolder(hwc);
}

void SysSyncReference::releasePatternFolder(Core::HWContext &hwc)
{
    Region_Timer rt( __PRETTY_FUNCTION__, __FILE__, __LINE__, 0 );

    if (patternEventFolder && patternEventFolder->isRegistered()) {
        patternEventFolder->releaseFolder(hwc);
        currentLoaderId = -1;
        patternEventFolder = NULL;
    }
}

bool SysSyncReference::getSyncLineForGDT(const UTL::StringS& syncName, UTL::PinML const &pins, UTL::IntM1D &crates, UTL::IntM1D &syncLines)
{
    bool rval = false;
    // get the virtual pattern trigger sync line for the generator action
    TriggerLineAllocations triggerLineAllocations(*this, syncAccess, currentLoaderId, eventFolder, rfEventFolder, patternEventFolder, false); // calledFromException = false
    if(triggerLineAllocations.ObjectIsSupported() == true)
        rval = triggerLineAllocations.GetVirtualSyncLines(syncName, pins, crates, syncLines);
    return rval;
}

bool SysSyncReference::getSyncLineForPatternTriggerGDT(const UTL::StringS& syncName, UTL::IntM1D &crates, UTL::IntM1D &syncLines)
{
    bool rval = false;
    // get the virtual pattern trigger sync line for the generator action
    TriggerLineAllocations triggerLineAllocations(*this, syncAccess, currentLoaderId, eventFolder, rfEventFolder, patternEventFolder, false); // calledFromException = false
    if(triggerLineAllocations.ObjectIsSupported() == true) {
        return triggerLineAllocations.GetVirtualSyncLineForPatternTrigger(syncName, crates, syncLines);
    }
    return rval;
}
bool SysSyncReference::getSyncLineForPatternTrigger(const StringS& syncName, UTL::SITE site, int& syncLine)
{
    bool rval = false;
    syncLine = -1;

    if ((currentLoaderId != -1) && patternEventFolder && patternEventFolder->isRegistered())
    {   
        UTLBurstLoaderSupport loaderAccess(currentLoaderId);
        bool perSiteFlag = (loaderAccess.GetBurstStatus() & UTL_PB_HAS_PER_SITE_EXECUTE);
        UTL::SITE siteForMsg = (perSiteFlag) ? site : UTL::NO_SITES;

        // build the event message name for the syncref / site
        ostringstream evtMsgNameStr;
        evtMsgNameStr << syncName;
        if (siteForMsg != UTL::NO_SITES)
            evtMsgNameStr << MSG_SEP << site; // for pattern based, per-site message, add the site number
        Cosmos::PooledString evtMsgName(evtMsgNameStr.str().c_str());
        // search for event message by name
        Core::EventMessage *evtMsg = patternEventFolder->findMessage(evtMsgName);
        if (evtMsg && !evtMsg->getGeneratorActions().empty())
        {   // get the first generator action (there should be exactly 1)
            rval = true;
            Core::EventMessage::Action *action = evtMsg->getGeneratorActions().front();
            if (action)
            {   
                // get the allocated backplane line for the generator action
                rval = true;
                syncLine = action->getHwId();
            }
        }
    }
    return rval;
}

// Search the registered event folders for a sync reference and pins corresponding to the
// passed in parameters. If found, return the allocated hw resource stored in the events.
bool SysSyncReference::getSyncLine(StringS const& syncName, PinML const& pins, IntM1D& syncLines, bool isGen)
{
    Region_Timer rt( __PRETTY_FUNCTION__, __FILE__, __LINE__, 0 );
    syncLines = -1; // initialize to no sync lines

    // if the syncRef is pattern based, make sure pattern based triggers have been allocated.
    if ((syncAccess.GetSyncType(syncName) == UTLSyncReferenceSupport::PatSyncType) && (currentLoaderId == -1)) {
        std::stringstream msg;
        msg << "Unable to determine the pattern based sync line for sync reference \"" << syncName << ".\""
            << " Use the DIGITAL.ConnectSyncRefs() API to establish the pattern based sync connection.";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,  msg.str().c_str());
        return false;
    }

    utl_IPinML ipins(UTL_GetInternalPinML(pins));
    ipins.DisableInvalidPins();
    Core::Resource ipinRsrc;
    int syncNameLen(syncName.Length());
    if (syncNameLen != 0)
        ipinRsrc = ipins.GetFilteredTesterBusResource(); // Start with all valid pins.
    if (ipinRsrc.empty()) {
        if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_10, 0) || _debugFlags&0x400) 
            std::cout<<"UTLSyncRef:getSyncLine("<<syncName<<(isGen?" gen":" dst")
                     <<") Pins:"<<pins<<" No resultant TesterBus Resources found"
                     <<std::endl;

        return false; // previous behavior of this function requires that empty pinlist returns false
    }

    if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_10, 0) || _debugFlags&0x400) 
        std::cout<<"UTLSyncRef:getSyncLine("<<syncName<<(isGen?" gen":" dst")
                 <<") Pins:"<<pins<<" Rsrcs:"<<ipins.GetFilteredTesterBusResource()<<" Sites:"<<ipinRsrc.getSites()
                 <<std::endl;

    std::vector<const Core::EventMessage::Action*> syncActions;
    // Loop over event folders, then events, then actions, then pins.
    vector<const LTXC::Core::EventFolder*> folders = { eventFolder, rfEventFolder, patternEventFolder };
    for (auto folderIter = folders.begin(), fEnd(folders.end()); 
         folderIter != fEnd && !ipinRsrc.empty(); folderIter++) 
    {
        const LTXC::Core::EventFolder* folder = *folderIter;
        if (!folder || !folder->isRegistered())
            continue;

        Core::EventFolder::MessageList const& evtMsgs(folder->getMessages());
        for (Core::EventFolder::MessageList::const_iterator mtr(evtMsgs.begin()), mEnd(evtMsgs.end());
             mtr != mEnd && !ipinRsrc.empty(); ++mtr) 
        {
            // This code used to use the std::string class, but that requires copying one of the
            // strings. I rewrote it to use standard c string operators to avoid the performance
            // hit of a string copy.
            Core::EventMessage const *const evtMsg(*mtr);
            const char *evtMsgName = evtMsg->getName().cString();
            if (!evtMsgName) continue; // evtMsgName is NULL, shouldn't happen

            // find the length of the syncName in evtMsgName, that's the part before the separator
            const char* sepLocation = strrchr (evtMsgName, (int)(MSG_SEP[0]));
            int len = (sepLocation == NULL) ? strlen(evtMsgName) : int(sepLocation-evtMsgName);
            if (len != syncNameLen) continue; // strings aren't the same length

            if (strncmp ((const char *)syncName, evtMsgName, len) != 0) continue;

            const Core::EventMessage::ActionList &actions((isGen) ? evtMsg->getGeneratorActions() : evtMsg->getActorActions());
            for (Core::EventMessage::ActionList::const_iterator atr(actions.begin()), aend(actions.end()); 
                 atr != aend && !ipinRsrc.empty(); ++atr) 
            {
                const Core::EventMessage::Action *action(*atr);
                if (action->getResource().hasIntersect(ipinRsrc)) {
                    syncActions.push_back(action);
                    ipinRsrc -= action->getResource(); // Knock out pins that were processed.
                }
            }
        }
    }

    if (!syncActions.empty()) { // Process pinlist for scanActions.
        utl_IPinMLIter pinItr;
        utl_IRWIntM1DIter syncItr(syncLines, pinItr);
        for(pinItr = ipins.Begin(); !pinItr.End(); ++pinItr)
            for(auto sitr(syncActions.begin()), setr(syncActions.end()); sitr != setr; ++sitr) {
                const Core::EventMessage::Action *action(*sitr);
                if (action->getResource().contains(pinItr->GetTesterBusResourceItem())) {
                    *syncItr = action->getHwId(); 
                    break; // Break out of action loop to go to next pin.
                }
            }
    }
    bool rval(ipinRsrc.empty()); // If we processed all pins the result is good.
    if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_10, 0) || _debugFlags&0x400) {
        std::cout<<"UTLSyncRef:getSyncLine="<<rval<<" syncLines="<<syncLines;
        if (!rval) std::cout<<" unresolved Rsrcs:"<<ipinRsrc;
        if (!syncActions.empty()) std::cout<<" matched:";
        for(auto const &act : syncActions)
            std::cout<<" "<<act->getMessage().getFolder().getName()
                     <<"."<<act->getMessage().getName();
        std::cout<<std::endl;
        if (!rval || TR_DEBUG_PROD(SYNC_REFERENCE, BIT_11, 0) || _debugFlags&0x800) {
            if (eventFolder)        { std::cout<<"Sync";    eventFolder->displayConfig(std::cout); }
            if (rfEventFolder)      { std::cout<<"Rf";      rfEventFolder->displayConfig(std::cout); }
            if (patternEventFolder) { std::cout<<"Pattern"; patternEventFolder->displayConfig(std::cout); }
        }
    }
    return rval;
}

//
// Search the registered event folders for a sync reference and pins corresponding to the
// passed in parameters. If found, return the allocated hw resource stored in the events.
bool SysSyncReference::getBackplaneSyncLine(StringS const& syncName, IntM& syncLines)
{
    Region_Timer rt( __PRETTY_FUNCTION__, __FILE__, __LINE__, 0 );
    bool rval = true;

    syncLines = -1; // initialize to no sync lines
    //
    // Loop over pins
        bool foundSyncLine = false;
        //
        // Loop over event folders
        for (int folderIdx = 0; folderIdx < 3 && !foundSyncLine; folderIdx++)
        {
            LTXC::Core::EventFolder *folder = NULL;
            switch (folderIdx)
            {
            case 0: folder = eventFolder; break;
            case 1: folder = rfEventFolder; break;
            case 2: folder = patternEventFolder; break;
            }
            if (!folder)
                continue;

            Core::EventFolder::MessageList const& evtMsgs(folder->getMessages());
            for (Core::EventFolder::MessageList::const_iterator mtr(evtMsgs.begin()), mEnd(evtMsgs.end()); 
                  mtr != mEnd && !foundSyncLine; 
                  ++mtr)
            {
                UTL::SITE site = UTL::NO_SITES;
                Core::EventMessage const *const evtMsg(*mtr);
                std::string evtMsgName(evtMsg->getName().cString());

                size_t sepLocation = evtMsgName.rfind(MSG_SEP);
                if (sepLocation != std::string::npos)
                {
                    string siteNumber = evtMsgName.substr(sepLocation+1);
                    if (!siteNumber.empty())
                        site = (UTL::SITE)(atoi(siteNumber.c_str()));
                    evtMsgName.resize(sepLocation); // extract only syncrow name
                }
                if (syncName != evtMsgName.c_str())
                    continue;

                if (site == UTL::NO_SITES)
                {
                    syncLines = evtMsg->getHwId();
                    foundSyncLine = true;
                    break;
                }
                else
                {
                    syncLines[site] = evtMsg->getHwId();
                    foundSyncLine = true;
                }
            }
        }
        if (!foundSyncLine)
        {
            rval = false;
        }

    return rval;
}

//
// Get the allocated pattern triggers which match the hwTypes filter and their associated sync lines.
bool SysSyncReference::getPatternTriggerAndSyncLines(utl_HWAttr hwTypes, vector<int>& slotId, vector<int>& segmentId, vector<int>& instanceId, vector<int>& syncLinesVal, std::vector<std::string> &syncRefs)
{
    Region_Timer rt( __PRETTY_FUNCTION__, __FILE__, __LINE__, 0 );
    bool rval = true;

    LTXC::Core::SiteHelper siteHelper;
    siteHelper.changeSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());

    slotId.clear();
    segmentId.clear();
    instanceId.clear();
    syncLinesVal.clear();
    syncRefs.clear();

    if (currentLoaderId != -1)
    {
        GlobalPatternSyncResolver *patternResolver = GlobalPatternSyncResolver::Instance();
        UTLBurstLoaderSupport loaderAccess(currentLoaderId);
        bool perSiteFlag = (loaderAccess.GetBurstStatus() & UTL_PB_HAS_PER_SITE_EXECUTE);
        vector<UTLBurstLoaderSupport::PatSyncRefIdPair> loaderSyncRefs = loaderAccess.GetSyncReferences(); // syncref ids for this burst
        for(const UTLBurstLoaderSupport::PatSyncRefIdPair & patternSyncPair : loaderSyncRefs)
        {
            UTL::StringS syncName = UTLPatternSupport::GetSyncRefName(patternSyncPair.second);
            for (SiteIter str(LoadedSites.Begin()); !str.End(); ++str)
            {
                UTL::SITE site = (perSiteFlag) ? *str : UTL::NO_SITES;
                GlobalPatternSyncResolver::SyncId syncId(patternSyncPair, site);
                int slot, segment, instance, syncLines;
                GlobalPatternSyncResolver::TriggerSet triggerSet = patternResolver->GetSyncRefPatternTriggerAssignment(syncId);
                for (GlobalPatternSyncResolver::TriggerSet::iterator triggerSetIter = triggerSet.begin(); 
                      triggerSetIter != triggerSet.end(); triggerSetIter++)
                {
                    GlobalPatternSyncResolver::PatternTrigger trigger = *triggerSetIter;
                    int syncLine = -1;
                    utl_PinSRec pinRec = patternResolver->getPinRecForTrigger(trigger);
                    if (hwTypes.Contains(pinRec.GetHardwareType()))
                    {
                        slotId.push_back(trigger.GetSlotId());
                        segmentId.push_back(trigger.GetSegmentId());
                        instanceId.push_back(trigger.GetInstance());
                        getSyncLineForPatternTrigger(syncName, site, syncLine);
                        syncLinesVal.push_back(syncLine);
                        syncRefs.push_back(std::string(EV_NS((const char *)syncName)));
                    }
                }
                if (!perSiteFlag)
                    break; 
            }
        }
    }
    return (rval);
}

bool SysSyncReference::LineAllocationReport()
{
    TriggerLineAllocations triggerLineAllocations(*this, syncAccess, currentLoaderId, eventFolder, rfEventFolder, patternEventFolder, false); // false = print summaries last
    if(triggerLineAllocations.ObjectIsSupported() == true) {
        triggerLineAllocations.DisplayTriggerLineAllocations(-1);
        std::cout << std::endl;
    }
    return true;
}

// Given a resource name, find an event message in one of the registered folders that includes
// that resource as either a generator or an actor.
Core::EventMessage* const SysSyncReference::getEventMessageByResourceName(std::string const& resourceName) const
{
    LTXC::Core::Resource resource(resourceName);
    //
    // Loop over event folders, searching for an event message that uses the requested pin resource
    vector<const LTXC::Core::EventFolder*> folders = { eventFolder, rfEventFolder, patternEventFolder };
    for (auto folderIter = folders.begin(); folderIter != folders.end(); folderIter++) {
        const LTXC::Core::EventFolder* folder = *folderIter;
        if (!folder || !folder->isRegistered())
            continue;
        //
        // Loop over messages in the folder
        Core::EventFolder::MessageList const& evtMsgs(folder->getMessages());
        for (Core::EventFolder::MessageList::const_iterator mtr(evtMsgs.begin()), mEnd(evtMsgs.end()); mtr != mEnd; ++mtr)
        {
            Core::EventMessage* const evtMsg(*mtr);
            for (int source = 0; source <= 1; source++)
            {
                Core::EventMessage::ActionList const& actions((source) ? evtMsg->getGeneratorActions() : evtMsg->getActorActions());
                for (Core::EventMessage::ActionList::const_iterator atr(actions.begin()); atr != actions.end(); ++atr)
                {
                    Core::EventMessage::Action const *const action(*atr);
                    if (action->getResource().isInclusive(resource))
                        return (evtMsg);
                }
            }
        }
    }
    return (NULL);
}

// Given a destinationRsrcItem and syncref name, find first event message in one of the registered folders which name starts with syncref name and contains destinationRsrcItem as actor.
Core::EventMessage *const SysSyncReference::findEventMessage(LTXC::Core::ResourceItem const &destinationRsrcItem, StringS const &syncRefName) const
{
    // Loop over event folders, searching for an event message that uses the requested pin resource
    vector<const LTXC::Core::EventFolder*> folders = { eventFolder, rfEventFolder, patternEventFolder };
    for (auto folderIter = folders.begin(); folderIter != folders.end(); ++folderIter) {
        const LTXC::Core::EventFolder *folder = *folderIter;
        StringS const &syncTableName(getName());
        if (!folder || !folder->isRegistered() || folder->getName().compare(0, syncTableName.Length(), syncTableName, syncTableName.Length()))
            continue;

        // Loop over messages in the folder
        Core::EventFolder::MessageList const& evtMsgs(folder->getMessages());
        for (Core::EventFolder::MessageList::const_iterator mtr(evtMsgs.begin()), mEnd(evtMsgs.end()); mtr != mEnd; ++mtr) {
            Core::EventMessage* const evtMsg(*mtr);
            // Next, check if EventMessage has matching syncRefName and Destination pin
            if(syncRefName.operator const char *() != GetSyncRefNameFromEvent(evtMsg->getName().cString())) 
                continue;
            Core::EventMessage::ActionList const& actions(evtMsg->getActorActions());
            for (Core::EventMessage::ActionList::const_iterator atr(actions.begin()); atr != actions.end(); ++atr) {
                Core::EventMessage::Action const *const action(*atr);
                if (action->getResource().isInclusive(destinationRsrcItem))
                    return (evtMsg);
            }
        }
    }
    return 0;
}

// Given a sourcePinSRec and syncref name, find event message in one of the registered folders which name matches the sourcePinSRec and syncref name.
Core::EventMessage *const SysSyncReference::findEventMessage(utl_PinSRec const &sourcePinSRec, StringS const &syncRefName) const
{
    // Build EventMessage name
    std::string stm;
    stm += syncRefName; // SyncRef
    stm += MSG_SEP;
    stm += sourcePinSRec.GetResourceName(); // source pin resource name
    LTXC::Cosmos::PooledString const evtMsgName(LTXC::Cosmos::PoolString(stm));

    // Loop over event folders, searching for an event message that uses the requested pin resource
    vector<const LTXC::Core::EventFolder*> folders = { eventFolder, rfEventFolder, patternEventFolder };
    for (auto folderIter = folders.begin(); folderIter != folders.end(); ++folderIter) {
        const LTXC::Core::EventFolder *folder = *folderIter;
        StringS const &syncTableName(getName());
        if (!folder || !folder->isRegistered() || folder->getName().compare(0, syncTableName.Length(), syncTableName, syncTableName.Length()))
            continue;

        // Loop over messages in the folder
        Core::EventFolder::MessageList const &evtMsgs(folder->getMessages());
        for (Core::EventFolder::MessageList::const_iterator mtr(evtMsgs.begin()), mEnd(evtMsgs.end()); mtr != mEnd; ++mtr) {
            Core::EventMessage *const evtMsg(*mtr);
            if (evtMsg->getName() == evtMsgName)
                return evtMsg;
        }
    }
    return 0;
}

void SysSyncReference::generateEvent(utl_PinSRec const &sourcePinSRec, StringS const &syncRefName)
{
    // caller guarantees pin is SYSTRIGOUTx only
#ifdef DEBUG_SYNC_TIME
    LTXC::Cosmos::CpuTickTime startTime;
#endif
    Core::EventMessage *const evtMsg = findEventMessage(sourcePinSRec, syncRefName);
#ifdef DEBUG_SYNC_TIME
    LTXC::Cosmos::CpuTickTime findEvtMsgTime;
#endif
    if (evtMsg == NULL)
    {
        ostringstream errMsg;
        errMsg << "SysSyncReference::generateEvent no event found for " << sourcePinSRec.GetResourceName();
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        return;
    }
    bool isSeqRecording(UTL_DataSeqManager::getInstance().IsSeqRecording());
    Core::HWContext &hwc(evtMsg->getFolder().getThreadInfo().getHWContext());
    if (isSeqRecording)
        UTL_DataSeqManager::getInstance().generateTrigger(hwc, *evtMsg);
    else
        evtMsg->generateEvent(hwc);
#ifdef DEBUG_SYNC_TIME
    LTXC::Cosmos::CpuTickTime endTime;
    std::cout << "SysSyncReference::generateEvent findEventMessage elapsed time," << findEvtMsgTime.time(startTime) 
              << ", generateEvent(hwc) elapsed time," << endTime.time(findEvtMsgTime) << ", total elapsed time," << endTime.time(startTime) << std::endl;
#endif
}

void SysSyncReference::waitForTrigger(std::string const &resourceName)
{
    // caller guarantees IsSeqRecording() is true and pin is SYSTRIGINx only
    Core::EventMessage *const evtMsg = getEventMessageByResourceName(resourceName);
    if (evtMsg == NULL)
    {
        ostringstream errMsg;
        errMsg << "SysSyncReference::waitForTrigger no event found for " << resourceName;
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        return;
    }
    Core::HWContext &hwc(evtMsg->getFolder().getThreadInfo().getHWContext());
    UTL_DataSeqManager::getInstance().waitForTrigger(hwc, *evtMsg);
#ifdef SYS_SYNC_DEBUG
    std::cout << "SysSyncReference::waitForTrigger: utlpin \"" << pinName << "\", evtMsg " << (*evtMsg) << std::endl;
#endif
}

void SysSyncReference::clearHistory(utl_PinSRec const &destinationPinSRec, StringS const &syncRefName)
{
    // caller guarantees pin is SYSTRIGINx only
    Core::EventMessage *const evtMsg = findEventMessage(destinationPinSRec.GetTesterBusResourceItem(), syncRefName);
    if (evtMsg == NULL)
    {
        ostringstream errMsg;
        errMsg << "SysSyncReference::clearHistory no event found for " << destinationPinSRec.GetResourceName();
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        return;
    }
    Core::HWContext &hwc(evtMsg->getFolder().getThreadInfo().getHWContext());
    #ifdef SYS_SYNC_DEBUG
    std::cout << "before SysSyncReference::clearHistory: utlpin \"" << pinName << "\", evtMsg " << (*evtMsg) << std::endl;
    #endif
    UTL_DataSeqManager::getInstance().clearHistory(hwc, *evtMsg);
    evtMsg->clearHistory(hwc);
    #ifdef SYS_SYNC_DEBUG
    std::cout << "after  SysSyncReference::clearHistory: utlpin \"" << pinName << "\", evtMsg " << (*evtMsg) << std::endl;
    #endif
}

bool SysSyncReference::hasOccured(utl_PinSRec const &destinationPinSRec, StringS const &syncRefName)
{
    // caller guarantees pin is SYSTRIGINx only
    bool result(false);
    Core::EventMessage *const evtMsg = findEventMessage(destinationPinSRec.GetTesterBusResourceItem(), syncRefName);
    if (evtMsg)
    {
        Core::HWContext &hwc(evtMsg->getFolder().getThreadInfo().getHWContext());
        result = evtMsg->hasOccured(hwc);
    }
    else
    {
        ostringstream errMsg;
        errMsg << "SysSyncReference::hasOccured no event found for " << destinationPinSRec.GetResourceName();
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return result;
}

bool SysSyncReference::isGenerator(std::string const &pinName)
{
    bool result(false);
    if (!result && eventFolder != NULL)
    {
        Core::EventFolder::MessageList const &evtMsgs(eventFolder->getMessages());
        for (Core::EventFolder::MessageList::const_iterator mtr(evtMsgs.begin()), mEnd(evtMsgs.end()); !result && mtr != mEnd; ++mtr)
        {
            Core::EventMessage const *const evtMsg(*mtr);
            std::string evtMsgName(evtMsg->getName().cString());
            if ((evtMsgName.size() - pinName.size()) == evtMsgName.rfind(pinName))
                result = true; // if generator, pin name is appended to eventMessage name
        }
    }
    if (!result && rfEventFolder != NULL)
    {
        Core::EventFolder::MessageList const &evtMsgs(rfEventFolder->getMessages());
        for (Core::EventFolder::MessageList::const_iterator mtr(evtMsgs.begin()), mEnd(evtMsgs.end()); !result && mtr != mEnd; ++mtr)
        {
            Core::EventMessage const *const evtMsg(*mtr);
            std::string evtMsgName(evtMsg->getName().cString());
            if ((evtMsgName.size() - pinName.size()) == evtMsgName.rfind(pinName))
                result = true;
        }
    }
#ifdef SYS_SYNC_DEBUG
    std::cout << "SysSyncReference::isGenerator: utlpin \"" << pinName << "\" = " << ((result) ? "Generator" : "Actor") << std::endl;
#endif
    return result;
}
//--------------------------------------
bool SysSyncReference::reportRFTriggerPins(StringS const &syncRowName,
                                           const PinML &rfPinML, 
                                           const PinML &substPinML,
                                           bool isGen,
                                           int combinedContextId, 
                                           int uid) 
{
    // For RFTrigger setup both the AWG/DIG (rfSrc/rfMeas) context is important.
    //   AWG context is upper 16, DIG context is lower 16.
    unsigned contextId(combinedContextId);
    unsigned buildUid(uid);

    utl_IPinML subIPin(UTL_GetInternalPinML(substPinML));
    const Core::Resource &subTbRsrc(subIPin.GetFilteredTesterBusResource());

    RfEventManager &rfEventMgr(RfEventManager::get(syncAccess.GetID()));

    if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_4, 0) || _debugFlags&0x10) {
        static unsigned prevUid(0);
        if (prevUid != buildUid) {
            std::cout << "\n**************************************************\n";
            prevUid = buildUid;
        }
        std::cout << "SysSyncReference::reportRFTriggerPins: SyncTable="
                  <<syncAccess.GetSyncTableName()<<" RfManager:"<<&rfEventMgr<<" Sites:"<<subTbRsrc.getSites()
                  <<"\n   SyncRow:"<<syncRowName<<", pinML= "<<rfPinML
                  <<(isGen?", GenPin= ":", DestPin= ")<<substPinML
                  <<", contextID =0x" <<std::hex<< contextId << std::dec
                  <<", buildUID="<<buildUid
                  <<std::endl;

        if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_11, 0) || _debugFlags&0x800) {
            std::cout << " rfPinML   =" << rfPinML << std::endl;
            utl_IPinML rfPinIPinML(UTL_GetInternalPinML(rfPinML));
            int numPins = rfPinIPinML.GetNumPins();
            for (SiteIter str(LoadedSites.Begin()); !str.End(); ++str) {
                int site(*str);
                for (int idx(0); idx < numPins; ++idx) {
                    utl_PinSRec pinSRec(rfPinIPinML.GetPinRec(*str, idx));
                    const Core::Resource &rsrc = pinSRec.GetTesterBusResourceItem();
                    
                    std::cout << "   rsrc=" << rsrc << std::endl;
                    std::cout << "   slot=" << rsrc.getSlotId() << std::endl;
                    std::cout << "   rnum=" << rsrc.getFirstResourceItem().getRsrcNum() << std::endl;
                    std::cout << "   site=" << pinSRec.GetSite() << std::endl;
                    std::cout << "   name=" << pinSRec.GetPinName() << std::endl;
                }
            }
            
            std::cout << " substPinML   =" << substPinML << std::endl;
            utl_IPinML subPinIPinML(UTL_GetInternalPinML(substPinML));
            numPins = subPinIPinML.GetNumPins();
            for (SiteIter str(LoadedSites.Begin()); !str.End(); ++str) {
                int site(*str);
                for (int idx(0); idx < numPins; ++idx) {
                    utl_PinSRec pinSRec(subPinIPinML.GetPinRec(*str, idx));
                    const Core::Resource &rsrc = pinSRec.GetTesterBusResourceItem();
                    
                    std::cout << "   rsrc=" << rsrc << std::endl;
                    std::cout << "   slot=" << rsrc.getSlotId() << std::endl;
                    std::cout << "   rnum=" << rsrc.getFirstResourceItem().getRsrcNum() << std::endl;
                    std::cout << "   site=" << pinSRec.GetSite() << std::endl;
                    std::cout << "   name=" << pinSRec.GetPinName() << std::endl;
                }
            }
        }
    }

    if (subTbRsrc.empty())
    {
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("SyncTable", syncAccess.GetSyncTableName()));
        errors.push_back(UTL_ErrorValueInfo("SyncRef", syncRowName));
        errors.push_back(UTL_ErrorValueInfo("RF Pin", rfPinML));
        errors.push_back(UTL_ErrorValueInfo("Substitute Pin", substPinML));
        errors.push_back(UTL_ErrorValueInfo("Source/Destination Pin", StringS(isGen ? "Source" : "Destination")));
        errors.push_back(UTL_ErrorValueInfo("ContextID", IntS(contextId)));
        errors.push_back(UTL_ErrorValueInfo("BuildUID", IntS(buildUid)));
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "SysSyncReference::reportRFTriggerPins(): Empty substitute pin.",
                        UTL_VOID, NO_SITES,
                        errors, __FILE__, __LINE__);
        return false;
    }

    if (isGen && (substPinML.GetNumPins() != 1))
    {
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("SyncTable", syncAccess.GetSyncTableName()));
        errors.push_back(UTL_ErrorValueInfo("SyncRef", syncRowName));
        errors.push_back(UTL_ErrorValueInfo("RF Source Pin", rfPinML));
        errors.push_back(UTL_ErrorValueInfo("Substitute Source Pin", substPinML));
        errors.push_back(UTL_ErrorValueInfo("ContextID", IntS(contextId)));
        errors.push_back(UTL_ErrorValueInfo("BuildUID", IntS(buildUid)));
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "SysSyncReference::reportRFTriggerPins(): Multiple Substitute Source pins not allowed.",
                        UTL_VOID, NO_SITES,
                        errors, __FILE__, __LINE__);
        return false;
    }

    // Report pin to the manager to be resolved.
    const std::string syncName(syncRowName);
    rfEventMgr.updatePins(syncName, rfPinML, substPinML, subTbRsrc, isGen, contextId, buildUid);

    return true; // If an error is needed it will be detected in the getSyncLine lookup.
}

void SysSyncReference::reportDeletedRFSetup(int contextId)
{
    RfEventManager &rfEventMgr(RfEventManager::get(syncAccess.GetID()));
    if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_4, 0) || _debugFlags&0x10) {
        std::cout << "SysSyncReference::reportDeletedRFSetup: SyncTable="
                  <<syncAccess.GetSyncTableName()<<" RfManager:"<<&rfEventMgr
                  << " contextId=0x" << std::hex << contextId << std::dec
                  << std::endl;
    }

    if (rfEventMgr.clear(contextId, rfEventFolder)) 
        rfEventFolder = NULL; // current context was deleted.

    if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_4, 0) || _debugFlags&0x10)
        rfEventMgr.display();
}

bool SysSyncReference::resolveRFTriggerPins ()
{
    Region_Timer rt( __PRETTY_FUNCTION__, __FILE__, __LINE__, 0 );

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Cosmos::BitMask actSites(hwc.getSites());
    RfEventManager &rfEventMgr(RfEventManager::get(syncAccess.GetID()));

    Core::SiteHelper siteHelper; // Set to all loaded sites for rfEventFolder release,creation,registration.
    siteHelper.changeSites(Core::ResourceManager::Reference().getLoadedSites());

    if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_4, 0) || _debugFlags&0x10) {
        std::cout << "SysSyncReference::resolveRFTriggerPins: SyncTable="
                  <<syncAccess.GetSyncTableName()<<" RfManager:"<<&rfEventMgr
                  <<" activeSites:"<<actSites<<" loadedSites:"<<hwc.getSites()
                  << std::endl;
    }

    if (rfEventMgr.getBuildContext().getRows().empty()) {// No RF defined as part of this setup.
        if (rfEventFolder)
            rfEventFolder->releaseFolder(hwc); // Release current folder.
        rfEventFolder = 0; // Removed from active duty.
        return true; 
    }

    bool needsRebuilt(false);
    RfFolderData &data(rfEventMgr.getBuildContextFolderData(needsRebuilt));
    Core::EventFolder *evFolder(data.evFolder);
    if (needsRebuilt && (evFolder != 0)) { // Existing folder needs rebuilt.
        evFolder->releaseFolder(hwc); // Assure is released from HW.
        if (rfEventFolder == evFolder) 
            rfEventFolder = 0; // Removed from active duty.
        data.evFolder = 0;
        delete evFolder; // Delete existing folder.
        evFolder = 0;
    }
    if ((rfEventFolder != 0) && (evFolder != rfEventFolder)) {
        rfEventFolder->releaseFolder(hwc);  // Assure current folder is released from HW.            
        rfEventFolder = 0; // Removed from active duty.
    }
    bool okToRegister(true);
    if (!evFolder) {
        okToRegister = ConnectSyncLinesRF();
        data.evFolder = rfEventFolder;
    }
    else rfEventFolder = evFolder;

    rfEventMgr.clearBuildContext(); // Done with build process, clear for next Prepare.

    if ((rfEventFolder != 0) && (!rfEventFolder->isRegistered())) {
        try {
            // this effectively clears any resource filtering so that none is applied to the resources in the EventFolder
            Core::Resource allRsrcs("AllSystemResources");
            Core::HWContext::ResourcePusher pusher(hwc, allRsrcs);
            rfEventFolder->registerFolder(hwc);
        }
        catch (Core::ActionAllocationError &e) {
            TriggerLineAllocations triggerLineAllocations(*this, syncAccess, currentLoaderId, eventFolder, rfEventFolder, patternEventFolder, true); // true = print summaries first
            if(triggerLineAllocations.ObjectIsSupported() == false) {
                ostringstream errMsg;
                errMsg << "Error in resolveRFTriggerPins:SyncTable: " << syncAccess.GetSyncTableName() << " " << e.what();
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), 0, __FILE__, __LINE__);
            }
            else {
                triggerLineAllocations.HandleActionException(e, __LINE__);
            }
        }
        catch (const exception &e) {
            ostringstream errMsg;
            errMsg << "Error in resolveRFTriggerPins:SyncTable: " << syncAccess.GetSyncTableName() << " " << e.what();
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        }
    }
    if (TR_DEBUG_PROD(SYNC_REFERENCE, BIT_4, 0) || _debugFlags&0x10) {
        std::cout << "RF after registration:" << *data.context << std::endl;
        if (rfEventFolder)
            rfEventFolder->displayConfig(std::cout);
    }

    if (!okToRegister) return true; // Not sure why this returns true, but need to maintain original logic.
    if (!rfEventFolder) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "SysSyncReference::resolveRFTriggerPins failed", UTL_VOID, NO_SITES,
                        "SyncTable", syncAccess.GetSyncTableName(),
                        __FILE__, __LINE__);
    }
    return rfEventFolder != 0;
}
