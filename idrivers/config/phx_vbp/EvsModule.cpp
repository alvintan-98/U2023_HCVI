/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"
#include "ThctlImaFabric.h"
#include "XDB/Phoenix/derived/registers/PHX_VTAP.h"

#include <iomanip>

using namespace LTXC;
using Phoenix::EvsModule;

namespace {
}

//--------------------------------------------------------------------------
EvsModule::EvsModule(Core::InstrumentInfo &iInfo, Core::RegisterBus &bus):
	InstrumentModule(iInfo, "EVS"),	_myBus(bus), _imaFabric(0)
{ 

	CpiRegBus &cpiBus(static_cast<CpiRegBus&>(_myBus.wrappedBus()));
	cpiBus.setSegEventActive(false); // Event link is not connected on EVS. This would be redundant.
}

EvsModule::~EvsModule()
{
}

void EvsModule::establishImaFabric(ThctlImaFabric &ifab)
{
	_imaFabric = &ifab;
}

//-----------------------------------------------------------------------
void EvsModule::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	TestSupport::SegBusRegRsrcIter *sItr(new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(),1));
	using namespace Core::TestSupport;
	using namespace PHX_VTAP::SEG1; // EVS in on Seg1 bus.
	// CPIn inserts FPGA_DIAG automatically.
	rset.insert(RegisterObj(getInstrTypeInfo(), "EVS", 0x3ffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(VTMC::STFRCXOR), 0, sItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "EVS", 0x0fff0fff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(VTMC::LTRG_MCMSK),
							&_myBus.getRegisterTable().getReg(VTMC::LTRG_SMSK), sItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "EVS", 0xffffffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(VTMC::LTRG_SMSK),
							&_myBus.getRegisterTable().getReg(VTMC::LTRG_MCMSK), sItr));

	ModMaskRegRsrcIter *mItr(new ModMaskRegRsrcIter(getInstrTypeInfo(),"0-4",getName()));
	rset.insert(RegisterObj(getInstrTypeInfo(), "EVS", 0xfffff, RegisterObj::BasicTest,
							_myBus.getRegisterTable().getReg(VTMC::F0_MASK0),
							&_myBus.getRegisterTable().getReg(VTMC::F1_MASK0), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "EVS", 0xfffff, RegisterObj::BasicTest,
							_myBus.getRegisterTable().getReg(VTMC::F1_MASK0),
							&_myBus.getRegisterTable().getReg(VTMC::F0_MASK0), mItr));
}

void EvsModule::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	TestSupport::SegBusRegRsrcIter *sItr(new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(),1));
	using namespace Core::TestSupport;
	using namespace PHX_VTAP::SEG1; // EVS in on Seg1 bus.
	// CPIn provides Remote SegBus LFSR automatically.

	RegisterObj flogDat(getInstrTypeInfo(), "EVS", 
						VTMC::FLOG_DAT, RegisterObj::MemoryPort, 
						_myBus.getRegisterTable().getReg(VTMC::FLOG), 0, sItr);
	RegisterObj flogPtr(getInstrTypeInfo(), "EVS", VTMC::FLOG_P_ADR,
						RegisterObj::AddrPointer+RegisterObj::DoNotTest,
						_myBus.getRegisterTable().getReg(VTMC::FLOG_P), 0, sItr);
	HydControlReg flogHyd(new BasicMemAddrReg(flogPtr, VTMC::FLOG_P_ADR, VTMC::FLOG_P_ADR_WE));
	hset.insert(TestHydrant("EVS_MLOG", flogDat, flogHyd));
}

//--------------------------------------------------------------------------
bool EvsModule::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);

	if (_state >= Configured) {
		Core::Register &reg(hwc.getRegister());
		using namespace PHX_VTAP::SEG1; // Set to Segment1 access.
		reg.setRegisterBus(_myBus);
		reg.write(VTMC::FPGA_DIAG, 0x1235);	// Try to talk to EVS fpga regs.
		unsigned int hwr1 = reg.read(VTMC::FPGA_REV);
		unsigned int dbg1 = reg.read(VTMC::FPGA_DIAG);
		reg.write(VTMC::FPGA_DIAG, 0xa7ce);
		unsigned int hwr2 = reg.read(VTMC::FPGA_REV);
		unsigned int dbg2 = reg.read(VTMC::FPGA_DIAG);
		alive = ((hwr1 == hwr2) && 
				 ((dbg1 & 0xffff) == 0x1235) &&
				 ((dbg2 & 0xffff) == 0xa7ce));
		alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

//--------------------------------------------------------------------------
// Initialize for EVS FPGA load.
void EvsModule::configInitialize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	// Disable event-link to the slots when EVS is going away for (re)load.
	//  If not disabled, the PLL's on the CPI's will loose there clock
	//  and may enter a un-recoverable state, needing power-cycle/reload to correct.
	if (_imaFabric && (cmode >= InstrumentConfig::Load)) {
		_imaFabric->disableEventLink(hwc);
		hwc.usDelay().wait();		// Wait for all slots before continuing.
	}
	InstrumentModule::configInitialize(hwc, cmode);
}

// Finalize the config (occurs 1 time object instance).
void EvsModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	using namespace PHX_VTAP::SEG1; // Set to our segment Bus.
	if (_state != Configured) return; // Do no redo other than first time.

	// Issue a reset on our external interface, Not the HW / Instrument itself.
	static_cast<CpiRegBus&>(_myBus.wrappedBus()).resetExternalInterface(hwc.getRegister());

	if (isAlive(hwc)) {
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
		//		Core::Register &reg(hwc.getRegister());
		//		reg.setRegisterBus(_myBus);
		//		unsigned int designRev(reg.read(VTMC::FPGA_REV));
		//		unsigned int   pureRev(designRev & (VTMC::FPGA_REV_MAJOR | VTMC::FPGA_REV_MINOR));
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

//-----------------------------------------------------------------------
namespace {
    bool detectError(const std::string vstr) {
        for(int i(0), len(vstr.size()); i < len-5; ++i) {
            if (tolower(vstr[i+0]) != 'e') continue;
            if (tolower(vstr[i+1]) != 'r') continue;
            if (tolower(vstr[i+2]) != 'r') continue;
            if (tolower(vstr[i+3]) != 'o') continue;
            if (tolower(vstr[i+4]) != 'r') continue;
            return true; // Matched error.
        }
        return false; // No detect if we get here.
    }
}

void EvsModule::displayExtra(Core::HWContext& context, std::ostream &str, 
                             Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
	if ((int) flgs & Core::ConfigDisplay::Errors) {
        // Scan our attributes and look for an Error entry.  If an Error entry exists, report as Error Status.
        //  The clockRef programming and the Event alignment report status to attributes as OK or xxxErrorxxx
        bool pflg(false);
        const Attributes &attTbl(getAttributes());
        for(Attributes::const_iterator itr(attTbl.begin()), etr(attTbl.end()); itr != etr; ++itr) 
            if (detectError(itr->second)) {
                if (pflg) str<<",";
                else      str<<offs;
                str<<itr->first<<"="<<itr->second;
                pflg = true;
            }
    }
}

//--------------------------------------------------------------------------
