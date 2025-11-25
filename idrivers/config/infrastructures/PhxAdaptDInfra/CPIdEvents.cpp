/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CPIdEvents.h" // Assure can compile standalone
#include "testerbus/manager/TesterBusIf.h"
#include "cosmlib/numeric/EngValue.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiDataSeqEvAction.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiHwDirectEvAction.h"
#include <iomanip>

#include "registers/PHX_DADAPTER.h"

using namespace LTXC;
using Phoenix::CPIdEvents;

//-----------------------------------------------------------------------------
namespace {
	// The ActionCreator for the common CPId Events.
	class CPIdEvAcc : public Core::EventLink::ActionCreator {
	public: 
		CPIdEvAcc(): ActionCreator("CPIdEvents") {}
		~CPIdEvAcc() {}
		void createAction(Core::EventMessage&, Core::EventLink&, 
						  const Core::EventLink::Capability&, bool actNGen,
						  const Core::EventMessage::Intent&) const;
		void applicableResources(Core::Resource&, const Core::InstrumentInfo&, 
								 const Core::EventLink::Capability&) const;
	private: // Disallow copies of any kind.
		CPIdEvAcc(const CPIdEvAcc&);
		CPIdEvAcc &operator=(const CPIdEvAcc&);
	};
	//-----------------------------------------------------
	CPIdEvAcc _cpidEvAcc; // A static <singleton> object.

	//-----------------------------------------------------
	// Specialized HwDirect mechanism, for opcode mapping support.
	class CPIdHwDirectEvent : public Phoenix::CpiHwDirectEvent {
		int _trgEvOut;
		int _trgDly;
	public:
		CPIdHwDirectEvent(const Cosmos::TokenCode &t, bool a, const Core::Resource &r, 
						  const Core::EventMessage::Intent &i, 
						  Phoenix::ImaEvent &e, Phoenix::CpiEventLink &l):
			CpiHwDirectEvent(t, a, r, i, e, l), _trgEvOut(0), _trgDly(0) {}
		virtual ~CPIdHwDirectEvent() {}

		bool validate(std::ostream&);
		void setup(Core::HWContext&); // Adds opcode mapping support to base class.
		void release(Core::HWContext&);
		void describeMapping(std::ostream&) const;

		double getTrigDlyLsb() const { // LSB = 10ns based on clockRef50.
			return 0.5/Core::TesterBusIf().getMasterClockFreq();
		}

	private: // Disallow copies of any kind.
		CPIdHwDirectEvent(const CPIdHwDirectEvent&);
		CPIdHwDirectEvent &operator=(const CPIdHwDirectEvent&);
	};
	enum { MaxTrigDly = (PHX_DADAPTER::SEG1::CPID::DIATRGDLY_DLY >> PHX_DADAPTER::SEG1::CPID::DIATRGDLY_DLY_OFFSET) };
	Cosmos::TokenCodeSet hwOut(false);	// CodeSet for Out types.
	const Cosmos::TokenCode _eHwE0("Ev0", 0, hwOut);
	const Cosmos::TokenCode _eHwE1("Ev1", 1, hwOut);
	const Cosmos::TokenCode _eHwE2("Ev2", 2, hwOut);
	const Cosmos::TokenCode _eHwE3("Ev3", 3, hwOut);
	const Cosmos::PooledString _pOut("Out");
	const Cosmos::PooledString _pDly("Delay");
}

//-----------------------------------------------------------------------
CPIdEvents::CPIdEvents(const Core::InstrumentInfo &i, Phoenix::InstrumentPciFabric &instrPci, Core::RegisterBus &s0, Core::RegisterBus &s1):
	CpiEventLink(i, instrPci, s0, s1)
{
	// Add the Generic CPI capabilities, specific to the CPId capabilities.
	CpiDataSeqEvent::registerToLink  (*this, _cpidEvAcc);
	CPIdHwDirectEvent::registerToLink(*this, _cpidEvAcc,
									  Core::EventLink::Capability::getEmptyAttMap(),
									  Core::EventLink::Capability::parseAtMap(std::string(_pOut.cString())+
																			  "="+hwOut.list()+";"+
																			  _pDly.cString()+"=655us"));
}

