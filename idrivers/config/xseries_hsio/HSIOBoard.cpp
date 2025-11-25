/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "HSIOBoard.h" // 1st include to assure can compile standalone.
#include "instrument_generic/generic/IdEeprom.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "xseries_initMgr/UTLXInit.h"
#include "registers/HSIO.h"
#include "HSIOGlobals.h"
#include "HsioInstrCal.h"

using namespace LTXC;
using Xseries::HSIOBoard;

//-----------------------------------------------------------------------------
HSIOBoard::HSIOBoard(const Core::InstrumentInfo &iInfo, Core::RegisterBus &bBus, 
                     Core::RegisterBus &hBus, Core::IdEeprom *id) :
    InstrumentModule(iInfo, "HSIO"),
    _BI_Fpga(iInfo, getName()+"_BIBB"),
    _SD_1_Fpga(iInfo, getName()+"_SD_1"),
    _SD_2_Fpga(iInfo, getName()+"_SD_2"),
    _bigBus(bBus), _hugeBus(hBus), _brdId(!id?iInfo.getId():id->getId()), _idEp(id)
{
    registerFpga(_BI_Fpga, true);
    registerFpga(_SD_1_Fpga);
    registerFpga(_SD_2_Fpga);
    _BI_Fpga.setLoadDelay(2000000); // Let BIBB settle before loading other FPGA's
    _SD_2_Fpga.setLoadDelay(1000000); // Let SD's settle before doing configFinalize
}

//-----------------------------------------------------------------------------
HSIOBoard::~HSIOBoard()
{
}

//-----------------------------------------------------------------------------
namespace {
    static const int HSIO_BI_FPGA_REV    = 0x08;
    static const int HSIO_BI_DIAG        = 0x0A;
    static const int HSIO_BI_RESET       = 0x0F;
    static const int HSIO_BI_SD_FPGA_REV = 0x12;
    static const int HSIO_BI_SD_DIAG     = 0x13;
}

//-----------------------------------------------------------------------------
void HSIOBoard::constructJtagChain(Core::JTagPort &chain)
{
    // Xseries backplanes do not have JTag chains.
    // DiamondX BI
    // This file is also  used in the DiamondX config driver, and this function is used only in DiamondX 
    Core::JTagDevice *bi_jdev   = new Core::JTagDevice(chain, "BIBB", 2, Core::JTagDevice::getControl("XC3S"));
    Core::JTagDevice *sd_1_jdev = new Core::JTagDevice(chain, "SD_1", 4, Core::JTagDevice::getControl("XC5V"));
    Core::JTagDevice *sd_2_jdev = new Core::JTagDevice(chain, "SD_2", 5, Core::JTagDevice::getControl("XC5V"));
    if (bi_jdev)
        _BI_Fpga.setJTagDevice(*bi_jdev);
    if (sd_1_jdev)
        _SD_1_Fpga.setJTagDevice(*sd_1_jdev);
    if (sd_2_jdev)
        _SD_2_Fpga.setJTagDevice(*sd_2_jdev);

    // No FPGA required since we do not want to reprogram this device with software release updates.
    new Core::JTagDevice(chain, "SD_FLASH",   3, Core::JTagDevice::getControl("XCF"));
    new Core::JTagDevice(chain, "BIBB_FLASH", 1, Core::JTagDevice::getControl("XCF"));
}

//-----------------------------------------------------------------------
void HSIOBoard::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace LTXC::XSeries_HSIO::HSIO_HUGE;

	rset.insert(RegisterObj(getInstrTypeInfo(), "BIBB", 0x0fffffff, RegisterObj::BasicTest, 
							_hugeBus.getRegisterTable().getReg(FX1::BDIAGHS),  // BDIAGHS is 32 bits wide
                            &_hugeBus.getRegisterTable().getReg(FX1::BADCMST), mItr));  // BADCMST is 28 bits wide
	rset.insert(RegisterObj(getInstrTypeInfo(), "SD", 0x000003ff, RegisterObj::BasicTest, 
							_hugeBus.getRegisterTable().getReg(FX1::SDIAG),  // SDIAG is 32 bits wide
                            &_hugeBus.getRegisterTable().getReg(FX1::STXSOSTADR), mItr));  // STXSOSTADR is 10 bits wide
	rset.insert(RegisterObj(getInstrTypeInfo(), "LAPIS", 0x00000007, RegisterObj::BasicTest, 
							_hugeBus.getRegisterTable().getReg(FX1::DIAGHI),  // DIAGHI is 16 bits wide
                            &_hugeBus.getRegisterTable().getReg(FX1::LANELOOP), mItr));  // LANELOOP is 3 bits wide
	rset.insert(RegisterObj(getInstrTypeInfo(), "LODI10", 0x0000001f, RegisterObj::BasicTest, 
							_hugeBus.getRegisterTable().getReg(FX1::LORXMD),  // LORXMD is 8 bits wide
                            &_hugeBus.getRegisterTable().getReg(FX1::LOLBDLY), mItr));  // LOLBDLY is 5 bits wide
	rset.insert(RegisterObj(getInstrTypeInfo(), "PLUTO", 0x0000ffff, RegisterObj::BasicTest, 
							_hugeBus.getRegisterTable().getReg(FX1::BPMUVCHCR),  // BPMUVCHCR is 16 bits wide 
                            &_hugeBus.getRegisterTable().getReg(FX1::BPMUVCLCR), mItr));  // BPMUVCLCR is 16 bits wide

}

