/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "AudioRider.h" // 1st include to assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"

#include "registers/DCTM.h" // Register defines.

using namespace LTXC;
using Xseries::AudioRider;

namespace{
	const Core::InstrumentId _simId("LTXC","ACTM_RIDER" "00.AA", "956-1234","00000006");
}

//-----------------------------------------------------------------------------
AudioRider::AudioRider(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus):
	InstrumentModule(iInfo, "AudioRider"),
	_myFpga(iInfo, "Audio"),
	_myBus(rBus), 
	_i2cMutex(__FILE__),
	_i2cBus(_i2cMutex, XSeries_DCTM::BIG::AUDIO::DCTM_AC_BDEEPROM, "ACI2C", _myBus),
	_eep(iInfo, "AudioID", _i2cBus, 0, 2048),
	_idEep(new Core::EepromSection(_eep, "Id", 0, 256), _simId),
	_temp(_i2cBus, 1)
{
    registerFpga(_myFpga);
	_idEep.registerId(_id);
	iInfo.getInstr().registerEeprom(*new Core::EepromSection(_eep, "Audio-Scratch", 256, _eep.getSize()));
}

//-----------------------------------------------------------------------------
AudioRider::~AudioRider()
{
}

//-------------------------------------------------------------------------
void AudioRider::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace LTXC::XSeries_DCTM::BIG::AUDIO;
	rset.insert(RegisterObj(getInstrTypeInfo(), "AUDIO", 0x0000ffff, RegisterObj::DiagOnly, 
							_myBus.getRegisterTable().getReg(DCTM_AC_TEST_REG),
							&_myBus.getRegisterTable().getReg(DCTM_ADIV_DDS_W3), mItr));

	rset.insert(RegisterObj(getInstrTypeInfo(), "AUDIO", 0x0000ffff, RegisterObj::BasicTest,
							_myBus.getRegisterTable().getReg(DCTM_ADIV_DDS_W3), 
							&_myBus.getRegisterTable().getReg(DCTM_AC_TEST_REG), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "AUDIO", 0x0000ffff, RegisterObj::BasicTest,
							_myBus.getRegisterTable().getReg(DCTM_ADIV_DDS_W1), 
							&_myBus.getRegisterTable().getReg(DCTM_ADIV_DDS_W2), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "AUDIO", 0x0000ffff, RegisterObj::BasicTest,
							_myBus.getRegisterTable().getReg(DCTM_ADIV_DDS_W2), 
							&_myBus.getRegisterTable().getReg(DCTM_ADIV_DDS_W1), mItr));
}

//-----------------------------------------------------------------------
namespace {
	using namespace Core::TestSupport;
	class ActmMemControl : public BaseHydControlReg {
		const RegisterObj _memPort;
		const RegisterObj _memAddr;
		const RegisterObj *_burstCnt; // Used on Xseries tester.  Built into interface for DMDx.

		~ActmMemControl() { } // Only deletable by destroy method.
	public:
		ActmMemControl(const RegisterObj &port, const RegisterObj &addr, const RegisterObj *bcnt):
			_memPort(port), _memAddr(addr), _burstCnt(bcnt) { }

		unsigned int minAccessSize() const { return 2; } // Block size is 64 bits.
		unsigned int maxMemSize()    const { return 0xffffff; } // 24bit address.
		bool needsControlledWr(bool) const { return true; } // Needs controlled write.
		bool needsControlledRd(bool) const { return true; } // Needs controlled read.

		void initForTest(Core::Register &reg, unsigned int baseAddr, bool) const {
			_memAddr.dataWrite(reg, baseAddr & 0x0000ffff); // set memaddr
			reg.write(_memAddr.getAddr()+1, (baseAddr & 0xffff0000) >> 16);
		}
		unsigned int getWordAccessCount(Core::Register&, unsigned int, unsigned int wsize) const { 
			return wsize; 
		}

		void doControlledWr(Core::Register &reg, bool dmaReq, const Cosmos::ConstArrayOfInt &wdat) const { 
			unsigned int qwSize(wdat.size()/2 -1);
			for(int i(0); i < wdat.size(); ++i) {
				unsigned int wval(wdat[i]); // Due to 16bit interface, no possibility for DMA on load.
				_memPort.dataWrite(reg, wval & 0x0000ffff);
				wval >>= 16;
				_memPort.dataWrite(reg, wval & 0x0000ffff);
			}
		}
		void doControlledRd(Core::Register &reg, bool dmaReq, Cosmos::ArrayOfInt &rdat) const { 
			unsigned int qwSize(rdat.size()/2 -1);
			if (dmaReq) {
                if (_burstCnt) { // For XSeries, include burst count programming for our board.
                    unsigned int wsz((rdat.size()*2)-1);
                    reg.write(_burstCnt->getAddr(),   (wsz & 0xffff0000) >> 16); // Upper
                    reg.write(_burstCnt->getAddr()+1, (wsz & 0x0000ffff));       // Lower
                }
				reg.dmaRead(_memPort.getAddr(), rdat); // Trigger memory read operation				
            }
			else
				for(int i(0); i < rdat.size(); ++i) {
					unsigned int rval(_memPort.dataRead(reg) & 0x0000ffff);
					rval |= (_memPort.dataRead(reg) & 0x0000ffff) << 16;
					rdat[i] = rval;
				}
		}

	private: // Disallow copies of any kind.
		ActmMemControl(const ActmMemControl&);
		ActmMemControl &operator=(const ActmMemControl&);
	};
}

