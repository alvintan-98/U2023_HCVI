/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "ImaEvent.h" // Assure can compile standalone
#include "testerbus/resource/SlotRsrcIter.h"
#include "CpiEventLink.h"
#include <iomanip>

using namespace LTXC;
using Phoenix::ImaEvent;

//-----------------------------------------------------------------------------
namespace {
}

//-----------------------------------------------------------------------
ImaEvent::ImaEvent(Core::EventFolder &p, const Cosmos::PooledString &n, const ImaEvent::Assistant &h):
	EventMessage(p, n), _handler(h), _opcType(EOpUnalloc), _dependsOn(0), _assignedId(0), _genId(-1), _idAttribute(0)
{
}

ImaEvent::~ImaEvent()
{
}

const char *ImaEvent::typeName(int code) const
{
	if (code<0) code = _opcType;
	switch (code) {
	case Phoenix::ImaEvent::EOpEvent:   return "Event";
	case Phoenix::ImaEvent::EOpSync:    return "Sync";
	case Phoenix::ImaEvent::EOpStart:   return "Start";
	case Phoenix::ImaEvent::EOpResume:  return "Resume";
	case Phoenix::ImaEvent::EOpStop:    return "Stop";
	case Phoenix::ImaEvent::EOpDone:    return "Done";
	case Phoenix::ImaEvent::EOpFrame:   return "Frame";
	case Phoenix::ImaEvent::EOpFail:    return "Fail";
	case Phoenix::ImaEvent::EOpCpuPoll: return "CpuPolled";
	case Phoenix::ImaEvent::EOpCpuGen:  return "CpuGenerate";
	case Phoenix::ImaEvent::EOpCpuMSync:return "CpuMSync";
	case Phoenix::ImaEvent::EOpUnalloc: return "*Unallocated*";
	default: return "*UnKnown*";
	}
}

std::string ImaEvent::typeInfo() const
{
	return typeName();
}

void ImaEvent::clearForRebuild()
{
	EventMessage::clearForRebuild();
	_opcType = EOpUnalloc;
	_slots.clear();
}

void ImaEvent::addAction(Action* action, bool isActor)
{
	EventMessage::addAction(action, isActor);
	if (action != NULL) {
		for (Core::SlotRsrcIter sItr(action->getResource()); !sItr.atEnd(); ++sItr)
			_slots += sItr.getSlotId();
	}
}

void ImaEvent::setType(int val)
{
	if (_opcType != EOpUnalloc) 
		return;					// First assignment sticks.

	_parent.markUpdated();
	_opcType = val;
	if (val == EOpFail)
		setRecordMode(false); // Fails cannot be recorded.

	clearLinkIds(0); // Grow linkId table size.
}

bool ImaEvent::validateActions(std::ostream &errDetail)
{
	bool err(EventMessage::validateActions(errDetail));

// 	if (!err && _opcType == EOpUnalloc) {
// 		err = true;
// 		errDetail<<"Unallocated msg type."
// 				 <<"Event["<<getUid()<<"]:"<<getName()<<" ";
// 	}
	return err;
}

int ImaEvent::getHwId() const
{
	if ((_opcType <= EOpHwIdIsAssigned) && (_assignedId > 0)) return _assignedId;
	if ((_opcType == EOpCpuMSync) && !_idTbl.empty()) 
		return _idTbl[0] | (EOpCpuMSync*256); // Match to 12bit HW Opcode/Operand value.
	if (_dependsOn && (getType() == _dependsOn->getType()))
		return _dependsOn->getHwId();
	return 0;
}

void ImaEvent::assignId(int id) 
{
	_assignedId = id;
}

// Id's determined with registration
void ImaEvent::clearLinkIds(int numIds) 
{
	int ival(0);
    unsigned int tsz(0);
	if      (getType() == EOpEvent) tsz = numIds, ival = -1;
	else if (getType() == EOpFail)  tsz = 8;
	else tsz = 2;

	if (_idTbl.size() < tsz) {
		_idTbl.reserve(tsz);
		while(_idTbl.size() < tsz)
			_idTbl.push_back(0);
	}
	_genId = -1;
	for(unsigned int i(0); i<tsz; ++i) 
		_idTbl[i] = ival;
}

