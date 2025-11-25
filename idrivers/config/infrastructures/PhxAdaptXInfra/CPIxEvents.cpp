/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CPIxEvents.h" // Assure can compile standalone
#include "testerbus/manager/TesterBusIf.h"
#include "cosmlib/numeric/EngValue.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiDataSeqEvAction.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiHwDirectEvAction.h"
#include <iomanip>

#include "registers/PHX_XADAPTER.h"

using namespace LTXC;
using Phoenix::CPIxEvents;

//-----------------------------------------------------------------------------
namespace {
	// The ActionCreator for the DataSequence Sync Event.
	class CPIxEvAcc : public Core::EventLink::ActionCreator {
	public: 
		CPIxEvAcc(): ActionCreator("CPIxEvents") {}
		~CPIxEvAcc() {}
		void createAction(Core::EventMessage&, Core::EventLink&, 
						  const Core::EventLink::Capability&, bool actNGen,
						  const Core::EventMessage::Intent&) const;
		void applicableResources(Core::Resource&, const Core::InstrumentInfo&, 
								 const Core::EventLink::Capability&) const;
	private: // Disallow copies of any kind.
		CPIxEvAcc(const CPIxEvAcc&);
		CPIxEvAcc &operator=(const CPIxEvAcc&);
	};
	//-----------------------------------------------------
	CPIxEvAcc _cpixEvAcc; // A static <singleton> object.

	//-----------------------------------------------------
	// Specialized HwDirect mechanism, for opcode mapping support.
	class CPIxHwDirectEvent : public Phoenix::CpiHwDirectEvent {
		bool _doIt;
		int _trgDly;
	public:
		CPIxHwDirectEvent(const Cosmos::TokenCode &t, bool a, const Core::Resource &r, 
						  const Core::EventMessage::Intent &i, 
						  Phoenix::ImaEvent &e, Phoenix::CpiEventLink &l):
			CpiHwDirectEvent(t, a, r, i, e, l), _doIt(false), _trgDly(0) {}
		virtual ~CPIxHwDirectEvent() {}

		bool validate(std::ostream&);
		void setup(Core::HWContext&); // Adds opcode mapping support to base class.
		void release(Core::HWContext&);
		void describeMapping(std::ostream&) const;

		double getTrigDlyLsb() const { // LSB = based on clockRef50.
			return 1.0/Core::TesterBusIf().getMasterClockFreq();
		}

	private: // Disallow copies of any kind.
		CPIxHwDirectEvent(const CPIxHwDirectEvent&);
		CPIxHwDirectEvent &operator=(const CPIxHwDirectEvent&);
	};
	enum { MaxTrigDly = (PHX_XADAPTER::SEG1::CPIX::FXEVDLY_DLY >> PHX_XADAPTER::SEG1::CPIX::FXEVDLY_DLY_OFFSET) };
	const Cosmos::PooledString _pOut("Out");
	const Cosmos::PooledString _pDIt("DoIt");
	const Cosmos::PooledString _pDly("Delay");
}

//-----------------------------------------------------------------------
CPIxEvents::CPIxEvents(const Core::InstrumentInfo &i, Phoenix::InstrumentPciFabric &instrPci, Core::RegisterBus &s0, Core::RegisterBus &s1):
	CpiEventLink(i, instrPci, s0, s1)
{
	// Add the DataSequence capabilities, specific to the CPIx capabilities.
	// Add the Generic CPI capabilities, specific to the CPIx capabilities.
	CpiDataSeqEvent::registerToLink  (*this, _cpixEvAcc);
	CPIxHwDirectEvent::registerToLink(*this, _cpixEvAcc,
									  Core::EventLink::Capability::getEmptyAttMap(),
									  Core::EventLink::Capability::parseAtMap(std::string(_pOut.cString())+"="+
																			  _pDIt.cString()+";"+
																			  _pDly.cString()+"=655us"));
}

CPIxEvents::~CPIxEvents()
{
}

bool CPIxEvents::localAlign(Core::HWContext &hwc, bool sNw, std::ostream *ostr)
{
	if (sNw)   return false;
	if (!ostr) return false;

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus(0));
	using namespace PHX_XADAPTER::SEG0::CPIX; // Use the SEG0 address space.
	reg.write(EMSYNC_OP, (EMSYNC_OP_LMSYNC | // LocalSync to flush SegToSlave event Fifo.
						  EMSYNC_OP_DAT_WE | (0x80 << EMSYNC_OP_DAT_OFFSET)));
	reg.read(EMSYNC_OP); // Dummy read to assure data flush on this bus.

	reg.write(ETX_CSR, ETX_CSR_SRC_WE);	// Set to normal source mode.
	reg.write(ERX_CSR, (ERX_CSR_EN_WE | ERX_CSR_EN | // Enable normal operation.
						ERX_CSR_LP_WE)); // Disable loopback.
	return false;
}

//-----------------------------------------------------------------------
void CPIxEvents::defaultSetup(Core::HWContext &hwc)
{
	clearAllocations();
	_segDefault(hwc, getRegisterBus(1)); // Set common segment defaults.

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus(1));
	using namespace PHX_XADAPTER::SEG1; // Set to Segment1 access.
}

