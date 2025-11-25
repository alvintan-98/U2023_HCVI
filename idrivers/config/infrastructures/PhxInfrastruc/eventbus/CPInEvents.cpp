/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "CPInEvents.h" // Assure can compile standalone
#include "core/instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "CpiDataSeqEvAction.h"
#include "CpiHwDirectEvAction.h"
#include "XDB/Phoenix/derived/registers/CPIN_ONLY.h"
#include <iomanip>

using namespace LTXC;
using Phoenix::CPInEvents;

//-----------------------------------------------------------------------------
namespace {
	// The ActionCreator for the common CPIn Events.
	class CPInEvAcc : public Core::EventLink::ActionCreator {
	public: 
		CPInEvAcc(): ActionCreator("CPInEvents") {}
		~CPInEvAcc() {}
		void createAction(Core::EventMessage&, Core::EventLink&, 
						  const Core::EventLink::Capability&, bool actNGen,
						  const Core::EventMessage::Intent&) const;
		void applicableResources(Core::Resource&, const Core::InstrumentInfo&, 
								 const Core::EventLink::Capability&) const;
	private: // Disallow copies of any kind.
		CPInEvAcc(const CPInEvAcc&);
		CPInEvAcc &operator=(const CPInEvAcc&);
	};
	//-----------------------------------------------------
	CPInEvAcc _cpinEvAcc; // A static <singleton> object.
}

//-----------------------------------------------------------------------
CPInEvents::CPInEvents(const Core::InstrumentInfo &i, Phoenix::InstrumentPciFabric &instrPci, Core::RegisterBus &s0, 
					   Core::RegisterBus &s1, Core::RegisterBus &s2):
	CpiEventLink(i, instrPci, s0, s1, s2)
{
	// Add the generic DataSequence and HwDirect capabilities, with CPIn dual segment usage.
	CpiDataSeqEvent::registerToLink (*this, _cpinEvAcc, /*numSegments*/2);
	CpiHwDirectEvent::registerToLink(*this, _cpinEvAcc, 
									 Core::EventLink::Capability::getEmptyAttMap(),
									 Core::EventLink::Capability::getEmptyAttMap());
}

CPInEvents::~CPInEvents()
{
}

