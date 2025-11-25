/*************************************************************************\
* (c) Copyright 2019-2025, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "MMW_SlotBoard.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/rf_brick/RF_ModuleSupportBoard.h"
#include "cosmlib/time/CpuTickTime.h"
#include "instrument_generic/jtag/JTagMaster.h"
#include "support_lib/rf_config/RFConfigManager.h"
#include "testerbus/capconnect/TesterBusCap.h"
#include "testerbus/itacap/ItaDriverCapability.h"
#include "testerbus/itacap/ItaFactory.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "XDB/Xseries/derived/registers/MMWBRICK.h"

using namespace LTXC;
using Xseries::MMW_SlotBoard;

namespace {
    enum {
        MMW_ControlSlotID = 12,
        MMW_DefaultSlot = 232,
        MAX_RESOURCES_PER_BOARD_MMW = 4
         };

	class SBClkOnOff_Adapter : public Xseries::RF_ModuleSupportBoard::SBC_Control {
		Core::RegisterBus &_myBus;
        int _mmwSlot;
	public:
		SBClkOnOff_Adapter(const Core::InstrumentInfo &i, Core::RegisterBus &b, int mslot):
			SBC_Control(i), _myBus(b), _mmwSlot(mslot) {
		}
		~SBClkOnOff_Adapter() {
		}

		bool isSupportedSlot(int slot) const {
			return (_mmwSlot == slot) || (getInstrInfo().getSlotId() == slot);
		}
		void enableDataBusClock(Core::HWContext &hwc, bool on1_Off0) {
            using namespace XS_MMWBRICK::BIG::MMWSS;
			Core::Register  &reg(hwc.getRegister());
			reg.setRegisterBus(_myBus);
            int rval(0), ebits(BOARD_CTRL_TMO | BOARD_CTRL_OVF);
            if (on1_Off0) rval = reg.read(BOARD_CTRL);
			reg.write(BOARD_CTRL, BOARD_CTRL_CLKDIS_WE | (on1_Off0 ? ebits // Clear error bits when enabling clock.
                                                          : BOARD_CTRL_CLKDIS));
            if (rval & ebits) {
                std::string msg("Warning: MMWave");
                if (rval & BOARD_CTRL_TMO) msg += " ReadTimeOut";
                if (rval & BOARD_CTRL_OVF) msg += " DataOverflow";
                msg += " detected.";
                if (!hwc.isSimMode()) 
                    hwc.getCOut()<<msg<<std::endl;
            }
		}

		SBClkOnOff_Adapter(const SBClkOnOff_Adapter&) = delete; // No copies
		SBClkOnOff_Adapter &operator=(const SBClkOnOff_Adapter&) = delete; // No assignment
	};
}

MMW_SlotBoard::MMW_SlotBoard(const Core::InstrumentInfo &iInfo, Core::RegisterBus &bigBus, Core::IdEeprom *id) :
	InstrumentModule(iInfo, "MMW_SLOT"),
	_BI_Fpga(iInfo, getName()+"_BI"),
	_myBus(bigBus),
        _brdId(!id?iInfo.getId():id->getId()),
        _idEp(id),
        _pwrI2c(bigBus)
{
	registerFpga(_BI_Fpga);
}

MMW_SlotBoard::~MMW_SlotBoard()
{
}

void MMW_SlotBoard::finalizeConstruction()
{
        // Register the I2c bus now that parent's construction process is complete.
        getInstrInfo().getInstr().getBus().registerI2cBus(_pwrI2c);    
}

//-----------------------------------------------------------------------
// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
// TODO: read/write tests should be implemented if/when dynamic loading is used
bool MMW_SlotBoard::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Configured) {
	        using namespace LTXC::XS_MMWBRICK::BIG::MMWSS;
	        Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_myBus);
		reg.write(DIAG, 0x1936); // Overwrite with debug value
		unsigned int hwr1 = reg.read(FPGA_REV); // Read revision register
		unsigned int dbg1 = reg.read(DIAG) & 0xFFFF; // Read debug value
		reg.write(DIAG, 0xa2cf);
		unsigned int hwr2 = reg.read(FPGA_REV); // Read registers again
		unsigned int dbg2 = reg.read(DIAG) & 0xFFFF;
		alive = ((hwr1 == hwr2) && 
			 (dbg1 == 0x1936) &&
			 (dbg2 == 0xa2cf)); // Make sure everything matches
		alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

//-----------------------------------------------------------------------
bool MMW_SlotBoard::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
    bool err(false);
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    if (!hwc.isSimMode()) {
        using namespace XS_MMWBRICK::BIG::MMWSS;
        Core::Register  &reg(hwc.getRegister());
        reg.setRegisterBus(_myBus);
        int rval(reg.read(BOARD_CTRL));
        if (rval & (BOARD_CTRL_TMO | BOARD_CTRL_OVF)) {
            std::string msg("MMWave ");
            if (rval & BOARD_CTRL_TMO) msg += " ReadTimeOut";
            if (rval & BOARD_CTRL_OVF) msg += " DataOverflow";
            msg += " detected.";
			err = true; estat.insertError(getSlotId(), 0x40000010, msg);
        }
    }
    return err;
}

//-----------------------------------------------------------------------
void MMW_SlotBoard::powerOnReset(Core::HWContext &hwc)
{
    //if (_mmwDi) // If we created the mmwDI instrument we need to pass thru the PowerOnReset command.
        //_mmwDi->powerOnReset(hwc);
}

//------------------------------------------------------------------------------------------
int MMW_SlotBoard::getResourceSpaceSize() const
{
    // System determines alignment rules within and across types.
    return MAX_RESOURCES_PER_BOARD_MMW;
}

// Instantiate the MMW_DI_Instrument if the HW is detected.
void MMW_SlotBoard::instantiateDependencies(Core::InstrumentConfig::ConfigMode, const Core::InstrumentIDMap &simIds) 
{
/*
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    int mmwSlot(-1);

    if (!hwc.isSimMode() && !_mmwDi) { // In SimMode, ConfigDriver instantiates based on Slot230/232 entry. 
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(_myBus.getBigBus());
        using namespace XS_MMWBRICK::BIG::MMWSS; // Enable clock / clear errors for databus startup access.
        unsigned int brdCtrl(reg.read(BOARD_CTRL));
        bool pamolaPresent(brdCtrl & BOARD_CTRL_BOX_PRES);
        Core::I2C_EepromT0 pwrEep(getInstrInfo(), "PwrEep", _pwrI2c, 0, 2048, Core::I2C_Bus::S400k);
        if (pamolaPresent || pwrEep.isAvailable(hwc)) {
            int tSlot(MMW_DefaultSlot); // See if running Sim with HPRF_DI in slot232 (utlrt).
            Core::Instrument *sInst = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(tSlot);
            if (sInst)
                std::cout<<" "<<getIndexName()<<":"<<getName()<<" Slot"<<tSlot<<" already filled:"<<*sInst
                         <<"\n Cannot create MMW_DI_Instrument"
                         <<std::endl;
            else { // Create the MMW_DI_Instrument and insert in the Instument table.
                Core::InstrumentId   mmwId("LTXC", "MMW_NO_MSBID", "00");
                Xseries::XseriesIdTranslator mmwIdT(MMW_DI_PowerBoard::getMMwIdSpace(pwrEep), mmwId);
                mmwIdT.registerId(mmwId);
                mmwIdT.updateInstrId(hwc); // Trigger read of the eeprom.

                RDMMWAVE::MMW_DI_Instrument *mmwDi(new RDMMWAVE::MMW_DI_Instrument(mmwId, *this));
                mmwDi->registerIndexName("MMW_DI"); // register the MMW_DI_Instrument to the the Instrument table.
                Core::TesterBus::InstrumentTable::getInstrumentTable().add(tSlot, mmwDi);
                _mmwDi = mmwDi;
                std::cout << "  Created Instrument: "<< *mmwDi << std::endl;
                mmwSlot = tSlot;
            }
        }
        else {
            std::cout<<" "<<getIndexName()<<":"<<getName()<<" MMWave not detected:"
                     <<" BrdCtrl:"<<std::hex<<brdCtrl<<std::dec;
            std::string i2cErr;
            if (_pwrI2c.hasError(hwc, &i2cErr))
                std::cout<<" PwrBoardI2cErr="<<i2cErr;
            std::cout<<std::endl;
        }
    }
    else // create ClkControl if sim and we are the MMW_DI control slot.
        if (getSlotId() == MMW_ControlSlotID) mmwSlot = MMW_DefaultSlot;

    if (mmwSlot >= 0) // Create clock control for MMW_DI_MSB to get access to
        new SBClkOnOff_Adapter(getInstrInfo(), _myBus.getBigBus(), mmwSlot);
*/
}

