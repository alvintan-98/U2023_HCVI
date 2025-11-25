//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBFPGA.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *   DIGHB FPGA Module
*/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// hummingbird
#include "DIGHBFPGA.h"

// core
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"

// XDB
#include "registers/HBDIG.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace LTXC;
using Phoenix::DIGHBFPGA;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace {
    class DigHB_RsrcWriter : public Phoenix::CpiRegBus::SegBusRsrcWriter {
    public:
        DigHB_RsrcWriter           (const DigHB_RsrcWriter&) = delete; // No copies / assignment allowed.
        DigHB_RsrcWriter &operator=(const DigHB_RsrcWriter&) = delete;

        DigHB_RsrcWriter() {}
        ~DigHB_RsrcWriter() {}

        static DigHB_RsrcWriter &get() {
            static DigHB_RsrcWriter *self(new DigHB_RsrcWriter); // Compiler assures 1time thread-safe instantiation.
            return *self;
        }

        // Used at instrument startup to verify PCIe bar size of the bus.
        int getNeededHwRsrcs(const Cosmos::BitMask &msk) {
            return 2; // Only 2 rsrcs per FPGA/SegBus.
        }

        void setupBusInfo(Phoenix::CpiRegBus &rbus, const Cosmos::BitMask &bmask) {
            Cosmos::BitMask hwMask("0-1");
            hwMask.shift(bmask.first());
            // Setup needs the true Segment HW size to create the PCIe resource modifier added to the mem-mapped register address.
            SegBusRsrcWriter::setupBusInfo(rbus, hwMask);

            setBaseMask(rbus, bmask); // Save/overwrite the _baseMsk with all channel A,B,C,D x2 channel resources
        }

        // Our worker method.  Need to fold A,B,C,D resources to the DigHB-FPGA-SegBus resource value 0,1 or both.
        void setResource(const Core::Resource &rsrc, Core::Register &reg, Phoenix::CpiRegBus &rbus)
        {
            // Something selected to get here. IE. Nulls are handled at parent rbus.
            //                      A    B    C     D
            // base Mask is:  Seg1-bits: 0,1, 4,5  8, 9, 12,13.
            //                Seg2-bits: 2,3, 6,7 10,11, 14,15.
            Cosmos::BitMask tmpRsrc(rbus.getBaseMask()); // Mask to our segment resources.  
            rsrc.andToMask(tmpRsrc, false); // First access without siteMask.
            if (!tmpRsrc.isSingle())		
                tmpRsrc &= rsrc.getSiteRsrcs(); // Not single, mask to site resources.
	
            if (tmpRsrc.isSingle()) { // Directly use individual resource, siteless or sited.
                int rval((tmpRsrc.first() - rbus.getBaseRsrc()) % 4); // Fold A,B,C,D to 0 or 1 value.
                shiftRsrcCode(rbus, reg, rval);
            }
            else if (!tmpRsrc.any())
                setNoopRsrcCode(rbus, reg); // Nothing selected, use noop resource.
            else {
                unsigned int rawMask(tmpRsrc.extract(rbus.getBaseRsrc()));
                unsigned int hmask = rawMask & 0x3; // A-port rsrcs.
                hmask |= (rawMask >>  4) & 0x3; // B-port rsrcs.
                hmask |= (rawMask >>  8) & 0x3; // C-port rsrcs.
                hmask |= (rawMask >> 12) & 0x3; // D-port rsrcs.
                if      (hmask == 1) shiftRsrcCode(rbus, reg, 0); 
                else if (hmask == 2) shiftRsrcCode(rbus, reg, 1); 
                else setAllRsrcCode(rbus, reg); // All rsrcs - hardwired selection.
            }
        }

        // For Broadcast, RSRC_MSK must always be used to setup the Broadcast RsrcMem.
        void setForBroadcast(const Cosmos::BitMask &bcstMask, Core::Register &reg, Phoenix::CpiRegBus &rbus)
        {
            Cosmos::BitMask tmpRsrc(rbus.getBaseMask()); // Focus to rBus resources.
            tmpRsrc &= bcstMask;

            unsigned int rawMask(tmpRsrc.extract(rbus.getBaseRsrc()));
            unsigned int hmask = rawMask & 0x3; // A-port rsrcs.  Build up hmask for RSRC_MSK
            hmask |= (rawMask >>  4) & 0x3; // B-port rsrcs.
            hmask |= (rawMask >>  8) & 0x3; // C-port rsrcs.
            hmask |= (rawMask >> 12) & 0x3; // D-port rsrcs.

            using namespace HBDIG::SEG1::CPIN;
            reg.setRsrcCode(0);
            reg.write(RSRC_MSK_P, RSRC_MSK_P_CLR | RSRC_MSK_P_ADR_WE); // Reset pointer and clear RsrcMask.
            reg.write(RSRC_MSK, hmask);  //  Write new mask.
        }
    };
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBFPGA methods
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBFPGA::DIGHBFPGA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
DIGHBFPGA::DIGHBFPGA(const std::string& name, const Core::InstrumentInfo &instr_info, Core::RegisterBus &reg_bus):
	InstrumentModule(instr_info, name),
	_bus(reg_bus),
	_fpga(instr_info, "DIGHB"),
	_adcSpi(_mutex, 0, "AdcSPI", _bus),
	_flashSpi(_mutex, 1, "FlashSPI", _bus),
    _hbFlash(instr_info, "HbCode", _flashSpi, 0x1000000, 256, 5), // Limit to 5MHz
	_spiFpga(instr_info, "FlashImage", _hbFlash, &_hbLoader, false)
{
	registerFpga(_fpga); // JTagFpga is default version for the standard SW config process.

    Phoenix::CpiRegBus &segBus(static_cast<Phoenix::CpiRegBus&>(_bus.wrappedBus()));
    DigHB_RsrcWriter::get().setWriter(segBus); // Assign our resource writer to fold our mux inputs to the real FPGA resource.
	//_status_error = segBus.registerStatusItem("HBDIG::ERROR", Core::HwStatus::Error, STAT, (STAT_MEM_OU|STAT_BIST_ER|STAT_CPU_ERR|STAT_LOCK_ERR), 0, true);
	//_status_busy  = segBus.registerStatusItem("HBDIG::BUSY",  Core::HwStatus::Busy,  STAT, (STAT_BIST_BUSY|STAT_REL_BUSY|STAT_DDS_BUSY), 0, true);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBFPGA::isAlive
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool DIGHBFPGA::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive = false;
	if (_state >= Configured) 
	{
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_bus);
		using namespace HBDIG::SEG1;
		reg.write(CPIN::FPGA_DIAG, 0xa382);
		unsigned int hwr1 = reg.read(CPIN::FPGA_REV);
		unsigned int dbg1 = reg.read(CPIN::FPGA_DIAG);
		reg.write(CPIN::FPGA_DIAG, 0xdb91);
		unsigned int hwr2 = reg.read(CPIN::FPGA_REV);
		unsigned int dbg2 = reg.read(CPIN::FPGA_DIAG);
		alive = ((hwr1 == hwr2) && (dbg1 & 0xFFFF) == 0xA382 && (dbg2 & 0xFFFF) == 0xDB91);
		alive |= hwc.isSimMode();
		if (!alive && str)
			*str << std::hex << hwr1 << "," << dbg1 << "," << hwr2 << "," << dbg2 << std::dec;
	}
	if (str) 
		*str << getStateString(alive);
	return alive;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBFPGA::checkAndClearStatus
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool DIGHBFPGA::checkAndClearStatus(Core::TesterBus::ErrorStatus &error_status)
{
//	if (_status_error->isSet()) 
//	{
//		Core::HWContext hwc;
//		Core::Register &reg(hwc.getRegister());
//		if (!reg.isSimMode()) 
//		{
//			reg.setRegisterBus(_bus);
//			unsigned long status = reg.read(STAT);
//			std::stringstream detail;
//			detail<<"DIGHBERR(0x"<<std::hex<<status<<std::dec<<"):";
//			if (status & (STAT_ERR_MASK | STATUS_BUSY_MASK))
//				reg.write();
//			error_status.insertError(getSlotId(), 0x40000010, detail.str());
//		}
//	}
	return false;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBFPGA::finalizeConstruction
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHBFPGA::finalizeConstruction(Core::JTagDevice *jdev)
{
	if (jdev) 
		_fpga.setJTagDevice(*jdev);
	// In U5.x add this code to allow spi debug access:
	//getInstrInfo().getInstr().getBus().registerSpiBusForDebugAccess(_adcSpi);
	//getInstrInfo().getInstr().getBus().registerSpiBusForDebugAccess(_flashSpi);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBFPGA::probeWrapup(Core::HWContext&)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHBFPGA::probeWrapup(Core::HWContext &hwc) // We exist, check for FlashEeprom access.
{
	bool accessOk(false);
	try 
	{
		accessOk = _hbFlash.isAvailable(hwc);
	}
	catch(...) 
	{
		static_cast<Phoenix::CpiRegBus&>(_bus.wrappedBus()).resetExternalInterface(hwc.getRegister());
		accessOk = false;
	}

	// If we can see the flash device, the loader is valid.
	if (accessOk || hwc.isSimMode()) 
	{
		_hbLoader.validate(_fpga);
		// Register the Flash programmable image for possible programming.
		registerFpga(_spiFpga); 
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBFPGA::findEeprom(const std::string &name, std::string *nameList)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
Core::Eeprom *DIGHBFPGA::findEeprom(const std::string &name, std::string *nameList)
{
	// Code flash is not accessable if spi is not valid.
	if (!_hbLoader.isValid()) 
		return 0; 

	Cosmos::Token tok(name.c_str());
	if (tok == _hbFlash.getName().c_str()) 
		return &_hbFlash;
	if (nameList && name.empty()) 
		*nameList = _hbFlash.getName();
	return 0; 
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBFPGA::getJTagDevControl
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
const Core::JTagDevice::DevControl &DIGHBFPGA::getJTagDevControl()
{
	return Core::JTagDevice::getControl("XC7K");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBFPGA::addTestHydrants
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHBFPGA::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
    // CPIn inserts FPGA_DIAG automatically.

    using namespace Core::TestSupport;
    using namespace HBDIG::SEG1::HBDIG; // Set to FPGA register space.
    const XDB::RegisterInfo &pinD0(_bus.getRegisterTable().getReg(DSPDAT_LEN)); // rsrc="0-1"
    const XDB::RegisterInfo &pinD1(_bus.getRegisterTable().getReg(SMP_LEN));    // rsrc="0-1"
    rset.insert(RegisterObj(getInstrTypeInfo(), "FPGA",DSPDAT_LEN_LEN, RegisterObj::BasicTest, 
                            pinD0, &pinD1, new ModMaskRegRsrcIter(getInstrTypeInfo(),pinD0.getRsrcs(),getName())));
    rset.insert(RegisterObj(getInstrTypeInfo(), "FPGA",SMP_LEN_LEN, RegisterObj::BasicTest, 
                            pinD1, &pinD0, new ModMaskRegRsrcIter(getInstrTypeInfo(),pinD1.getRsrcs(),getName())));
}

void DIGHBFPGA::addTestHydrants(Core::TestSupport::HydrantSet &hydrant_set) const
{
	using namespace HBDIG::SEG1::HBDIG;
	using namespace Core::TestSupport;
	Phoenix::TestSupport::SegBusRegRsrcIter *i_seg_bus(new Phoenix::TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(), 1));
	RegisterObj address(getInstrTypeInfo(), "DIGHB FPGA", MEMDAT_P_ADR, RegisterObj::AddrPointer+RegisterObj::DoNotTest, _bus.getRegisterTable().getReg(MEMDAT_P), 0, i_seg_bus);
	RegisterObj data(getInstrTypeInfo(), "DIGHB FPGA", MEMDAT_DAT, RegisterObj::MemoryPort, _bus.getRegisterTable().getReg(MEMDAT), 0, i_seg_bus);
	hydrant_set.insert(TestHydrant("DIGHB_MEM", data, HydControlReg(new BasicMemAddrReg(address, MEMDAT_P_ADR))));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBFPGA::DIGHBFPGA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHBFPGA::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode config_mode)
{
	if (_state == Configured) 
	{
		static_cast<Phoenix::CpiRegBus&>(_bus.wrappedBus()).resetExternalInterface(hwc.getRegister());
		if (isAlive(hwc)) 
		{
			_state = IsAlive;
			using namespace HBDIG::SEG1;
			Core::Register &reg(hwc.getRegister());
			reg.setRegisterBus(_bus);
			unsigned long design_rev(reg.read(CPIN::FPGA_REV));
			unsigned long pure_rev(design_rev & (CPIN::FPGA_REV_MAJOR | CPIN::FPGA_REV_MINOR));
			setFpgaDesignRev(   _fpga, design_rev, pure_rev);
			setFpgaDesignRev(_spiFpga, design_rev, pure_rev);
		}
		else if (_state != NeedsFpga)
		{
			_state = ConfigError;
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBFPGA::DIGHBFPGA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHBFPGA::selfReset(Core::HWContext &hwc)
{
	{
		Cosmos::Mutex::Lock lock(_adcSpi.getMutex());
		// Init the ADC to the correct state for runtime usage.
		_adcSpi.init(hwc, 5); 
		enum { NumLocs = 17 };
		unsigned char address[NumLocs] = {0x06, 0x07, 0x08, 0x0B, 0x0C, 0x0D, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x20};
		unsigned char data[NumLocs]    = {0x80, 0x00, 0x00, 0x00, 0x00, 0x6C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00};
		unsigned char buff[2];
		for(int i(0); i < NumLocs; i++) 
		{
			_adcSpi.blockWrite(hwc, &address[i], 1, &data[i], 1);
			hwc.usDelay().wait(100);
		}
		_adcSpi.disable(hwc);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBFPGA::HBLoadAssist::HBLoadAssist()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
DIGHBFPGA::HBLoadAssist::HBLoadAssist() : _fpga(0)
{
}

DIGHBFPGA::HBLoadAssist::~HBLoadAssist()
{
}

namespace 
{
	class KintexJtagCmd : public Core::JTagAccess::JTagData 
	{
		const int _cmd;
    public:
			KintexJtagCmd(int code): _cmd(code) {}
			~KintexJtagCmd() {}
			int numBits() const { return 6;    }
			bool hasWrData() const { return true; }
			unsigned char wrData(int idx) const { return idx == 0 ? _cmd : 0; }
    private: 
			// Disallow copies of any kind.
			KintexJtagCmd(const KintexJtagCmd&);
			KintexJtagCmd &operator=(const KintexJtagCmd&);
	};
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBFPGA::HBLoadAssist::triggerLoad
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHBFPGA::HBLoadAssist::triggerLoad(Core::HWContext &hwc)
{
	if (!_fpga || !_fpga->jTagDevice()) 
		return; // Cannot retrigger a reload without a jtagDevice.

	Core::JTagDeviceList dlist;
	dlist.push_back(_fpga->jTagDevice());

	Core::JTagAccess jtag(hwc, dlist);

	enum { jProgram = 0x0b, // JPROGRAM command for Xilinx Kintex7
           jStart   = 0x0c, // JSTART   command for Xilinx Kintex7
           jBypass  = 0x3f  // Allones = bypass command
    };
	jtag.gotoState(jtag.Reset); // Take to reset state so we know where we are at.
	jtag.gotoState(jtag.Idle);  //  Move to idle, 
	jtag.accessInstReg(KintexJtagCmd(jProgram)); // then execute the program command.
	jtag.accessInstReg(KintexJtagCmd(jBypass));  // move to bypass (no-op)
	jtag.genClk(10000000); // Run 10sec of clocks to support reprogramming.
	jtag.accessInstReg(KintexJtagCmd(jStart)); // then execute the start command.
	jtag.genClk(10000); // Run 10msec of clocks to support the start command.
	jtag.accessInstReg(KintexJtagCmd(jBypass));  // move to bypass (no-op)
	// Terminate the session.
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBFPGA::HBLocalSpi::HBLocalSpi
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HBLocalSpi defines register Offset to HB implementation.
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
DIGHBFPGA::HBLocalSpi::HBLocalSpi(Cosmos::Mutex &m, int id, const std::string &n, Core::RegisterBus &b): CpiSpi(m,id,n,b)
{
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBFPGA::HBLocalSpi::~HBLocalSpi
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
DIGHBFPGA::HBLocalSpi::~HBLocalSpi()
{
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBFPGA::HBLocalSpi::_calcFunc
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned int DIGHBFPGA::HBLocalSpi::_calcFunc(unsigned int func)
{
	switch (func) 
	{
		case HBDIG::SEG1::CPIN::SPI_CSR:	  return HBDIG::SEG1::HBDIG::ADCSPI_CSR;
		case HBDIG::SEG1::CPIN::SPI_WR:	    return HBDIG::SEG1::HBDIG::ADCSPI_WR;
		case HBDIG::SEG1::CPIN::SPI_RD:		  return HBDIG::SEG1::HBDIG::ADCSPI_RD;
		case HBDIG::SEG1::CPIN::SPI_RD_DMA: return HBDIG::SEG1::HBDIG::ADCSPI_RD_DMA;
		default:                            return func;
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBFPGA::HBLocalSpi::init
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHBFPGA::HBLocalSpi::init(Core::HWContext &hwc, int spd, Core::SPI_Bus::SpiMode mode)
{
	// Standard init spi output.
	CpiSpi::init(hwc, spd, mode);

	// Then for the Flash interface,
	if (getId() != 0) 
	{
		// Generate 8 clocks without CS to flush-out clock chain.
		using namespace HBDIG::SEG1; 
		hwc.getRegister().write(_calcFunc(CPIN::SPI_WR), (1<<CPIN::SPI_WR_SHFT_CNT_OFFSET));
	}
}