void AudioRider::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace LTXC::XSeries_DCTM::BIG::AUDIO;

	RegisterObj *bcnt(0);
	if (Core::TesterBusIf().getSystemConfiguratorName() != "PHX") 
		bcnt = new RegisterObj(getInstrTypeInfo(), "AUDIO", 0x0000ffff, RegisterObj::DoNotTest, 
		                       _myBus.getRegisterTable().getReg(XSeries_DCTM::BIG::DCTM::DCTM_BD_BCNT_H), 0, mItr);

	RegisterObj dport(getInstrTypeInfo(), "AUDIO", 0xffffffff, RegisterObj::BasicTest, 
					  _myBus.getRegisterTable().getReg(DCTM_AC_MEM_DAT_W0), 0, mItr);
	RegisterObj daddr(getInstrTypeInfo(), "AUDIO", 0xffffffff, RegisterObj::BasicTest, 
					  _myBus.getRegisterTable().getReg(DCTM_AC_CPU_START_ADDR_W1), 0, mItr);
	hset.insert(TestHydrant("AUDIO_MEM", dport, new ActmMemControl(dport, daddr, bcnt)));
}

//-----------------------------------------------------------------------
bool AudioRider::validId(Core::HWContext&)
{
	return doesExist();
}

Core::IdEeprom *AudioRider::findIdEeprom()
{
	if (doesExist()) return &_idEep;
	return 0;
}

Core::Eeprom *AudioRider::findEeprom(const std::string &name, std::string *nameList)
{
	Cosmos::Token tok(name.c_str());
	if (tok == "Id") return &_eep;
	if (nameList && name.empty()) *nameList = "Id";
	return 0; 
}

//-----------------------------------------------------------------------
// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
// TODO: read/write tests should be implemented if/when dynamic loading is used
bool AudioRider::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Instanciated) {
		Core::Register &reg(hwc.getRegister());
		using namespace XSeries_DCTM::BIG::AUDIO; // Set to RiderFpga register namespace.
		reg.setRegisterBus(_myBus);
		unsigned int sav1 = reg.read(DCTM_AC_TEST_REG);
		reg.write(DCTM_AC_TEST_REG, 0x35c9);  // Try to talk to SDU fpga regs.
		unsigned int hwr1 = reg.read(DCTM_AC_BDID);
		unsigned int dbg1 = reg.read(DCTM_AC_TEST_REG);
		reg.write(DCTM_AC_TEST_REG, 0x4a16);
		unsigned int hwr2 = reg.read(DCTM_AC_BDID);
		unsigned int dbg2 = reg.read(DCTM_AC_TEST_REG);
		reg.write(DCTM_AC_TEST_REG, sav1);
		alive = ((hwr1 == hwr2) &&
				 ((dbg1 & 0xffff) == 0x35c9) &&
				 ((dbg2 & 0xffff) == 0x4a16));

		alive |= reg.isSimMode();  // Simulator not functional currently.
		if (!alive && (str != 0))
			*str<<std::hex<<"AUDIO("
				<<sav1<<","
				<<hwr1<<","<<dbg1<<","
				<<hwr2<<","<<dbg2<<") "<<std::dec;
	}
	if (str) *str << getStateString(alive);
	return alive;
}

bool AudioRider::hasTemp(bool hot) const
{
	return false;
	//return doesExist() && hot;
}

double AudioRider::getTemp(Core::HWContext &hwc, bool) const
{
	return _temp.readTemp(hwc);
}

//--------------------------------------------------------------------------
void AudioRider::hwProbe(Core::HWContext &hwc)
{
    //getInstrInfo().getInstr().getBus().registerI2cBus(_i2cBus);
	if (_state == Instanciated) {
		if (hwc.getResource().empty()) // Parent give use a empty resource if we do not exist.
			_state = NonExistent;
		else 
			_state = Configured;
	}
}

// Finalize the config (occurs 1 time object instance).
// Also sets the FPGA revisions for all FPGAs and CPLDs
void AudioRider::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	if (isAlive(hwc)) {
		Core::Register &reg(hwc.getRegister());
		using namespace XSeries_DCTM::BIG::AUDIO; // Set to RiderFpga register namespace.
		reg.setRegisterBus(_myBus);
		unsigned int designRev((reg.read(DCTM_AC_BDEEPROM) & DCTM_AC_BDEEPROM_FPGA_REVISION)
							   >> DCTM_AC_BDEEPROM_FPGA_REVISION_OFFSET);
		setFpgaDesignRev(_myFpga, designRev, designRev);

		//_temp.init(hwc);  // Init temp sensor;

		_state = IsAlive;
		if (_idEep.updateInstrId(hwc))  // If Id eeprom has error on a Rider Card it is a config err.
			return;
	}
	else if (_state == NeedsFpga)
		return; // Let NeedsFpga state remain if already set.

	_state = ConfigError; // Anything else is a configerror.
}

void AudioRider::instantiateDrivers(Core::InstrumentTypeInfo&)
{
}

//-----------------------------------------------------------------------
// Initalize the ACTM (may occur multiple times after power-on).
void AudioRider::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
}

//-----------------------------------------------------------------------
// Reset from any condition.
void AudioRider::selfReset(Core::HWContext &hwc)
{
    Core::Register &reg(hwc.getRegister());
    using namespace XSeries_DCTM::BIG::AUDIO; // Set to RiderFpga register namespace.
    reg.setRegisterBus(_myBus);
    reg.write(DCTM_AC_BRD_CSR, (DCTM_AC_BRD_CSR_W0 | DCTM_AC_BRD_CSR_CE | DCTM_AC_BRD_CSR_R0));
}

//-----------------------------------------------------------------------
bool AudioRider::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false;
}

//-----------------------------------------------------------------------------