void ImaEvent::setGenId(const CpiEventLink &iLink, int id)
{
	int iSlt(iLink.imaSlot());
	if (iSlt>20) iSlt = 20;		// Handle THCTL at Bucket#Slot[30].
	if (!iLink.isMasterIma()) 
		iSlt += 32;

	_genId = iSlt*8 + id; // Make a GenId value.  If 32*8 is set, is in Ima1.
}

void ImaEvent::markActive(const CpiEventLink &iLink, bool anyDone)
{
	int iSlt(iLink.imaSlot());
	if (iSlt>20) iSlt = 20;		// Handle THCTL at Bucket#Slot[30].
	int msk = (1<<iSlt);
	if (anyDone) 
		msk |= 0x80000000;		// Done events need to wait for all.

	if (!iLink.isMasterIma()) { // not master
		_idTbl[0] |= 0x200000; // Ima0 needs to or in IMA1.
		_idTbl[1] |= msk;
	}
	else
		_idTbl[0] |= msk;
	

}

void ImaEvent::setLinkId(int link, int id)
{

	if ((link < 0) || (link >= (int)_idTbl.size())) {
		std::stringstream detail; 
		detail<<"Msg= "<<getName()<<" type:"<<typeName()<<", invalid idx="<<link<<", max="<<_idTbl.size();
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "ImaEvent::setLinkId: Invalid index", detail.str());
	}
	_idTbl[link] = id;
}

int ImaEvent::getLinkId(int link) const
{
	if ((link < 0) || (link >= (int)_idTbl.size())) {
		std::stringstream detail; 
		detail<<"Msg= "<<getName()<<" type:"<<typeName()<<", invalid idx="<<link<<", max="<<_idTbl.size();
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "ImaEvent::getLinkId: Invalid index", detail.str());
	}
	return _idTbl[link];
}

void ImaEvent::setIdAttribute(int bit, bool value)
{
	if ((bit < 0) || (bit >= (int)(sizeof(int)*8))) {
		std::stringstream detail; 
		detail<<"Msg= "<<getName()<<" type:"<<typeName()<<", invalid bit="<<bit<<", max="<< (sizeof(int)*8 - 1);
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "ImaEvent::setIdAttribute: Invalid bit", detail.str());
	}
	if (value)
		_idAttribute |= (0x1 << bit);
	else
		_idAttribute &= ~(0x1 << bit);
}

bool ImaEvent::isIdAttributeSet(int bit) const
{
	if ((bit < 0) || (bit >= (int)(sizeof(int)*8))) {
		std::stringstream detail; 
		detail<<"Msg= "<<getName()<<" type:"<<typeName()<<", invalid bit="<<bit<<", max="<< (sizeof(int)*8 - 1);
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "ImaEvent::isIdAttributeSet: Invalid bit", detail.str());
	}
	return (_idAttribute & (0x1 << bit)) ? true : false;
}

void ImaEvent::setFailGroup(const CpiEventLink &iLink, int grp)
{
	int iSlt(iLink.imaSlot());
	if ((iSlt>=20) || (_idTbl.size() != 8)) {
		std::stringstream detail; 
		detail<<"Msg= "<<getName()<<" type:"<<typeName()<<", slot="<<iSlt<<", tblSize="<<_idTbl.size();
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "ImaEvent::setFailGroup: Invalid Selection", detail.str());
	}
	if ((grp < 0) || (grp > 1)) {
		std::stringstream detail; 
		detail<<"Msg= "<<getName()<<" type:"<<typeName()<<", slot="<<iSlt<<", failGroup="<<grp;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "ImaEvent::setFailGroup: Invalid failGroup", detail.str());
	}
	int msk = (1<<iSlt);
	if (!iLink.isMasterIma()) _idTbl[4+grp] |= msk;   // slave
	else                   _idTbl[0+grp] |= msk;
}