//-----------------------------------------------------------------------
bool CPInEvents::_segAlign(Core::HWContext &hwc, int segNum, std::ostream *ostr)
{
	if (ostr == 0) return false; // Only valid in a check mode.

	Core::RegisterBus &bus(getRegisterBus(segNum));
	if (!static_cast<CpiRegBus&>(bus.wrappedBus()).isSegEventActive())
		return false;			// Event link not active, skip alignment.
	
	Core::Register &reg(hwc.getRegister());
	using namespace CPIN_ONLY;
	reg.setRegisterBus(bus);
	unsigned evMapStore[2][8]; // store previous event mapping by  direction and index
	{ // save current event mapping
		using namespace SEG1::CPIN;
		for (int edx(0); edx<8; ++edx) {
			reg.write(EVMAP, EVMAP_PTR_WE | (edx << EVMAP_PTR_OFFSET) | EVMAP_OUT);
			evMapStore[0][edx] = reg.read(EVMAP) & EVMAP_EV;
			// Set Event#edx for 1 to 1 mapping from board to bus, for both In/Out.
			reg.write(EVMAP, EVMAP_EV_WE  | (edx << EVMAP_EV_OFFSET));
			reg.write(EVMAP, EVMAP_PTR_WE | (edx << EVMAP_PTR_OFFSET));
			evMapStore[1][edx] = reg.read(EVMAP) & EVMAP_EV;
			reg.write(EVMAP, EVMAP_EV_WE  | (edx << EVMAP_EV_OFFSET));
		}
	}

	reg.setRegisterBus(getRegisterBus(0)); // Enable alignment in cpi segment interface. (Seg0 reg space).
	if (segNum == 1) reg.write(SEG0::CPIN::EV1DBG, SEG0::CPIN::EV1DBG_ALGN_EN);
	else             reg.write(SEG0::CPIN::EV2DBG, SEG0::CPIN::EV2DBG_ALGN_EN);
	reg.read(SEG0::CPIN::ERX_CSR); // Dummy read to assure data flush on this bus.

	reg.setRegisterBus(bus); // Enable alignment in external segment interface.
	{ 
		// ** All ready, 
		using namespace SEG1::CPIN;
		// Enable alignment mode in external segment.
		reg.write(EVRDBG, EVRDBG_ALGN_EN);
		reg.read(EVRDBG); // Dummy read to assure data flush for EVRDBG
    }
    _downStreamSegAlign(hwc, segNum, NULL);
    reg.setRegisterBus(bus); // Enable alignment in external segment interface.
    {
		using namespace SEG1::CPIN;
		//  Generate the alignment event. FPGA HardCodes this to event Bit#1.
		reg.write(EVGEN, (EVGEN_EV_WE | (2 << EVGEN_EV_OFFSET)));
		reg.read(EVGEN); 	// Dummy read
	}
	// Read / verify the result.
	unsigned int rstat(reg.read(SEG1::CPIN::EVRDBG));
	bool err((rstat & SEG1::CPIN::EVRDBG_ALGN_EN) != 0);
    err |= _downStreamSegAlign(hwc, segNum, ostr);

	reg.setRegisterBus(getRegisterBus(0)); // Verify result. (Seg0 reg space).
	unsigned int cstat(reg.read((segNum == 1) ? SEG0::CPIN::EV1DBG : SEG0::CPIN::EV2DBG));
	err |= ((cstat & ((segNum == 1) ? SEG0::CPIN::EV1DBG_ALGN_EN : SEG0::CPIN::EV2DBG_ALGN_EN)) != 0);

	*ostr<<", Slot["<<imaSlot()<<"]:"<<bus.getName(false)
		 <<"="<<std::hex<<rstat<<"/"<<cstat<<std::dec;
//std::cout << "CPInEvents::_segAlign" << ", Slot["<<imaSlot()<<"]:"<<bus.getName(false) <<"=" <<std::hex<<rstat<<"/"<<cstat<<std::dec<<std::endl;
	{ // restore previous event mapping
		using namespace SEG1::CPIN;
		reg.setRegisterBus(bus);
		for (int edx(0); edx<8; ++edx) {
			reg.write(EVMAP, (EVMAP_PTR_WE | (edx << EVMAP_PTR_OFFSET) | EVMAP_OUT |
			                  EVMAP_EV_WE  | evMapStore[0][edx]));
			reg.write(EVMAP, (EVMAP_PTR_WE | (edx << EVMAP_PTR_OFFSET) |
			                  EVMAP_EV_WE  | evMapStore[1][edx]));
		}
	}
	return err;
}

// Returns true if an error occurred; false = no errors
bool CPInEvents::localAlign(Core::HWContext &hwc, bool sNw, std::ostream *ostr)
{
	if (sNw)   return false;
	if (!ostr) return false;

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus(0));
	using namespace CPIN_ONLY::SEG0::CPIN; // Use the SEG0 address space.
	reg.write(EMSYNC_OP, (EMSYNC_OP_LMSYNC | // LocalSync to flusg SegToSlave event Fifo.
						  EMSYNC_OP_DAT_WE | (0x80 << EMSYNC_OP_DAT_OFFSET)));
	reg.read(EMSYNC_OP); // Dummy read to assure data flush on this bus.

	// Set loopback mode and enable functional control.
	reg.write(ERX_CSR, (ERX_CSR_LP_WE | ERX_CSR_LP |
						ERX_CSR_EN_WE | ERX_CSR_EN));
	bool err(false);
	err |= _segAlign(hwc, 1, ostr);
	err |= _segAlign(hwc, 2, ostr);

	reg.setRegisterBus(getRegisterBus(0)); // restore to normal operation.
	reg.write(ETX_CSR, ETX_CSR_SRC_WE);	// Set to normal source mode.
	reg.write(ERX_CSR, (ERX_CSR_EN_WE | ERX_CSR_EN | // Enable normal operation.
						ERX_CSR_LP_WE)); // Disable loopback.
	return err;
}