//---------------------------------------------------------------------------------------
namespace {
    Cosmos::PooledString psSync("SYNC");
    class PxiSyncConfigHelper : public RFSystem::HwConfigTable::InstrHelper {
      Cosmos::BitMask _allocSyncs;
    public:
      PxiSyncConfigHelper(const Core::InstrumentInfo &iInfo):
	InstrHelper(iInfo, psSync) { 
      }
      ~PxiSyncConfigHelper() {
      }

      bool isValidConfigString(const std::string &rfStr) {
	const char* cptr(caselessCompare(rfStr.c_str(), "rfsync"));
	if (!cptr) return false; // Not a sync item.
	char c;
	while(isdigit(c = *cptr++));
	if (c                != '_') return false;
	if (toupper(*cptr++) != 'J') return false;
	if (!isdigit(*cptr++))       return false;
	return true; // Valid rfmux#_J# = xxx string.
      }
      
      ParseState parseConfig(const std::string &rfStr) {
	const char* cptr(caselessCompare(rfStr.c_str(), "rfsync"));
	if (!cptr) return NotMine; // Not a sync item.
	char c;
	int slotNum(0);
	for(; isdigit(c = *cptr++); slotNum += c - '0') slotNum *= 10;
	if (slotNum != getInstrInfo().getSlotId()) return NotMine; // Not our Id item.
	if (c != '_') return BadParse;
	if (toupper(*cptr++) != 'J') return BadParse;
	if (!isdigit(c = *cptr++)) return BadParse;
	char d = *cptr++;
	if (isdigit(d)) {     // handle the J11-J14 case
		if (c != '1') 
			return BadParse;
		else 
			c = d;
	}
	int syncNum(c - '0');
	if ((syncNum < 1) || (syncNum > 4)) return BadParse;
	syncNum--; // Make 0 based for resource allocation.

	std::string syncStr(rfStr.substr(0, (int)(cptr-rfStr.c_str())));
	while(((c = *cptr++) != 0) && (c != '=') && isspace(c)); 
	if (c != '=') return BadParse;
	// Expect line: RFSYNC#_J# = <connectName>
	std::string connectName;
	while(((c = *cptr++) != 0) && isspace(c));
	for(; isprint(c) && !isspace(c) && (c != ','); c = *cptr++) connectName += c;
	while((c != 0) && isspace(c)) c = *cptr++;
	if (c != 0) return BadParse;

	Core::Resource syncRsrc(connectName);
	if (_allocSyncs[syncNum] || syncRsrc.any())
	  return MissingHardware; // Resource Name already defined/ syncNum already allocated.

	_allocSyncs += syncNum; // Allocate the syncLine.

	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	syncNum += getInstrInfo().getBaseRsrc();
	Cosmos::BitMask tMsk;
	tMsk += syncNum;
	rMgr.growResourceGroup(connectName, tMsk);
	return ParseOk;
      }
      void finalizeConfig() {
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	Cosmos::BitMask tMsk("0-3");
	tMsk -= _allocSyncs; // Knock out allocate syncs.
	tMsk.shift(getInstrInfo().getBaseRsrc()); // Shift into proper resource position.
	rMgr.growResourceGroup("PXISYNC", tMsk); // Assign all non-allocated sync lines to generic PXISync.
      }
    };
}

