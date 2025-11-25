/*************************************************************************\
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include "UILB_Lbrd.h"
#include "instrument_generic/i2c/I2cDeviceScanner.h"
#include "testerbus/manager/InstrumentTable.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/FingerChickletModule.h"
#include "boost/lexical_cast.hpp"
// #include "cosmlib/numeric/EngValue.h"
// #include "cosmlib/time/CpuTickTime.h"

//#define DEBUG_ENABLE
#ifdef DEBUG_ENABLE
static int showDebug(1);
#else
static int showDebug(0);
#endif

using namespace LTXC;
using Xseries::UILB_Lbrd;
using Xseries::CX_UILB_Lbrd;
using Xseries::EX_UILB_Lbrd;
using Xseries::EX_UILBII_Lbrd;
using CommonSys::LoadBoardFactory;
using namespace std;

//-----------------------------------------------------------------------------
namespace {
    LoadBoardFactory<  EX_UILB_Lbrd>   EX_UILB_LbrdFac("LTXC_EX_UILB");
    LoadBoardFactory<EX_UILBII_Lbrd> EX_UILBII_LbrdFac("LTXC_EX_UILBII");
    LoadBoardFactory<  CX_UILB_Lbrd>   CX_UILB_LbrdFac("LTXC_CX_UILB");
	std::string                    UILB_Name("UILB");
	std::string                  UILBII_Name("UILBII");

	unsigned const NumSlotsPerCrate = 22;
	unsigned const numCrates = 4;

	Cosmos::BitMask i2cResetCBit("40");

	enum {
		FNGR_PWR_GOOD    = 0x40,
		FNGR_PWR_DISABLE = 0xDF,
		FNGR_PWR_ENABLE  = 0xFF,
		POWERON_TIMEOUT  = 400000,
	};

	enum {
		// From UILB functional spec, 924H0040
		DUT_REG3 = 0x82,
		DUT_REG4 = 0x83,
	};

	Core::InstrumentId   const _nullInstrId;

}

//-----------------------------------------------------------------------------
// All UILB designs have a 24LC16 (2048-byte) eeprom on the main idI2c
UILB_Lbrd::UILB_Lbrd(const Core::InstrumentId &brdId, LoadBoard::HwInterface &hwIf)
	: Xseries::LoadBoard(brdId, hwIf, hwIf.idI2c(), /*eeprom size*/ 2048)
	// TODO:  Pass a unique mutex as the 1st arg below.
	, _i2c0(_mut, DUT_REG4, DUT_REG3, "UILB_I2C0")
	, _i2c1(_mut, DUT_REG4, DUT_REG3, "UILB_I2C1")
	, _i2c2(_mut, DUT_REG4, DUT_REG3, "UILB_I2C2")
	, _i2c3(_mut, DUT_REG4, DUT_REG3, "UILB_I2C3")
{
	using namespace LTXC::Core::TesterBus;
	if (showDebug)
		cout << __func__ << endl;

	InstrumentTable &iTbl = InstrumentTable::getInstrumentTable();
	for (int crate=0; crate<numCrates; ++crate) {
		// Notice we are accessing the SSBA thru slot 0, which is the better known
		// as the backplane or xseries_testhead instrument in Unison.  The Dut Bus
		// registers (which are needed here) are addressed via slot 0, whereas the
		// more common SSBA registers (such as relay control and DUT power) are
		// accessed via slot 1.
		unsigned bkplSlot = (crate * 32) + 0;
		Core::Instrument *bkplInstr = iTbl.getInstrument(bkplSlot);
		if (bkplInstr) {
			if (showDebug)
				cout << "found backplane instr at slot " << bkplSlot << endl;
			Core::RegisterBus *bigBus = bkplInstr->getBus().findRegisterBus("BigBus");
			if (bigBus) {
				if (showDebug)
					cout << "found BigBus at slot " << bkplSlot << endl;
				// Associate the per-crate I2C buses with the SSBA dutbus.  Register
				// the bus only if it exists (e.g. an LX has only 1 crate and 1
				// I2C bus).
				dynamic_cast<DutBusI2c *>(&(_getI2cBus(crate)))->setRegisterBus(bigBus);
				_myBus.registerI2cBus(_getI2cBus(crate));
			}  // if bigBus
		}  // if bkplInstr
	}
	// Xseries::LoadBoard ctor calls finalizeConstruction, so don't do it
	// again here.
}

UILB_Lbrd::~UILB_Lbrd()
{
	// Null out the instr name resource, it is now Null.
	Core::ResourceManager::Reference().createResourceGroup(getId().partName(), Cosmos::BitMask::emptyMask());

	// Delete the chicklets
	const InstrModList &mods(getModules());
    for(int i(0); i < mods.size(); ++i)
		delete mods[i];
}

const std::string &UILB_Lbrd::getName() const
{
	// All UILB's are called "UILB" except UILBII
	return UILB_Name;
}

const std::string &UILB_Lbrd::getInstallDir() const
{
	return EX_UILB_LbrdFac.findInstallDir();
}

const std::string &EX_UILBII_Lbrd::getInstallDir() const
{
	return EX_UILBII_LbrdFac.findInstallDir();
}

void UILB_Lbrd::identifyUnisonIDrivers()
{
}