CPIdEvents::~CPIdEvents()
{
}

bool CPIdEvents::localAlign(Core::HWContext &hwc, bool sNw, std::ostream *ostr)
{
	if (sNw)   return false;
	if (!ostr) return false;

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus(0));
	using namespace PHX_DADAPTER::SEG0::CPID; // Use the SEG0 address space.
	reg.write(EMSYNC_OP, (EMSYNC_OP_LMSYNC | // LocalSync to flush SegToSlave event Fifo.
						  EMSYNC_OP_DAT_WE | (0x80 << EMSYNC_OP_DAT_OFFSET)));
	reg.read(EMSYNC_OP); // Dummy read to assure data flush on this bus.

	reg.write(ETX_CSR, ETX_CSR_SRC_WE);	// Set to normal source mode.
	reg.write(ERX_CSR, (ERX_CSR_EN_WE | ERX_CSR_EN | // Enable normal operation.
						ERX_CSR_LP_WE)); // Disable loopback.
	return false;
}

//-----------------------------------------------------------------------
void CPIdEvents::defaultSetup(Core::HWContext &hwc)
{
	clearAllocations();
	_segDefault(hwc, getRegisterBus(1)); // Set common segment defaults.

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus(1));
	using namespace PHX_DADAPTER::SEG1; // Set to Segment1 access.
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
// Singleton action creator for CPId, using generic EventLink baseclass knowledge.
void CPIdEvAcc::createAction(Core::EventMessage &msg, Core::EventLink &iLink, 
							 const Core::EventLink::Capability &evCap, bool actNGen,
							 const Core::EventMessage::Intent &utt) const
{
	if (&evCap.getActionCreator() != this) return; // Not our capability, nothing to do.
	const Cosmos::TokenCode *dSeqTCode(Phoenix::CpiDataSeqEvent::matchUserIntent(utt,evCap));
	const Cosmos::TokenCode *hDirTCode(CPIdHwDirectEvent::matchUserIntent(utt,evCap));
	if (!dSeqTCode && !hDirTCode) return;

	// CPId control is whole instrument
	Core::Resource rsrc(iLink.getInstrInfo().getRsrcId());
	rsrc &= utt.getResource(); // And to instrument resources.
	if (dSeqTCode)
		msg.addAction(new Phoenix::CpiDataSeqEvent(*dSeqTCode, actNGen, rsrc, utt, 
												   static_cast<Phoenix::ImaEvent&>(msg),
												   static_cast<Phoenix::CpiEventLink&>(iLink)),
					  actNGen);
	if (hDirTCode)
		msg.addAction(new CPIdHwDirectEvent(*hDirTCode, actNGen, rsrc, utt,
											static_cast<Phoenix::ImaEvent&>(msg),
											static_cast<Phoenix::CpiEventLink&>(iLink)),
					  actNGen);
}