//-----------------------------------------------------------------------
void CPIxEvAcc::createAction(Core::EventMessage &msg, Core::EventLink &iLink, 
							 const Core::EventLink::Capability &evCap, bool actNGen,
							 const Core::EventMessage::Intent &utt) const
{
	if (&evCap.getActionCreator() != this) return; // Not our capability, nothing to do.
	const Cosmos::TokenCode *dSeqTCode(Phoenix::CpiDataSeqEvent::matchUserIntent(utt,evCap));
	const Cosmos::TokenCode *hDirTCode(CPIxHwDirectEvent::matchUserIntent(utt,evCap));
	if (!dSeqTCode & !hDirTCode) return;

	// CPIx datasequencer control is whole instrument
	Core::Resource rsrc(iLink.getInstrInfo().getRsrcId());
	rsrc &= utt.getResource(); // And to instrument resources.
	if (dSeqTCode)
		msg.addAction(new Phoenix::CpiDataSeqEvent(*dSeqTCode, actNGen, rsrc, utt, 
												   static_cast<Phoenix::ImaEvent&>(msg),
												   static_cast<Phoenix::CpiEventLink&>(iLink)),
					  actNGen);
	if (hDirTCode)
		msg.addAction(new CPIxHwDirectEvent(*hDirTCode, actNGen, rsrc, utt,
											static_cast<Phoenix::ImaEvent&>(msg),
											static_cast<Phoenix::CpiEventLink&>(iLink)),
					  actNGen);
}

void CPIxEvAcc::applicableResources(Core::Resource &rsrc, const Core::InstrumentInfo &iInfo,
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
bool CPIxHwDirectEvent::validate(std::ostream &errDetail)
{
	if (CpiHwDirectEvent::validate(errDetail))
		return true;			// Donot add anything if error.
	if ((_hwEI & CpiHwDirectEvent::CodeMask) != CpiHwDirectEvent::OpcCode)
		return false;	 // Not an action opcode, nothing extra to do.

	Core::EventMessage::Intent::AttributeMap::const_iterator aItr;
	aItr = getIntent().getAttributes().find(_pOut);
	if (aItr != getIntent().getAttributes().end()) { 
		if (!aItr->second.empty()) 
			_doIt = *aItr->second.begin() == _pDIt;
		if (!_doIt) { 
			errDetail<<"Invalid attribute. Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
					 <<"', Intent["<<getIntent().getName()<<"] Out='";
			if (!aItr->second.empty()) errDetail<<*aItr->second.begin();
			errDetail<<"', expected='"<<_pDIt<<"'";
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

void CPIxHwDirectEvent::setup(Core::HWContext &hwc)
{
	CpiHwDirectEvent::setup(hwc); // Let CPI do the common setup.

	Core::Register &reg(hwc.getRegister());
	using namespace PHX_XADAPTER::SEG1::CPIX; // Use the SEG1 CPIX address space.
	reg.setRegisterBus(_instrLink.getRegisterBus(1));

	if ((_hwEI & CpiHwDirectEvent::CodeMask) != CpiHwDirectEvent::OpcCode) {
            int wdata(((_hwEI & CpiHwDirectEvent::CodeMask) == CpiHwDirectEvent::ActCode)?2:0); // enable for actors. instrument driver enables/disables for generators
		wdata  |= XSYNCEN_S1_WE;
		wdata <<= ((_hwEI&7) *4); // Shift into position.
		reg.write(XSYNCEN, wdata);
	}
	else 
		reg.write(FXEVDLY, (FXEVDLY_PTR_WE | FXEVDLY_DLY_WE
							| (_doIt ? FXEVDLY_EN : 0)
							| ((_hwEI  <<FXEVDLY_PTR_OFFSET) & FXEVDLY_PTR)
							| ((_hwEI  <<FXEVDLY_OPC_OFFSET) & FXEVDLY_OPC)
							| ((_trgDly<<FXEVDLY_DLY_OFFSET) & FXEVDLY_DLY)));
}

void CPIxHwDirectEvent::release(Core::HWContext &hwc)
{
	CpiHwDirectEvent::release(hwc); // Let CPI do the common release.

	Core::Register &reg(hwc.getRegister());
	using namespace PHX_XADAPTER::SEG1::CPIX; // Use the SEG1 CPIX address space.
	reg.setRegisterBus(_instrLink.getRegisterBus(1));

	if ((_hwEI & CpiHwDirectEvent::CodeMask) != CpiHwDirectEvent::OpcCode)
		reg.write(XSYNCEN, (XSYNCEN_S1_WE << ((_hwEI&7) *4))); // Clear XSYNC I/O enable.
	else
		reg.write(FXEVDLY, (FXEVDLY_PTR_WE | FXEVDLY_DLY_WE	// Turn off / clear Opc&Dly
							| ((_hwEI <<FXEVDLY_PTR_OFFSET) & FXEVDLY_PTR)));
}

void CPIxHwDirectEvent::describeMapping(std::ostream &ostr) const
{
	if ((_hwEI & CpiHwDirectEvent::CodeMask) != CpiHwDirectEvent::OpcCode)
		CpiHwDirectEvent::describeMapping(ostr); // Let CPI do the common setup.
	else {
		ostr<<"S"<<_instrLink.getInstrInfo().getSlotId()
			<<"(opc"<<(int)(_hwEI&7);
		if (_doIt) ostr<<"=DoIt";
		if (_trgDly > 0)
			ostr<<",Dly"<<Cosmos::SecondsValue(_trgDly*getTrigDlyLsb());
		ostr<<")";
	}
}

//-----------------------------------------------------------------------