//-----------------------------------------------------------------------
void CPInEvents::defaultSetup(Core::HWContext &hwc)
{
	clearAllocations();
	_segDefault(hwc, getRegisterBus(1));
	_segDefault(hwc, getRegisterBus(2));
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
// Singleton action creator for CPIn, using generic EventLink baseclass knowledge.
void CPInEvAcc::createAction(Core::EventMessage &msg, Core::EventLink &iLink, 
							 const Core::EventLink::Capability &evCap, bool actNGen,
							 const Core::EventMessage::Intent &utt) const
{
	if (&evCap.getActionCreator() != this) return; // Not our capability, nothing to do.
	const Cosmos::TokenCode *dSeqTCode(Phoenix::CpiDataSeqEvent::matchUserIntent(utt,evCap));
	const Cosmos::TokenCode *hDirTCode(Phoenix::CpiHwDirectEvent::matchUserIntent(utt,evCap));
	if (!dSeqTCode && !hDirTCode) return;					// No match, nothing to do.
	// Determine which segment(s) to map
	Core::Resource seg1(iLink.getInstrInfo().getInstr().getRegisterBusByIndex(1).getRsrcId());
	Core::Resource seg2(iLink.getInstrInfo().getInstr().getRegisterBusByIndex(2).getRsrcId());
	seg1 &= utt.getResource();
	seg2 &= utt.getResource();
	if (dSeqTCode) {
		if (seg1.any())
			msg.addAction(new Phoenix::CpiDataSeqEvent(*dSeqTCode, actNGen, seg1, utt,
			                                           static_cast<Phoenix::ImaEvent&>(msg),
			                                           static_cast<Phoenix::CpiEventLink&>(iLink), /*segNum*/ 1),
			              actNGen);
		if (seg2.any())
			msg.addAction(new Phoenix::CpiDataSeqEvent(*dSeqTCode, actNGen, seg2, utt,
			                                           static_cast<Phoenix::ImaEvent&>(msg),
			                                           static_cast<Phoenix::CpiEventLink&>(iLink), /*segNum*/ 2),
			              actNGen);
	}
	if (hDirTCode) {
		if (seg1.any())
			msg.addAction(new Phoenix::CpiHwDirectEvent(*hDirTCode, actNGen, seg1, utt,
			                                           static_cast<Phoenix::ImaEvent&>(msg),
			                                           static_cast<Phoenix::CpiEventLink&>(iLink), /*segNum*/ 1),
			              actNGen);
		if (seg2.any())
			msg.addAction(new Phoenix::CpiHwDirectEvent(*hDirTCode, actNGen, seg2, utt,
			                                           static_cast<Phoenix::ImaEvent&>(msg),
			                                           static_cast<Phoenix::CpiEventLink&>(iLink), /*segNum*/ 2),
			              actNGen);
	}
}

void CPInEvAcc::applicableResources(Core::Resource &rsrc, const Core::InstrumentInfo &iInfo, 
									const Core::EventLink::Capability &evCap) const
{
	if (&evCap.getActionCreator() != this) 
		rsrc -= rsrc;			// Set to null resource group.
	else {
		Core::Resource seg1(iInfo.getInstr().getRegisterBusByIndex(1).getRsrcId());
		Core::Resource seg2(iInfo.getInstr().getRegisterBusByIndex(2).getRsrcId());
		seg1 &= rsrc;		// Set to first resource of selected segments.
		seg2 &= rsrc;
		rsrc  = seg1.getFirstResourceItem();
		rsrc |= seg2.getFirstResourceItem();
	}
}

//--------------------------------------------------------------------------------