//------------------------------------------------------------------------------------------
// Create the special Resource Groups for the instrument.
void MMW_SlotBoard::createSpecialGroups()
{
    Cosmos::BitMask tMsk, bMsk;
    bMsk += getSlotId();
    Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
    rMgr.growResourceGroup("MMW_SLOTCONTROL", bMsk);

    // Name our SYNC resources and accum baseMask;
    std::string slotName = "Slot";
    slotName += std::to_string(getSlotId());
    std::string syncBase = slotName + ".SYNC_";
    bMsk = 0;
    for (int idx(0); idx < getResourceSpaceSize(); ++idx) { // Process user resources.
          tMsk = 0; tMsk += idx + getBaseRsrc(); // First name is the User AdapterBoard channel ID.
          bMsk |= tMsk;
          rMgr.createResourceGroup(syncBase+std::to_string(idx+1), tMsk);
    }
    rMgr.growResourceGroup("PXI_SYNC_CONTROL", bMsk);
    new PxiSyncConfigHelper(getInstrInfo());
}

void MMW_SlotBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	if (isAlive(hwc)) {
	        using namespace XS_MMWBRICK::BIG::MMWSS;
	        Core::Register &reg(hwc.getRegister());
	        reg.setRegisterBus(_myBus);
		unsigned int designRev = (reg.read(FPGA_REV) >> FPGA_REV_MINOR_OFFSET) & FPGA_REV_MAJOR;
		setFpgaDesignRev(_BI_Fpga, designRev, designRev);
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

void MMW_SlotBoard::selfReset(Core::HWContext &hwc)
{
    Core::Register  &reg(hwc.getRegister());
    reg.setRegisterBus(getRegBus());

    using namespace XS_MMWBRICK::BIG::MMWSS;
    reg.write(BD_SB_EN, 0);
    reg.write(PXIE12_CSR, 0xA0A0);
    reg.write(PXIE34_CSR, 0xA0A0);
}

//-----------------------------------------
namespace {
    // PwrId2c is mixed in register with other IO bits.
    // Standard Xseries softwareI2c driver sets all other bits to 1.
    // For the Pwr_Ctrl this turns on 48V and Forces the Pamolao IO bus.
    //  We need our own version to always write the other bits to 0.

    enum { SDA_STUCK_LOW = 1 };
    Cosmos::Mutex _pwrI2cMutex;
    unsigned int _accumErrs; // "or" of the ErrorType's
    int _clk_hilo_time;   // 50% of period, in uSec
    int _half_clk_time;   // 25% of period, in uSec

    // The next register value to be written, used by setLo(), setHi()
    unsigned int _regVal;

	// Do the wait the simplest way possible.
    void _taggedWait(Core::Register &reg, int delay_in_uSec) {
        unsigned short readback(reg.read(XS_MMWBRICK::BIG::MMWSS::PWR_CTRL));
        if ((readback & XS_MMWBRICK::BIG::MMWSS::PWR_CTRL_I2C_RDAT) != 0)
            _accumErrs &= ~SDA_STUCK_LOW; // Clear StuckLow bit, it is not stuck anymore.
        Cosmos::MicroSecDelay::wait(delay_in_uSec);	
    }

    void _setLo (Core::Register &reg, unsigned short bitPos, int delayInUsec) {
        _regVal &= ~bitPos;
        reg.write(XS_MMWBRICK::BIG::MMWSS::PWR_CTRL, _regVal);
        _taggedWait(reg, delayInUsec);
    }

    void _setHi (Core::Register &reg, unsigned short bitPos, int delayInUsec) {
        _regVal |=  bitPos;
        reg.write(XS_MMWBRICK::BIG::MMWSS::PWR_CTRL, _regVal);
        _taggedWait(reg, delayInUsec);
    }

    void _sendStart(Core::Register &reg) {
        _setHi(reg, XS_MMWBRICK::BIG::MMWSS::PWR_CTRL_I2C_DATA, _half_clk_time);
        _setHi(reg, XS_MMWBRICK::BIG::MMWSS::PWR_CTRL_I2C_SCLK, _clk_hilo_time);
        _setLo(reg, XS_MMWBRICK::BIG::MMWSS::PWR_CTRL_I2C_DATA, _clk_hilo_time);
        _setLo(reg, XS_MMWBRICK::BIG::MMWSS::PWR_CTRL_I2C_SCLK, _half_clk_time);
    }

    void _sendStop(Core::Register &reg) {
        _setLo(reg, XS_MMWBRICK::BIG::MMWSS::PWR_CTRL_I2C_SCLK, _clk_hilo_time);
        _setLo(reg, XS_MMWBRICK::BIG::MMWSS::PWR_CTRL_I2C_DATA, _clk_hilo_time);
        _setHi(reg, XS_MMWBRICK::BIG::MMWSS::PWR_CTRL_I2C_SCLK, _clk_hilo_time);
        _setHi(reg, XS_MMWBRICK::BIG::MMWSS::PWR_CTRL_I2C_DATA, _clk_hilo_time);
    }

    bool _getBitVal(Core::Register &reg, unsigned short bitPos) {
        unsigned short readback(reg.read(XS_MMWBRICK::BIG::MMWSS::PWR_CTRL));
        return (readback & bitPos);
    }

    bool _rawRdBit(Core::Register &reg) {
        _setHi(reg, XS_MMWBRICK::BIG::MMWSS::PWR_CTRL_I2C_DATA, _clk_hilo_time);
        _setHi(reg, XS_MMWBRICK::BIG::MMWSS::PWR_CTRL_I2C_SCLK, _clk_hilo_time);
        bool bit = _getBitVal(reg, XS_MMWBRICK::BIG::MMWSS::PWR_CTRL_I2C_RDAT);
        _setLo(reg, XS_MMWBRICK::BIG::MMWSS::PWR_CTRL_I2C_SCLK, _clk_hilo_time);
        return bit;
    }

    void _rawWrBit(Core::Register &reg, bool isHigh) {
        if (isHigh) _setHi(reg, XS_MMWBRICK::BIG::MMWSS::PWR_CTRL_I2C_DATA, _half_clk_time); 
        else 		_setLo(reg, XS_MMWBRICK::BIG::MMWSS::PWR_CTRL_I2C_DATA, _half_clk_time);
        _setHi(reg, XS_MMWBRICK::BIG::MMWSS::PWR_CTRL_I2C_SCLK, _clk_hilo_time);
        _setLo(reg, XS_MMWBRICK::BIG::MMWSS::PWR_CTRL_I2C_SCLK, _half_clk_time);
    }

    bool _rawWrByte(Core::Register &reg, const unsigned char data) {
        for(unsigned char bitPos = 0x80; bitPos; bitPos >>= 1) {
            bool bitVal = ((data & bitPos) != 0);
            _rawWrBit(reg, bitVal);
        }
        bool NAK = _rawRdBit(reg); // After last bit, read ACK/NAK from device.
        return !NAK;
    }
}

MMW_SlotBoard::PwrSoftI2c::PwrSoftI2c(Core::RegisterBus &rbus):
    I2C_Bus("PwrI2c"), _regBus(rbus)
{
}

MMW_SlotBoard::PwrSoftI2c::~PwrSoftI2c()
{
}

Cosmos::Mutex &MMW_SlotBoard::PwrSoftI2c::getMutex()
{
    return _pwrI2cMutex;
}

void MMW_SlotBoard::PwrSoftI2c::init(Core::HWContext &hwc, Core::I2C_Bus::Speed spd)
{
	int periodInUs = 10; // 100KHz
	switch(spd) {
		case S1M:   periodInUs =  1; break;
		case S4M:   periodInUs =  1; break;
		case S100k: periodInUs = 10; break;
		case S400k: periodInUs =  3; break;
	}
	// Round up to the nearest uSec.  Don't round down (to zero)!!
	_clk_hilo_time = (periodInUs     + 1) / 2; // 50% of period, in uSec
	_half_clk_time = (_clk_hilo_time + 1) / 2; // 25% of period, in uSec

	_accumErrs = 0;
	_regVal = 0;

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);
    _setLo (reg, XS_MMWBRICK::BIG::MMWSS::PWR_CTRL_I2C_SCLK,  _half_clk_time); // A-B
    // Set the input bit high, in case it was inadvertently written low.
    _setHi (reg, XS_MMWBRICK::BIG::MMWSS::PWR_CTRL_I2C_RDAT, 0);
    _setHi (reg, XS_MMWBRICK::BIG::MMWSS::PWR_CTRL_I2C_DATA,  _half_clk_time); // B-C
    // WPROT signal is inverted; write High to enable writes
    _setHi (reg, XS_MMWBRICK::BIG::MMWSS::PWR_CTRL_I2C_WE,    _half_clk_time); // C-D

    // Check the sdaInBit to detect stuck low.
    // (should be pulled high by external resistor).
    bool isHigh = _getBitVal(reg, XS_MMWBRICK::BIG::MMWSS::PWR_CTRL_I2C_RDAT);
    if (!isHigh && !hwc.isSimMode()) {
        _accumErrs |= SDA_STUCK_LOW;
    }
}