//-----------------------------------------------------------------------
void HSIOBoard::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace LTXC::XSeries_HSIO::HSIO_HUGE;

    // Data Register
	RegisterObj bibbFpgaDat(getInstrTypeInfo(), "BIBB", 
             FX1::BADCMDATA_DATA,  // width of data register (mask)
             RegisterObj::MemoryPort, 
             _hugeBus.getRegisterTable().getReg(FX1::BADCMDATA),  // addr of data reg
             0, mItr);
    // Pointer Register
	RegisterObj bibbFpgaPtr(getInstrTypeInfo(), "BIBB",
             FX1::BADCMIND_INDEX,  // width of ptr reg; implies memory depth
             RegisterObj::AddrPointer + RegisterObj::DoNotTest,
             _hugeBus.getRegisterTable().getReg(FX1::BADCMIND),  // addr of ptr reg
             0, mItr);
	HydControlReg bibbFpgaHyd(new BasicMemAddrReg(bibbFpgaPtr, FX1::BADCMIND_INDEX));
	hset.insert(TestHydrant("BIBB_FPGA_RAM", bibbFpgaDat, bibbFpgaHyd));


    // Data Register
	RegisterObj sdFpgaDat(getInstrTypeInfo(), "SD", 
             FX1::STXSLDA_TX_SL,  // width of data register (mask)
             RegisterObj::MemoryPort, 
             _hugeBus.getRegisterTable().getReg(FX1::STXSLDA),  // addr of data reg
             0, mItr);
    // Pointer Register
	RegisterObj sdFpgaPtr(getInstrTypeInfo(), "SD",
             FX1::STXSLIX_TX_SL_IND,  // width of ptr reg; implies memory depth
             RegisterObj::AddrPointer + RegisterObj::DoNotTest,
             _hugeBus.getRegisterTable().getReg(FX1::STXSLIX),  // addr of ptr reg
             0, mItr);
	HydControlReg sdFpgaHyd(new BasicMemAddrReg(sdFpgaPtr, FX1::STXSLIX_TX_SL_IND));
	hset.insert(TestHydrant("SD_FPGA_RAM", sdFpgaDat, sdFpgaHyd));

}

//-----------------------------------------------------------------------
// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
// TODO: read/write tests should be implemented if/when dynamic loading is used
bool HSIOBoard::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
    bool alive(false);
    if (_state >= Configured) {
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(_bigBus);
        reg.write(HSIO_BI_DIAG, 0x1936); // Overwrite with debug value
        unsigned int hwr1 = reg.read(HSIO_BI_FPGA_REV); // Read revision register
        unsigned int dbg1 = reg.read(HSIO_BI_DIAG) & 0xFFFF; // Read debug value
        reg.write(HSIO_BI_DIAG, 0xa2cf);
        unsigned int hwr2 = reg.read(HSIO_BI_FPGA_REV); // Read registers again
        unsigned int dbg2 = reg.read(HSIO_BI_DIAG) & 0xFFFF;
        alive = ((hwr1 == hwr2) && 
            (dbg1 == 0x1936) &&
            (dbg2 == 0xa2cf)); // Make sure everything matches
        if (alive) {
            for (int i = 0;i < 2;i++) {
                reg.write(HSIO_BI_SD_DIAG, 0x1936); // Overwrite with debug value
                unsigned int sd_hwr1 = reg.read(HSIO_BI_SD_FPGA_REV); // Read revision register
                unsigned int sd_dbg1 = reg.read(HSIO_BI_SD_DIAG) & 0xFFFF; // Read debug value
                reg.write(HSIO_BI_SD_DIAG, 0xa2cf);
                unsigned int sd_hwr2 = reg.read(HSIO_BI_SD_FPGA_REV); // Read registers again
                unsigned int sd_dbg2 = reg.read(HSIO_BI_SD_DIAG) & 0xFFFF;
                alive = ((sd_hwr1 == sd_hwr2) && 
                    (sd_dbg1 == 0x1936) &&
                    (sd_dbg2 == 0xa2cf)); // Make sure everything matches
                if (alive)
                    break;
                reg.write(HSIO_BI_RESET,0x4); // If isAlive test failed, try BI reset once
                Cosmos::MicroSecDelay::wait(1000000);
            }
        }
        alive |= hwc.isSimMode();
    }
    if (str) *str << getStateString(alive);
    return alive;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
