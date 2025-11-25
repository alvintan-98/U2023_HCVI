/*************************************************************************\
* (c) Copyright 2002-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "CpiEventLink.h" // Assure can compile standalone.
#include "cap/worker/server/CapServer.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "XDB/Phoenix/derived/registers/CPIN_ONLY.h"
#include "ImaEvent.h"

#include <sstream>
#include <iomanip>

using namespace LTXC;
using Phoenix::CpiEventLink;

namespace {
	Cosmos::Mutex _mutex(__FILE__); // Keep it simple, one lock for all Id access.
	const Cosmos::BitMask _evActIds("0-7");
	const Cosmos::BitMask _evGenIds("8-15");
	const Cosmos::BitMask _evLinkIds(_evActIds | _evGenIds);
}

//-----------------------------------------------------------------------
CpiEventLink::CpiEventLink(const Core::InstrumentInfo &i, Phoenix::InstrumentPciFabric &instrPci,
                           Core::RegisterBus &s0, Core::RegisterBus &s1,
                           Core::RegisterBus &s2, Core::RegisterBus &s3,
                           Core::RegisterBus &s4) :
	EventLink(i), _allocMutex(__FILE__), 
	_evsRId(&Core::ResourceManager::Reference().getNullResourceGroup()), 
	_linkId(-1), _instrPci(instrPci), _rBus0(s0), _rBus1(s1),
    _rBus2(s2), _rBus3(s3), _rBus4(s4), _activeSegments(0)
{
	_allocTbl = _evLinkIds;
    memset(_segEvCounter,0,sizeof(_segEvCounter));
}

CpiEventLink::~CpiEventLink()
{
}

Phoenix::InstrumentPciFabric &CpiEventLink::getPciFabric() const
{
    return _instrPci;
}

int CpiEventLink::imaSlot()      const { return getPciFabric().getImaSlot(); }
int CpiEventLink::imaId()        const { return getPciFabric().getImaId(); }
bool CpiEventLink::isMasterIma() const { return getPciFabric().isMasterIma(); }

//-----------------------------------------------------------------------
Core::RegisterBus &CpiEventLink::getRegisterBus(int segId) const
{
	if (segId == 1) return _rBus1;
	if (segId == 2) return _rBus2;
	if (segId == 3) return _rBus3;
	if (segId == 4) return _rBus4;
	if (segId == 0) return _rBus0;
	return Core::RegisterBus::getNullBus();
}

const Core::ResourceId &CpiEventLink::evsRsrcId() const
{
	return *_evsRId;
}

int CpiEventLink::evLinkId() const
{
	return _linkId;
}

void CpiEventLink::setEvsRsrcId(const Core::ResourceId &id)
{
	_evsRId = &id; // Assigned by ThctlImaFabric.
}

void CpiEventLink::setEvLinkId(int id)
{
	_linkId = id;// Assigned by EvsEventHandler.
}

//-----------------------------------------------------------------------
void CpiEventLink::disableLink(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_rBus0);
	using namespace CPIN_ONLY::SEG0; // Use the SEG0 address space.
	reg.write(CPIN::ERX_CSR, CPIN::ERX_CSR_PLLEN_WE); // Disable the PLL, disables the link.
	hwc.usDelay() |= reg.getTag(0).get();
}

bool CpiEventLink::syncClocks(Core::HWContext &hwc, bool sNw, std::ostream *ostr)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_rBus0);
	using namespace CPIN_ONLY::SEG0; // Use the SEG0 address space.

	if (sNw) { // Start condition.
		if (ostr) { // First disable normal / diag event usage prior to resync.
			reg.write(CPIN::ERX_CSR, (CPIN::ERX_CSR_LP_WE |	 // Disable diag loop back.
									  CPIN::ERX_CSR_EN_WE)); // Disable normal event usage.
			hwc.usDelay() |= reg.getTag(0).get();	// Re-lock spec is 500us
			return true; // Wait for write needed.
		}

		// Enable the PLL (incase it is still disabled from power-on).
		reg.write(CPIN::ERX_CSR, CPIN::ERX_CSR_PLLEN_WE | CPIN::ERX_CSR_PLLEN);
		reg.write(CPIN::ERX_CSR, (CPIN::ERX_CSR_ALCK   | // Retrigger alignment.
								  CPIN::ERX_CSR_CHKERR | // Disable checker and clear errors.
								  CPIN::ERX_CSR_CHKR_WE |
								  CPIN::ERX_CSR_LP_WE |	 // Disable diag loop back.
								  CPIN::ERX_CSR_EN_WE)); // Disable normal event usage.
		hwc.usDelay() |= reg.getTag(500).get();	// Re-lock spec is 500us
		return true;			// Resync started, wait needed.
	}
	// Wait/Check&clean condition, return busy/notDone status.
	unsigned int rdata(reg.read(CPIN::ERX_CSR));
	return (rdata & CPIN::ERX_CSR_ALCK) == 0; // Expect ALCK == 1.
}

bool CpiEventLink::eyeCenterRx(Core::HWContext &hwc, bool sNw, std::ostream *ostr)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_rBus0);
	using namespace CPIN_ONLY::SEG0; // Use the SEG0 address space.
	if (sNw) { // Start condition.
		reg.write(CPIN::ERX_CSR, (CPIN::ERX_CSR_ABUSY  | // Retrigger alignment.
								  CPIN::ERX_CSR_AULCK  | // Watch for pll unlock
								  CPIN::ERX_CSR_LNKERR | // Clear link errors.
								  CPIN::ERX_CSR_AERR));  // Clear align errors.
		hwc.usDelay() |= reg.getTag(500).get();	// Re-lock spec is 500us
		return true;			// Eye center started.
	}
	else if (!ostr) { // Wait condition, return busy/notDone status.
		unsigned int rdata(reg.read(CPIN::ERX_CSR));
		return (rdata & CPIN::ERX_CSR_ADONE) == 0; // Expect ADONE == 1
	}

	// Check&clean condition, return error flag.
	unsigned int rdata(reg.read(CPIN::ERX_CSR));
	if ((rdata ^ (CPIN::ERX_CSR_ADONE | 
				  CPIN::ERX_CSR_ALCK)) & (CPIN::ERX_CSR_LNKERR |
										  CPIN::ERX_CSR_AERR   |
										  CPIN::ERX_CSR_ALCK   |
										  CPIN::ERX_CSR_AULCK  |
										  CPIN::ERX_CSR_ADONE  |
										  CPIN::ERX_CSR_APEND  |
										  CPIN::ERX_CSR_CHKERR)) {
		*ostr<<", Slot"<<getPciFabric().getImaSlot()<<" ERX_CSR=0x"<<std::hex<<rdata<<std::dec<<" (";
		if (  rdata & CPIN::ERX_CSR_LNKERR) *ostr<<" LNKERR";
		if (  rdata & CPIN::ERX_CSR_AERR)   *ostr<<" AERR";
		if (!(rdata & CPIN::ERX_CSR_ALCK))  *ostr<<" ALCK";
		if (  rdata & CPIN::ERX_CSR_AULCK)  *ostr<<" AULCK";
		if (!(rdata & CPIN::ERX_CSR_ADONE)) *ostr<<" ADONE";
		if (  rdata & CPIN::ERX_CSR_APEND)  *ostr<<" APEND";
		if (  rdata & CPIN::ERX_CSR_CHKERR) *ostr<<" CHKERR";
		*ostr<<" )";
		return true;
	}
	return false;
}

bool CpiEventLink::eyeCenterTx(Core::HWContext &hwc, bool sNw, std::ostream *ostr)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_rBus0);
	using namespace CPIN_ONLY::SEG0; // Use the SEG0 address space.
	if (sNw) { // Start condition, trigger generaton of 0xd03 training code.
		reg.write(CPIN::ETX_CSR, ((CPIN::ETX_CSR_FDAT_WE | (0x0d << CPIN::ETX_CSR_FDAT_OFFSET)) |
								  (CPIN::ETX_CSR_SRC_WE  | (3    << CPIN::ETX_CSR_SRC_OFFSET))));
	}
	else if (ostr) { // Check&clean condition.  We are done set back to normal mode.
		// There is nothing to check / wait for when we are transmitting.
		reg.write(CPIN::ETX_CSR, CPIN::ETX_CSR_SRC_WE);	// Set to normal source mode.
		reg.write(CPIN::ERX_CSR, CPIN::ERX_CSR_LP_WE); // Disable possible loopback mode.
	}
	hwc.usDelay() |= reg.getTag(0).get();	// Setup to assure all slots are complete.
	return false;
}

bool CpiEventLink::dataAlignRx(Core::HWContext &hwc, bool sNw, std::ostream *ostr)
{
	if (sNw)   return false; // No start event.
	if (!ostr) return false; // No wait event.

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_rBus0);
	using namespace CPIN_ONLY::SEG0; // Use the SEG0 address space.
	unsigned int rdata(reg.read(CPIN::ERX_CSR));
	bool err(false);
	if ((rdata ^ (CPIN::ERX_CSR_ADONE | 
				  CPIN::ERX_CSR_ALCK)) & (CPIN::ERX_CSR_LNKERR |
										  CPIN::ERX_CSR_AERR   |
										  CPIN::ERX_CSR_ALCK   |
										  CPIN::ERX_CSR_AULCK  |
										  CPIN::ERX_CSR_ADONE  |
										  CPIN::ERX_CSR_ABUSY  |
										  CPIN::ERX_CSR_APEND  |
										  CPIN::ERX_CSR_CHKERR)) {
		*ostr<<", Slot"<<getPciFabric().getImaSlot()<<" ERX_CSR=0x"<<std::hex<<rdata<<std::dec<<" (";
		if (  rdata & CPIN::ERX_CSR_LNKERR) *ostr<<" LNKERR";
		if (  rdata & CPIN::ERX_CSR_AERR)   *ostr<<" AERR";
		if (!(rdata & CPIN::ERX_CSR_ALCK))  *ostr<<" ALCK";
		if (  rdata & CPIN::ERX_CSR_AULCK)  *ostr<<" AULCK";
		if (!(rdata & CPIN::ERX_CSR_ADONE)) *ostr<<" ADONE";
		if (  rdata & CPIN::ERX_CSR_ABUSY)  *ostr<<" ABUSY";
		if (  rdata & CPIN::ERX_CSR_APEND)  *ostr<<" APEND";
		if (  rdata & CPIN::ERX_CSR_CHKERR) *ostr<<" CHKERR";
		*ostr<<" )";
		err = true;
	}

	// restore to normal operation.
	reg.write(CPIN::ETX_CSR, CPIN::ETX_CSR_SRC_WE);	// Set to normal source mode.
	reg.write(CPIN::ERX_CSR, (CPIN::ERX_CSR_EN_WE | CPIN::ERX_CSR_EN | // Enable normal operation.
							  CPIN::ERX_CSR_LP_WE)); // Disable loopback.
	hwc.usDelay() |= reg.getTag(0).get();	// Setup to assure all slots are complete.
	return err;
}

bool CpiEventLink::localAlign(Core::HWContext &hwc, bool sNw, std::ostream *ostr)
{
	return false;
}

unsigned int CpiEventLink::captureTickRTC(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_rBus0);
	using namespace CPIN_ONLY::SEG0; // Use the SEG0 address space.
	return reg.read(CPIN::RTC) & CPIN::RTC_DAT;  // 500ns LSB = 524ms
	//return reg.read(CPIN::ERTC) & CPIN::ERTC_DAT; // 10ns LSB = 671ms
}

void CpiEventLink::_segDefault(Core::HWContext &hwc, Core::RegisterBus &bus)
{
	if (!static_cast<CpiRegBus&>(bus.wrappedBus()).isSegEventActive())
		return;			 // Event link not active, skip default setup.
	
	Core::Register &reg(hwc.getRegister());
	using namespace CPIN_ONLY; 
	reg.setRegisterBus(bus);

	// Both Segments have same registers at this level.
	using namespace SEG1::CPIN;
	for(int i(0); i < 8; ++i) { // Set EventMap for 1to1 mapping, both in/out.
		reg.write(EVMAP, (EVMAP_PTR_WE | (i << EVMAP_PTR_OFFSET) | EVMAP_OUT |
		                  EVMAP_EV_WE  | (i << EVMAP_EV_OFFSET)));
		reg.write(EVMAP, (EVMAP_PTR_WE | (i << EVMAP_PTR_OFFSET) | EVMAP_OPID_WE |
		                  EVMAP_EV_WE  | (i << EVMAP_EV_OFFSET)));
	}
	for(int i(0); i < 4; ++i) { // Set DataSeq Done for 1to1 mapping, both in/out.
		reg.write(EVMAP, (EVMAP_PTR_WE  | (i << EVMAP_PTR_OFFSET) | EVMAP_OUT |
		                  EVMAP_OPID_WE | (i << EVMAP_OPID_OFFSET)));
		reg.write(EVDSQ, (EVDSQ_PTR_WE  | (i << EVDSQ_PTR_OFFSET) |
		                  EVDSQ_OPC_WE  | (ImaEvent::EOpDone << EVDSQ_OPC_OFFSET) |
		                  (i << EVDSQ_EV_OFFSET)));
	}
}

//-----------------------------------------------------------------------
void CpiEventLink::addManagedEventIds(const Cosmos::BitMask &newIds)
{
	Cosmos::Mutex::Lock lock(_allocMutex);
	if (_instrManageMask.hasIntersect(newIds)) {
		Cosmos::BitMask errIds(newIds);
		errIds &= _instrManageMask;
		std::stringstream detail;
		detail<<"Ids:"<<errIds;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getInstrInfo().getIndexName()+
					  "CpiEventLink:addManagedEventIds Non-unique EventIds."), detail.str());
	}
	_instrManageMask |= newIds;
	_allocTbl        |= newIds;
}

namespace {
    int getInstanceId(Phoenix::ImaEvent &msg) {
        static bool isServer(Cosmos::CapServer::getServerMode() & Cosmos::CapServer::SessLeader);
        if (!isServer) return -1; // If not a server we are not instancing.
        const char *fPtr(msg.getFolder().getName().c_str());
        const char *mPtr("MIU"); // All server EventFolders start with MIU<instanceID>_<name>.
        char c, d;
        while(((c = *fPtr++) == (d = *mPtr++)) && (d != 0));
        if (d != 0) return -1; // Not MIU
        int id(0);
        while(isdigit(c)) {
            id = id*10 + (c - '0');
            c = *fPtr++;
        }
        if (c != '_') return -1; // Not MIU#_
        return id; // We are instancing with proper FolderName prefix.
    }
}

CpiEventLink::AllocationCounter &CpiEventLink::getEvCounter(Phoenix::ImaEvent &msg, int segNum)
{
    if (!_activeSegments) {
        for(int i(1); i <= 4; ++i) {
            Phoenix::CpiRegBus *myBus(dynamic_cast<Phoenix::CpiRegBus*>(&getRegisterBus(i).wrappedBus()));
            if ((myBus) && myBus->isSegEventActive()) _activeSegments++;
        }
    }
    if ((_activeSegments == 1) || (segNum < 1) || (segNum > _activeSegments))
        segNum = 0; // Always reference a valid counter.  
    else --segNum; // Adjust to 0-3;
    AllocationCounter *cntr(_segEvCounter[segNum]);
    if (!cntr) {
        int iId(getInstanceId(msg));
        if ((iId < 0) || (_activeSegments == 1)) { // Non instancing or single segment.
            cntr = new AllocationCounter(*this, 8);
            for(int i(0); i<_activeSegments; ++i) // Put into all active segments.
                _segEvCounter[i] = cntr;
        }
        else { // Instancing, find how many segments used in this instance.
            // InstanceGroup setup by RemoteEventHandler from utlrt process.
            Core::Resource myGroup("InstanceGroup"+std::to_string(iId));
            myGroup &= getInstrInfo().getManagedResources(); // Mask to our slots resources.
            int numSegs(0), segMsk(0);
            for(Core::SegmentRsrcIter segItr(myGroup); !segItr.atEnd(); ++segItr) {
                std::string segName(segItr.getRegisterBus().getName(false));
                int segId = segName[3] - '0';
                if ((segId < 1) || (segId > _activeSegments)) continue;
                numSegs++;
                segMsk |= 1<<segId;
            }
            if (numSegs == _activeSegments) { // Whole instrument used in instance
                cntr = new AllocationCounter(*this, 8);
                for(int i(0); i<_activeSegments; ++i) // Put into active segments.
                    _segEvCounter[i] = cntr;
            }
            else if (_activeSegments == 2) {
                // Both segments are splitting the events.
                _segEvCounter[0] = new AllocationCounter(*this, 4);
                _segEvCounter[1] = new AllocationCounter(*this, 4);
                cntr = _segEvCounter[segNum];
            }
            else if (_activeSegments == 3) {
                if (numSegs == 2) { // Segments split 2 / 1. Fill in both sections (but check for single already allocated).
                    int other = (((segMsk ^ 0xe) / 2) / 2); // Will be index of other 0..2
                    if (!_segEvCounter[other]) _segEvCounter[other] = new AllocationCounter(*this, 2);
                    cntr = new AllocationCounter(*this, 6);
                    if (segMsk & 0x2) _segEvCounter[0] = cntr;
                    if (segMsk & 0x4) _segEvCounter[1] = cntr;
                    if (segMsk & 0x8) _segEvCounter[2] = cntr;
                }
                else { // Single segment, we can only stuff our instance.
                    cntr = new AllocationCounter(*this, 2);
                    if (segMsk & 0x2) _segEvCounter[0] = cntr;
                    if (segMsk & 0x4) _segEvCounter[1] = cntr;
                    if (segMsk & 0x8) _segEvCounter[2] = cntr;
                }
            }
            else { // 4 Segment instrument.
                if (numSegs == 3) { // 3 segments used, we can stuff whole instrument
                    int other = (((segMsk ^ 0x1e) / 2) / 2); // Will be index of other 0,1,2,4
                    if (other == 4) other = 3;
                    if (!_segEvCounter[other]) _segEvCounter[other] = new AllocationCounter(*this, 2);
                    cntr = new AllocationCounter(*this, 6);
                    if (segMsk & 0x2)  _segEvCounter[0] = cntr;
                    if (segMsk & 0x4)  _segEvCounter[1] = cntr;
                    if (segMsk & 0x8)  _segEvCounter[2] = cntr;
                    if (segMsk & 0x10) _segEvCounter[3] = cntr;
                }
                else if (numSegs == 2) { // 2 segments used, we can only stuff our instance
                    cntr = new AllocationCounter(*this, 4);
                    if (segMsk & 0x2)  _segEvCounter[0] = cntr;
                    if (segMsk & 0x4)  _segEvCounter[1] = cntr;
                    if (segMsk & 0x8)  _segEvCounter[2] = cntr;
                    if (segMsk & 0x10) _segEvCounter[3] = cntr;
                }
                else { // Single segment used, we can only stuff our instance.
                    cntr = new AllocationCounter(*this, 2);
                    if (segMsk & 0x2)  _segEvCounter[0] = cntr;
                    if (segMsk & 0x4)  _segEvCounter[1] = cntr;
                    if (segMsk & 0x8)  _segEvCounter[2] = cntr;
                    if (segMsk & 0x10) _segEvCounter[3] = cntr;
                }
            }
        }
    }
    return *cntr;
}

// Runtime allocation, mutex locked.
void CpiEventLink::clearAllocations()
{	// Get next available 0-7 actor, 8-15 generation, -1 == nothing.
	Cosmos::Mutex::Lock lock(_allocMutex);
	_allocTbl  = _instrManageMask;
	_allocTbl |= _evLinkIds;			// Assure eventLink ids are excluded.a
    for(int i(0); i < 4; ++i)
        if (_segEvCounter[i]) _segEvCounter[i]->_clear();
}

int CpiEventLink::allocateEv(bool actNgen)
{ // Get next available 0-7 actor, 8-15 generation, -1 == nothing.
	if (_linkId < 0) return -1;
	Cosmos::BitMask amsk(actNgen?_evActIds:_evGenIds);
	Cosmos::Mutex::Lock lock(_allocMutex);
	amsk &= _allocTbl;			// Mask to remaining events.
	if (amsk.empty()) return -1;
	int id(amsk.first());		// Allocate next remaining.
	_allocTbl -= id;
	return id;
}

void CpiEventLink::releaseEv(int id)
{
	Cosmos::Mutex::Lock lock(_allocMutex);
	if (_evLinkIds[id])
		_allocTbl += id;
}

int CpiEventLink::allocateId(const Cosmos::BitMask &ref, bool from_top)
{ // Returns next available or -1.
	if (_linkId < 0) return -1;
	Cosmos::BitMask amsk(ref);
	amsk &= _instrManageMask;
	Cosmos::Mutex::Lock lock(_allocMutex);
	amsk &= _allocTbl; 			// Mask to remaining ids.
	if (amsk.empty()) return -1;
	int id(from_top?amsk.last():amsk.first());	// Allocate next remaining.
	_allocTbl -= id;
	return id;
}

bool CpiEventLink::registerId(int id)
{ // Returns true if available, false if not available (already allocated).
	if (_linkId < 0) return false;
	Cosmos::Mutex::Lock lock(_allocMutex);
	if (!_instrManageMask[id]) return false; // Not legal id.
	if (!_allocTbl[id]) return false; // Already allocated.
	_allocTbl -= id; // Allocate id.
	return true;
}

void CpiEventLink::releaseId(int id) // Releases ID. 
{
	Cosmos::Mutex::Lock lock(_allocMutex);
	if (_instrManageMask[id])
		_allocTbl += id;
}

bool CpiEventLink::idAllocated(int id) const
{
	if (_linkId < 0) return false;
	Cosmos::Mutex::Lock lock(_allocMutex);
	return !_allocTbl[id];
}

void CpiEventLink::displayConfig(std::ostream &ostr, const std::string &offs) const
{
	Cosmos::Mutex::Lock lock(_allocMutex);
	Cosmos::BitMask used(_evLinkIds);
	used |= _instrManageMask;
	used -= _allocTbl;
	if (used.any()) 
		ostr<<offs<<getInstrInfo().getIndexName()<<" allocEvents="<<used<<std::endl;
}

//---------------------------------------------------------
CpiEventLink::AllocationCounter::AllocationCounter(CpiEventLink &par, int lim):
    _parent(par), _limit(lim), _actCount(0), _genCount(0)
{
}

CpiEventLink::AllocationCounter::~AllocationCounter()
{
}

int CpiEventLink::AllocationCounter::count(bool isAct) const
{
    return isAct ? _actCount : _genCount;
}

int CpiEventLink::AllocationCounter::allocateEv(bool actNGen)
{ // Copy of parent code to only lock once.
    if (_parent._linkId < 0) return -1;
    int id(-1);
    Cosmos::Mutex::Lock lock(_parent._allocMutex);
    if (actNGen) {
        if (_actCount >= _limit) return -1;
        Cosmos::BitMask amsk(_evActIds);
        amsk &= _parent._allocTbl;			// Mask to remaining events.
        if (amsk.empty()) return -1;
        ++_actCount;
        id = amsk.first();
    }
    else {
        if (_genCount >= _limit) return -1;
        Cosmos::BitMask gmsk(_evGenIds);
        gmsk &= _parent._allocTbl;			// Mask to remaining events.
        if (gmsk.empty()) return -1;
        ++_genCount;
        id = gmsk.first();
    }
    _parent._allocTbl -= id;    // Allocate next remaining.
    return id;
}

void CpiEventLink::AllocationCounter::releaseEv(int id)
{
    Cosmos::Mutex::Lock lock(_parent._allocMutex);
    if (_evLinkIds[id]) {
        _parent._allocTbl += id;
        if (id < _evGenIds.first()) {
            if (--_actCount < 0) _actCount = 0;
        } else
            if (--_genCount < 0) _genCount = 0;
    }
}

void CpiEventLink::AllocationCounter::_clear() // Called within lock.
{
    _actCount = 0;
    _genCount = 0;
}

//---------------------------------------------------------