bool MMW_SlotBoard::PwrSoftI2c::hasError(Core::HWContext &hwc, std::string *str)
{
	if (_accumErrs != 0) {
		if (str) {

			Core::Register &reg(hwc.getRegister());
			reg.setRegisterBus(_regBus);
			unsigned int rval(reg.read(XS_MMWBRICK::BIG::MMWSS::PWR_CTRL));
			std::stringstream sstr;
			sstr<<"I2C["<<name()<<"]:RegData=0x"<<std::hex<<rval<<std::dec;
			if (_accumErrs & SDA_STUCK_LOW  ) sstr<<" SDA stuck low";
			if (rval == 0) {
				reg.write(XS_MMWBRICK::BIG::MMWSS::PWR_CTRL, _regVal);
				rval = reg.read(XS_MMWBRICK::BIG::MMWSS::PWR_CTRL);
				sstr<<" Re-write:0x"<<std::hex<<_regVal<<", Rd:0x"<<rval
					<<" TickTime:0x"<<Cosmos::CpuTickTime::readCpuClockCount()<<std::dec;

			}
			*str = sstr.str();
		}
		return true;			// SW control errors detected.
	}
	return false; 				// No errors.
}

bool MMW_SlotBoard::PwrSoftI2c::write(Core::HWContext &hwc, const unsigned char data[], int size, bool isb, bool isa)
{
    if (size <= 0) return false;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_regBus);

    if (isb) _sendStart(reg);
    bool all_ACK(true);
    for(int i = 0; (i < size) && all_ACK; i++) 
        all_ACK &= _rawWrByte(reg, data[i]);
    if (isa) _sendStop(reg);
    return all_ACK;
}