int ImaEvent::getFailMask(const CpiEventLink &iLink, int grp)
{
	int iSlt(iLink.imaSlot());
         if (iSlt>=20) return 0;
	if (_idTbl.size() != 8) {
		std::stringstream detail; 
		detail<<"Msg= "<<getName()<<" type:"<<typeName()<<", slot="<<iSlt<<", tblSize="<<_idTbl.size();
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "ImaEvent::getFailMask: Invalid Selection", detail.str());
	}
	if ((grp < 0) || (grp > 3)) {
		std::stringstream detail; 
		detail<<"Msg= "<<getName()<<" type:"<<typeName()<<", slot="<<iSlt<<", failGroup="<<grp;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "ImaEvent::getFailMask: Invalid failGroup", detail.str());
	}
	int ima_off = (!iLink.isMasterIma()) ? 4 : 0;   // slave
	// setFailMask puts the information in grp 0 and 1 based off F0 fail or F1 fail for each slot in the
	// this Event. Upon read we have to determine if the slot of the Link was not reported for this group
	// (return 0) or if it was reported in F0 or F1. If reported in F0 we want to return the F0 and F1
	// information for grp 0 and 1. If reported in t F1 we want to return the F0 and F1 information for
	// grp 2 and 3 respectively.
	int enab = (1<<iSlt);
	if ((_idTbl[ima_off] & enab) || (_idTbl[ima_off+1] & enab)) {		// This slot is part of Event
		int offs = (_idTbl[ima_off] & enab) ? 0 : 2;			// is it output F0 or F1
		if ((grp >= offs) && (grp <= (offs + 1)))			// return it for either grp 0,1 (F0) or 2,3 (F1)
			return _idTbl[ima_off+(grp & 1)];
    	}
    	
	return 0;
}

bool ImaEvent::hasInvalidDependsOn(const Core::EventFolder *newDependOnFolder, const Core::EventFolder &folder, std::stringstream &err)
{
	// If msgFolder has any dependencies that are not the root folder then return true.
	const Core::EventFolder::MessageList &msgs(folder.getMessages());
	for(unsigned int i(0); i < msgs.size(); ++i) {
		if(msgs[i]->isDependent()) {
			const Core::EventFolder *folder(&msgs[i]->getDependsOn().getFolder());
			if(folder != newDependOnFolder) {
				err<< "ImaEvent::hasInvalidDependsOn: folder " << folder->getName()
				   << " for EventMessage " << msgs[i]->getName()
				   << " differs from " << newDependOnFolder->getName();
				return true;
			}
		}
	}
	return false;
}

//-----------------------------------------------------------------------
void ImaEvent::dependOn(const Core::EventMessage &msg)
{
	const ImaEvent &imaEv(static_cast<const ImaEvent&>(msg));
	if ((_dependsOn != 0) && (_dependsOn != &imaEv)) {
		std::stringstream detail;
		detail<<"Msg="<<getName()<<" already depends on "
			  <<_dependsOn->getName()<<", cannot add dependence on "<<imaEv.getName();
		COSMOS_THROW(Cosmos::RuntimeError,
					 ("EventMessage::dependOn: Cannot over-ride dependence."), 
					 detail.str());
	}
	if(&msg.getFolder() == &getFolder()) {
		std::stringstream detail;
		detail<<"Msg="<<getName();
		COSMOS_THROW(Cosmos::RuntimeError,
			     ("EventMessage::dependOn: Messages within a folder cannot depend on each other."), 
			     detail.str());
	}
	// Find the root folder that msg depends on and
	// determine if I already have dependencies to a different folder.
	const Core::EventFolder *newDependOnFolder(msg.isDependent() ? &msg.getDependsOn().getFolder() : &msg.getFolder());
	std::stringstream err;
	if(hasInvalidDependsOn(newDependOnFolder, getFolder(), err)){
		std::stringstream detail;
		detail<<"Msg="<<getName() << " " << err.str();
		COSMOS_THROW(Cosmos::RuntimeError,
			     ("EventMessage::dependOn: Messages within a folder must all depend on the same EventFolder."), 
			     detail.str());
	}
	_dependsOn = &imaEv;
}

void ImaEvent::clearDependOn()
{
	_dependsOn = 0;
}

bool ImaEvent::isDependent() const
{
	return _dependsOn != 0;        
}

