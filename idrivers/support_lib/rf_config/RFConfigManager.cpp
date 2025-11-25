/*************************************************************************\
* (c) Copyright 2018-2018, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/

#include "RFConfigManager.h" // First include to assure can compile standalone.
#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "config/infrastructures/InfrastrucSupport/configuration/ConfigParser.h"
#include "testerbus/resource/ResourceManager.h"
#include "testerbus/resource/SitelessHwResource.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "instrument_generic/generic/Instrument.h"
#include <fstream>

using namespace LTXC;
using RFSystem::HwConfigTable;
using RFSystem::RfConnection;
using RFSystem::RfConnectionSequence;
using RFSystem::RfConnectionNest;
using RFSystem::RfBrickConfigHelper;
using RFSystem::RfGenConfigHelper;
using RFSystem::RfAwgCalConfigHelper;

//---------------------------------------------------------------------------------------
namespace {
    class RootInitializer {
        Core::ResourceManager &_rMngr;
        int _debugFlags;
        const RFSystem::PooledStringList _nullPList;
        const RFSystem::AttributeValues  _nullAtVal;
        const RFSystem::AttributeMap     _nullAtMap;
        const RfConnection               _nullConn;
        const RFSystem::RfConnectionList _nullCList;
        const Core::InstrumentList       _nullIList;

        const Core::ResourceId *_rsrcIdIntrp;
        const Core::ResourceId *_rsrcIdBrick;
        const Core::ResourceId *_rsrcIdPort;
        const Core::ResourceId *_rsrcIdOverl;
        const Core::ResourceId *_rsrcIdAwg;
        const Core::ResourceId *_rsrcIdDig;
        const Core::ResourceId *_rsrcIdGen;
        const Core::ResourceId *_rsrcIdLo;
        const Core::ResourceId *_rsrcIdRf;
        const Core::ResourceId *_rsrcIdCfg;
        const Core::ResourceId *_rsrcIdUserCoax;

		std::string _configErrs;
		int _nextBrickId;

        RootInitializer():
            _rMngr(Core::ResourceManager::Reference()),
            _debugFlags(Cosmos::EnvAccess::getInt("UTL_RFConfigDebug",0)),
            _nullConn(_rMngr.getNullResourceItem(), 
                      _rMngr.getNullResourceItem(), _nullAtMap),
            _rsrcIdIntrp(&_rMngr.getNullResourceGroup()),
            _rsrcIdBrick(&_rMngr.getNullResourceGroup()),
            _rsrcIdPort(&_rMngr.getNullResourceGroup()),
            _rsrcIdOverl(&_rMngr.getNullResourceGroup()),
            _rsrcIdAwg(&_rMngr.getNullResourceGroup()),
            _rsrcIdDig(&_rMngr.getNullResourceGroup()),
            _rsrcIdGen(&_rMngr.getNullResourceGroup()),
            _rsrcIdLo(&_rMngr.getNullResourceGroup()),
            _rsrcIdRf(&_rMngr.getNullResourceGroup()),
            _rsrcIdCfg(&_rMngr.getNullResourceGroup()),
            _rsrcIdUserCoax(&_rMngr.getNullResourceGroup()),
			_nextBrickId(1) {
        }
        ~RootInitializer() {
        }
    public:
        static RootInitializer &get() {
            static RootInitializer *self(new RootInitializer); // Compiler assures thread-safe one time instantiation.
            return *self;
        }

        int getDebugFlags() const { return _debugFlags; }

        const RFSystem::PooledStringList &nullPList() const { return _nullPList; }
        const RFSystem::AttributeValues  &nullAtVal() const { return _nullAtVal; }
        const RFSystem::AttributeMap     &nullAtMap() const { return _nullAtMap; }
        const RfConnection          &nullConnection() const { return _nullConn;  }
        const RFSystem::RfConnectionList &nullCList() const { return _nullCList; }
        const Core::InstrumentList       &nullIList() const { return _nullIList; }

        void gatherRfResources() {
            _rsrcIdIntrp = &_rMngr.getResourceId("RF_CONTROL_INTERPOSER");
            _rsrcIdBrick = &_rMngr.getResourceId("RF_CONTROL_BRICK");
            _rsrcIdPort  = &_rMngr.getResourceId("RF_CONTROL_PORT");
            _rsrcIdOverl = &_rMngr.getResourceId("RF_OVERLAID_PORT");
            _rsrcIdAwg   = &_rMngr.getResourceId("RF_CONTROL_AWG");
            _rsrcIdDig   = &_rMngr.getResourceId("RF_CONTROL_DIG");
            _rsrcIdGen   = &_rMngr.getResourceId("RF_CONTROL_GEN");
            _rsrcIdLo    = &_rMngr.getResourceId("RF_CONTROL_LO");
            _rsrcIdRf    = &_rMngr.getResourceId("RF_CONTROLABLE");
            _rsrcIdUserCoax = &_rMngr.getResourceId("RF_USERCOAX");
        }

        const Core::ResourceId &intrpRsrcId() const { return *_rsrcIdIntrp; }
        const Core::ResourceId &ovldRsrcId()  const { return *_rsrcIdOverl; }
        const Core::ResourceId &brickRsrcId() const { return *_rsrcIdBrick; }
        const Core::ResourceId &portRsrcId()  const { return *_rsrcIdPort; }
        const Core::ResourceId &awgRsrcId()   const { return *_rsrcIdAwg; }
        const Core::ResourceId &digRsrcId()   const { return *_rsrcIdDig; }
        const Core::ResourceId &genRsrcId()   const { return *_rsrcIdGen; }
        const Core::ResourceId &loRsrcId()    const { return *_rsrcIdLo; }
        const Core::ResourceId &rfRsrcId()    const { return *_rsrcIdRf; }
        const Core::ResourceId &cfgRsrcId()   const { return *_rsrcIdCfg; }
        const Core::ResourceId &userCoaxRsrcId() const { return *_rsrcIdUserCoax; }

        const Core::ResourceItem &getRsrcItem(int rsrcNum) const {
            return _rMngr.getResourceItem(rsrcNum);
        }
        const Core::ResourceItem &getSlotRsrcItem(Core::Instrument *instr) const {
            return _rMngr.getResourceItem(instr->getSlotId());
        }
        const Core::ResourceItem &getSlotRsrcItem(const Core::InstrumentInfo &iInfo) const {
            return _rMngr.getResourceItem(iInfo.getSlotId());
        }
        const Core::ResourceItem &getSlotRsrcItem(const Core::ResourceItem &rItem) const {
            if (rItem.getRsrcNum() < 256) return rItem; // Already a slot ResourceItem.
            return getRsrcItem(rItem.getInstrument().getSlotId());
        }

        void growConfigGroup(const Core::ResourceItem &rItm) {
            if (!_rsrcIdCfg->getMask()[rItm.getRsrcNum()])
                _rsrcIdCfg = &_rMngr.growResourceGroup("RF_CONFIGURED", rItm.getMask());
        }
        void growConfigGroup(const Cosmos::BitMask &bMsk) {
            _rsrcIdCfg = &_rMngr.growResourceGroup("RF_CONFIGURED", bMsk);
        }

		int determineBrickId(int slotId) {
			if (_nextBrickId & 1) { // Odd brickID is next.
				if (slotId & 1) _nextBrickId++; // Odd slot == Need even, Inc to even brick.
			}
			else if (!(slotId & 1)) _nextBrickId++; // next is Even, Inc to odd brick.
			return _nextBrickId++; // Return new value and inc to next.
		}

		void accumError(const std::string &err) {
			if (err.empty()) return;
			_configErrs += err;
		}

		const std::string configErrors() const {
			return _configErrs;
		}

        RootInitializer(const RootInitializer&) = delete;
        RootInitializer &operator=(const RootInitializer&) = delete;
    };
}

//---------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------
HwConfigTable::HwConfigTable():
    _updCount(0)
{
    static Manager *manager(new Manager); // Trigger manager to instantiate also.
}

HwConfigTable::~HwConfigTable()
{
}

HwConfigTable &HwConfigTable::get() 
{
    static HwConfigTable *self(new HwConfigTable);
    return *self;
}

//---------------------------------------------------------------------------------------
bool HwConfigTable::isConfigValid(std::string *errMsg) const
{
    RootInitializer &root(RootInitializer::get());
	if (errMsg) *errMsg = root.configErrors(); // Return errs it any.
	return !_configuredTypes.empty(); 
}

//---------------------------------------------------------------------------------------
namespace {
    void printRfConnectionMap(std::ostream &ostr, const RFSystem::RfConnectionMap &rmap, const std::string &offs) {
        if (rmap.empty()) return;
        for(RFSystem::RfConnectionMap::const_iterator iMtr(rmap.begin()), 
                eMtr(rmap.end()); iMtr != eMtr; ++iMtr)
            for(RFSystem::RfConnectionList::const_iterator iLtr(iMtr->second.begin()),
                    eLtr(iMtr->second.end()); iLtr != eLtr; ++iLtr)
                ostr<<offs<<*(*iLtr)<<"\n";
        ostr.flush();
    }
}

//---------------------------------------------------------------------------------------
void HwConfigTable::displayConfig(std::ostream &ostr, bool fullDetail) const
{
    RootInitializer &root(RootInitializer::get());

    ostr<<"RFConfigManager: NumHelpers="<<_configHelpers.size()<<", updCount="<<_updCount;
	if (!root.configErrors().empty()) ostr<<" **** Errors detected.";
	ostr <<"\n Detected   == ";
    const char *sep="";
    for(RfSupportMap::const_iterator itr(_registeredInstruments.begin()), 
            etr(_registeredInstruments.end()); itr != etr; ++itr, sep=",") {
        ostr<<sep<<itr->first<<"("<<itr->second.size()<<")";
    }
    ostr<<"\n Configured == "; sep="";
    for(RfSupportMap::const_iterator itr(_configuredInstruments.begin()), 
            etr(_configuredInstruments.end()); itr != etr; ++itr, sep=",") {
        ostr<<sep<<itr->first<<"("<<itr->second.size()<<")";
    }
    int numDigConnects(_digBrickMap.size());
    int numAwgConnects(_awgGenMap.size());
    int numOvldConnects(_interposerMap.size());
    if ((numAwgConnects + numDigConnects + numOvldConnects) == 0)
        ostr<<sep<<" No RfConnectionMap found in config file.";
    else
        ostr<<sep<<" MappedConnections"
            <<": Awg="<<numAwgConnects
            <<", Dig="<<numDigConnects
            <<", Overlaid="<<numOvldConnects;
    ostr<<std::endl;
	if (!root.configErrors().empty()) 
		ostr<<" Errors:"<<root.configErrors()<<std::endl;

    if (fullDetail) {
        ostr<<"   RF Resources:";
        if (root.intrpRsrcId().getMask().any()) ostr<<"\n    "<<root.intrpRsrcId();
        if (root.brickRsrcId().getMask().any()) ostr<<"\n    "<<root.brickRsrcId();
        if (root.portRsrcId().getMask().any())  ostr<<"\n    "<<root.portRsrcId();
        if (root.ovldRsrcId().getMask().any())  ostr<<"\n    "<<root.ovldRsrcId();
        if (root.awgRsrcId().getMask().any())   ostr<<"\n    "<<root.awgRsrcId();
        if (root.digRsrcId().getMask().any())   ostr<<"\n    "<<root.digRsrcId();
        if (root.genRsrcId().getMask().any())   ostr<<"\n    "<<root.genRsrcId();
        if (root.loRsrcId().getMask().any())    ostr<<"\n    "<<root.loRsrcId();
        if (root.rfRsrcId().getMask().any())    ostr<<"\n    "<<root.rfRsrcId();
        if (root.cfgRsrcId().getMask().any())   ostr<<"\n    "<<root.cfgRsrcId();
        ostr<<"\n   Connection details:"<<std::endl;
        printRfConnectionMap(ostr, _awgGenMap,   "    ");
        printRfConnectionMap(ostr, _genBrickMap, "    ");
        printRfConnectionMap(ostr, _loBrickMap,  "    ");
        printRfConnectionMap(ostr, _digBrickMap, "    ");
        printRfConnectionMap(ostr, _interposerMap, "    ");
        printRfConnectionMap(ostr, _genericMap,  "    ");
        printRfConnectionMap(ostr, _awgCalMap,   "    ");
        ostr<<"   Instrument details:";
		for(ConfigHelpers::const_iterator itr(_configHelpers.begin()),
				etr(_configHelpers.end()); itr != etr; ++itr)
			ostr<<"\n    "<<*itr->second;
		ostr<<std::endl;
    }
}

//---------------------------------------------------------------------------------------
const Core::InstrumentList HwConfigTable::getRegisteredInstruments(const Cosmos::PooledString &rt) const
{
	if (rt.empty()) { // Empty type == get all types.
		Core::InstrumentList ilist;
		for(RfSupportMap::const_iterator mitr(_registeredInstruments.begin()),
				metr(_registeredInstruments.end()); mitr != metr; ++mitr) 
			ilist.insert(ilist.end(), mitr->second.begin(), mitr->second.end());
		return ilist;
	}
    RfSupportMap::const_iterator itr(_registeredInstruments.find(rt));
    if (itr != _registeredInstruments.end())
        return itr->second;
    return RootInitializer::get().nullIList();
}

const Core::InstrumentList HwConfigTable::getConfiguredInstruments(const Cosmos::PooledString &rt) const
{
	if (rt.empty()) { // Empty type == get all types.
		Core::InstrumentList ilist;
		for(RfSupportMap::const_iterator mitr(_configuredInstruments.begin()),
				metr(_configuredInstruments.end()); mitr != metr; ++mitr) 
			ilist.insert(ilist.end(), mitr->second.begin(), mitr->second.end());
		return ilist;
	}
    RfSupportMap::const_iterator ftr(_configuredInstruments.find(rt));
    if (ftr != _configuredInstruments.end())
        return ftr->second;
    return RootInitializer::get().nullIList();
}

const HwConfigTable::HelperList HwConfigTable::getRegisteredHelpers(const Cosmos::PooledString &rt) const
{
    HwConfigTable::HelperList hList;
	if (rt.empty()) { // Empty type == get all types.
		for(RfSupportMap::const_iterator mitr(_registeredInstruments.begin()),
				metr(_registeredInstruments.end()); mitr != metr; ++mitr) 
			for(Core::InstrumentList::const_iterator itr(mitr->second.begin()),
					etr(mitr->second.end()); itr != etr; ++itr) {
				ConfigHelpers::const_iterator ctr(_configHelpers.find(*itr));
				if (ctr != _configHelpers.end())
					hList.push_back(ctr->second);
			}
	}
	else {
		RfSupportMap::const_iterator ftr(_registeredInstruments.find(rt));
		if (ftr != _registeredInstruments.end()) 
			for(Core::InstrumentList::const_iterator itr(ftr->second.begin()),
					etr(ftr->second.end()); itr != etr; ++itr) {
				ConfigHelpers::const_iterator ctr(_configHelpers.find(*itr));
				if (ctr != _configHelpers.end())
					hList.push_back(ctr->second);
			}
	}
    return hList;
}

const HwConfigTable::HelperList HwConfigTable::getConfiguredHelpers(const Cosmos::PooledString &rt) const
{
    HwConfigTable::HelperList hList;
	if (rt.empty()) { // Empty type == get all types.
		for(RfSupportMap::const_iterator mitr(_configuredInstruments.begin()),
				metr(_configuredInstruments.end()); mitr != metr; ++mitr) 
			for(Core::InstrumentList::const_iterator itr(mitr->second.begin()),
					etr(mitr->second.end()); itr != etr; ++itr) {
				ConfigHelpers::const_iterator ctr(_configHelpers.find(*itr));
				if (ctr != _configHelpers.end())
					hList.push_back(ctr->second);
			}
	}
	else {
		RfSupportMap::const_iterator ftr(_configuredInstruments.find(rt));
		if (ftr != _configuredInstruments.end()) 
			for(Core::InstrumentList::const_iterator itr(ftr->second.begin()),
					etr(ftr->second.end()); itr != etr; ++itr) {
				ConfigHelpers::const_iterator ctr(_configHelpers.find(*itr));
				if (ctr != _configHelpers.end())
					hList.push_back(ctr->second);
			}
	}
    return hList;
}

bool HwConfigTable::isInConfig(int slotId) const
{
    if (slotId >= 256) return false; // Not a slotId.
    const Core::ResourceItem *rItm(Core::ResourceManager::Reference().findResourceItem(slotId));
    if (!rItm) return false; // Slot not defined for system.
    return isInConfig(rItm->getInstrInfo());
}

bool HwConfigTable::isInConfig(const Core::InstrumentInfo &iInfo) const
{
    return RootInitializer::get().cfgRsrcId().getMask().hasIntersect(iInfo.getRsrcId().getMask());
}

bool HwConfigTable::isInConfig(const Core::ResourceItem &rItm) const
{
    return RootInitializer::get().cfgRsrcId().getMask()[rItm.getRsrcNum()];
}

HwConfigTable::InstrHelper *HwConfigTable::getHelper(const Core::Resource &rsrc) const
{
	ConfigHelpers::const_iterator ftr(_configHelpers.find(rsrc.currInstrumentBase()));
	if (ftr != _configHelpers.end()) return ftr->second;
	return 0;
}

//-----------------------------------------------------------------------------
const RFSystem::RfConnectionList &HwConfigTable::getAwgGenList (const Core::ResourceItem &awg) const
{ // Awg-src to Gen-dest
    RfConnectionMap::const_iterator ftr(_awgGenMap.find(&awg));
    if (ftr != _awgGenMap.end())
        return ftr->second;
    return RootInitializer::get().nullCList();    
}

const RFSystem::RfConnectionList &HwConfigTable::getGenAwgList (const Core::ResourceItem &gen) const
{ // Gen-dest from Awg-src
    RfConnectionMap::const_iterator ftr(_genAwgMap.find(&gen));
    if (ftr != _genAwgMap.end())
        return ftr->second;
    return RootInitializer::get().nullCList();    
}

const RFSystem::RfConnectionList &HwConfigTable::getGenBrickList (const Core::ResourceItem &gen) const
{ // Gen-src to Brick-dest
    RfConnectionMap::const_iterator ftr(_genBrickMap.find(&gen));
    if (ftr != _genBrickMap.end())
        return ftr->second;
    return RootInitializer::get().nullCList();
}

const RFSystem::RfConnectionList &HwConfigTable::getBrickGenList (const Core::ResourceItem &porb) const
{ // Brick-dest from Gen-src
    RootInitializer &root(RootInitializer::get());
    const Core::ResourceItem &brick(root.getSlotRsrcItem(porb));
    RfConnectionMap::const_iterator ftr(_brickGenMap.find(&brick));
    if (ftr != _brickGenMap.end())
        return ftr->second;
    return root.nullCList();
}

const RFSystem::RfConnectionList &HwConfigTable::getLoBrickList (const Core::ResourceItem &lo) const
{ // Lo-src to Brick-dest
    RfConnectionMap::const_iterator ftr(_loBrickMap.find(&lo));
    if (ftr != _loBrickMap.end())
        return ftr->second;
    return RootInitializer::get().nullCList();
}

const RFSystem::RfConnectionList &HwConfigTable::getBrickLoList (const Core::ResourceItem &porb) const
{ // Brick-dest from Lo-src
    RootInitializer &root(RootInitializer::get());
    const Core::ResourceItem &brick(root.getSlotRsrcItem(porb));
    RfConnectionMap::const_iterator ftr(_brickLoMap.find(&brick));
    if (ftr != _brickLoMap.end())
        return ftr->second;
    return root.nullCList();
}

const RFSystem::RfConnectionList &HwConfigTable::getBrickDigList (const Core::ResourceItem &porb) const
{ // Brick-src to Dig-dest
    RootInitializer &root(RootInitializer::get());
    const Core::ResourceItem &brick(root.getSlotRsrcItem(porb));
    RfConnectionMap::const_iterator ftr(_brickDigMap.find(&brick));
    if (ftr != _brickDigMap.end())
        return ftr->second;
    return root.nullCList();
}

const RFSystem::RfConnectionList &HwConfigTable::getDigBrickList (const Core::ResourceItem &dig) const
{ // Dig-dest from Brick-src
    RfConnectionMap::const_iterator ftr(_digBrickMap.find(&dig));
    if (ftr != _digBrickMap.end())
        return ftr->second;
    return RootInitializer::get().nullCList();
}

const RFSystem::RfConnectionList &HwConfigTable::getInterposerList (const Core::ResourceItem &porb) const
{ // Interposer port to overloaded port.
    RfConnectionMap::const_iterator ftr(_interposerMap.find(&porb));
    if (ftr != _interposerMap.end())
        return ftr->second;
    RootInitializer &root(RootInitializer::get());
    const Core::ResourceItem &brick(root.getSlotRsrcItem(porb));
    ftr = _interposerMap.find(&brick);
    if (ftr != _interposerMap.end())
        return ftr->second;
    return RootInitializer::get().nullCList();
}

const RFSystem::RfConnectionList &HwConfigTable::getAwgCalList (const Core::ResourceItem &awg) const
{ // Awg-src to Dig-dest cal connection
    RfConnectionMap::const_iterator ftr(_awgCalMap.find(&awg));
    if (ftr != _awgCalMap.end())
        return ftr->second;
    return RootInitializer::get().nullCList();    
}

const RFSystem::RfConnectionList &HwConfigTable::getDigCalList (const Core::ResourceItem &dig) const
{ // Dig-dest from Awg-src cal connection
    RfConnectionMap::const_iterator ftr(_digCalMap.find(&dig));
    if (ftr != _digCalMap.end())
        return ftr->second;
    return RootInitializer::get().nullCList();
}

//-----------------------------------------------------------------------------
const RfConnection &HwConfigTable::getBrickLoConn(const Core::ResourceItem &porb, const Core::ResourceItem &lo) const
{
    RootInitializer &root(RootInitializer::get());
    const Core::ResourceItem &brick(root.getSlotRsrcItem(porb));
    RfConnectionMap::const_iterator ftr(_brickLoMap.find(&brick));
    if (ftr != _brickLoMap.end()) 
        for(RfConnectionList::const_iterator itr(ftr->second.begin()), etr(ftr->second.end()); itr != etr; ++itr)
            if (&(*itr)->getSrc() == &lo) // Lo is source to the brick - port mixers.
                return *(*itr);
    return root.nullConnection();    
}

const RfConnection &HwConfigTable::getLoBrickConn(const Core::ResourceItem &lo, const Core::ResourceItem &porb) const
{
    RootInitializer &root(RootInitializer::get());
    const Core::ResourceItem &brick(root.getSlotRsrcItem(porb));
    RfConnectionMap::const_iterator ftr(_loBrickMap.find(&lo));
    if (ftr != _loBrickMap.end()) 
        for(RfConnectionList::const_iterator itr(ftr->second.begin()), etr(ftr->second.end()); itr != etr; ++itr)
            if (&(*itr)->getDest() == &brick) // Brick is destination from the Lo
                return *(*itr);
    return root.nullConnection();    
}

const RfConnection &HwConfigTable::getBrickDigConn(const Core::ResourceItem &porb, const Core::ResourceItem &dig) const
{
    RootInitializer &root(RootInitializer::get());
    const Core::ResourceItem &brick(root.getSlotRsrcItem(porb));
    RfConnectionMap::const_iterator ftr(_brickDigMap.find(&brick));
    if (ftr != _brickDigMap.end()) 
        for(RfConnectionList::const_iterator itr(ftr->second.begin()), etr(ftr->second.end()); itr != etr; ++itr)
            if (&(*itr)->getDest() == &dig) // Dig is destination from the Brick-port mixer.
                return *(*itr);
    return root.nullConnection();    
}

const RfConnection &HwConfigTable::getDigBrickConn(const Core::ResourceItem &dig, const Core::ResourceItem &porb) const
{
    RootInitializer &root(RootInitializer::get());
    const Core::ResourceItem &brick(root.getSlotRsrcItem(porb));
    RfConnectionMap::const_iterator ftr(_digBrickMap.find(&dig));
    if (ftr != _digBrickMap.end()) 
        for(RfConnectionList::const_iterator itr(ftr->second.begin()), etr(ftr->second.end()); itr != etr; ++itr)
            if (&(*itr)->getSrc() == &brick) // Brick is source to the Dig.
                return *(*itr);
    return RootInitializer::get().nullConnection();    
}

const RfConnection &HwConfigTable::getBrickGenConn(const Core::ResourceItem &porb, const Core::ResourceItem &gen) const
{
    RootInitializer &root(RootInitializer::get());
    const Core::ResourceItem &brick(root.getSlotRsrcItem(porb));
    RfConnectionMap::const_iterator ftr(_brickGenMap.find(&brick));
    if (ftr != _brickGenMap.end()) 
        for(RfConnectionList::const_iterator itr(ftr->second.begin()), etr(ftr->second.end()); itr != etr; ++itr)
            if (&(*itr)->getSrc() == &gen) // Gen is source to the port.
                return *(*itr);
    return root.nullConnection();    
}

const RfConnection &HwConfigTable::getGenBrickConn(const Core::ResourceItem &gen, const Core::ResourceItem &porb) const
{
    RootInitializer &root(RootInitializer::get());
    const Core::ResourceItem &brick(root.getSlotRsrcItem(porb));
    RfConnectionMap::const_iterator ftr(_genBrickMap.find(&gen));
    if (ftr != _genBrickMap.end()) 
        for(RfConnectionList::const_iterator itr(ftr->second.begin()), etr(ftr->second.end()); itr != etr; ++itr)
            if (&(*itr)->getDest() == &brick) // Brick is destination from the Gen.
                return *(*itr);
    return root.nullConnection();    
}

const RfConnection &HwConfigTable::getGenAwgConn(const Core::ResourceItem &gen, const Core::ResourceItem &awg) const
{
    RfConnectionMap::const_iterator ftr(_genAwgMap.find(&gen));
    if (ftr != _genAwgMap.end()) 
        for(RfConnectionList::const_iterator itr(ftr->second.begin()), etr(ftr->second.end()); itr != etr; ++itr)
            if (&(*itr)->getSrc() == &awg) // Awg is source to the generator.
                return *(*itr);
    return RootInitializer::get().nullConnection();    
}

const RfConnection &HwConfigTable::getAwgGenConn(const Core::ResourceItem &awg, const Core::ResourceItem &gen) const
{
    RfConnectionMap::const_iterator ftr(_awgGenMap.find(&awg));
    if (ftr != _awgGenMap.end()) 
        for(RfConnectionList::const_iterator itr(ftr->second.begin()), etr(ftr->second.end()); itr != etr; ++itr)
            if (&(*itr)->getDest() == &gen) // Gen is destination from the Awg.
                return *(*itr);
    return RootInitializer::get().nullConnection();    
}

const RFSystem::RfConnection &HwConfigTable::getInterposerConn (const Core::ResourceItem &porb, const Core::ResourceItem &port) const
{ // Interposer port to overloaded port.
    RfConnectionMap::const_iterator ftr(_interposerMap.find(&porb));
    if (ftr == _interposerMap.end()) {
		RootInitializer &root(RootInitializer::get());
		const Core::ResourceItem &brick(root.getSlotRsrcItem(porb));
		ftr = _interposerMap.find(&brick);
	}
    if (ftr != _interposerMap.end())
        for(RfConnectionList::const_iterator itr(ftr->second.begin()), etr(ftr->second.end()); itr != etr; ++itr)
            if ((&(*itr)->getDest() == &port) || (&(*itr)->getSrc() == &port))
                return *(*itr);
    return RootInitializer::get().nullConnection();    
}

const RfConnection &HwConfigTable::getAwgCalConn(const Core::ResourceItem &awg, const Core::ResourceItem &xxx) const
{
    RfConnectionMap::const_iterator ftr(_awgCalMap.find(&awg));
    if (ftr != _awgCalMap.end()) 
        for(RfConnectionList::const_iterator itr(ftr->second.begin()), etr(ftr->second.end()); itr != etr; ++itr)
            if (&(*itr)->getDest() == &xxx) // XXX is destination from the Awg.
                return *(*itr);
    return RootInitializer::get().nullConnection();    
}

const RfConnection &HwConfigTable::getDigCalConn(const Core::ResourceItem &dig, const Core::ResourceItem &xxx) const
{
    RfConnectionMap::const_iterator ftr(_digCalMap.find(&dig));
    if (ftr != _digCalMap.end()) 
        for(RfConnectionList::const_iterator itr(ftr->second.begin()), etr(ftr->second.end()); itr != etr; ++itr)
            if (&(*itr)->getSrc() == &xxx) // XXX is source to the digitzer.
                return *(*itr);
    return RootInitializer::get().nullConnection();    
}

//---------------------------------------------------------------------------------------
RFSystem::RfResourceType HwConfigTable::getResourceType(const Core::ResourceItem &ritm) const
{
    // Use configured lookup maps to determine type, this assures it is configured as such.
    RootInitializer &root(RootInitializer::get());
    const Core::ResourceItem &brick(root.getSlotRsrcItem(ritm));
    if (_interposerMap.find(&brick) != _interposerMap.end()) return InterposerRsrcType;
    if (_brickLoMap.find(&brick) != _brickLoMap.end())
        return root.brickRsrcId().getMask()[ritm.getRsrcNum()] ? BrickRsrcType : PortRsrcType;
    if (_loBrickMap.find(&ritm)  != _loBrickMap.end())  return LoRsrcType;
    if (_genBrickMap.find(&ritm) != _genBrickMap.end()) return GenRsrcType;
    if (_awgGenMap.find(&ritm)   != _awgGenMap.end())   return AwgRsrcType;
    if (_digBrickMap.find(&ritm) != _digBrickMap.end()) return DigRsrcType;
    if (_genericMap.find(&ritm)  != _genericMap.end())  return GenericRsrcType;
    if (RootInitializer::get().rfRsrcId().getMask()[ritm.getRsrcNum()])
        return NonConfigureRfRsrcType; // Is RF_Controlable but is not mapped in the current RF config
    return NonRfRsrcType;
}

//---------------------------------------------------------------------------------------
bool HwConfigTable::checkForDup(const RFSystem::RfConnectionMap &connMap, const RfConnection &con, bool chkSrc) 
{
	const Core::ResourceItem &rItm(chkSrc ? con.getSrc() : con.getDest());
    RfConnectionMap::const_iterator fitr(connMap.find(&rItm));
    if (fitr == connMap.end()) return false; //  RsrcItem does not exist in map, cannot be dup.
    for(RfConnectionList::const_iterator itr(fitr->second.begin()),
            etr(fitr->second.end()); itr != etr; ++itr)
        if ((*itr)->isDuplicate(con)) {
            std::cout<<"RFConfig:Duplicate connection detected: "<<con
                     <<std::endl;
            return true;
        }
    return false; 
}

//---------------------------------------------------------------------------------------
void HwConfigTable::addToConfig(const Core::ResourceItem &rItm)
{
	if (rItm.getMask().empty()) return;

    bool found(false);
    Core::Instrument *inst(&rItm.getInstrInfo().getInstr());
    Core::InstrumentList &ilist(_configuredInstruments[_configHelpers[inst]->getConfigType()]);
    for(Core::InstrumentList::const_iterator itr(ilist.begin()), 
            etr(ilist.end()); !found && itr != etr; ++itr) found = (inst == (*itr));
    if (!found) ilist.push_back(inst); // new Instrument, Add to config.

    RootInitializer::get().growConfigGroup(rItm); // Add rsrcItem to configGroup.
}

void HwConfigTable::addToConfig(const RfConnection &con)
{
    addToConfig(con.getSrc());
    addToConfig(con.getDest());
    if (con.isNest())
        for(RfConnectionList::const_iterator itr(con.getNest().begin()), 
                etr(con.getNest().end()); itr != etr; ++itr)
            addToConfig(*(*itr));
}

//---------------------------------------------------------------------------------------
bool HwConfigTable::insertConnection(const RfConnection &con)
{
    RootInitializer &root(RootInitializer::get());
	bool wasRegistered(false);

    ++_updCount;
	if (con.isCal()) { // Awg / Dig cal connection.
		if (root.awgRsrcId().getMask()[con.getSrc().getRsrcNum()] &&
			!checkForDup(_awgCalMap, con)) { // Don't insert duplicates
			addToConfig(con);
			_awgCalMap[&con.getSrc()].push_back(&con);
			wasRegistered = true;
		}
		if (root.digRsrcId().getMask()[con.getDest().getRsrcNum()] &&
			!checkForDup(_digCalMap, con, false)) { // Don't insert duplicates
			addToConfig(con);
			_digCalMap[&con.getDest()].push_back(&con);
			wasRegistered = true;
		}
		return wasRegistered;
	}

    if (root.brickRsrcId().getMask()[con.getSrc().getRsrcNum()] && // Brick -> Dig
		root.digRsrcId().getMask()[con.getDest().getRsrcNum()]) {
		if (!checkForDup(_brickDigMap, con)) { // Don't insert duplicates
			addToConfig(con);
			_brickDigMap[&con.getSrc()].push_back(&con);
			_digBrickMap[&con.getDest()].push_back(&con);
			wasRegistered = true;
		}
		return wasRegistered;
    }

    if (root.awgRsrcId().getMask()[con.getSrc().getRsrcNum()] && // Awg -> Gen
		root.genRsrcId().getMask()[con.getDest().getRsrcNum()]) {
		if (!checkForDup(_awgGenMap, con)) { // Don't insert duplicates
			addToConfig(con);
			_awgGenMap[&con.getSrc()].push_back(&con);
			_genAwgMap[&con.getDest()].push_back(&con);
			wasRegistered = true;
		}
		return wasRegistered;
	}

    // Check Lo before Gen. Lo's may also be Gen's.
    if (root.loRsrcId().getMask()[con.getSrc().getRsrcNum()] && // Lo -> Brick
        root.brickRsrcId().getMask()[con.getDest().getRsrcNum()]) {
		if (!checkForDup(_loBrickMap, con)) { // Don't insert duplicates
			addToConfig(con);
			_loBrickMap[&con.getSrc()].push_back(&con);
			_brickLoMap[&con.getDest()].push_back(&con);
			wasRegistered = true;
		}
		return wasRegistered;
    }

    if (root.genRsrcId().getMask()[con.getSrc().getRsrcNum()] && // Gen -> Brick
        root.brickRsrcId().getMask()[con.getDest().getRsrcNum()]) {
		if (!checkForDup(_genBrickMap, con)) { // Don't insert duplicates
			addToConfig(con);
			_genBrickMap[&con.getSrc()].push_back(&con);
			_brickGenMap[&con.getDest()].push_back(&con);
			wasRegistered = true;
		}
		return wasRegistered;
    }

    if (root.intrpRsrcId().getMask()[con.getSrc().getRsrcNum()] && // InterposerPort->BrickPort
		root.portRsrcId().getMask()[con.getDest().getRsrcNum()]) {
		if (!checkForDup(_interposerMap, con)) { // Don't insert duplicates
			addToConfig(con);
			_interposerMap[&con.getSrc()].push_back(&con);
			wasRegistered = true;
		}
		return wasRegistered;
    }

	if (con.getSrc().getMask().empty() && // Null -> Dig == must be non-existent brick reference.
		root.digRsrcId().getMask()[con.getDest().getRsrcNum()]) {
		if (!checkForDup(_digBrickMap, con, false)) { // Don't insert duplicates
			addToConfig(con);
			_digBrickMap[&con.getDest()].push_back(&con);
			wasRegistered = true;
		}
		return wasRegistered;
    }

    if (root.awgRsrcId().getMask()[con.getSrc().getRsrcNum()] && // Awg -> Null == must be non-existent Gen reference.
		con.getDest().getMask().empty()) {
		if (!checkForDup(_awgGenMap, con)) { // Don't insert duplicates
			addToConfig(con);
			_awgGenMap[&con.getSrc()].push_back(&con);
			wasRegistered = true;
		}
		return wasRegistered;
    }

    // Non expected connection type. Capture it as generic.
    if (root.rfRsrcId().getMask()[con.getSrc().getRsrcNum()]) {
        _genericMap[&con.getSrc()].push_back(&con);
		wasRegistered = true;
    }
    if (root.rfRsrcId().getMask()[con.getDest().getRsrcNum()]) {
        _genericMap[&con.getDest()].push_back(&con);
		wasRegistered = true;
    }
	return wasRegistered;// Return indication that connection was not registered.
}

bool HwConfigTable::findAndReplace (RfConnectionMap &connMap, const RfConnection *newCon, const RfConnection *priorCon)
{
	bool wasReplaced(false);
    for(RfConnectionMap::iterator itr(connMap.begin()), etr(connMap.end()); itr != etr; ++itr)
		for(unsigned int i(0); i < itr->second.size(); ++i)
			if (itr->second[i] == priorCon) {
				itr->second[i] = newCon;
				wasReplaced = true;
			}
	return wasReplaced;
}

void HwConfigTable::registerInstrument(InstrHelper &hlpr)
{
    Core::Instrument &instr(hlpr.getInstrInfo().getInstr());
    _registeredInstruments[hlpr.getConfigType()].push_back(&instr);
    _configHelpers[&instr] = &hlpr;
}

//---------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------
namespace {
    const Cosmos::PooledString psBRICK("BRICK");
    const Cosmos::PooledString psGEN("GEN");
    const Cosmos::PooledString psAWG("AWG");
    const Cosmos::PooledString psDIG("DIG");
    const Cosmos::PooledString psLO("LO");
	// For connection type (Coax types).
	const Cosmos::PooledString psUSER("USER");
}

//---------------------------------------------------------------------------------------
HwConfigTable::InstrHelper::InstrHelper(const Core::InstrumentInfo &i, const Cosmos::PooledString &t, int devId):
    _iInfo(i), _cfgType(t), _cfgId(devId)
{
    HwConfigTable::get().registerInstrument(*this);
}

HwConfigTable::InstrHelper::~InstrHelper()
{
}

void HwConfigTable::InstrHelper::setConfigId(int id)
{
    _cfgId = id;
}

// Main construction method used during RfConnectionMap processing.
bool HwConfigTable::InstrHelper::registerConn(const RfConnection *con)
{
    if (!con) return false;
	if (con->getSrc().getMask().empty() && con->getDest().getMask().empty()) {
		std::cerr<<"Null RfConnection connection:"<<*con<<std::endl;
		return false;
	}

	if (HwConfigTable::get().insertConnection(*con)) 
		return true;

	// Not expected connection.
	std::cout<<"Unhandled connection:"<<*con
			 <<std::endl;
    return false; // Return indication that connection was not registered.
}

bool HwConfigTable::InstrHelper::replaceConn(const RfConnection *con, const RfConnection *old)
{
    if (!old) {
		std::cerr<<"Null old connection cannot be replaced."<<std::endl;
		return false;
	}
    if (!con) {
		std::cerr<<"Null connection cannot be used for replacement."<<std::endl;
		return false;
	}
	if (con->getSrc().getMask().empty() || con->getDest().getMask().empty()) {
		std::cerr<<"Partial RfConnection can not be used for replacement: "<<*con<<std::endl;
		return false;
	}
	if ((con->getSrc().getMask()  != old->getSrc().getMask()) ||
		(con->getDest().getMask() != old->getDest().getMask())) {
		std::cerr<<"Non-matching RfConnection can not be used for replacement: "<<*con<<std::endl;
		return false;
	}

    RootInitializer &root(RootInitializer::get());
	HwConfigTable &tbl(HwConfigTable::get());
	bool wasReplaced(false);
	if (root.awgRsrcId().getMask()[con->getSrc().getRsrcNum()]) {
		wasReplaced |= tbl.findAndReplace(tbl._awgGenMap,   con, old);
		wasReplaced |= tbl.findAndReplace(tbl._genAwgMap,   con, old);
		wasReplaced |= tbl.findAndReplace(tbl._awgCalMap,   con, old);
	}
	if (root.loRsrcId().getMask()[con->getSrc().getRsrcNum()]) {
		wasReplaced |= tbl.findAndReplace(tbl._loBrickMap,  con, old);
		wasReplaced |= tbl.findAndReplace(tbl._brickLoMap,  con, old);
	}
	if (root.genRsrcId().getMask()[con->getSrc().getRsrcNum()]) {
		wasReplaced |= tbl.findAndReplace(tbl._genBrickMap, con, old);
		wasReplaced |= tbl.findAndReplace(tbl._brickGenMap, con, old);
	}
	if (root.digRsrcId().getMask()[con->getDest().getRsrcNum()]) {
		wasReplaced |= tbl.findAndReplace(tbl._brickDigMap, con, old);
		wasReplaced |= tbl.findAndReplace(tbl._digBrickMap, con, old);
		wasReplaced |= tbl.findAndReplace(tbl._digCalMap,   con, old);
	}
	wasReplaced |= tbl.findAndReplace(tbl._genericMap,  con, old);

    if (wasReplaced) ++tbl._updCount;

	return wasReplaced;
}

namespace {
	void growCList(RFSystem::RfConnectionList &cLst, const Core::ResourceItem &dst, const RFSystem::RfConnectionList &rLst) {
		for(unsigned int i(0); i < rLst.size(); ++i) 
			if (rLst[i]->getDest().getRsrcNum() == dst.getRsrcNum()) {
				bool dup(false);
				for(unsigned int j(0); !dup && (j < cLst.size()); ++j) 
					if (cLst[j] == rLst[i]) dup = true;
				if (!dup)
					cLst.push_back(rLst[i]);
			}

	}
}

RFSystem::RfConnectionList HwConfigTable::InstrHelper::findExisting(const Core::ResourceItem &src, const Core::ResourceItem &dst)
{
    RootInitializer &root(RootInitializer::get());
	HwConfigTable &hwTbl(HwConfigTable::get());
	RFSystem::RfConnectionList cLst;
	if (!root.cfgRsrcId().getMask()[src.getRsrcNum()]) return cLst;
	if (!root.cfgRsrcId().getMask()[dst.getRsrcNum()]) return cLst;

	if (root.awgRsrcId().getMask()[src.getRsrcNum()]) {
		if (root.genRsrcId().getMask()[dst.getRsrcNum()]) 
			growCList(cLst, dst, hwTbl.getAwgGenList(src));
		if (root.digRsrcId().getMask()[dst.getRsrcNum()]) 
			growCList(cLst, dst, hwTbl.getAwgCalList(src));
	} else if (root.loRsrcId().getMask()[src.getRsrcNum()]) 
		growCList(cLst, dst, hwTbl.getLoBrickList(src));
	else if (root.genRsrcId().getMask()[src.getRsrcNum()]) 
		growCList(cLst, dst, hwTbl.getGenBrickList(src));
	else if (root.brickRsrcId().getMask()[src.getRsrcNum()]) 
		growCList(cLst, dst, hwTbl.getBrickDigList(src));
	// FIXME add interposer

	return cLst;
}

void HwConfigTable::InstrHelper::finalizeConfig()
{
	HwConfigTable &hwTbl(HwConfigTable::get());
	if (_cfgId >= 0) return; // Already have ID set.  Assume it was done correctly.
	if (!hwTbl.isInConfig(getInstrInfo())) {
		if (_cfgId >= 0) _cfgId = -2;
		return;
	}
	const HelperList hList(hwTbl.getConfiguredHelpers(_cfgType));
	int lastId(0);
	for(unsigned int i(0); i < hList.size(); ++i) 
		if (lastId < hList[i]->getConfigTypeId()) 
			lastId = hList[i]->getConfigTypeId();
	_cfgId = lastId+1;
}

const Core::ResourceItem &HwConfigTable::InstrHelper::getSlotRsrcItem(const Core::InstrumentInfo &iInfo) const
{
	return RootInitializer::get().getSlotRsrcItem(iInfo);
}

const Cosmos::PooledString &HwConfigTable::InstrHelper::getConnectionType(const RfConnection &rcon, bool isSrc)
{
    RootInitializer &root(RootInitializer::get());
	int hwRsrc((isSrc ? rcon.getSrc() : rcon.getDest()).getRsrcNum());
	return root.userCoaxRsrcId().getMask()[hwRsrc] ? psUSER : Cosmos::PooledString::nullStr();
}

const char* HwConfigTable::InstrHelper::caselessCompare(const char *str, const char *tag) const
{
	if (!str || !tag) return 0; // Crash protect.
	char c, m;
	const char *sPtr(str), *tPtr(tag);
	while(((m = tolower(*tPtr++)) != 0) && ((c = tolower(*sPtr++)) != 0) && (c == m));
	if ((m == 0) && (c != 0)) return sPtr; // Must consume all of tag string for find.
	return 0;
}

const char* HwConfigTable::InstrHelper::caselessFind(const char *str, const char *tag) const
{
	if (!str || !tag) return 0; // Crash protect.
	char c = 0, m = 0;
	for(const char *cPtr(str); *cPtr != 0; ++cPtr) {
		const char *sPtr(cPtr), *tPtr(tag); // Restart on next character in str.
		while(((m = tolower(*tPtr++)) != 0) && ((c = tolower(*sPtr++)) != 0) && (c == m));
		if ((m == 0) && (c != 0)) return sPtr; // Must consume all of tag string for find.
	}
	return 0; // No match found.
}

namespace LTXC { 
    namespace RFSystem {
        std::ostream &operator<<(std::ostream &ostr, HwConfigTable::InstrHelper const &rhs) {
            HwConfigTable &tbl(HwConfigTable::get());              
			ostr<<(tbl.isInConfig(rhs.getInstrInfo())?"RfConfig: ":"NonConfig-RfCapable: ")
				<<rhs.getConfigType();
			if (rhs.getConfigTypeId() != -1) ostr<<rhs.getConfigTypeId();
			ostr<<" == "<<rhs.getInstrInfo();
            return ostr;
        }
	}
}

//---------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------
HwConfigTable::Manager::Manager():
    Cosmos::CapFactory("RfConfigManager")
{
}

HwConfigTable::Manager::~Manager()
{
}

const Cosmos::CapImpl::DriverDesc &HwConfigTable::Manager::getDescription() const 
{
    static Cosmos::CapImpl::DriverDesc myDesc("\
RfConfigManager: Validates system Rf configuration at process startup time.");
    return myDesc;
}

namespace {
    bool caselessTag(const char* sptr, const char *tag) {
        char c, m;
        while(((c = tolower(*sptr++)) != 0) && ((m = *tag++) != 0) && (c == m));
        // Must consume all of tag string and end in a close bracket.
        return (m == 0) && (c == ']');
    }

    // For U1909 early TPRA support, must force HwConfigTable to be created at loadtime.
    HwConfigTable &tpraForceIt(HwConfigTable::get()); // Remove in 2109 release 
}

void HwConfigTable::Manager::doInit(Cosmos::CapContext&)
{
    HwConfigTable &tbl(HwConfigTable::get());  
    if (tbl._updCount != 0) return; // Only perform once at startup time.
    tbl._updCount++;

    RootInitializer &root(RootInitializer::get());
    root.gatherRfResources();

    for(RfSupportMap::const_iterator itr(tbl._registeredInstruments.begin()), 
            etr(tbl._registeredInstruments.end()); itr != etr; ++itr)
        tbl._registeredTypes.push_back(itr->first);  // Record each unique type of instrument.

    // Before doing anything, have all helpers initialize themselves.
    for(ConfigHelpers::const_iterator itr(tbl._configHelpers.begin()), etr(tbl._configHelpers.end()); itr != etr; ++itr)
        itr->second->initializeConfig();

    bool badConfig(false);
    int goodLines(0);
    std::ifstream configFile(LTXC::CommonSys::ConfigParser::getConfigFile().cString());
    if (configFile) {
        std::vector<std::string> oldMapData;
        std::vector<std::string> badParseData;
        std::vector<std::string> missHwData;
        std::vector<std::string> noParseData;
        bool processedNewMap(false);
        char buff[4096];
        enum { ANY, RfConMapN, RfConMapO, Done } state(ANY);
        while (configFile.getline(buff, sizeof(buff))) {
            char c, *linePtr(buff);
            while (((c = *linePtr++) != 0) && isspace(c));
            if (c == 0) continue;
            char nc = *linePtr;
            if (nc == 0) continue;
            if ((c == ';') || ((c == '-') && (nc == '-')))
                continue; // Skip complete comment lines, either format.

            if (c == '[') {
                if      (caselessTag(linePtr,"rfconnectionmap"))   state = RfConMapN;
                else if (caselessTag(linePtr,"rf_connection_map")) state = RfConMapO;
                else state = ANY;
                continue;
            }
            if (state == RfConMapN) {
                processedNewMap = true;
                linePtr--;
				bool noParse(true), badLine(false);
                std::string line(linePtr);
                for(ConfigHelpers::const_iterator itr(tbl._configHelpers.begin()), 
                        etr(tbl._configHelpers.end()); itr != etr; ++itr) {
					InstrHelper::ParseState pstat(itr->second->parseConfig(line));
					if (pstat != InstrHelper::NotMine) {
						noParse = false; // Line is recognised.
						if (pstat == InstrHelper::ParseOk) ++goodLines; // Count good lines.
						else if (!badLine) {
							badLine = true; 
							if (pstat == InstrHelper::MissingHardware) missHwData.push_back(line);
							else if (pstat == InstrHelper::BadParse) badParseData.push_back(line);
						}
					}
				}
				if (noParse) 
					for(ConfigHelpers::const_iterator itr(tbl._configHelpers.begin()), 
							etr(tbl._configHelpers.end()); noParse && itr != etr; ++itr) 
						noParse = !itr->second->isValidConfigString(line);
				if (noParse) noParseData.push_back(line);
            }
            else if (state == RfConMapO) {
                linePtr--;
                oldMapData.push_back(linePtr); // Save old map data incase it is all we have.
            }
        }
        if (!oldMapData.empty()) {
            if (processedNewMap)
                std::cerr<<"RFConfigManager: Using unison_config [RFConnectionMap] information,"
                         <<" ignoring old format [RF_Connection_Map]"
						 <<"\n file: "<<LTXC::CommonSys::ConfigParser::getConfigFile()
                         <<std::endl;
            else // All we have is old data. Process it.
                for(unsigned int i(0); i < oldMapData.size(); ++i) {
					const std::string &line(oldMapData[i]);
					bool noParse(true), badLine(false);					
                    for(ConfigHelpers::const_iterator itr(tbl._configHelpers.begin()), 
                            etr(tbl._configHelpers.end()); itr != etr; ++itr) {
						InstrHelper::ParseState pstat(itr->second->parseConfig(line));
						if (pstat != InstrHelper::NotMine) {
							noParse = false; // Line is recognised.
							if (pstat == InstrHelper::ParseOk) ++goodLines;
							else if (!badLine) {
								badLine = true; 
								if (pstat == InstrHelper::MissingHardware) missHwData.push_back(line);
								else if (pstat == InstrHelper::BadParse) badParseData.push_back(line);
							}
						}
					}
					if (noParse) 
						for(ConfigHelpers::const_iterator itr(tbl._configHelpers.begin()), 
								etr(tbl._configHelpers.end()); noParse && itr != etr; ++itr) 
							noParse = !itr->second->isValidConfigString(line);
					if (noParse) noParseData.push_back(line);
				}
		}
		if (!badParseData.empty() || !noParseData.empty() || !missHwData.empty()) {
			if (!goodLines) badConfig = true; // If we had some good lines, let system config.
			std::stringstream ostr;
			ostr<<"******************************************************************************"
				<<"\nRFConfigManager: Error parsing pwrup/unison_config [RFConnectionMap] information:"
				<<"\n file: "<<LTXC::CommonSys::ConfigParser::getConfigFile()
				<<std::endl;
			for(unsigned int i(0); i < badParseData.size(); ++i) 
				ostr<<"  *****BadParse: "<<badParseData[i]<<std::endl;
			for(unsigned int i(0); i < missHwData.size(); ++i) 
				ostr<<"  ****MissingHw: "<<missHwData[i]<<std::endl;
			for(unsigned int i(0); i < noParseData.size(); ++i) 
				ostr<<"  *Unrecognized: "<<noParseData[i]<<std::endl;
			root.accumError(ostr.str());
			std::cerr<<"\n"<<ostr.str()<<std::endl;
		}
	}

	std::stringstream errMsgs;
	if (!badConfig) {
                root.gatherRfResources(); // Regather after parseConfig

		// Done with parse, have all helpers add any additional dependencies.
		for(ConfigHelpers::const_iterator itr(tbl._configHelpers.begin()), etr(tbl._configHelpers.end()); itr != etr; ++itr)
			itr->second->addDependencies();

                root.gatherRfResources(); // Regather after addDependencies

		// Done with dependencies, have all helpers finalize the config.
		for(ConfigHelpers::const_iterator itr(tbl._configHelpers.begin()), etr(tbl._configHelpers.end()); itr != etr; ++itr)
			itr->second->finalizeConfig();

		// All finalized, validateConfig
		for(ConfigHelpers::const_iterator itr(tbl._configHelpers.begin()), etr(tbl._configHelpers.end()); itr != etr; ++itr)
			badConfig |= itr->second->validateConfig(errMsgs);
	}

	// Look for collisions in the configId.
	if (goodLines != 0) {
		for(RfSupportMap::const_iterator iRItr(tbl._configuredInstruments.begin()), 
				eRItr(tbl._configuredInstruments.end()); iRItr != eRItr; ++iRItr) {
			Cosmos::BitMask usedIds, collisionSlots;
			for(Core::InstrumentList::const_iterator iILtr(iRItr->second.begin()),
					eILtr(iRItr->second.end()); iILtr != eILtr; ++iILtr) {
				int slot((*iILtr)->getSlotId());
				int id(tbl._configHelpers[(*iILtr)]->getConfigTypeId());
				if (id > 0) {
					if (!usedIds[id]) usedIds += id;
					else collisionSlots += slot;
				}
			}
			if (collisionSlots.any()) {
				badConfig = true;
				errMsgs<<"RFSystem::"<<iRItr->first
					   <<" RFConfig detected id collisions on slots:"<<collisionSlots
					   <<std::endl;
			}
		}
	}

	if (badConfig)
		root.accumError(errMsgs.str());

	if (goodLines != 0) {
		RfSupportMap::const_iterator btr(tbl._configuredInstruments.find(psBRICK));
		if (btr != tbl._configuredInstruments.end()) // For all configured bricks.
			for(Core::InstrumentList::const_iterator iILtr(btr->second.begin()),
					eILtr(btr->second.end()); iILtr != eILtr; ++iILtr) {
				Cosmos::BitMask pMsk((*iILtr)->getRsrcId().getMask());
				pMsk &= root.portRsrcId().getMask();
				root.growConfigGroup(pMsk); // Add Ports to RF Config Group
			}

		// Now fill in the configTypes list for quick lookups.
		for(RfSupportMap::const_iterator itr(tbl._configuredInstruments.begin()), 
				etr(tbl._configuredInstruments.end()); itr != etr; ++itr) 
			tbl._configuredTypes.push_back(itr->first);  // Record each unique type of instrument.

	}
    root.gatherRfResources(); // Regather after the full sequence.
    if (root.getDebugFlags() != 0)
        tbl.displayConfig(std::cout, true);
}

//---------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------
const RfConnection &RfConnection::getNullConnection()
{
    return RootInitializer::get().nullConnection();
}

const RFSystem::AttributeMap &RfConnection::getNullAttributeMap()
{
    return RootInitializer::get().nullAtMap();
}

RfConnection::RfConnection(const Core::ResourceItem &s, const Core::ResourceItem &d, const RFSystem::AttributeMap &a, bool c):
    _isCal(c), _src(s), _dest(d), _attributes(a)
{
}

RfConnection::~RfConnection()
{
}

bool RfConnection::isDuplicate(const RfConnection &rhs) const 
{
    if (this == &rhs) return true;
    if (&getSrc()                != &rhs.getSrc())  return false;
    if (&getDest()               != &rhs.getDest()) return false;
    if (isCal()                  !=  rhs.isCal())   return false;
    if (isNest()                 !=  rhs.isNest())  return false;
    if (getConnectionSequence().size() != rhs.getConnectionSequence().size()) return false;
    if (getAttributes().size()   !=  rhs.getAttributes().size())  return false;
    if (isNest()) 
        if (getNest().size()     != rhs.getNest().size())         return false;

    // Sizes all match, deep check the lists.
    if (getConnectionSequence() != rhs.getConnectionSequence()) return false;
    if (getAttributes()         != rhs.getAttributes())         return false;
    if (isNest()) {
        if (getNest().size() != rhs.getNest().size()) return false;
        for(unsigned int i(0); i<getNest().size(); ++i) 
            if (!getNest()[i]->isDuplicate(*rhs.getNest()[i])) return false;
    }
    return true; // If we get here, the rhs is a duplicate to our data.
}

bool RfConnection::isNull() const 
{
    return this == &RootInitializer::get().nullConnection();
}

const RFSystem::RfConnectionList &RfConnection::getNest() const
{
    return RootInitializer::get().nullCList();
}

const RFSystem::PooledStringList &RfConnection::getConnectionSequence() const
{
    return RootInitializer::get().nullPList();
}

const RFSystem::AttributeValues &RfConnection::getAttribute(const Cosmos::PooledString &tok) const 
{
    RFSystem::AttributeMap::const_iterator ftr(_attributes.find(tok));
    if (ftr != _attributes.end())
        return ftr->second;
    return RootInitializer::get().nullAtVal();
}

namespace {
    const char* getRfRsrcTypeName(const Core::ResourceItem &id) {
		RFSystem::RfResourceType t(HwConfigTable::get().getResourceType(id));
        switch(t) {
        case RFSystem::NonRfRsrcType: return "NonRF";
        case RFSystem::PortRsrcType:  
			if (RootInitializer::get().ovldRsrcId().getMask()[id.getRsrcNum()]) return "OverlaidPort";
			return "Port";
        case RFSystem::BrickRsrcType: return "Brick";
        case RFSystem::GenRsrcType:   return "Gen";
        case RFSystem::AwgRsrcType:   return "Awg";
        case RFSystem::DigRsrcType:   return "Dig";
        case RFSystem::LoRsrcType:    return "Lo";
        case RFSystem::InterposerRsrcType: return "Interposer";
        case RFSystem::GenericRsrcType: return "Generic";
        case RFSystem::NonConfigureRfRsrcType: return "NonConfigRf";
        default: return "Unknw";
        }
    }
}

namespace LTXC { 
    namespace RFSystem {
        std::ostream &operator<<(std::ostream &ostr, RfConnection const &rhs) {
            const char *sep="";
            ostr<<getRfRsrcTypeName(rhs.getSrc())
                <<":Rsrc["<<rhs.getSrc().getRsrcNum()
                <<"] to "
                <<getRfRsrcTypeName(rhs.getDest())
                <<":Rsrc["<<rhs.getDest().getRsrcNum()
                <<"]";
            if (rhs.isNest()) ostr<<" == Nest("<<rhs.getNest().size()<<")";
            const PooledStringList &seq(rhs.getConnectionSequence());
            if (!seq.empty()) {
                ostr<<", Seq="; sep="";
                for(PooledStringList::const_iterator itr(seq.begin()),
                        etr(seq.end()); itr != etr; ++itr, sep=",") 
                    ostr<<sep<<*itr;
            }
            const AttributeMap &atmap(rhs.getAttributes());
            if (!atmap.empty()) {
                ostr<<", Atts="; sep=" ";
                for(AttributeMap::const_iterator iMtr(atmap.begin()),
                        eMtr(atmap.end()); iMtr != eMtr; ++iMtr, sep="; ") {
                    ostr<<sep<<iMtr->first<<"="; sep="";
                    for(AttributeValues::const_iterator iVtr(iMtr->second.begin()),
                            eVtr(iMtr->second.end()); iVtr != eVtr; ++iVtr, sep=",") 
                        ostr<<sep<<*iVtr;
                }
            }
            return ostr;
        }
    }
}

//---------------------------------------------------------------------------------------
RfConnectionSequence::RfConnectionSequence(const Core::ResourceItem &s, const Core::ResourceItem &d, 
                                           const PooledStringList &p, const AttributeMap &a, bool c):
    RfConnection(s,d,a,c), _connSeq(p)
{
}

RfConnectionSequence::~RfConnectionSequence()
{
}

RfConnectionNest::RfConnectionNest(const Core::ResourceItem &s, const Core::ResourceItem &d, 
                                   const RFSystem::RfConnectionList &n, const RFSystem::AttributeMap &a, bool c):
    RfConnection(s,d,a,c), _nest(n)
{
}

RfConnectionNest::~RfConnectionNest()
{
}

//---------------------------------------------------------------------------------------
//---------------------------------------------------------------------------
RfBrickConfigHelper::RfBrickConfigHelper(const Core::InstrumentInfo &iInfo):
    InstrHelper(iInfo, psBRICK, RootInitializer::get().determineBrickId(iInfo.getSlotId()))
{
}

RfBrickConfigHelper::~RfBrickConfigHelper()
{
}

void RfBrickConfigHelper::addSystemLoDependency()
{
    RootInitializer &root(RootInitializer::get());
    HwConfigTable &rfTbl(HwConfigTable::get());
    const Core::ResourceItem &myRItm(root.getSlotRsrcItem(getInstrInfo()));

    if (rfTbl.getBrickLoList(myRItm).empty()) { // No LO yet, check registered LO list.
        const HwConfigTable::HelperList lList(rfTbl.getRegisteredHelpers(psLO));
		if (!lList.empty())
			registerConn(new RfConnection(root.getSlotRsrcItem(lList.front()->getInstrInfo()), myRItm));
    }
    if (rfTbl.getBrickLoList(myRItm).empty()) 
        std::cout<<"****Warning: No LO generator detected for:"<<getInstrInfo()
                 <<std::endl;
}

bool RfBrickConfigHelper::isValidConfigString(const std::string &rfStr) 
{
	const char* cptr(caselessCompare(rfStr.c_str(), "rf32msb"));
	if (!cptr) return false; // Not a gen item.
	if (!isdigit(*cptr++)) return false;
	if (*cptr++ != '_') return false;
	if (tolower(*cptr++) != 'j') return false;
	if (!isdigit(*cptr++)) return false;
	char c;
	while(isdigit(c = *cptr++));
	while((c != 0) && (c != '=') && isspace(c)) c = *cptr++;
	if (c != '=') return false;
	return true; // Valid rfmsb#_j# = xxx string.
}

RfBrickConfigHelper::ParseState RfBrickConfigHelper::parseConfig(const std::string &rfStr) 
{
	const char* cptr(caselessCompare(rfStr.c_str(), "rf32msb"));
	if (!cptr) return NotMine; // Not a brick item.
	if (*cptr++ != ('0'+getConfigTypeId())) return NotMine; // Not our Id item.

	if (        *cptr++  != '_') return BadParse;
	if (tolower(*cptr++) != 'j') return BadParse;
	char c;
	if (!isdigit(c = *cptr++))   return BadParse;
	unsigned int jnum(c-'0');
	for(; isdigit(c = *cptr++); jnum += c-'0') jnum *= 10;
	std::string msbStr(rfStr.substr(0, (int)(cptr-rfStr.c_str()-1)));
	while((c != 0) && (c != '=') && isspace(c)) c = *cptr++;
	if (c != '=') return BadParse;

	std::string rsrcName;
	while(((c = *cptr++) != 0) && isspace(c));
	for(; isprint(c) && !isspace(c) && (c != ';'); c = *cptr++) rsrcName += c;
	Core::Resource rsrc(rsrcName);
	InstrHelper *digCfg(HwConfigTable::get().getHelper(rsrc));
	if (digCfg && (digCfg->getConfigType() == psDIG) && rsrc.isSingle()) {
		// We have parsed a valid Brick to Dig Connection.
		AttributeMap atMap;
		PooledStringList plist;
		plist.push_back(Cosmos::PooledString(msbStr.c_str()));
		plist.push_back(Cosmos::PooledString(rsrcName.c_str()));
		const Core::ResourceItem &src(translateConnectionRsrcItem(getSlotRsrcItem(getInstrInfo()),msbStr,atMap));
		const Core::ResourceItem &dst(digCfg->translateConnectionRsrcItem(rsrc.getFirstResourceItem(),rsrcName,atMap));
		registerConn(new RFSystem::RfConnectionSequence(src,dst,plist,atMap));
		return ParseOk;
	}
	return MissingHardware;
}

//---------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------
RfGenConfigHelper::RfGenConfigHelper(const Core::InstrumentInfo &iInfo, int devId):
    InstrHelper(iInfo, psGEN, devId)
{
}

RfGenConfigHelper::~RfGenConfigHelper()
{
}

bool RfGenConfigHelper::isValidConfigString(const std::string &rfStr)
{
    const char* cptr(caselessCompare(rfStr.c_str(), "rfgen"));
    if (!cptr) return false; // Not a gen item.
    if (!isdigit(*cptr++)) return false;
    if (*cptr++ != '_') return false;
	char c, inC(toupper(*cptr++));
    if ((inC != 'I') && (inC != 'Q')) return false;
    while(((c = *cptr++) != 0) && (c != '=') && isspace(c)); 
    if (c != '=') return false;
	return true; // Valid generator = xxx string.
}

RfGenConfigHelper::ParseState RfGenConfigHelper::parseConfig(const std::string &rfStr)
{
    const char* cptr(caselessCompare(rfStr.c_str(), "rfgen"));
    if (!cptr) return NotMine; // Not a gen item.
    if (*cptr++ != ('0'+getConfigTypeId())) return NotMine; // Not our Id item.

    char c, inC;
    if (        *cptr++ != '_') return BadParse;
    if (!(((inC = toupper(*cptr++)) == 'I') || (inC == 'Q'))) return BadParse;
	std::string genStr(rfStr.substr(0, (int)(cptr-rfStr.c_str())));
    while(((c = *cptr++) != 0) && (c != '=') && isspace(c)); 
    if (c != '=') return BadParse;

	std::string rsrcName;
	while(((c = *cptr++) != 0) && isspace(c));
	for(; isprint(c) && !isspace(c) && (c != ';'); c = *cptr++) rsrcName += c;
	Core::Resource rsrc(rsrcName);
	InstrHelper *awgCfg(HwConfigTable::get().getHelper(rsrc));
	if (awgCfg && (awgCfg->getConfigType() == psAWG) && rsrc.isSingle()) { 
		// We have parsed a valid Awg to Gen RFConnection.
		AttributeMap atMap;
		PooledStringList plist;
		plist.push_back(Cosmos::PooledString(rsrcName.c_str()));
		plist.push_back(Cosmos::PooledString(genStr.c_str()));
		const Core::ResourceItem &src(awgCfg->translateConnectionRsrcItem(rsrc.getFirstResourceItem(),rsrcName,atMap));
		const Core::ResourceItem &dst(translateConnectionRsrcItem(getSlotRsrcItem(getInstrInfo()),genStr,atMap));
		registerConn(new RfConnectionSequence(src,dst,plist,atMap)); // Make new connection.
		awgCfg->setConfigId(getConfigTypeId()); // Set AWG configID to match the Generator ID.
		return ParseOk;
	}
	return MissingHardware;
}

//---------------------------------------------------------------------------------------
RfAwgCalConfigHelper::RfAwgCalConfigHelper(const Core::InstrumentInfo &iInfo, const Cosmos::PooledString &pName):
    InstrHelper(iInfo, psAWG), _calParseName(pName),
	_myName(Cosmos::PooledString((pName.cString()+std::to_string(iInfo.getSlotId())+"_J1").c_str()))
{
}

RfAwgCalConfigHelper::~RfAwgCalConfigHelper()
{
}

bool RfAwgCalConfigHelper::isValidConfigString(const std::string &rfStr)
{
    const char* cptr(caselessCompare(rfStr.c_str(), _calParseName.cString()));
    if (!cptr) return false; // Not an AwgCal entry.
	char c;
    while (isdigit(c = *cptr++));
    if (c                != '_') return false; // default is exactly _J1 for the cal connection.
    if (tolower(*cptr++) != 'j') return false; //  Anything else needs a specialization.
    if (*cptr++          != '1') return false; 
    while(((c = *cptr++) != 0) && (c != '=') && isspace(c)); 
    if (c != '=') return false;
	return true; // Valid AWG#_J1 = xxx string.
}

RfAwgCalConfigHelper::ParseState RfAwgCalConfigHelper::parseConfig(const std::string &rfStr)
{
    const char* cptr(caselessCompare(rfStr.c_str(), _myName.cString()));
    if (!cptr) return NotMine; // Not a gen item.

	char c;
    while(((c = *cptr++) != 0) && (c != '=') && isspace(c)); 
    if (c != '=') return BadParse;

	std::string digStr;
	while(((c = *cptr++) != 0) && isspace(c));
	for(; isprint(c) && !isspace(c) && (c != ';'); c = *cptr++) digStr += c;
	Core::Resource digRsrc(digStr);
	InstrHelper *digCfg(HwConfigTable::get().getHelper(digRsrc));
	if (digCfg && (digCfg->getConfigType() == psDIG)) { 
		// We have parsed a valid Awg to Dig cal Connection.
		AttributeMap atMap;
		PooledStringList plist;
		plist.push_back(_myName);
		plist.push_back(Cosmos::PooledString(digStr.c_str()));
		const Core::ResourceItem &src(translateConnectionRsrcItem(getSlotRsrcItem(getInstrInfo()),_myName.cString(),atMap));
		const Core::ResourceItem &dst(digCfg->translateConnectionRsrcItem(digRsrc.getFirstResourceItem(),digStr,atMap));
		registerConn(new RfConnectionSequence(src,dst,plist,atMap,true)); // Make new cal connection.
		return ParseOk;
	}
	return MissingHardware;
}

//---------------------------------------------------------------------------------------