void CPIdEvAcc::applicableResources(Core::Resource &rsrc, const Core::InstrumentInfo &iInfo, 
									const Core::EventLink::Capability &evCap) const
{
	if (&evCap.getActionCreator() != this) 
		rsrc -= rsrc;			// Set to null resource group.
	else {
		rsrc &= iInfo.getRsrcId(); // Verify instrument is selected.
		if (rsrc.any())			// Truncate to single resource (first on slot).
			rsrc = rsrc.getFirstResourceItem();
    }
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
bool CPIdHwDirectEvent::validate(std::ostream &errDetail)
{
	if (CpiHwDirectEvent::validate(errDetail))
		return true;			// Donot add anything if error.
	if ((_hwEI & CpiHwDirectEvent::CodeMask) != CpiHwDirectEvent::OpcCode)
		return false;	 // Not an action opcode, nothing extra to do.

	Core::EventMessage::Intent::AttributeMap::const_iterator aItr;
	aItr = getIntent().getAttributes().find(_pOut);
	if (aItr != getIntent().getAttributes().end()) { 
		const Cosmos::TokenCode *oCd(0); // Parse output codes.
		if (!aItr->second.empty()) 
			oCd = hwOut.find(aItr->second.begin()->cString());
		
		if (oCd) _trgEvOut = oCd->code();
		else {
			errDetail<<"Invalid attribute. Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
					 <<"', Intent["<<getIntent().getName()<<"] Out='";
			if (!aItr->second.empty()) errDetail<<*aItr->second.begin();
			errDetail<<"', expected="<<hwOut.list();
			return true;
		}
	}
	aItr = getIntent().getAttributes().find(_pDly);
	if (aItr != getIntent().getAttributes().end()) {
		std::string dstr("<-->");
		if (aItr->second.empty()) _trgDly = -1; // Force validate err if no value.
		else {
			dstr = aItr->second.begin()->cString();
			_trgDly = (int) (Cosmos::SecondsValue(dstr, -1) / getTrigDlyLsb());
		}
		if ((_trgDly < 0) || (_trgDly > MaxTrigDly)) {
			_trgDly = 0;
			errDetail<<"Invalid delay value. Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
					 <<"', Intent["<<getIntent().getName()<<"] Delay='"<<dstr
					 <<"', Max="<<Cosmos::SecondsValue(+MaxTrigDly*getTrigDlyLsb());
			return true;
		}
	}
	return false;				// No errors.
}

void CPIdHwDirectEvent::setup(Core::HWContext &hwc)
{
	CpiHwDirectEvent::setup(hwc); // Let CPI do the common setup.
	if ((_hwEI & CpiHwDirectEvent::CodeMask) != CpiHwDirectEvent::OpcCode)
		return;					// Not an action opcode, nothing extra to do.

	Core::Register &reg(hwc.getRegister());
	using namespace PHX_DADAPTER::SEG1::CPID; // Use the SEG1 CPID address space.
	reg.setRegisterBus(_instrLink.getRegisterBus(1));
	reg.write(DIATRGDLY, (DIATRGDLY_PTR_WE | DIATRGDLY_DAT_WE | DIATRGDLY_EN
						  | ((_trgEvOut<<DIATRGDLY_PTR_OFFSET) & DIATRGDLY_PTR)
						  | ((_hwEI    <<DIATRGDLY_OPC_OFFSET) & DIATRGDLY_OPC)
						  | ((_trgDly  <<DIATRGDLY_DLY_OFFSET) & DIATRGDLY_DLY)));
}

void CPIdHwDirectEvent::release(Core::HWContext &hwc)
{
	CpiHwDirectEvent::release(hwc); // Let CPI do the common release.
	if ((_hwEI & CpiHwDirectEvent::CodeMask) != CpiHwDirectEvent::OpcCode)
		return;					// Not an action opcode, nothing extra to do.

	Core::Register &reg(hwc.getRegister());
	using namespace PHX_DADAPTER::SEG1::CPID; // Use the SEG1 CPID address space.
	reg.setRegisterBus(_instrLink.getRegisterBus(1)); // Turn off enable, clear Opc&Dly
	reg.write(DIATRGDLY, (DIATRGDLY_PTR_WE | DIATRGDLY_DAT_WE
						  | ((_trgEvOut<<DIATRGDLY_PTR_OFFSET) & DIATRGDLY_PTR)));
}

void CPIdHwDirectEvent::describeMapping(std::ostream &ostr) const
{
	if ((_hwEI & CpiHwDirectEvent::CodeMask) != CpiHwDirectEvent::OpcCode)
		CpiHwDirectEvent::describeMapping(ostr); // Let CPI do the common setup.
	else {
		ostr<<"S"<<_instrLink.getInstrInfo().getSlotId()
			<<"(opc"<<(int)(_hwEI&7)<<"=u"<<_trgEvOut;
		if (_trgDly > 0)
			ostr<<",Dly"<<Cosmos::SecondsValue(_trgDly*getTrigDlyLsb());
		ostr<<")";
	}
}

//-----------------------------------------------------------------------
