/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "CPIqEvents.h" // Assure can compile standalone
#include "core/instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "CpiDataSeqEvAction.h"
#include "CpiHwDirectEvAction.h"
#include "XDB/Phoenix/derived/registers/CPIQ_ONLY.h"
#include <iomanip>

using namespace LTXC;
using Phoenix::CPIqEvents;

//-----------------------------------------------------------------------------
namespace {
	// The ActionCreator for the common CPIq Events.
	class CPIqEvAcc : public Core::EventLink::ActionCreator {
	public: 
		CPIqEvAcc(): ActionCreator("CPIqEvents") {}
		~CPIqEvAcc() {}
		void createAction(Core::EventMessage&, Core::EventLink&, 
						  const Core::EventLink::Capability&, bool actNGen,
						  const Core::EventMessage::Intent&) const;
		void applicableResources(Core::Resource&, const Core::InstrumentInfo&, 
								 const Core::EventLink::Capability&) const;
	private: // Disallow copies of any kind.
		CPIqEvAcc(const CPIqEvAcc&);
		CPIqEvAcc &operator=(const CPIqEvAcc&);
	};
	//-----------------------------------------------------
	CPIqEvAcc _cpiqEvAcc; // A static <singleton> object.
}

//-----------------------------------------------------------------------
CPIqEvents::CPIqEvents(const Core::InstrumentInfo &i, Phoenix::InstrumentPciFabric &instrPci, Core::RegisterBus &s0, 
					   Core::RegisterBus &s1, Core::RegisterBus &s2, Core::RegisterBus &s3, Core::RegisterBus &s4):
	CpiEventLink(i, instrPci, s0, s1, s2, s3, s4)
{
	// Add the generic DataSequence and HwDirect capabilities, with 4-segments
	CpiDataSeqEvent::registerToLink (*this, _cpiqEvAcc, /*numSegments*/ 4);
	CpiHwDirectEvent::registerToLink(*this, _cpiqEvAcc, 
									 Core::EventLink::Capability::getEmptyAttMap(),
									 Core::EventLink::Capability::getEmptyAttMap());
}

CPIqEvents::~CPIqEvents()
{
}

//-----------------------------------------------------------------------
bool CPIqEvents::_segAlign(Core::HWContext &hwc, int segNum, std::ostream *ostr)
{
	if (ostr == 0) return false; // Only valid in a check mode.

	Core::RegisterBus &bus(getRegisterBus(segNum));
	if (!static_cast<CpiRegBus&>(bus.wrappedBus()).isSegEventActive())
		return false;			// Event link not active, skip alignment.
	
	Core::Register &reg(hwc.getRegister());
	using namespace CPIQ_ONLY;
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
	XDB::REG_ADDR_TYPE EVnDBG(0);
	XDB::REG_MASK_TYPE EVnDBG_ALGN_EN(0);
	if      (segNum == 1) { EVnDBG = SEG0::CPIN::EV1DBG;  EVnDBG_ALGN_EN = SEG0::CPIN::EV1DBG_ALGN_EN; }
	else if (segNum == 2) { EVnDBG = SEG0::CPIN::EV2DBG;  EVnDBG_ALGN_EN = SEG0::CPIN::EV2DBG_ALGN_EN; }
	else if (segNum == 3) { EVnDBG = SEG0::CPIN4::EV3DBG; EVnDBG_ALGN_EN = SEG0::CPIN4::EV3DBG_ALGN_EN; }
	else if (segNum == 4) { EVnDBG = SEG0::CPIN4::EV4DBG; EVnDBG_ALGN_EN = SEG0::CPIN4::EV4DBG_ALGN_EN; }
	if (EVnDBG) {
		reg.write(EVnDBG, EVnDBG_ALGN_EN);
		reg.read(SEG0::CPIN::ERX_CSR); // Dummy read to assure data flush on this bus.
	}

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

	*ostr<<", Slot["<<imaSlot()<<"]:"<<bus.getName(false)
		 <<"="<<std::hex<<rstat;

	if (EVnDBG) {
		reg.setRegisterBus(getRegisterBus(0)); // Verify result. (Seg0 reg space).
		unsigned int cstat(reg.read(EVnDBG));
		err |= ((cstat & EVnDBG_ALGN_EN) != 0);

		*ostr<<"/"<<cstat<<std::dec;
	}
	*ostr<<std::dec;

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
bool CPIqEvents::localAlign(Core::HWContext &hwc, bool sNw, std::ostream *ostr)
{
	if (sNw)   return false;
	if (!ostr) return false;
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus(0));
	using namespace CPIQ_ONLY::SEG0::CPIN; // Use the SEG0 address space.
	reg.write(EMSYNC_OP, (EMSYNC_OP_LMSYNC | // LocalSync to flusg SegToSlave event Fifo.
						  EMSYNC_OP_DAT_WE | (0x80 << EMSYNC_OP_DAT_OFFSET)));
	reg.read(EMSYNC_OP); // Dummy read to assure data flush on this bus.

	// Set loopback mode and enable functional control.
	reg.write(ERX_CSR, (ERX_CSR_LP_WE | ERX_CSR_LP |
						ERX_CSR_EN_WE | ERX_CSR_EN));
	bool err(false);
	err |= _segAlign(hwc, 1, ostr);
	err |= _segAlign(hwc, 2, ostr);
	err |= _segAlign(hwc, 3, ostr);
	err |= _segAlign(hwc, 4, ostr);

	reg.setRegisterBus(getRegisterBus(0)); // restore to normal operation.
	reg.write(ETX_CSR, ETX_CSR_SRC_WE);	// Set to normal source mode.
	reg.write(ERX_CSR, (ERX_CSR_EN_WE | ERX_CSR_EN | // Enable normal operation.
						ERX_CSR_LP_WE)); // Disable loopback.
	return err;
}