bool MMW_SlotBoard::PwrSoftI2c::read (Core::HWContext &hwc, unsigned char data[], int size, bool isb, bool isa)
{
	if (size <= 0) return false;
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);

	if (isb) _sendStart(reg);
	for(int i = 0; i < size; i++) {
		bool lastByte(i == (size - 1));
        unsigned char rByte = 0;
        for(int i = 0; i < 8; i++) {
            rByte <<= 1;
            if (_rawRdBit(reg)) rByte |= 1;
		}
        _rawWrBit(reg, lastByte); // Send 0(ACK) for each byte except last.
		data[i] = rByte;
	}
	if (isa) _sendStop(reg);
	return true;
}

//-------------------------------------------------------------------------------------------
namespace {
    class PXISyncConnect : public Core::ItaDriver {

    public:
        class Factory : public Core::ItaFactory {
            const Cosmos::CapImpl::DriverDesc &getDescription() const;
            void doInit(Core::ItaContext&) {}
            void doReset(Core::ItaContext&) {}
            public:
                Factory(Core::InstrumentTypeInfo&);
                ~Factory() { }
                Factory(const Factory&) = delete;            // No copies
                Factory &operator=(const Factory&) = delete; // No assignment
                PXISyncConnect *driverTokenHandler(Core::ItaContext &cxt, Core::TesterBus::ItaCallBack*);
        };
        PXISyncConnect(const PXISyncConnect&) = delete;  // No copies
        PXISyncConnect &operator=(const PXISyncConnect&) = delete;  // No assignment
    private:
        PXISyncConnect(Factory&);
        ~PXISyncConnect();