// Also sets the FPGA revisions for all FPGAs and CPLDs
void HSIOBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

    if (isAlive(hwc)) {
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(_bigBus);
        unsigned int designRev = (reg.read(HSIO_BI_FPGA_REV) & 0xFF) << 8;
        designRev |= (reg.read(HSIO_BI_FPGA_REV) >> 8) & 0xFF;
        setFpgaDesignRev(_BI_Fpga, designRev, designRev); // Set the FPGA Design rev to allow for SW revision checking.
        designRev = (reg.read(HSIO_BI_SD_FPGA_REV) & 0xFF) << 8;
        designRev |= (reg.read(HSIO_BI_SD_FPGA_REV) >> 8) & 0xFF;
        setFpgaDesignRev(_SD_1_Fpga, designRev, designRev); // Set the FPGA Design rev to allow for SW revision checking.
        setFpgaDesignRev(_SD_2_Fpga, designRev, designRev); // Set the FPGA Design rev to allow for SW revision checking.
        _state = IsAlive;
    }
    else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
        _state = ConfigError;
}

// Instantiate and initialize legacy drivers (occurs 1 time object instance).
void HSIOBoard::instantiateDrivers()
{
    UTL_XInit();
}

//-----------------------------------------------------------------------
// Use to initialize default setup (e.g., LOLBDLY) for the board based on system type (for DMDx, systemType = 0)
void HSIOBoard::initDefaultBoardSetup(Core::HWContext &hwc, int systemType)
{
    if (systemType == 0) { // Do default register setup for DMDx system
        using namespace LTXC::XSeries_HSIO::HSIO_HUGE;
        const unsigned int default_LOLBDLY_values[MAX_CHANNELS_PER_BOARD_HSIO] = { 0x00, 0x0A, 0x18, 0x16, 0x00, 0x0A, 0x1C, 0x1E };
        Core::Register &reg(hwc.getRegister());
        // Iterate over the board resources and program FX1::LOLBDLY (FMT004 / MAX_RESOURCES_PER_CHANNEL_HSIO resource) per lane
        int hsio_lane_index = 0;
        const Core::Resource &rsrc(getRsrcId());
        Core::RsrcItemIter itemIter(rsrc);
        ++itemIter; // Skip the 1st resource item (it represents the Slot number) to start with actual resource items of this module
        for (/* Intentionally left blank */; (!itemIter.atEnd()) && (hsio_lane_index < MAX_CHANNELS_PER_BOARD_HSIO); itemIter += MAX_RESOURCES_PER_CHANNEL_HSIO, ++hsio_lane_index) {
            reg.setResource(*itemIter);
            reg.write(FX1::LOLBDLY, default_LOLBDLY_values[hsio_lane_index]);
        }
    }
}

//-----------------------------------------------------------------------
// Initalize the HSIO (may occur multiple times after power-on).
void HSIOBoard::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
	if (_state >= Configured) {
		// Make sure the cal data object has been instantiated before cal expired
		// checking occurs.  This is the cal data object for cal expired checking
		// only, the actual cal data are found in ThctlBoardCalData.
		HsioInstrCal &caldata(HsioInstrCal::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
	}
}

//-----------------------------------------------------------------------
// Reset from any condition.
void HSIOBoard::selfReset(Core::HWContext &hwc)
{
}

//-----------------------------------------------------------------------
bool HSIOBoard::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
    return false;
}

//-----------------------------------------------------------------------
void HSIOBoard::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------
void HSIOBoard::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------------