//-----------------------------------------------------------------------
void CPIqEvents::defaultSetup(Core::HWContext &hwc)
{
	clearAllocations();
	_segDefault(hwc, getRegisterBus(1));
	_segDefault(hwc, getRegisterBus(2));
	_segDefault(hwc, getRegisterBus(3));
	_segDefault(hwc, getRegisterBus(4));
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
// Singleton action creator for CPIq, using generic EventLink baseclass knowledge.
void CPIqEvAcc::createAction(Core::EventMessage &msg, Core::EventLink &iLink, 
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
	Core::Resource seg3(iLink.getInstrInfo().getInstr().getRegisterBusByIndex(3).getRsrcId());
	Core::Resource seg4(iLink.getInstrInfo().getInstr().getRegisterBusByIndex(4).getRsrcId());
	seg1 &= utt.getResource();
	seg2 &= utt.getResource();
	seg3 &= utt.getResource();
	seg4 &= utt.getResource();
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
		if (seg3.any())
			msg.addAction(new Phoenix::CpiDataSeqEvent(*dSeqTCode, actNGen, seg3, utt,
			                                           static_cast<Phoenix::ImaEvent&>(msg),
			                                           static_cast<Phoenix::CpiEventLink&>(iLink), /*segNum*/ 3),
			              actNGen);
		if (seg4.any())
			msg.addAction(new Phoenix::CpiDataSeqEvent(*dSeqTCode, actNGen, seg4, utt,
			                                           static_cast<Phoenix::ImaEvent&>(msg),
			                                           static_cast<Phoenix::CpiEventLink&>(iLink), /*segNum*/ 4),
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
		if (seg3.any())
			msg.addAction(new Phoenix::CpiHwDirectEvent(*hDirTCode, actNGen, seg3, utt,
			                                           static_cast<Phoenix::ImaEvent&>(msg),
			                                           static_cast<Phoenix::CpiEventLink&>(iLink), /*segNum*/ 3),
			              actNGen);
		if (seg4.any())
			msg.addAction(new Phoenix::CpiHwDirectEvent(*hDirTCode, actNGen, seg4, utt,
			                                           static_cast<Phoenix::ImaEvent&>(msg),
			                                           static_cast<Phoenix::CpiEventLink&>(iLink), /*segNum*/ 4),
			              actNGen);
	}
}

void CPIqEvAcc::applicableResources(Core::Resource &rsrc, const Core::InstrumentInfo &iInfo, 
									const Core::EventLink::Capability &evCap) const
{
	if (&evCap.getActionCreator() != this) 
		rsrc -= rsrc;			// Set to null resource group.
	else {
		Core::Resource seg1(iInfo.getInstr().getRegisterBusByIndex(1).getRsrcId());
		Core::Resource seg2(iInfo.getInstr().getRegisterBusByIndex(2).getRsrcId());
		Core::Resource seg3(iInfo.getInstr().getRegisterBusByIndex(3).getRsrcId());
		Core::Resource seg4(iInfo.getInstr().getRegisterBusByIndex(4).getRsrcId());
		seg1 &= rsrc;		// Set to first resource of selected segments.
		seg2 &= rsrc;
		seg3 &= rsrc;
		seg4 &= rsrc;
		rsrc  = seg1.getFirstResourceItem();
		rsrc |= seg2.getFirstResourceItem();
		rsrc |= seg3.getFirstResourceItem();
		rsrc |= seg4.getFirstResourceItem();
	}
}

//--------------------------------------------------------------------------------