        void makeConn(const Cosmos::Token&, int, Core::ItaContext&, bool);
        void getConn(const Cosmos::Token&, int&, Core::ItaContext&);
    };

    const Cosmos::Token _pxiSyncConnectPath("Connect.Sync");

    Cosmos::CapImpl::DriverDesc _pxiSyncConnectCapDescription("Connect.Sync: Connects backplane SyncLines(8) to PXI Sync cable lines.");

    Cosmos::CapImpl::CallbackToken tGen("Generator",      "Connects selected resource to backplane Sync line# for generation");
    Cosmos::CapImpl::CallbackToken tDest("Destination",   "Connects backplane Sync line# to selected resource destination");
}

void MMW_SlotBoard::instantiateDrivers(Core::InstrumentTypeInfo &tInfo)
{
  new PXISyncConnect::Factory(tInfo);
}

//-----------------------------------------------------------------------
void MMW_SlotBoard::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace XS_MMWBRICK::BIG::MMWSS;
	rset.insert(RegisterObj(getInstrTypeInfo(), "MMWBRICK", 0x0000ffff, RegisterObj::DiagOnly, 
							_myBus.getRegisterTable().getReg(DIAG), 0, mItr));
}

//-----------------------------------------------------------------------------
void MMW_SlotBoard::constructJtagChain(Core::JTagPort &chain)
{
	// Xseries backplanes do not have JTag chains.
	// Construct the JTag devices on each chain.

	// DiamondX BI
	// This file is also  used in the DiamondX config driver, and this function is used only in DiamondX 
	_BI_Fpga.setJTagDevice(*new Core::JTagDevice(chain, "BI_MAX10M04", 1, Core::JTagDevice::getControl("MAX10")));
	chain.master().setPortIndependentMaxSpeed(chain, 1); // Limit chain to 1MHz
}

//-------------------------------------------------------------------------------------------
PXISyncConnect::Factory::Factory(Core::InstrumentTypeInfo& tInfo):
    ItaFactory(_pxiSyncConnectPath.str(), tInfo)
{
    add(new Core::ItaDriverICallback<PXISyncConnect,Factory> (tGen, this,&PXISyncConnect::makeConn, &PXISyncConnect::getConn));
    add(new Core::ItaDriverICallback<PXISyncConnect,Factory> (tDest,this,&PXISyncConnect::makeConn, &PXISyncConnect::getConn));
}

const Cosmos::CapImpl::DriverDesc &PXISyncConnect::Factory::getDescription() const
{
    return _pxiSyncConnectCapDescription;
}

PXISyncConnect *PXISyncConnect::Factory::driverTokenHandler(Core::ItaContext &cxt, Core::TesterBus::ItaCallBack*)
{
    PXISyncConnect *dvr(static_cast<PXISyncConnect*>(cxt.getDriver(this)));
    if (!dvr) cxt.setDriver(this, dvr = new PXISyncConnect(*this));
    return dvr;
}