bool ImaEvent::isDependValid() const
{
	if (!_dependsOn) return true; // No depends, always valid.
	pthread_t tId(getThreadId());
	if (!tId) return true;		// Is always valid if we are not active.
	return tId == _dependsOn->getThreadId(); // ThreadId must match.
}

const Core::EventMessage& ImaEvent::getDependsOn() const
{
	if (!_dependsOn) {
		COSMOS_THROW(Cosmos::RuntimeError,
			     ("ImaEvent::getDependsOn: called for uninitialized dependsOn."), 
			     "");
	}
	if(_dependsOn->isDependent())
		return _dependsOn->getDependsOn();
	return *_dependsOn;
}

//-----------------------------------------------------------------------
namespace {
	const char *fmode(int i) {
		switch(i&3) {
		case 0:  return ",F0M0=";
		case 1:  return ",F0M1=";
		case 2:  return ",F1M1=";
		default: return ",F1M1=";
		}
	}
}
void ImaEvent::displayActs(std::ostream &ostr, const std::string &offs) const
{
	if (!_actorActions.empty()) {
		ostr<<offs<<"ActMap"; const char* sep=":";
		for(ActionList::const_iterator itr(_actorActions.begin()), 
				endi(_actorActions.end()); itr != endi; ++itr, sep=",")
			(*itr)->describeMapping(ostr<<sep);
		ostr<<std::endl;
	}
	if (getType() == EOpFail) {
		ostr<<offs<<"FailMap"<<std::hex<<std::setfill('0'); 
		const char* sep=":"; const char* ima="IMA";
		for(unsigned int i(0); i<_idTbl.size(); ++i) {
			if (_idTbl[i]) {
				ostr<<sep<<ima<<(i/4)<<fmode(i)<<_idTbl[i];
				sep=","; ima="";
			}
			if (i == 3) ima="IMA";
		}
		ostr<<std::dec<<std::endl;
	}

	// Let each action display any extended detail it has.
	for(ActionList::const_iterator itr(_actorActions.begin()), 
			endi(_actorActions.end()); itr != endi; ++itr)
		(*itr)->displayDetail(ostr,offs);
}

void ImaEvent::displayGens(std::ostream &ostr, const std::string &offs) const
{
	if (_generatorActions.empty()) return;

	if (getType() != EOpFail) {
		ostr<<offs<<"Gen";
		if (getType() == EOpEvent) {
			int genId(getGenId());
			if(genId<0) ostr<<"=IxSxEx ";
			else ostr<<"=I"<<(genId>=32*8)<<"S"<<((genId/8)&31)<<"E"<<(genId&7)<<" ";
		}
		ostr<<"Map"; const char* sep=":";
		for(ActionList::const_iterator itr(_generatorActions.begin()), 
				endi(_generatorActions.end()); itr != endi; ++itr, sep=",")
			(*itr)->describeMapping(ostr<<sep);
		ostr<<std::endl;
	}
	if (getType() == EOpDone) {
		ostr<<offs<<"DoneMask/Remainder: "; 
		if (_idTbl[0] & 0x200000) ostr<<"Ima0=";
		ostr<<std::hex<<"0x"<<_idTbl[0]<<"/"<<_handler.getDoneState(0,_assignedId);
		if (_idTbl[0] & 0x200000) 
			ostr<<", Ima1=0x"<<_idTbl[1]<<"/"<<_handler.getDoneState(1,_assignedId);
		ostr<<std::dec<<std::endl;
	}
	if (getType() == EOpFrame) {
		ostr<<offs<<"FrameMask/Remainder: "; 
		if (_idTbl[0] & 0x200000) ostr<<"Ima0=";
		ostr<<std::hex<<"0x"<<_idTbl[0]<<"/"<<_handler.getDoneState(0,_assignedId);
		if (_idTbl[0] & 0x200000) 
			ostr<<", Ima1=0x"<<_idTbl[1]<<"/"<<_handler.getDoneState(1,_assignedId);
		ostr<<std::dec<<std::endl;
	}
		
	// Let each action display any extended detail it has.
	for(ActionList::const_iterator itr(_generatorActions.begin()), 
			endi(_generatorActions.end()); itr != endi; ++itr)
		(*itr)->displayDetail(ostr,offs);
}

//-----------------------------------------------------------------------