Core::I2C_Bus &UILB_Lbrd::_getI2cBus(int crate)
{
	switch (crate) {
		case 0:  return _i2c0;
		case 1:  return _i2c1;
		case 2:  return _i2c2;
		case 3:  return _i2c3;
		default:
		  return Core::I2C_Bus::getNullBus();
	}
}

//-----------------------------------------------------------------------------
// Resets and re-enables the power if power was off, or forceReset is set.
// 
bool UILB_Lbrd::applyPowerAndReset(Core::HWContext &hwc, bool forceReset)
{
	if (hwc.isSimMode()) return false;
	return true;
}

//-----------------------------------------------------------------------------
void UILB_Lbrd::hwProbe(Core::HWContext &hwc) 
{
	if (showDebug)
		cout << __func__ << endl;
	const Instrument::InstrModList &mList(getModules());
	std::set<std::string> knownNames; // Make set of known modules.
	for(int i(0); i < mList.size(); ++i) 
		knownNames.insert(mList[i]->getName());

	// Scan for chicklets on the Chicklet I2C ports,
	// which are accessible via the 4 dutBus CPLD's (one per dutBus)
	for(int i(0); i < numCrates; ++i) {
		Core::I2C_Bus &i2c(_getI2cBus(i));
		bool valid = dynamic_cast<DutBusI2c *>(&(i2c))->isValid();
		if (!valid)
			continue;

		// Scan for chicklets at even I2C addresses 130..190.  Addresses 0..127
		// are for the GPIO ports on PCA9501, and 128 is the PCA9501 for the UILB
		// itself (not a chicklet).
		Cosmos::BitMask scanIds("0x82,0x84..0xBE");
		Cosmos::BitMask availIds;
		if (showDebug) {
			cout << i2c.name() << " : " ;
			cout << "scanning for I2C devices at addresses:  " << scanIds  << endl;
		}
		Core::I2C_DeviceScanner(i2c).scan(hwc, scanIds, availIds);
		if (showDebug)
			cout << "Found I2C devices at addresses:  " << availIds << endl;

		for(Cosmos::BitMask::iterator itr(availIds.begin()); !itr.atEnd(); ++itr) {
			if (showDebug) {
				cout << "probing chicklet for slot " << (*itr) << endl;
			}
			int chickletSlot(*itr);
			ostringstream modName;
			// Example:  module name is Chicklet_0_130 for the device in crate 0 slot 1
			modName << "Chicklet_" << i << "_" << (*itr);
			if (!knownNames.count(modName.str())) {
				Core::InstrumentModule *mod(new CommonSys::FingerChickletModule(*this, modName.str(), i2c, chickletSlot));
				doConfigFinal(*mod, hwc, Update); // Trigger IdEeprom to be read.
				registerModule(*mod);  // add it to the loadboard's module list
				if (showDebug)
					cout << "       " << (*mod) << endl;
			}
		}  // for availIds
	}  // for i
}

void UILB_Lbrd::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode mode)
{
	LoadBoard::configFinalize(hwc, mode);

	Core::ResourceManager::Reference().createResourceGroup(getId().partName(), getInstrInfo().getRsrcId().getMask());
}

void UILB_Lbrd::initialize (Core::HWContext &hwc) 
{
	// Must do serial initialization for each chicklet
	Instrument::initSerial(hwc);
}

void UILB_Lbrd::fullReset(Core::HWContext &hwc) 
{
	// Must do serial reset for each chicklet
	// Instrument::resetSerial(hwc);
}

void UILB_Lbrd::selfReset(Core::HWContext &hwc) 
{
#if 0
	applyPowerAndReset(hwc, true);
#endif /* 0 */
}

//-----------------------------------------------------------------------------
// Derived classes

//----------------------------------------------------------
CX_UILB_Lbrd::CX_UILB_Lbrd(const Core::InstrumentId &brdId, LoadBoard::HwInterface &hwIf)
	: UILB_Lbrd(brdId, hwIf)
{
}

CX_UILB_Lbrd::~CX_UILB_Lbrd()
{
}

const std::string &CX_UILB_Lbrd::getFactoryName() const
{
	return CX_UILB_LbrdFac.name();
}

//----------------------------------------------------------
EX_UILB_Lbrd::EX_UILB_Lbrd(const Core::InstrumentId &brdId, LoadBoard::HwInterface &hwIf)
	: UILB_Lbrd(brdId, hwIf)
{
}

EX_UILB_Lbrd::~EX_UILB_Lbrd()
{
}

const std::string &EX_UILB_Lbrd::getFactoryName() const
{
	return EX_UILB_LbrdFac.name();
}

//----------------------------------------------------------
EX_UILBII_Lbrd::EX_UILBII_Lbrd(const Core::InstrumentId &brdId, LoadBoard::HwInterface &hwIf)
	: UILB_Lbrd(brdId, hwIf)
{
}

EX_UILBII_Lbrd::~EX_UILBII_Lbrd()
{
}

const std::string &EX_UILBII_Lbrd::getName() const
{
	return UILBII_Name;
}

const std::string &EX_UILBII_Lbrd::getFactoryName() const
{
	return EX_UILBII_LbrdFac.name();
}

//----------------------------------------------------------