PXISyncConnect::PXISyncConnect(PXISyncConnect::Factory& fac):
    ItaDriver(fac)
{
}

PXISyncConnect::~PXISyncConnect()
{
}

void PXISyncConnect::makeConn(const Cosmos::Token &tok, int val, Core::ItaContext &cxt, bool vflg)
{
    if (vflg) return;			// Skip writing HW in validate mode.
    Core::HWContext &hwc(cxt.getHWContext());
    const Core::Resource &rsrc(hwc.getResource());
    if (rsrc.empty()) return;    // No HW reference.

    bool isDest(tok == tDest);
    Core::Register &reg(hwc.getRegister());
    using namespace XS_MMWBRICK::BIG::MMWSS;

    int syncLine(val);
    bool opDisconnect(val < 0);
    bool opConnect(not opDisconnect);
    if (opDisconnect) syncLine = ~syncLine;
    syncLine &= 7;

    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
    {
        reg.setResource(*rItr);
        int item(rItr.getInstrRelativeId());    // item 0-3 for the 4 sync lines.

// @formatter:off
        if (opConnect)
        {
             if (isDest)
            {
                switch (syncLine)
                {
                    case 0:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) | BD_SB_EN_R1);  break;
                    case 1:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) | BD_SB_EN_R2);  break;
                    case 2:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) | BD_SB_EN_R3);  break;
                    case 3:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) | BD_SB_EN_R4);  break;
                    case 4:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) | BD_SB_EN_R5);  break;
                    case 5:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) | BD_SB_EN_R6);  break;
                    case 6:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) | BD_SB_EN_R7);  break;
                    case 7:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) | BD_SB_EN_R8);  break;
                    default: break;
                }

                switch (item)
                {
                    case 0:  reg.write(PXIE12_CSR, PXIE12_CSR_P1_WE | PXIE12_CSR_P1_DRV_ENB | (syncLine << PXIE12_CSR_P1_SEL_OFFSET)); break;
                    case 1:  reg.write(PXIE12_CSR, PXIE12_CSR_P2_WE | PXIE12_CSR_P2_DRV_ENB | (syncLine << PXIE12_CSR_P2_SEL_OFFSET)); break;
                    case 2:  reg.write(PXIE34_CSR, PXIE34_CSR_P3_WE | PXIE34_CSR_P3_DRV_ENB | (syncLine << PXIE34_CSR_P3_SEL_OFFSET)); break;
                    case 3:  reg.write(PXIE34_CSR, PXIE34_CSR_P4_WE | PXIE34_CSR_P4_DRV_ENB | (syncLine << PXIE34_CSR_P4_SEL_OFFSET)); break;
                    default: break;
                }

            }
            else
            {
                switch (syncLine)
                {
                    case 0:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) | BD_SB_EN_D1); break;
                    case 1:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) | BD_SB_EN_D2); break;
                    case 2:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) | BD_SB_EN_D3); break;
                    case 3:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) | BD_SB_EN_D4); break;
                    case 4:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) | BD_SB_EN_D5); break;
                    case 5:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) | BD_SB_EN_D6); break;
                    case 6:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) | BD_SB_EN_D7); break;
                    case 7:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) | BD_SB_EN_D8); break;
                    default: break;
                }

                switch (item)
                {
                    case 0:  reg.write(PXIE12_CSR, PXIE12_CSR_P1_WE | PXIE12_CSR_P1_RCV_ENB | (syncLine << PXIE12_CSR_P1_SEL_OFFSET)); break;
                    case 1:  reg.write(PXIE12_CSR, PXIE12_CSR_P2_WE | PXIE12_CSR_P2_RCV_ENB | (syncLine << PXIE12_CSR_P2_SEL_OFFSET)); break;
                    case 2:  reg.write(PXIE34_CSR, PXIE34_CSR_P3_WE | PXIE34_CSR_P3_RCV_ENB | (syncLine << PXIE34_CSR_P3_SEL_OFFSET)); break;
                    case 3:  reg.write(PXIE34_CSR, PXIE34_CSR_P4_WE | PXIE34_CSR_P4_RCV_ENB | (syncLine << PXIE34_CSR_P4_SEL_OFFSET)); break;
                    default: break;
                }
            }
        }
        else
        {
            if (isDest)
            {
                switch (syncLine)
                {
                    case 0:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) & ~BD_SB_EN_R1); break;
                    case 1:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) & ~BD_SB_EN_R2); break;
                    case 2:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) & ~BD_SB_EN_R3); break;
                    case 3:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) & ~BD_SB_EN_R4); break;
                    case 4:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) & ~BD_SB_EN_R5); break;
                    case 5:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) & ~BD_SB_EN_R6); break;
                    case 6:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) & ~BD_SB_EN_R7); break;
                    case 7:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) & ~BD_SB_EN_R8); break;
                    default: break;
                }
            }
            else
            {
                switch (syncLine)
                {
                    case 0:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) & ~BD_SB_EN_D1);  break;
                    case 1:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) & ~BD_SB_EN_D2);  break;
                    case 2:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) & ~BD_SB_EN_D3);  break;
                    case 3:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) & ~BD_SB_EN_D4);  break;
                    case 4:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) & ~BD_SB_EN_D5);  break;
                    case 5:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) & ~BD_SB_EN_D6);  break;
                    case 6:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) & ~BD_SB_EN_D7);  break;
                    case 7:  reg.write(BD_SB_EN, reg.read(BD_SB_EN) & ~BD_SB_EN_D8);  break;
                    default: break;
                }
            }
            switch (item)
            {
                case 0:  reg.write(PXIE12_CSR, PXIE12_CSR_P1_WE);  break;
                case 1:  reg.write(PXIE12_CSR, PXIE12_CSR_P2_WE);  break;
                case 2:  reg.write(PXIE34_CSR, PXIE34_CSR_P3_WE);  break;
                case 3:  reg.write(PXIE34_CSR, PXIE34_CSR_P4_WE);  break;
                default: break;
            }
        }
    }
