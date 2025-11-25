/*************************************************************************\    
* (c) Copyright 2016-2016 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "ViperTopHat.h" // Assure can compile standalone
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/jtag/JTagMaster.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"
#include <boost/lexical_cast.hpp>

#define INSTALL_REGTABLE 1
#include "../adriver/include/PHX_VIPER_TOPHAT.h"  // Viper-TopHat::VTHAT  register definition
#undef INSTALL_REGTABLE

using namespace LTXC;
using Tailor::ViperTopHat;

namespace {
    Core::InstrumentId _ViperId("LTXC","PHX_VIPER","00.AA","969-1665","0");
    Tailor::TailorFactory<ViperTopHat> myFac(_ViperId.getFullName().c_str(), "LTXC_PHX_RF32_ADAPTER");

    const XDB::RegisterTable topRegs("ViperSPI", PHX_VIPER_TOPHAT::SPIBUS::installRegTable);
}

//-----------------------------------------------------------------------------
ViperTopHat::ViperTopHat(const Core::InstrumentId &id, Tailor::TailorHwInterface &hwif):
    TailorInstrModule(id, hwif),
    _myFpga(getInstrInfo(), "VTHAT"),
	_rawBus(hwif.getSpiBus(0), hwif.getRegisterBus(), "TopBus", 5, true, topRegs),
    _myBus(_rawBus.registerToBusManager())
{ 
    registerFpga(_myFpga);

    Core::JTagPort &jport(hwif.getJTagPort(0));
    _myFpga.setJTagDevice(*new Core::JTagDevice(jport, _myFpga.getName(), 3, Core::JTagDevice::getControl("XC6S")));
	jport.master().setPortIndependentMaxSpeed(jport, 10);	//	Set Viper JTag to 10MHz max
}

ViperTopHat::~ViperTopHat()
{
}

void ViperTopHat::finalizeConstruction()
{
	getInstrInfo().getInstr().getBus().registerRegBus(_myBus); // Make available to all.
}

void ViperTopHat::identifyUnisonIDrivers()
{
}

void ViperTopHat::instantiateDrivers()
{
}

const std::string &ViperTopHat::getInstallDir() const
{
	return myFac.findInstallDir();
}

const std::string &ViperTopHat::getFactoryName() const
{
	return myFac.name();
}

//-----------------------------------------------------------------------------
// Resource config interfaces
int ViperTopHat::getResourceSpaceSize() const
{
    //FIXME: Should be a global define.
    return 4;  // Viper TopHat has 2 RF horns with Rx/Tx support == 4 user accessable resources.
}

void ViperTopHat::initBus(const Cosmos::BitMask &userRsrcs)
{
    Cosmos::BitMask hwMsk;
    if (userRsrcs.any())
        hwMsk += userRsrcs.first();
    _rawBus.setupBusInfo(userRsrcs, hwMsk); // $ user resources with 1 (global) HW Resource.
}

//-----------------------------------------------------------------------------
void ViperTopHat::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	_rawBus.addTestRegisters(rset, getName()); // All we have is the FPGA_DIAG register provided by the IP module.
}

void ViperTopHat::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	_rawBus.addTestHydrants(hset, getName()); // All we have is the SPIIP_LFSR hydrant provided by the IP module.
}

//-----------------------------------------------------------------------------
void ViperTopHat::hwProbe(Core::HWContext &hwc)
{
    _state = Instanciated;
}

void ViperTopHat::configFinalize(Core::HWContext &hwc, ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	if (isAlive(hwc)) {
        _state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(_myBus);
        using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
        unsigned int tmpRev(reg.read(FPGA_REV));	
        // Only 16 bit readback on channel, move MS nibble of rev to conform
        // Plagiarized this line from ltxc_phx_ucst/config/UcstInstrument.cpp
        unsigned int designRev(((tmpRev&0xf000) << 4) | (tmpRev&0xfff)); 
        unsigned int pureRev(designRev & (FPGA_REV_MAJOR | FPGA_REV_MINOR));
        setFpgaDesignRev(_myFpga, designRev, pureRev);
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

//-----------------------------------------------------------------------------
// Create the special Resource Groups for the instrument.
void ViperTopHat::createSpecialGroups()
{
	Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
	Cosmos::BitMask tMsk;
    for (int chanId(0); chanId < getResourceSpaceSize(); ++chanId) {
        tMsk = 0; tMsk += chanId + _rawBus.getBaseRsrc();

        std::string chnName = "Slot";
        chnName += boost::lexical_cast<std::string>(getSlotId());
        chnName += ".WaveG";  // FIXME:  What DSP channel name to use??
        chnName += ((chanId % 2) == 0) ? "_RX" : "_TX";
        chnName += boost::lexical_cast<std::string>((chanId / 2) +1);
        rmgr.createResourceGroup(chnName, tMsk); // First name is the User AdapterBoard channel ID.
    }

    rmgr.growResourceGroup("VIPER", getInstrInfo().getManagedResources().getMask());

	setRsrcList(_rawBus.getBaseMask()); // Build a RsrcId for our module.
	_rawBus.assignRsrcId(getRsrcId()); // Then assign it back to the Bus.
}

//-----------------------------------------------------------------------------
bool ViperTopHat::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Configured) {
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(_myBus);

        using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
        reg.write(FPGA_DIAG, 0xa382);  // Try to talk to seg diag fpga regs.
        unsigned int hwr1 = reg.read(FPGA_REV);
        unsigned int dbg1 = reg.read(FPGA_DIAG);
        reg.write(FPGA_DIAG, 0xdb91);
        unsigned int hwr2 = reg.read(FPGA_REV);
        unsigned int dbg2 = reg.read(FPGA_DIAG);
        alive = ((hwr1 == hwr2) &&
                 ((dbg1 & 0xffff) == 0xa382) &&
                 ((dbg2 & 0xffff) == 0xdb91));

        alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

//--------------------------------------------------------------------------
bool ViperTopHat::checkAndClearStatus(Core::TesterBus::ErrorStatus &)
{
    return false;
}

//-----------------------------------------------------------------------------
void ViperTopHat::selfReset(Core::HWContext &hwc)
{
	  Core::Register &reg(hwc.getRegister());
	  reg.setRegisterBus(_myBus);
	  //reg.write(UCST_B::ST_SW_OFF_DLY, 0); // No specified minimum
}

//-----------------------------------------------------------------------------
