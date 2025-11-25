/*************************************************************************\    
* (c) Copyright 2010-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "ResourceCap.h" // Assure can compile standalone.
#include "cap/worker/driver/CapDriverCapability.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SiteRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include <iomanip>

#include "RegisterCap.h"
#include "InstrumentCap.h"

using namespace LTXC;
using Core::TesterBus::Cap::ResourceCap;
using Core::TesterBus::Cap::RsrcIterCap;
using Core::TesterBus::Cap::RsrcItemCap;
using Core::TesterBus::Cap::RsrcCreatCap;

//-------------------------------------------------------------------------------------------
namespace {
	//------------------------------------------------------------------------------
	class ITypeItr : public RsrcIterCap {
		Core::InstrTypeRsrcIter _myItr;
		Core::ResourceIter &getRItr() { return _myItr; }
		~ITypeItr() {} // Only deletable by base-class destroy method.
	public:
		ITypeItr(Cosmos::CapContext &cxt, Core::TesterBusCap &par): 
			RsrcIterCap(par), _myItr(par.getHWC().getResource()) {
			Core::TesterBusCap::getHWC(cxt, *_myItr);
		}
	private: // Disallow copies of any kind.
		ITypeItr(const ITypeItr&);
		ITypeItr &operator=(const ITypeItr&);
	};

	class IItemItr : public RsrcIterCap {
		Core::InstrItemRsrcIter _myItr;
		Core::ResourceIter &getRItr() { return _myItr; }
		~IItemItr() {} // Only deletable by base-class destroy method.
	public:
		IItemItr(Cosmos::CapContext &cxt, Core::TesterBusCap &par): 
			RsrcIterCap(par), _myItr(par.getHWC().getResource()) {
			Core::TesterBusCap::getHWC(cxt, *_myItr);
		}
	private: // Disallow copies of any kind.
		IItemItr(const IItemItr&);
		IItemItr &operator=(const IItemItr&);
	};

	class SlotRItr : public RsrcIterCap {
		Core::SlotRsrcIter _myItr;
		Core::ResourceIter &getRItr() { return _myItr; }
		~SlotRItr() {} // Only deletable by base-class destroy method.
	public:
		SlotRItr(Cosmos::CapContext &cxt, Core::TesterBusCap &par): 
			RsrcIterCap(par), _myItr(par.getHWC().getResource()) {
			Core::TesterBusCap::getHWC(cxt, *_myItr);
		}
	private: // Disallow copies of any kind.
		SlotRItr(const SlotRItr&);
		SlotRItr &operator=(const SlotRItr&);
	};

	class SiteRItr : public RsrcIterCap {
		Core::SiteRsrcIter _myItr;
		Core::ResourceIter &getRItr() { return _myItr; }
		~SiteRItr() {} // Only deletable by base-class destroy method.
	public:
		SiteRItr(Cosmos::CapContext &cxt, Core::TesterBusCap &par): 
			RsrcIterCap(par), _myItr(par.getHWC().getResource()) {
			Core::TesterBusCap::getHWC(cxt, *_myItr);
		}
	private: // Disallow copies of any kind.
		SiteRItr(const SiteRItr&);
		SiteRItr &operator=(const SiteRItr&);
	};

	class SegBusRItr : public RsrcIterCap {
		Core::SegmentRsrcIter _myItr;
		Core::ResourceIter &getRItr() { return _myItr; }
		~SegBusRItr() {} // Only deletable by base-class destroy method.
	public:
		SegBusRItr(Cosmos::CapContext &cxt, Core::TesterBusCap &par): 
			RsrcIterCap(par), _myItr(par.getHWC().getResource()) {
			Core::TesterBusCap::getHWC(cxt, *_myItr);
		}
	private: // Disallow copies of any kind.
		SegBusRItr(const SegBusRItr&);
		SegBusRItr &operator=(const SegBusRItr&);
	};

	class RItemItr : public RsrcIterCap {
		Core::RsrcItemIter _myItr;
		Core::ResourceIter &getRItr() { return _myItr; }
		~RItemItr() {} // Only deletable by base-class destroy method.
	public:
		RItemItr(Cosmos::CapContext &cxt, Core::TesterBusCap &par): 
			RsrcIterCap(par), _myItr(par.getHWC().getResource()) {
			Core::TesterBusCap::getHWC(cxt, *_myItr);
		}
	private: // Disallow copies of any kind.
		RItemItr(const RItemItr&);
		RItemItr &operator=(const RItemItr&);
	};

	//------------------------------------------------------------------------------
	const Cosmos::Token _rsrcCapPath("TesterBus.Resource");
	const Cosmos::Token _rItmCapPath("TesterBus.ResourceItem");
	const Cosmos::Token _rItrCapPath("TesterBus.Resource.Iterator");
	const Cosmos::Token _rCrtCapPath("TesterBus.Resource.Create");

	Cosmos::CapImpl::DriverDesc _resourceDescription("\
TesterBus::Resource: Provides HW selection and sub-area iteration.");
	Cosmos::CapImpl::DriverDesc _rsrcIterDescription("\
TesterBus::ResourceIter:  Resource Iterator for InstrumentType/Item/Slot/Site/RsrcItem");
	Cosmos::CapImpl::DriverDesc _rsrcItemDescription("\
TesterBus::ResourceItem:  Represents an individual resource Item.");
	Cosmos::CapImpl::DriverDesc _rsrcCreateDescription("\
TesterBus::Resource.Create:  Helper to create resource groups.");

	Cosmos::CapImpl::CallbackToken tRsrc("Resource", "Resource for area.");

	Cosmos::CapImpl::CallbackToken tAnd("AND",      "Self &= given resource(name/ResourceArea");
	Cosmos::CapImpl::CallbackToken tOr ("OR",       "Self |= given resource(name/ResourceArea");
	Cosmos::CapImpl::CallbackToken tSub("Subtract", "Self -= given resource(name/ResourceArea");

	Cosmos::CapImpl::CallbackToken tParsNam("Parse", "Parse string of RsrcNames with +|-&().");
    
	Cosmos::CapImpl::CallbackToken tITyRItr("InstrTypeRsrcIter", "ResourceIterator by Instrument Type");
	Cosmos::CapImpl::CallbackToken tIItRItr("InstrItemRsrcIter", "ResourceIterator by Instrument Item");
	Cosmos::CapImpl::CallbackToken tSltRItr("SlotRsrcIter",      "ResourceIterator by System Slot");
	Cosmos::CapImpl::CallbackToken tSitRItr("SiteRsrcIter",      "ResourceIterator by Active Site");
	Cosmos::CapImpl::CallbackToken tSegRItr("SegmentRsrcIter",   "ResourceIterator by Bus Segment");
	Cosmos::CapImpl::CallbackToken tRItRItr("ResourceItemIter",  "ResourceIterator by ResourceItem");

	Cosmos::CapImpl::CallbackToken tFRItem ("FirstRsrcItem", "First selected ResourceItem");
	Cosmos::CapImpl::CallbackToken tInstr  ("Instrument",    "Selected Instrument");
	Cosmos::CapImpl::CallbackToken tITInfo ("InstrType",     "Selected InstrType");
	Cosmos::CapImpl::CallbackToken tInInfo ("InstrInfo",     "Selected InstrInfo");
	Cosmos::CapImpl::CallbackToken tRegBus ("RegisterBus",   "Selected RegisterBus");

	Cosmos::CapImpl::CallbackToken tSlotId ("SlotId",        "Selected SlotId");
	Cosmos::CapImpl::CallbackToken tSiteId ("SiteId",        "Selected SiteId");
	Cosmos::CapImpl::CallbackToken tNumItms("NumItems",      "Number of items for iteration");
	Cosmos::CapImpl::CallbackToken tItIdNms("IterIdNames",   "Name of items included in iteration.");
	Cosmos::CapImpl::CallbackToken tIterId ("IterId",        "Current interation id information");
	Cosmos::CapImpl::CallbackToken tItrIndx("IterIndex",     "Current index in iteration sequence");
	Cosmos::CapImpl::CallbackToken tITypeId("InstrTypeId",   "Get Instrument TypeId");
	Cosmos::CapImpl::CallbackToken tIItemId("InstrItemId",   "Get Instrument ItemId");
	Cosmos::CapImpl::CallbackToken tInRelId("RelativeIndex", "Get relativeIndex of resourceItem in parent instrument");
	Cosmos::CapImpl::CallbackToken tRItmNum("RsrcItemNum",   "ResourceItem number");
	Cosmos::CapImpl::CallbackToken tName   ("Name",       "Name of item");
	Cosmos::CapImpl::CallbackToken tFndName("FindName",   "Find named resource if exists, test IsValid or NumRsrcItems.");
	Cosmos::CapImpl::CallbackToken tMakName("MakeName",   "Make a named resource from current Resource.");
	Cosmos::CapImpl::CallbackToken tGrwName("GrowName",   "Grow a named resource from current Resource.");    
	Cosmos::CapImpl::CallbackToken tDisplay("Display", "Display available info");
	Cosmos::CapImpl::CallbackToken tPogoNm ("PogoName", "PogoName of item");

	Cosmos::CapImpl::CallbackToken tNumType("NumTypes",     "Number of selected Types");
	Cosmos::CapImpl::CallbackToken tNumSlot("NumSlots",     "Number of selected Slots");
	Cosmos::CapImpl::CallbackToken tNumSite("NumSites",     "Number of selected Sites");
	Cosmos::CapImpl::CallbackToken tNumSegs("NumSegments",  "Number of selected Segments");
	Cosmos::CapImpl::CallbackToken tNumRsrc("NumRsrcItems", "Number of selected ResourceItems");

	Cosmos::CapImpl::CallbackToken tLstType("ListTypes", "List of selected InstrumentTypes.");
	Cosmos::CapImpl::CallbackToken tLstItem("ListItems", "List of selected InstrumentItems.");
	Cosmos::CapImpl::CallbackToken tLstSlot("ListSlots", "List of selected Slots.");
	Cosmos::CapImpl::CallbackToken tLstSite("ListSites", "List of selected Sites.");
	Cosmos::CapImpl::CallbackToken tLstSegs("ListSegments", "List of selected Segments");
	Cosmos::CapImpl::CallbackToken tLstRsrc("ListRsrcItems", "List of selected ResourceItems");
	Cosmos::CapImpl::CallbackToken tLstItrs("ListIntersecting", "List of intersecting Resources");

	Cosmos::CapImpl::CallbackToken tEmpty("Empty",   "Test if empty resource / iterator");
	Cosmos::CapImpl::CallbackToken tIsVld("IsValid", "Resource/Iterator is valid == !Empty, !AtEnd");
	Cosmos::CapImpl::CallbackToken tINext("IncNext", "Increment to next Resource, returns valid status");
	Cosmos::CapImpl::CallbackToken tAtEnd("AtEnd",   "Iteration done?");

	Cosmos::CapImpl::CallbackToken tSelItms("SelectItems", "Select list of RsrcItems or RsrcNames for a ResourceGroup");
	Cosmos::CapImpl::CallbackToken tSelMsk ("SelectMask",  "Select a bitMask sequence '0,1,3..33,40-47,60,62' for a ResourceGroup");
	Cosmos::CapImpl::CallbackToken tShift  ("ShiftMask",   "Offset / Shift a relative mask into resource position");
	Cosmos::CapImpl::CallbackToken tCreate ("CreateGroup", "Create named resourceGroup from selection.");

	ResourceCap::Factory  _rsrcFactory; // Instanciate (register) the TesterBus::Resource     factory.
	RsrcIterCap::Factory  _rItrFactory; // Instanciate (register) the TesterBus::ResourceIter factory.
	RsrcItemCap::Factory  _rItmFactory; // Instanciate (register) the TesterBus::ResourceItem factory.
	RsrcCreatCap::Factory _rCrtFactory; // Instanciate (register) the TesterBus::Resource.Create factory.
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
ResourceCap::Factory::Factory(): CapFactory(_rsrcCapPath.str())
{
	if (this != &_rsrcFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::CapFactory(Resource) only supports singleton existence.",
					 "Multiple existence requested");

	// Register our callbacks.
	//  set to contain another rsrc
	add(new Cosmos::CapDriverAreaCallback<ResourceCap,ResourceCap::Factory>(tRsrc,this, &ResourceCap::setRsrc,0));
	add(new Cosmos::CapDriverSCallback<ResourceCap,ResourceCap::Factory>(tName,this, &ResourceCap::setName,&ResourceCap::getName));
	add(new Cosmos::CapDriverSCallback<ResourceCap,ResourceCap::Factory>(tDisplay,this, &ResourceCap::doDisplay, &ResourceCap::getDisplay));
	add(new Cosmos::CapDriverSCallback<ResourceCap,ResourceCap::Factory>(tFndName,this, &ResourceCap::findName,0));
	add(new Cosmos::CapDriverSCallback<ResourceCap,ResourceCap::Factory>(tParsNam,this, &ResourceCap::parseName,0));
    
	//  and Rsrc
	Cosmos::CapDriverAnyCallback<ResourceCap,ResourceCap::Factory> *andCb;
	add(andCb = new Cosmos::CapDriverAnyCallback<ResourceCap,ResourceCap::Factory>(tAnd,this));
	andCb->addArea(&ResourceCap::andRsrc,0);
	andCb->addS(&ResourceCap::andRsrc,0);

	//  or Rsrc
	Cosmos::CapDriverAnyCallback<ResourceCap,ResourceCap::Factory> *orCb;
	add(orCb = new Cosmos::CapDriverAnyCallback<ResourceCap,ResourceCap::Factory>(tOr,this));
	orCb->addArea(&ResourceCap::orRsrc,0);
	orCb->addS(&ResourceCap::orRsrc,0);

	//  sub Rsrc
	Cosmos::CapDriverAnyCallback<ResourceCap,ResourceCap::Factory> *subCb;
	add(subCb = new Cosmos::CapDriverAnyCallback<ResourceCap,ResourceCap::Factory>(tSub,this));
	subCb->addArea(&ResourceCap::subRsrc,0);
	subCb->addS(&ResourceCap::subRsrc,0);

	add(new Cosmos::CapDriverSCallback<ResourceCap,ResourceCap::Factory>(tMakName,this, &ResourceCap::makeGroup,0));
    add(new Cosmos::CapDriverSCallback<ResourceCap,ResourceCap::Factory>(tGrwName,this, &ResourceCap::growGroup,0));

	add(new Cosmos::CapDriverBCallback<ResourceCap,ResourceCap::Factory>(tEmpty,this, 0, &ResourceCap::isEmpty));
	add(new Cosmos::CapDriverBCallback<ResourceCap,ResourceCap::Factory>(tIsVld,this, 0, &ResourceCap::isValid));

	//  Get Iters
	add(new Cosmos::CapDriverAreaCallback<ResourceCap,ResourceCap::Factory>(tITyRItr,this, 0,&ResourceCap::getITypeRItr));
	add(new Cosmos::CapDriverAreaCallback<ResourceCap,ResourceCap::Factory>(tIItRItr,this, 0,&ResourceCap::getIItemRItr));
	add(new Cosmos::CapDriverAreaCallback<ResourceCap,ResourceCap::Factory>(tSltRItr,this, 0,&ResourceCap::getSlotRItr));
	add(new Cosmos::CapDriverAreaCallback<ResourceCap,ResourceCap::Factory>(tSitRItr,this, 0,&ResourceCap::getSiteRItr));
	add(new Cosmos::CapDriverAreaCallback<ResourceCap,ResourceCap::Factory>(tSegRItr,this, 0,&ResourceCap::getSegmRItr));
	add(new Cosmos::CapDriverAreaCallback<ResourceCap,ResourceCap::Factory>(tRItRItr,this, 0,&ResourceCap::getRItemItr));

	add(new Cosmos::CapDriverAreaCallback<ResourceCap,ResourceCap::Factory>(tFRItem,this, 0,&ResourceCap::getFirstRItem));
	add(new Cosmos::CapDriverAreaCallback<ResourceCap,ResourceCap::Factory>(tInstr, this, 0,&ResourceCap::getInstrument));
	add(new Cosmos::CapDriverAreaCallback<ResourceCap,ResourceCap::Factory>(tITInfo,this, 0,&ResourceCap::getITypeInfo));
	add(new Cosmos::CapDriverAreaCallback<ResourceCap,ResourceCap::Factory>(tInInfo,this, 0,&ResourceCap::getInstrInfo));
	add(new Cosmos::CapDriverAreaCallback<ResourceCap,ResourceCap::Factory>(tRegBus,this, 0,&ResourceCap::getRegBus));

	add(new Cosmos::CapDriverICallback<ResourceCap,ResourceCap::Factory>(tSlotId,   this, 0,&ResourceCap::getSlotId));
	add(new Cosmos::CapDriverICallback<ResourceCap,ResourceCap::Factory>(tSiteId,   this, 0,&ResourceCap::getSiteId));

	add(new Cosmos::CapDriverICallback<ResourceCap,ResourceCap::Factory>(tNumType,  this, 0,&ResourceCap::numITypes));
	add(new Cosmos::CapDriverICallback<ResourceCap,ResourceCap::Factory>(tNumItms,  this, 0,&ResourceCap::numIItems));
	add(new Cosmos::CapDriverICallback<ResourceCap,ResourceCap::Factory>(tNumSlot,  this, 0,&ResourceCap::numSlots));
	add(new Cosmos::CapDriverICallback<ResourceCap,ResourceCap::Factory>(tNumSite,  this, 0,&ResourceCap::numSites));
	add(new Cosmos::CapDriverICallback<ResourceCap,ResourceCap::Factory>(tNumSegs,  this, 0,&ResourceCap::numSegms));
	add(new Cosmos::CapDriverICallback<ResourceCap,ResourceCap::Factory>(tNumRsrc,  this, 0,&ResourceCap::numRItems));

	add(new Cosmos::CapDriverSCallback<ResourceCap,ResourceCap::Factory>(tLstType,  this, 0,0,0,&ResourceCap::listITypes));
	add(new Cosmos::CapDriverSCallback<ResourceCap,ResourceCap::Factory>(tLstItem,  this, 0,0,0,&ResourceCap::listIItems));
	add(new Cosmos::CapDriverSCallback<ResourceCap,ResourceCap::Factory>(tLstSegs,  this, 0,0,0,&ResourceCap::listSegms));
	add(new Cosmos::CapDriverSCallback<ResourceCap,ResourceCap::Factory>(tLstItrs,  this, 0,0,0,&ResourceCap::listItrsec));

	Cosmos::CapDriverAnyCallback<ResourceCap,ResourceCap::Factory> *lxCb;
	add(lxCb = new Cosmos::CapDriverAnyCallback<ResourceCap,ResourceCap::Factory>(tLstSlot,this));
	lxCb->addS(0,0,0,&ResourceCap::listSlots);
	lxCb->addI(0,0,0,&ResourceCap::listSlotNs);
	add(lxCb = new Cosmos::CapDriverAnyCallback<ResourceCap,ResourceCap::Factory>(tLstSite,this));
	lxCb->addS(0,0,0,&ResourceCap::listSites);
	lxCb->addI(0,0,0,&ResourceCap::listSiteNs);
	add(lxCb = new Cosmos::CapDriverAnyCallback<ResourceCap,ResourceCap::Factory>(tLstRsrc,this));
	lxCb->addS(0,0,0,&ResourceCap::listRItems);
	lxCb->addI(0,0,0,&ResourceCap::listRNums);
}

ResourceCap::Factory::~Factory()
{
}

void ResourceCap::Factory::doInit(Cosmos::CapContext&)
{
}

void ResourceCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &ResourceCap::Factory::getDescription() const 
{
	return _resourceDescription;
}

ResourceCap *ResourceCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	ResourceCap *dvr = static_cast<ResourceCap*>(cxt.getDriver(this));
	if (!dvr) cxt.setDriver(this, dvr = new ResourceCap(TesterBusCap::Factory::getTesterBusCap(cxt)));
	return dvr;
}

const Core::Resource *ResourceCap::Factory::find(Cosmos::CapContext &cxt)
{
	TesterBusCap *tbc(TesterBusCap::Factory::find(cxt));
	if (!tbc) return 0;
	return &tbc->getHWC().getResource();
}

const Cosmos::CapRoute::Node *ResourceCap::Factory::stuff(Cosmos::CapContext &cxt, const Core::Resource &rsrc)
{	// Stuff new Resource-driver into the context, referencing the given rsrc.
	TesterBusCap &tbc(TesterBusCap::Factory::getTesterBusCap(cxt));
	tbc.getHWC().forceResource(rsrc);
	cxt.setDriver(&_rsrcFactory, new ResourceCap(tbc));
	return _rsrcFactory.getRouteNode(_rsrcCapPath, cxt);
}

//--------------------------------------------------------------------------------------------		
ResourceCap::ResourceCap(TesterBusCap &tbc):
	CapDriver(_rsrcFactory), _parentTBC(&tbc)
{
}

ResourceCap::~ResourceCap()
{
}

const Core::Resource &ResourceCap::getRsrc() 
{
	return _parentTBC->getHWC().getResource();
}

Core::Resource &ResourceCap::accessRsrc()
{
	return _parentTBC->getHWC().setLocalResource();
}

//-----------------------------------------------------------------------------
void ResourceCap::setRsrc(const Cosmos::Token&, Cosmos::CapContext &value, Cosmos::CapContext &cxt)
{
	const Core::Resource *rsrc(ResourceCap::Factory::find(value));
	if (!rsrc) 
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+".setArea(Resource) resource not available"),
						  ("AreaName= "+value.getAreaName()));

	_parentTBC->getHWC().forceResource(*rsrc); // Stuff into the context.
}

//-----------------------------------------------------------------------------
void ResourceCap::setName(const Cosmos::Token&, const std::string &name, Cosmos::CapContext &cxt, bool)
{
	bool validRsrc;
	Core::Resource rsrc(name, &validRsrc);
	if (!validRsrc)
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+".setS(Name) undefined resource given"),
						  ("ResourceName= "+name));

	_parentTBC->getHWC().forceResource(rsrc); // Stuff into the context.
}

void ResourceCap::findName(const Cosmos::Token&, const std::string &name, Cosmos::CapContext&, bool)
{
	bool validRsrc;
	Core::Resource rsrc(name, &validRsrc); // Ignore validity.
	_parentTBC->getHWC().forceResource(rsrc); // Stuff into the context.
}

void ResourceCap::getName(const Cosmos::Token&, std::string &name, Cosmos::CapContext&)
{
	name = getRsrc().getName();
}

namespace {
    Core::Resource parseForRsrc(const std::string &valStr, unsigned i, unsigned e, Cosmos::CapContext &cxt) {
        Core::Resource myRsrc, tmpRsrc;
        enum { SetR, OrOp, AndOp, SubOp } opType = SetR, opNext = SetR;
        enum { BldNam, FindOp } state = BldNam;        
        std::string rsrcName;
        unsigned nStart = e;
        while(i<e) {
            char c(valStr[i++]);
            if (c == '(') {
                if (!rsrcName.empty() || (state == FindOp)) { 
                    std::stringstream detail;
                    detail<<"Offset="<<nStart<<", String= "<<valStr;
                    COSMOS_USER_THROW(Cosmos::RuntimeError,
                                      (cxt.getAreaName()+".Parse(): missing operator"), detail.str());
                }
                int nest(1);
                nStart = i;
                for(; i<e && (((c = valStr[i]) != ')') || (--nest > 0)); ++i) {
                    if (c == '(') ++nest;
                }
                if ((c == ')') && (nest == 0)) {
                    switch(opType) {
                    case SetR:  myRsrc  = parseForRsrc(valStr, nStart, i, cxt); break;
                    case OrOp:  myRsrc |= parseForRsrc(valStr, nStart, i, cxt); break;
                    case AndOp: myRsrc &= parseForRsrc(valStr, nStart, i, cxt); break;
                    case SubOp: myRsrc -= parseForRsrc(valStr, nStart, i, cxt); break;
                    }
                }
                else { 
                    std::stringstream detail;
                    detail<<"Offset="<<nStart<<", String= "<<valStr;
                    COSMOS_USER_THROW(Cosmos::RuntimeError, 
                                      (cxt.getAreaName()+".Parse(): parentheses mis-match"), detail.str());
                }
                nStart = e;
                state = FindOp;
                ++i;
                continue; // Continue in loop.
            }
            if (c == ')') { 
                std::stringstream detail;
                detail<<"Offset="<<nStart<<", String= "<<valStr;
                COSMOS_USER_THROW(Cosmos::RuntimeError, 
                                  (cxt.getAreaName()+".Parse(): parentheses mis-match"), detail.str());
            }
            switch (c) {
            case '|':
            case '+': opNext = OrOp;  break;
            case '&': opNext = AndOp; break;
            case '-': opNext = SubOp; break;
            default:  opNext = SetR;  break;
            }
            if (opNext == SetR) {
                if (state == FindOp) {
                    if (isspace(c)) break; // Skip whitespace when looking for operator.
                    std::stringstream detail;
                    detail<<"Offset="<<nStart<<", String= "<<valStr;
                    COSMOS_USER_THROW(Cosmos::RuntimeError, 
                                      (cxt.getAreaName()+".Parse(): missing operator"), detail.str());
                }
                rsrcName += c; // Capture characted in rsrcName;
                if (i<e) continue; // More characters, handle in loop otherwise fallthru.
            }
            else if (state == FindOp) {
                opType = opNext;
                state  = BldNam;  // Switch to building name.
                nStart = i;
                continue;
            }
            // Fallthru with state = BldNam and end of input or a operator value.
            //  Process the current resourceName and operate on it.
            if (rsrcName.empty()) {
                std::stringstream detail;
                detail<<"Offset="<<nStart<<", String= "<<valStr;
                COSMOS_USER_THROW(Cosmos::RuntimeError, 
                                  (cxt.getAreaName()+".Parse(): missing name"), detail.str());
            }
            bool valid(tmpRsrc.updateId(rsrcName.c_str()));
            if (valid) {
                switch(opType) {
                case SetR:  myRsrc  = tmpRsrc; break;
                case OrOp:  myRsrc |= tmpRsrc; break;
                case AndOp: myRsrc &= tmpRsrc; break;
                case SubOp: myRsrc -= tmpRsrc; break;
                }
            }
            else {
                std::stringstream detail;
                detail<<"Name="<<rsrcName<<", Offset="<<nStart<<", String= "<<valStr;
                COSMOS_USER_THROW(Cosmos::RuntimeError, 
                                  (cxt.getAreaName()+".Parse(): unknown name"), detail.str());
            }
            rsrcName = ""; // Empty rsrcName without memory release.
            opType   = opNext;
            nStart   = i;
        }
        return myRsrc;
    }
}

void ResourceCap::parseName(const Cosmos::Token&, const std::string &name, Cosmos::CapContext &cxt, bool)
{
	_parentTBC->getHWC().forceResource(parseForRsrc(name, 0, name.size(), cxt)); // Stuff into the context.
}

void ResourceCap::doDisplay(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
	TesterBusCap::getDisplayStream(cxt) << getRsrc() <<std::endl;
}

void ResourceCap::getDisplay(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	std::stringstream sstr;
	sstr<< getRsrc();
	val = sstr.str();
}

//-----------------------------------------------------------------------------
void ResourceCap::isEmpty(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	val = getRsrc().empty();
}

void ResourceCap::isValid(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	val = !getRsrc().empty();
}

//-----------------------------------------------------------------------------
void ResourceCap::andRsrc(const Cosmos::Token&, Cosmos::CapContext &value, Cosmos::CapContext &cxt)
{
	const Core::Resource *rsrc(ResourceCap::Factory::find(value));
	if (!rsrc) 
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+".setArea(And) resource not available"),
						  ("AreaName= "+value.getAreaName()));
	accessRsrc() &= *rsrc;
}

void ResourceCap::orRsrc(const Cosmos::Token&, Cosmos::CapContext &value, Cosmos::CapContext &cxt)
{
	const Core::Resource *rsrc(ResourceCap::Factory::find(value));
	if (!rsrc)
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+".setArea(Or) resource not available"),
						  ("AreaName= "+value.getAreaName()));
	accessRsrc() |= *rsrc;
}

void ResourceCap::subRsrc(const Cosmos::Token&, Cosmos::CapContext &value, Cosmos::CapContext &cxt)
{
	const Core::Resource *rsrc(ResourceCap::Factory::find(value));
	if (!rsrc) 
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+".setArea(Sub) resource not available"),
						  ("AreaName= "+value.getAreaName()));
	accessRsrc() -= *rsrc;
}

//-----------------------------------------------------------------------------
void ResourceCap::andRsrc(const Cosmos::Token&, const std::string &name, Cosmos::CapContext &cxt, bool)
{
	bool validRsrc;
	Core::Resource rsrc(name, &validRsrc);
	if (!validRsrc)
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+".setS(And) undefined resource given"),
						  ("Resource= "+name));
	accessRsrc() &= rsrc;
}

void ResourceCap::orRsrc(const Cosmos::Token&, const std::string &name, Cosmos::CapContext &cxt, bool)
{
	bool validRsrc;
	Core::Resource rsrc(name, &validRsrc);
	if (!validRsrc)
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+".setS(Or) undefined resource given"),
						  ("Resource= "+name));
	accessRsrc() |= rsrc;
}

void ResourceCap::subRsrc(const Cosmos::Token&, const std::string &name, Cosmos::CapContext &cxt, bool)
{
	bool validRsrc;
	Core::Resource rsrc(name, &validRsrc);
	if (!validRsrc)
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+".setS(Subtract) undefined resource given"),
						  ("Resource= "+name));
	accessRsrc() -= rsrc;
}

//-----------------------------------------------------------------------------
// Make a named ResourceGroup from the given contents and re-assign self to new group.
void ResourceCap::makeGroup(const Cosmos::Token&, const std::string& val, Cosmos::CapContext&, bool)
{
	Resource rsrc(ResourceManager::Reference().createResourceGroup(val, getRsrc().constructMask(false)));
	_parentTBC->getHWC().forceResource(rsrc); // Stuff into the context.
}

// Grow a named ResourceGroup from the given contents and re-assign self to new group.
void ResourceCap::growGroup(const Cosmos::Token&, const std::string& val, Cosmos::CapContext&, bool)
{
	Resource rsrc(ResourceManager::Reference().growResourceGroup(val, getRsrc().constructMask(false)));
	_parentTBC->getHWC().forceResource(rsrc); // Stuff into the context.
}

//-----------------------------------------------------------------------------
// Iter access.
const Cosmos::CapRoute::Node *ResourceCap::getITypeRItr(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) 
{
	return _rItrFactory.stuff(rhs, *new ITypeItr(rhs, *_parentTBC.get()));
}

const Cosmos::CapRoute::Node *ResourceCap::getIItemRItr(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) 
{
	return _rItrFactory.stuff(rhs, *new IItemItr(rhs, *_parentTBC.get()));
}

const Cosmos::CapRoute::Node *ResourceCap::getSlotRItr(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) 
{
	return _rItrFactory.stuff(rhs, *new SlotRItr(rhs, *_parentTBC.get()));
}

const Cosmos::CapRoute::Node *ResourceCap::getSiteRItr(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) 
{
	return _rItrFactory.stuff(rhs, *new SiteRItr(rhs, *_parentTBC.get()));
}

const Cosmos::CapRoute::Node *ResourceCap::getSegmRItr(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) 
{
	return _rItrFactory.stuff(rhs, *new SegBusRItr(rhs, *_parentTBC.get()));
}

const Cosmos::CapRoute::Node *ResourceCap::getRItemItr(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) 
{
	return _rItrFactory.stuff(rhs, *new RItemItr(rhs, *_parentTBC.get()));
}

//-----------------------------------------------------------------------------
const Cosmos::CapRoute::Node *ResourceCap::getFirstRItem(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) 
{
	TesterBusCap::getHWC(rhs, getRsrc().getFirstResourceItem());
	return TesterBus::Cap::RsrcItemCap::Factory::stuff(rhs, getRsrc().getFirstResourceItem());
}

const Cosmos::CapRoute::Node *ResourceCap::getInstrument(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) 
{
	const Core::InstrumentInfo *iInfo(getRsrc().currInstrInfo());
	if (iInfo) {
		TesterBusCap::getHWC(rhs, iInfo->getRsrcId());
		return TesterBus::Cap::InstrConfigCap::Factory::stuff(rhs, iInfo->getInstrBase());
	}
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" instrument not available"), 
					  ("Resource="+getRsrc().getName()));
}

const Cosmos::CapRoute::Node *ResourceCap::getITypeInfo(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) 
{
	const Core::InstrumentTypeInfo *tInfo(getRsrc().currInstrTypeInfo());
	if (tInfo) {
		TesterBusCap::getHWC(rhs, tInfo->getInstrRsrcId());
		return TesterBus::Cap::InstrTypeCap::Factory::stuff(rhs, *tInfo);
	}
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" instrumentType not available"), 
					  ("Resource="+getRsrc().getName()));
}

const Cosmos::CapRoute::Node *ResourceCap::getInstrInfo(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) 
{
	const Core::InstrumentInfo *iInfo(getRsrc().currInstrInfo());
	if (iInfo) {
		TesterBusCap::getHWC(rhs, iInfo->getRsrcId());
		return TesterBus::Cap::InstrInfoCap::Factory::stuff(rhs, *iInfo);
	}
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" instrumentInfo not available"), 
					  ("Resource="+getRsrc().getName()));
}

const Cosmos::CapRoute::Node *ResourceCap::getRegBus(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) 
{
	Core::RegisterBus *rBus(getRsrc().currRegisterBus());
	if (rBus) {
		TesterBusCap::getHWC(rhs, getRsrc());
		return TesterBus::Cap::RegBusCap::Factory::stuff(rhs, *rBus);
	}
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" registerBus not available"), 
					  ("Resource="+getRsrc().getName()));
}

//-----------------------------------------------------------------------------
void ResourceCap::getSlotId(const Cosmos::Token &t, int &val, Cosmos::CapContext &cxt) 
{
	val = getRsrc().getSlotId();
}

void ResourceCap::getSiteId(const Cosmos::Token &t, int &val, Cosmos::CapContext &cxt) 
{
	val = getRsrc().getSiteId();
}

//-----------------------------------------------------------------------------
namespace {
	void getIterItems(const Core::ResourceIter &rItr, Cosmos::ArrayOfString &arr) {
		Core::ResourceIter::RsrcIdTbl idTbl;
		rItr.getIterRsrcIds(idTbl);
		arr.resize(idTbl.size());
		for(unsigned int i(0); i < idTbl.size(); ++i)
			if (idTbl[i]) 
				arr[i] = idTbl[i]->getName();
	}
}

//-----------------------------------------------------------------------------
void ResourceCap::listITypes(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	getIterItems(Core::InstrTypeRsrcIter(getRsrc()), arr);
	// Strip possible leading underscore on Type resources.
	for(int i(0); i<arr.size(); ++i) 
		if (arr[i][0] == '_') arr[i].erase(0,1);
}

void ResourceCap::listIItems(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	getIterItems(Core::InstrItemRsrcIter(getRsrc()), arr);
}

void ResourceCap::listSlots (const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	getIterItems(Core::SlotRsrcIter(getRsrc()), arr);
	// Strip possible leading underscore on Slot resources.
	for(int i(0); i<arr.size(); ++i) 
		if (arr[i][0] == '_') arr[i].erase(0,1);
}

void ResourceCap::listSites (const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	getIterItems(Core::SiteRsrcIter(getRsrc()), arr);
}

void ResourceCap::listSegms (const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	getIterItems(Core::SegmentRsrcIter(getRsrc()), arr);
}

void ResourceCap::listRItems(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	getIterItems(Core::RsrcItemIter(getRsrc()), arr);
}

void ResourceCap::listRNums(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext&)
{
	std::set<int> ids;
	for(Core::RsrcItemIter ritr(getRsrc()); !ritr.atEnd(); ++ritr)
		ids.insert(ritr.getIterId());

	int i(0);
	arr.resize(ids.size());
	for(std::set<int>::const_iterator itr(ids.begin()), etr(ids.end()); itr != etr; ++itr, ++i)
		arr[i] = (*itr);
}

void ResourceCap::listSlotNs (const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext&)
{
	std::set<int> ids;
	for(Core::SlotRsrcIter sitr(getRsrc()); !sitr.atEnd(); ++sitr)
		ids.insert(sitr.getSlotId());

	int i(0);
	arr.resize(ids.size());
	for(std::set<int>::const_iterator itr(ids.begin()), etr(ids.end()); itr != etr; ++itr, ++i)
		arr[i] = (*itr);
}

void ResourceCap::listSiteNs (const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext&)
{
	std::set<int> ids;
	for(Core::SiteRsrcIter sitr(getRsrc()); !sitr.atEnd(); ++sitr)
		ids.insert(sitr.getSiteId());

	int i(0);
	arr.resize(ids.size());
	for(std::set<int>::const_iterator itr(ids.begin()), etr(ids.end()); itr != etr; ++itr, ++i)
		arr[i] = (*itr);
}

void ResourceCap::listItrsec(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	std::vector<const ResourceId*> idTbl;
	Core::ResourceManager::Reference().findIntersectingResources(getRsrc(), idTbl);
	int i(0);
	std::set<std::string> nameList; // Sort to unique name list. Some user/diag rsrcItem names could be common.
	for(int z(idTbl.size()); i<z; ++i) 
		nameList.insert(idTbl[i]->getName());
	arr.resize(nameList.size()); i=0;
	for(std::set<std::string>::const_iterator itr(nameList.begin()), 
			etr(nameList.end()); itr != etr; ++itr, ++i)
		arr[i] = *itr;
}

void ResourceCap::numITypes(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = Core::InstrTypeRsrcIter(getRsrc()).numItems();
}

void ResourceCap::numIItems(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = Core::InstrItemRsrcIter(getRsrc()).numItems();
}

void ResourceCap::numSlots (const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = Core::SlotRsrcIter(getRsrc()).numItems();
}

void ResourceCap::numSites (const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = Core::SiteRsrcIter(getRsrc()).numItems();
}

void ResourceCap::numSegms (const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = Core::SegmentRsrcIter(getRsrc()).numItems();
}

void ResourceCap::numRItems(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = Core::RsrcItemIter(getRsrc()).numItems();
}

//-----------------------------------------------------------------------------
RsrcIterCap::Factory::Factory(): CapFactory(_rItrCapPath.str())
{
	if (this != &_rItrFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::CapFactory(ResourceIter) only supports singleton existence.",
					 "Multiple existence requested");

	// Register our callbacks.
	Cosmos::CapDriverAnyCallback<RsrcIterCap,RsrcIterCap::Factory> *iNextCb;
	add(iNextCb = new Cosmos::CapDriverAnyCallback<RsrcIterCap,RsrcIterCap::Factory>(tINext,this));
	iNextCb->addInvoke(&RsrcIterCap::incNext);
	iNextCb->addB(0,&RsrcIterCap::incNext);
	add(new Cosmos::CapDriverBCallback<RsrcIterCap,RsrcIterCap::Factory>(tAtEnd,this, 0, &RsrcIterCap::atEnd));
	add(new Cosmos::CapDriverBCallback<RsrcIterCap,RsrcIterCap::Factory>(tEmpty,this, 0, &RsrcIterCap::atEnd));
	add(new Cosmos::CapDriverBCallback<RsrcIterCap,RsrcIterCap::Factory>(tIsVld,this, 0, &RsrcIterCap::isValid));

	// Get iter objects.
	add(new Cosmos::CapDriverAreaCallback<RsrcIterCap,RsrcIterCap::Factory>(tRsrc,  this, 0,&RsrcIterCap::getResource));
	add(new Cosmos::CapDriverAreaCallback<RsrcIterCap,RsrcIterCap::Factory>(tFRItem,this, 0,&RsrcIterCap::getFirstRItem));

	add(new Cosmos::CapDriverAreaCallback<RsrcIterCap,RsrcIterCap::Factory>(tInstr, this, 0,&RsrcIterCap::getInstrument));
	add(new Cosmos::CapDriverAreaCallback<RsrcIterCap,RsrcIterCap::Factory>(tITInfo,this, 0,&RsrcIterCap::getITypeInfo));
	add(new Cosmos::CapDriverAreaCallback<RsrcIterCap,RsrcIterCap::Factory>(tInInfo,this, 0,&RsrcIterCap::getInstrInfo));
	add(new Cosmos::CapDriverAreaCallback<RsrcIterCap,RsrcIterCap::Factory>(tRegBus,this, 0,&RsrcIterCap::getRegBus));

	add(new Cosmos::CapDriverICallback<RsrcIterCap,RsrcIterCap::Factory>(tSlotId,   this, 0,&RsrcIterCap::getSlotId));
	add(new Cosmos::CapDriverICallback<RsrcIterCap,RsrcIterCap::Factory>(tSiteId,   this, 0,&RsrcIterCap::getSiteId));
	add(new Cosmos::CapDriverICallback<RsrcIterCap,RsrcIterCap::Factory>(tItrIndx,  this, 0,&RsrcIterCap::getIterIndex));
	add(new Cosmos::CapDriverICallback<RsrcIterCap,RsrcIterCap::Factory>(tNumItms,  this, 0,&RsrcIterCap::getNumItems));
	add(new Cosmos::CapDriverSCallback<RsrcIterCap,RsrcIterCap::Factory>(tItIdNms,  this, 0,0,0,&RsrcIterCap::listItems));

	// get IterId
	Cosmos::CapDriverAnyCallback<RsrcIterCap,RsrcIterCap::Factory> *itrIdCb;
	add(itrIdCb = new Cosmos::CapDriverAnyCallback<RsrcIterCap,RsrcIterCap::Factory>(tIterId,this));
	itrIdCb->addArea(0,&RsrcIterCap::getIterId);
	itrIdCb->addI(0,&RsrcIterCap::getIterId);
	itrIdCb->addS(0,&RsrcIterCap::getIterId);
}

RsrcIterCap::Factory::~Factory()
{
}

void RsrcIterCap::Factory::doInit(Cosmos::CapContext&)
{
}

void RsrcIterCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &RsrcIterCap::Factory::getDescription() const 
{
	return _rsrcIterDescription;
}

RsrcIterCap *RsrcIterCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	RsrcIterCap *dvr = static_cast<RsrcIterCap*>(cxt.getDriver(this));
	if (dvr) return dvr;
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" ResourceIter not available"), 
					  "Area only available from a Resource");
}

const Cosmos::CapRoute::Node *RsrcIterCap::Factory::stuff(Cosmos::CapContext &cxt, RsrcIterCap &dvr)
{	// Stuff new driver into the context, referencing the given driver/rsrc.
	cxt.setDriver(&_rItrFactory, &dvr);
	return _rItrFactory.getRouteNode(_rItrCapPath, cxt);
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
RsrcIterCap::RsrcIterCap(TesterBusCap &par):
	CapDriver(_rItrFactory), _parentTBC(&par)
{
}

RsrcIterCap::~RsrcIterCap()
{
}

//-----------------------------------------------------------------------------
void RsrcIterCap::incNext(const Cosmos::Token&, Cosmos::CapContext &cxt)
{
	if (!getRItr().atEnd()) // invoke version.
		++getRItr();

	TesterBusCap::getHWC(cxt, *getRItr());
}

void RsrcIterCap::incNext(const Cosmos::Token&, bool &good, Cosmos::CapContext &cxt)
{
	if (!getRItr().atEnd())
		++getRItr();

	good = !getRItr().atEnd(); 	// Return status.

	TesterBusCap::getHWC(cxt, *getRItr());
}

void RsrcIterCap::atEnd(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt)
{
	val = getRItr().atEnd(); 	// Return status.
}

void RsrcIterCap::isValid(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt)
{
	val = !getRItr().atEnd(); 	// Return status.
}

//-----------------------------------------------------------------------------
const Cosmos::CapRoute::Node *RsrcIterCap::getResource(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) 
{
	return _rsrcFactory.stuff(rhs, *getRItr());
}

const Cosmos::CapRoute::Node *RsrcIterCap::getFirstRItem(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) 
{
	TesterBusCap::getHWC(rhs, getRItr().getFirstResourceItem());
	return TesterBus::Cap::RsrcItemCap::Factory::stuff(rhs, getRItr().getFirstResourceItem());
}

const Cosmos::CapRoute::Node *RsrcIterCap::getInstrument(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) 
{
	const Core::InstrumentInfo *iInfo(getRItr().currInstrInfo());
	if (iInfo) {
		TesterBusCap::getHWC(rhs, iInfo->getRsrcId());
		return TesterBus::Cap::InstrConfigCap::Factory::stuff(rhs, iInfo->getInstrBase());
	}
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" instrument not available"), 
					  ("Resource="+getRItr()->getName()));
}

const Cosmos::CapRoute::Node *RsrcIterCap::getITypeInfo(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) 
{
	const Core::InstrumentTypeInfo *tInfo(getRItr().currInstrTypeInfo());
	if (tInfo) {
		TesterBusCap::getHWC(rhs, tInfo->getInstrRsrcId());
		return TesterBus::Cap::InstrTypeCap::Factory::stuff(rhs, *tInfo);
	}
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" instrumentType not available"), 
					  ("Resource="+getRItr()->getName()));
}

const Cosmos::CapRoute::Node *RsrcIterCap::getInstrInfo(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) 
{
	const Core::InstrumentInfo *iInfo(getRItr().currInstrInfo());
	if (iInfo) {
		TesterBusCap::getHWC(rhs, iInfo->getRsrcId());
		return TesterBus::Cap::InstrInfoCap::Factory::stuff(rhs, *iInfo);
	}
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" instrumentInfo not available"), 
					  ("Resource="+getRItr()->getName()));
}

const Cosmos::CapRoute::Node *RsrcIterCap::getRegBus(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) 
{
	Core::RegisterBus *rBus(getRItr().currRegisterBus());
	if (rBus) {
		TesterBusCap::getHWC(rhs, *getRItr());		
		return TesterBus::Cap::RegBusCap::Factory::stuff(rhs, *rBus);
	}
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" registerBus not available"), 
					  ("Resource="+getRItr()->getName()));
}

void RsrcIterCap::getSlotId(const Cosmos::Token &t, int &val, Cosmos::CapContext &cxt) 
{
	val = getRItr().getSlotId();
}

void RsrcIterCap::getSiteId(const Cosmos::Token &t, int &val, Cosmos::CapContext &cxt) 
{
	val = getRItr().getSiteId();
}

void RsrcIterCap::getIterIndex(const Cosmos::Token &t, int &val, Cosmos::CapContext &cxt) 
{
	val = getRItr().currIndex();
}

void RsrcIterCap::getNumItems(const Cosmos::Token &t, int &val, Cosmos::CapContext &cxt) 
{
	val = getRItr().numItems();
}

void RsrcIterCap::listItems(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	getIterItems(getRItr(), arr);
}

void RsrcIterCap::getIterId(const Cosmos::Token &t, int &val, Cosmos::CapContext &cxt) 
{
	val = getRItr().getIterId();
}

void RsrcIterCap::getIterId(const Cosmos::Token &t, std::string &val, Cosmos::CapContext &cxt) 
{
	val = getRItr().getRsrcId().getName();
}

const Cosmos::CapRoute::Node *RsrcIterCap::getIterId(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&) 
{
	return _rsrcFactory.stuff(val, getRItr().getRsrcId());
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
RsrcItemCap::Factory::Factory(): CapFactory(_rItmCapPath.str())
{
	if (this != &_rItmFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::CapFactory(ResourceItem) only supports singleton existence.",
					 "Multiple existence requested");

	// Register our callbacks.
	add(new Cosmos::CapDriverICallback<RsrcItemCap,RsrcItemCap::Factory>(tRItmNum,this, &RsrcItemCap::setRsrcNum,&RsrcItemCap::getRsrcNum));
	add(new Cosmos::CapDriverICallback<RsrcItemCap,RsrcItemCap::Factory>(tSlotId, this, 0,&RsrcItemCap::getSlotId));
	add(new Cosmos::CapDriverICallback<RsrcItemCap,RsrcItemCap::Factory>(tSiteId, this, 0,&RsrcItemCap::getSiteId));
	add(new Cosmos::CapDriverICallback<RsrcItemCap,RsrcItemCap::Factory>(tITypeId,this, 0,&RsrcItemCap::getTypeId));
	add(new Cosmos::CapDriverICallback<RsrcItemCap,RsrcItemCap::Factory>(tIItemId,this, 0,&RsrcItemCap::getIItemId));
	add(new Cosmos::CapDriverICallback<RsrcItemCap,RsrcItemCap::Factory>(tInRelId,this, 0,&RsrcItemCap::getInstRelId));

	add(new Cosmos::CapDriverSCallback<RsrcItemCap,RsrcItemCap::Factory>(tName,   this, 0,&RsrcItemCap::getName));
	add(new Cosmos::CapDriverSCallback<RsrcItemCap,RsrcItemCap::Factory>(tPogoNm, this, 0,&RsrcItemCap::getPogoName));

	add(new Cosmos::CapDriverAreaCallback<RsrcItemCap,RsrcItemCap::Factory>(tRsrc,  this, 0,&RsrcItemCap::getResource));
	add(new Cosmos::CapDriverAreaCallback<RsrcItemCap,RsrcItemCap::Factory>(tInstr, this, 0,&RsrcItemCap::getInstrument));
	add(new Cosmos::CapDriverAreaCallback<RsrcItemCap,RsrcItemCap::Factory>(tITInfo,this, 0,&RsrcItemCap::getITypeInfo));
	add(new Cosmos::CapDriverAreaCallback<RsrcItemCap,RsrcItemCap::Factory>(tInInfo,this, 0,&RsrcItemCap::getInstrInfo));
	add(new Cosmos::CapDriverAreaCallback<RsrcItemCap,RsrcItemCap::Factory>(tRegBus,this, 0,&RsrcItemCap::getRegBus));
}

RsrcItemCap::Factory::~Factory()
{
}

void RsrcItemCap::Factory::doInit(Cosmos::CapContext&)
{
}

void RsrcItemCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &RsrcItemCap::Factory::getDescription() const 
{
	return _rsrcItemDescription;
}

RsrcItemCap *RsrcItemCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	RsrcItemCap *dvr = static_cast<RsrcItemCap*>(cxt.getDriver(this));
	if (!dvr) cxt.setDriver(this, dvr = new RsrcItemCap(cxt, ResourceManager::Reference().getNullResourceItem()));
	return dvr;
}

const Cosmos::CapRoute::Node *RsrcItemCap::Factory::stuff(Cosmos::CapContext &cxt, const Core::ResourceItem &i)
{	// Stuff new driver into the context, referencing the given driver/rsrc.
	cxt.setDriver(&_rItmFactory, new RsrcItemCap(cxt, i));
	return _rItmFactory.getRouteNode(_rItmCapPath, cxt);
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
RsrcItemCap::RsrcItemCap(Cosmos::CapContext &cxt, const Core::ResourceItem &itm):
	CapDriver(_rItmFactory), _rItem(&itm)
{
	TesterBusCap::getHWC(cxt, itm); 
}

RsrcItemCap::~RsrcItemCap()
{
}

void RsrcItemCap::setRsrcNum(const Cosmos::Token &t, int val, Cosmos::CapContext &cxt, bool vflg)
{
	_rItem = &ResourceManager::Reference().getResourceItem(val);
}

//-----------------------------------------------------------------------------
const Cosmos::CapRoute::Node *RsrcItemCap::getResource(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) 
{
	return _rsrcFactory.stuff(rhs, *_rItem);
}

const Cosmos::CapRoute::Node *RsrcItemCap::getInstrument(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) 
{
	Core::InstrumentBase *iBase(_rItem->currInstrumentBase());
	if (iBase) {
		TesterBusCap::getHWC(rhs, _rItem->getInstrInfo().getRsrcId());
		return TesterBus::Cap::InstrConfigCap::Factory::stuff(rhs, *iBase);
	}
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" instrument not available"), 
					  ("ResourceItem="+_rItem->getName()));
}

const Cosmos::CapRoute::Node *RsrcItemCap::getITypeInfo(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) 
{
	TesterBusCap::getHWC(rhs, _rItem->getInstrTypeInfo().getInstrRsrcId());
	return TesterBus::Cap::InstrTypeCap::Factory::stuff(rhs, _rItem->getInstrTypeInfo());
}

const Cosmos::CapRoute::Node *RsrcItemCap::getInstrInfo(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) 
{
	TesterBusCap::getHWC(rhs, _rItem->getInstrInfo().getRsrcId());
	return TesterBus::Cap::InstrInfoCap::Factory::stuff(rhs, _rItem->getInstrInfo());
}

const Cosmos::CapRoute::Node *RsrcItemCap::getRegBus(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) 
{
	TesterBusCap::getHWC(rhs, *_rItem);
	return TesterBus::Cap::RegBusCap::Factory::stuff(rhs, _rItem->getRegisterBus());
}

void RsrcItemCap::getSlotId(const Cosmos::Token &t, int &val, Cosmos::CapContext &cxt) 
{
	val = _rItem->getSlotId();
}

void RsrcItemCap::getSiteId(const Cosmos::Token &t, int &val, Cosmos::CapContext &cxt) 
{
	val = _rItem->getSiteId();
}

void RsrcItemCap::getTypeId(const Cosmos::Token &t, int &val, Cosmos::CapContext &cxt) 
{
	val = _rItem->getInstrTypeId();
}

void RsrcItemCap::getIItemId(const Cosmos::Token &t, int &val, Cosmos::CapContext &cxt) 
{
	val = _rItem->getInstrItemId();
}

void RsrcItemCap::getRsrcNum(const Cosmos::Token &t, int &val, Cosmos::CapContext &cxt) 
{
	val = _rItem->getRsrcNum();
}

void RsrcItemCap::getInstRelId(const Cosmos::Token &t, int &val, Cosmos::CapContext &cxt) 
{
	val = _rItem->getInstrRelativeId();
}

void RsrcItemCap::getName(const Cosmos::Token &t, std::string &val, Cosmos::CapContext &cxt) 
{
	val = _rItem->getName();
}

void RsrcItemCap::getPogoName(const Cosmos::Token &t, std::string &val, Cosmos::CapContext &cxt) 
{
	Core::InstrumentBase *iBase(_rItem->currInstrumentBase());
	if (!iBase)
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+" instrument not available"), 
						  ("ResourceItem="+_rItem->getName()));

	val = iBase->getPogoId(*_rItem);
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
RsrcCreatCap::Factory::Factory(): CapFactory(_rCrtCapPath.str())
{
	if (this != &_rCrtFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::CapFactory(RsrcCreator) only supports singleton existence.",
					 "Multiple existence requested");

	// Register our callbacks.
	Cosmos::CapDriverAnyCallback<RsrcCreatCap,RsrcCreatCap::Factory> *selectCb;
	add(selectCb = new Cosmos::CapDriverAnyCallback<RsrcCreatCap,RsrcCreatCap::Factory>(tSelItms,this));
	selectCb->addI(0,0,&RsrcCreatCap::selectItems);
	selectCb->addS(0,0,&RsrcCreatCap::selectNames);

	add(new Cosmos::CapDriverSCallback<RsrcCreatCap,RsrcCreatCap::Factory>(tSelMsk, this, &RsrcCreatCap::selectMask,0));
	add(new Cosmos::CapDriverICallback<RsrcCreatCap,RsrcCreatCap::Factory>(tShift,  this, &RsrcCreatCap::shiftMask,0));
	add(new Cosmos::CapDriverSCallback<RsrcCreatCap,RsrcCreatCap::Factory>(tCreate, this, &RsrcCreatCap::createRsrc,0));
}

RsrcCreatCap::Factory::~Factory()
{
}

void RsrcCreatCap::Factory::doInit(Cosmos::CapContext&)
{
}

void RsrcCreatCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &RsrcCreatCap::Factory::getDescription() const 
{
	return _rsrcCreateDescription;
}

RsrcCreatCap *RsrcCreatCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	RsrcCreatCap *dvr = static_cast<RsrcCreatCap*>(cxt.getDriver(this));
	if (!dvr) cxt.setDriver(this, dvr = new RsrcCreatCap);
	return dvr;
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
RsrcCreatCap::RsrcCreatCap():
	CapDriver(_rCrtFactory)
{
}

RsrcCreatCap::~RsrcCreatCap()
{
}

void RsrcCreatCap::selectItems(const Cosmos::Token&, const Cosmos::ConstArrayOfInt &arr, int,int, Cosmos::CapContext&, bool)
{
	_bitmask = 0;				// Clear mask for selection process.
	for(int i(0); i < arr.size(); ++i)
		_bitmask += arr[i];
}

void RsrcCreatCap::selectNames(const Cosmos::Token&, const Cosmos::ConstArrayOfString &arr, int,int, Cosmos::CapContext&, bool)
{
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	_bitmask = 0;				// Clear mask for selection process.
	for(int i(0); i < arr.size(); ++i)
		_bitmask |= rMgr.getResourceId(arr[i].c_str()).getMask();
}

void RsrcCreatCap::selectMask(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	_bitmask = val;
}

void RsrcCreatCap::shiftMask(const Cosmos::Token&, int val, Cosmos::CapContext&, bool) 
{
	_bitmask.shift(val);
}

void RsrcCreatCap::createRsrc(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
	TesterBusCap::getHWC(cxt,ResourceManager::Reference().createResourceGroup(val, _bitmask));
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