// @formatter:on
}
void PXISyncConnect::getConn(const Cosmos::Token &tok, int &val, Core::ItaContext &cxt)
{
    Core::HWContext &hwc(cxt.getHWContext());
    const Core::Resource &rsrc(hwc.getResource());
    val = -1;    // Default to no connection.
    if (rsrc.empty()) return;    // No HW reference.

    bool isDest(tok == tDest);
    Core::Register &reg(hwc.getRegister());
    using namespace XS_MMWBRICK::BIG::MMWSS;
    reg.setResource(rsrc.getFirstResourceItem());    // Only return value for first Resource.
    int item(rsrc.getFirstResourceItem().getInstrRelativeId());    // item 0-3 for the 4 sync lines.

    int csrVal;
// @formatter:off
    if (isDest)
    {
        switch (item)
        {
            case 0:  csrVal = reg.read(PXIE12_CSR); if (csrVal & PXIE12_CSR_P1_DRV_ENB) val =  (csrVal & PXIE12_CSR_P1_SEL) >> PXIE12_CSR_P1_SEL_OFFSET; break;
            case 1:  csrVal = reg.read(PXIE12_CSR); if (csrVal & PXIE12_CSR_P2_DRV_ENB) val =  (csrVal & PXIE12_CSR_P2_SEL) >> PXIE12_CSR_P2_SEL_OFFSET; break;
            case 2:  csrVal = reg.read(PXIE34_CSR); if (csrVal & PXIE34_CSR_P3_DRV_ENB) val =  (csrVal & PXIE34_CSR_P3_SEL) >> PXIE34_CSR_P3_SEL_OFFSET; break;
            case 3:  csrVal = reg.read(PXIE34_CSR); if (csrVal & PXIE34_CSR_P4_DRV_ENB) val =  (csrVal & PXIE34_CSR_P4_SEL) >> PXIE34_CSR_P4_SEL_OFFSET; break;
            default: break;
        }
    }
    else
    {
        switch (item)
        {
            case 0:  csrVal = reg.read(PXIE12_CSR); if (csrVal & PXIE12_CSR_P1_RCV_ENB) val =  (csrVal & PXIE12_CSR_P1_SEL) >> PXIE12_CSR_P1_SEL_OFFSET; break;
            case 1:  csrVal = reg.read(PXIE12_CSR); if (csrVal & PXIE12_CSR_P2_RCV_ENB) val =  (csrVal & PXIE12_CSR_P2_SEL) >> PXIE12_CSR_P2_SEL_OFFSET; break;
            case 2:  csrVal = reg.read(PXIE34_CSR); if (csrVal & PXIE34_CSR_P3_RCV_ENB) val =  (csrVal & PXIE34_CSR_P3_SEL) >> PXIE34_CSR_P3_SEL_OFFSET; break;
            case 3:  csrVal = reg.read(PXIE34_CSR); if (csrVal & PXIE34_CSR_P4_RCV_ENB) val =  (csrVal & PXIE34_CSR_P4_SEL) >> PXIE34_CSR_P4_SEL_OFFSET; break;
            default: break;
        }
    }
// @formatter:on
}
