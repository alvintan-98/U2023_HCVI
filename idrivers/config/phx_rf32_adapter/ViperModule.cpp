/*************************************************************************\    
* (c) Copyright 2016-2016 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "ViperModule.h" // Assure can compile standalone.
#include <boost/lexical_cast.hpp>

#include "registers/PHX_RF32_ADAPTER.h"	// RF32 Adapter is a basic XAdapter for now.

using namespace LTXC;
using Phoenix::ViperModule;

//--------------------------------------------------------------------------
ViperModule::ViperModule(const Core::InstrumentInfo &iInfo, bool exists,
                         Phoenix::AdapterCPIx &cpi, const XDB::RegisterTable &clkRegs):
	InstrumentModule(iInfo, "ViperMod"),
	_clkJtag(cpi.getJTagPort("JTag1"), CPIxJTag::Port1_E1, "ClkModJtag"),
    _topJtag(cpi.getJTagPort("JTag1"), CPIxJTag::Port1_E0, "TopHatJtag"),
    _myFpga(iInfo, "VDDS"),
	_rawBus(cpi.allocateSpiPort(1), cpi.getRegisterBus("Seg1"), "ClkBus", 20, true, clkRegs),
    _myBus(_rawBus.registerToBusManager()),
    _topHatItf(cpi, cpi.allocateSpiPort(2))
{
    if (exists) {
        registerFpga(_myFpga);
        _myFpga.setJTagDevice(*new Core::JTagDevice(_clkJtag, _myFpga.getName(), 1, Core::JTagDevice::getControl("XC6S")));

        cpi.registerJTagPort(_clkJtag);
        cpi.registerJTagPort(_topJtag);

        _state = Instanciated;
    }
    else _state = NonExistent;
}

ViperModule::~ViperModule()
{
}

void ViperModule::finalizeConstruction()
{
	getInstrInfo().getInstr().getBus().registerRegBus(_myBus); // Make available to all.
}

int ViperModule::getResourceSpaceSize() const
{
    // FIXME  Should be a global define since this is a user visible resource.
    return 6; // Viper provides 6 CLK resources.
}

void ViperModule::initBus(const Cosmos::BitMask &clkMask)
{
	Cosmos::BitMask hwMsk;
	if (clkMask.any())
		hwMsk += clkMask.first();
	_rawBus.setupBusInfo(clkMask, hwMsk); // Assign bus rsrcMask with global HW access.
}

void ViperModule::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	_rawBus.addTestRegisters(rset, getName()); // All we have is the FPGA_DIAG register provided by the IP module.
}

void ViperModule::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	_rawBus.addTestHydrants(hset, getName()); // All we have is the SPIIP_LFSR hydrant provided by the IP module.
}

//--------------------------------------------------------------------------
void ViperModule::createSpecialGroups()
{
	Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
	Cosmos::BitMask tMsk;
	std::string	DdsClocks[ 3 ] = { "RX", "TX", "ClkRef" };
	for (int idx = 0; idx < 3; idx++ )
	{
#if 0
    for (int chanId(0); chanId < getResourceSpaceSize(); ++chanId) {
#else
		for (int chanId(0); chanId < 2; ++chanId) {
#endif
			tMsk = 0; tMsk += chanId + idx * 2 +  _rawBus.getBaseRsrc();

        std::string chnName = "Slot";
        chnName += boost::lexical_cast<std::string>(getSlotId());
#if 0
        chnName += ".DSP_Clk";  // FIXME:  What DSP channel name to use??
#else
			chnName += ".DDS_" + DdsClocks[ idx ]; 
#endif
        chnName += boost::lexical_cast<std::string>(chanId +1);
        rmgr.createResourceGroup(chnName, tMsk); // First name is the User AdapterBoard channel ID.
    }
	}

	setRsrcList(_rawBus.getBaseMask()); // Build a RsrcId for our module.
	_rawBus.assignRsrcId(getRsrcId()); // Then assign it back to the Bus.
}

//--------------------------------------------------------------------------
bool ViperModule::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Instanciated) {
		Core::Register &reg(hwc.getRegister());
		using namespace PHX_RF32_ADAPTER::SPIBUS::VDDS; 
		reg.setRegisterBus(_myBus);
		reg.write(FPGA_DIAG, 0x3b82);
		unsigned int hwr1 = reg.read(FPGA_REV);
		unsigned int dbg1 = reg.read(FPGA_DIAG);
		reg.write(FPGA_DIAG, 0x74cd);
		unsigned int hwr2 = reg.read(FPGA_REV);
		unsigned int dbg2 = reg.read(FPGA_DIAG);
		alive = ((hwr1 == hwr2) &&
				 (dbg1 == 0x3b82) &&
				 (dbg2 == 0x74cd));
		alive |= hwc.isSimMode();
        if (!alive && (str != 0))
            *str<<std::hex<<"("
                <<hwr1<<","<<dbg1<<","
                <<hwr2<<","<<dbg2<<") "<<std::dec;
	}
	if (str) *str << getStateString(alive);
	return alive;
}

void ViperModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do no redo other than first time.

	if (isAlive(hwc)) {
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.

		using namespace PHX_RF32_ADAPTER::SPIBUS::VDDS; 
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_myBus);
        unsigned int tmpRev(reg.read(FPGA_REV));	
        // Only 16 bit readback on channel, move MS nibble of rev to conform
        // Plagiarized this line from ltxc_phx_ucst/config/UcstInstrument.cpp
        unsigned int designRev(((tmpRev&0xf000) << 4) | (tmpRev&0xfff)); 
		unsigned int pureRev(designRev & (FPGA_REV_MAJOR | FPGA_REV_MINOR));
		setFpgaDesignRev(_myFpga, designRev, pureRev);

        _rawBus.configFinalize(hwc);
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

//--------------------------------------------------------------------------
bool ViperModule::checkAndClearStatus(Core::TesterBus::ErrorStatus &)
{
    return false;
}

//--------------------------------------------------------------------------
void ViperModule::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
}

void ViperModule::selfReset(Core::HWContext &hwc)
{
    Core::Register &reg(hwc.getRegister());
    using namespace PHX_RF32_ADAPTER::SPIBUS::VDDS; // Set to VCLK register space.
    reg.setRegisterBus(_myBus);

    // FIXME  default clk module settings.

    //reg.write(DVAL_P, (DVAL_P_FIFO_RESET_WE | DVAL_P_FIFO_RESET | DVAL_P_PTR_WE));
    //reg.write(DVAL,  200); // Val 0 = photoMos switch   open delay =  200us
}

//--------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------
ViperModule::TopHatItf::TopHatItf(Phoenix::AdapterCPIx &b, Core::SPI_Bus &s):
    _bus(b), _spi(s)
{
}

ViperModule::TopHatItf::~TopHatItf()
{
}

const Core::InstrumentInfo &ViperModule::TopHatItf::parentInstrInfo()
{ 
    return _bus.getInstrInfo(); 
}

double ViperModule::TopHatItf::measTemp(Core::HWContext &hwc, int i) 
{
    return _bus.getTemp(hwc, i);
}

Core::RegisterBus &ViperModule::TopHatItf::getRegisterBus()
{
    return _bus.getRegisterBus("Seg1");
}

Core::I2C_Bus &ViperModule::TopHatItf::getI2cBus(int)
{
    return _bus.getI2cBus("CpiB2");
}

Core::SPI_Bus &ViperModule::TopHatItf::getSpiBus(int)
{
    return _spi;
}

Core::JTagPort &ViperModule::TopHatItf::getJTagPort(int)
{
    return _bus.getJTagPort("TopHatJtag");
}

int ViperModule::TopHatItf::numI2cBuses() const
{
    return 1;
}

int ViperModule::TopHatItf::numSpiBuses() const
{
    return 1;
}

int ViperModule::TopHatItf::numJTagPorts() const
{
    return 1;
}

Core::USB_Port &ViperModule::TopHatItf::getUsbPort(int idx)
{
    return Core::USB_Port::getNullPort();
}

//----------------------------------------------------------------------------------------------------------
