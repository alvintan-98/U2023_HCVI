/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "SSBAInstrument.h" // 1st include to assure can compile standalone.
#include "SSBAGlobals.h"
#include "include/hssbox.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"
#include "config/infrastructures/XseriesInfrastruc/rf_brick/RF_ModuleSupportBoard.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/numeric/EngValue.h"

#include <boost/lexical_cast.hpp>

using namespace LTXC;
using Xseries::SSBAInstrumentBase;
using Xseries::SSBAInstrument;
using Xseries::SSBAInstrumentOld;
using Xseries::SSBATerminator;
using Xseries::SBCInstrument;
using Xseries::XSResourceHelper;

namespace {
	Xseries::InstrumentFactory<SSBAInstrument>    SSBAInstrumentFac   ("LTXC_STEPBUSII_ADAP_NEW" );
	Xseries::InstrumentFactory<SSBAInstrumentOld> SSBAInstrumentOldFac("LTXC_STEPBUSII_ADAP"     );
	Xseries::InstrumentFactory<SSBATerminator>    SSBATerminatorFac   ("LTXC_STEPBUSII_ADAP_TERM");
	Xseries::InstrumentFactory<SBCInstrument>     SBCInstrumentFac    ("LTXC_CX_SBC"             );

	enum 
	{
		SBC_CLOCK_CTRL_REG	= 0x09,
		SBC_CLOCK_ENABLE	= 0x00,
		SBC_CLOCK_DISABLE	= 0x0F
	};

  void createNumberedResourceGroup(int idx, int slot, char const *chDesig, std::string &chnName, Cosmos::BitMask const &mask)
  {
    if(!chDesig)
      COSMOS_THROW(Cosmos::RuntimeError, "Xseries::createNumberedResourceGroup ", "chDesig is NULL");

    chnName = Xseries::XSResourceHelper::getSlotChannelSyntax(idx, slot, chDesig);
    Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
  }
}

//---------------------------------------------------------------------------------------------
// For the derived classes (SSBAInstrumentOld, SSBATerminator, SBCInstrument),
// all we really need is the factory name.
// The constructor and destructor are required by the compiler.

SSBATerminator::SSBATerminator(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus* hugeBus) :
	SSBAInstrumentBase(id,bigBus,0)
{
}

SSBATerminator::~SSBATerminator()
{
}

const std::string &SSBATerminator::getFactoryName() const
{
	return SSBATerminatorFac.name();
}

//---------------------------------------------------------------------------------------------

SSBAInstrumentOld::SSBAInstrumentOld(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus* hugeBus) :
	SSBAInstrument(id,bigBus,0)
{
}

SSBAInstrumentOld::~SSBAInstrumentOld()
{
}

const std::string &SSBAInstrumentOld::getFactoryName() const
{
	return SSBAInstrumentOldFac.name();
}

//---------------------------------------------------------------------------------------------
namespace {
	class SBClkOnOff_SBC : public Xseries::RF_ModuleSupportBoard::SBC_Control {
		Core::RegisterBus &_myBus;
		Cosmos::BitMask _mySlots;

		SBClkOnOff_SBC(const Core::InstrumentInfo &i, Core::RegisterBus &b):
			SBC_Control(i), _myBus(b), _mySlots("228-231") {
		}
		~SBClkOnOff_SBC() {
		}
	public:
		static SBClkOnOff_SBC &get(const Core::InstrumentInfo &i, Core::RegisterBus &b) {
			static SBClkOnOff_SBC *self(new SBClkOnOff_SBC(i, b));
			return *self;
		}

		bool isSupportedSlot(int slot) const {
			return _mySlots[slot];
		}
		void enableDataBusClock(Core::HWContext &hwc, bool on1_Off0) {
			Core::Register  &reg(hwc.getRegister());
			reg.setRegisterBus(_myBus);
			// DO NOT FIX! MK backed out QuietMode fix per spr188452
			reg.write(SBC_CLOCK_CTRL_REG, (on1_Off0 ? SBC_CLOCK_ENABLE : 0)); // Turn on /off to RF Bricks
			//reg.write(SBC_CLOCK_CTRL_REG, (on1_Off0 ? SBC_CLOCK_ENABLE : SBC_CLOCK_DISABLE)); // Turn on /off to RF Bricks
		}
		unsigned doDummyRead(Core::HWContext &hwc) {
			Core::Register  &reg(hwc.getRegister());
			reg.setRegisterBus(_myBus);
			return reg.read(SBC_CLOCK_CTRL_REG); // Simple interlock read to assure all data between CPU and instrument is processed.
		}

		SBClkOnOff_SBC(const SBClkOnOff_SBC&) = delete; // No copies
		SBClkOnOff_SBC &operator=(const SBClkOnOff_SBC&) = delete; // No assignment
	};
}

SBCInstrument::SBCInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus* hugeBus) :
	SSBAInstrumentBase(id,bigBus,0)
{
}

SBCInstrument::~SBCInstrument()
{
}

const std::string &SBCInstrument::getFactoryName() const
{
	return SBCInstrumentFac.name();
}

void SBCInstrument::powerOnReset(Core::HWContext &hwc)
{ 
	getBus().powerOnReset(hwc);

	Core::RegisterBus &bus(getRegisterBusByName("BigBus") );
#ifdef	DO_DEBUG
	Core::Register  &reg( hwc.getRegister() );
	reg.setRegisterBus(bus);
	fprintf( stderr, "\t ######   SBCInstrument::powerOnReset  : slot %d  : read %#04X before\n", getSlotId(), reg.read( SBC_CLOCK_CTRL_REG ) );
	fflush( stderr );
#endif

	SBClkOnOff_SBC::get(getInstrInfo(), bus).enableDataBusClock(hwc, true); // restore the clock to RF Bricks

#ifdef	DO_DEBUG
	fprintf( stderr, "\t ######   SBCInstrument::powerOnReset  : slot %d  : read %#04X after\n", getSlotId(), reg.read( SBC_CLOCK_CTRL_REG ) );
	fflush( stderr );
#endif
}

void SBCInstrument::hwProbe(Core::HWContext &hwc)
{
	Core::RegisterBus &bus(getRegisterBusByName("BigBus") );
#ifdef	DO_DEBUG
	Core::Register  &reg( hwc.getRegister() );
	reg.setRegisterBus(bus);
	//	reg.write( SBC_CLOCK_CTRL_REG, SBC_CLOCK_DISABLE );
	fprintf( stderr, "\t ######   SBCInstrument::hwProbe  : slot %d  : read %#04X before\n", getSlotId(), reg.read( SBC_CLOCK_CTRL_REG ) );
	fflush( stderr );
#endif

	SBClkOnOff_SBC::get(getInstrInfo(), bus).enableDataBusClock(hwc, true); // restore the clock to RF Bricks

#ifdef	DO_DEBUG
	fprintf( stderr, "\t ######   SBCInstrument::hwProbe  : slot %d  : read %#04X after\n", getSlotId(), reg.read( SBC_CLOCK_CTRL_REG ) );
	fflush( stderr );
#endif
}

void SBCInstrument::selfInit(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	Core::Register  &reg( hwc.getRegister() );
	reg.setRegisterBus( getRegisterBusByName("BigBus") );
#ifdef	DO_DEBUG
	fprintf( stderr, "\t ######   SBCInstrument::selfInit  : slot %d  : read %#04X before\n", getSlotId(), reg.read( SBC_CLOCK_CTRL_REG ) );
	fflush( stderr );
#endif

	reg.write( SBC_CLOCK_CTRL_REG, SBC_CLOCK_ENABLE );						//	restore the clock to RF Bricks

    /* // See if SBC clock can be controlled.  As of 11/5/2021 with current SSB3 image, the clock is always on.
    Core::Resource brick("Slot228"); 
    Core::HwAccess breg;
    breg.setResource(brick);
    Cosmos::CpuTickTime stag; // ClkOn:  Loops 0,1,14,15 should readback as expected.
    int regArr[6];            // ClkOff: Loops 2-13 should readback written data only.
    for(int tc(0); tc < 16; ++tc) {
        Cosmos::CpuTickTime atag;
        regArr[0] = reg.read(SBC_CLOCK_CTRL_REG);
        breg.write(0x140, 0x1293);
        regArr[1] = breg.read(0x141);  // BReg from brick has 3 read pump built in for modules.
        regArr[2] = breg.read(0x140);
        breg.write(0x140, 0xab5c);
        regArr[3] = breg.read(0x141);
        regArr[4] = breg.read(0x140);
        regArr[5] = reg.read(SBC_CLOCK_CTRL_REG);
        Cosmos::CpuTickTime etag;
        std::cout<<"loop"<<tc<<" "<<Cosmos::SecondsValue(etag.time(stag))
                 <<" "<<Cosmos::SecondsValue(etag.time(atag))<<std::hex;
        for(int x(0); x<6; ++x) std::cout<<" "<<regArr[x];
        std::cout<<std::dec<<std::endl;
        if (tc == 1) reg.write(SBC_CLOCK_CTRL_REG, 0); // Turn clock off.
        if (tc == 13) reg.write(SBC_CLOCK_CTRL_REG, SBC_CLOCK_ENABLE); // Turn clock on.
    }
    Cosmos::CpuTickTime atag;
    int rval0(reg.read(0));
    int rval1(reg.read(1));
    Cosmos::CpuTickTime etag;
    std::cout<<"Reg[0,1]="<<std::hex<<rval0<<" "<<rval1<<std::dec
             <<" "<<Cosmos::SecondsValue(etag.time(atag))
             <<std::endl;
	reg.write( SBC_CLOCK_CTRL_REG, SBC_CLOCK_ENABLE );						//	restore the clock to RF Bricks
    */

#ifdef	DO_DEBUG
	fprintf( stderr, "\t ######   SBCInstrument::selfInit  : slot %d  : read %#04X after\n", getSlotId(), reg.read( SBC_CLOCK_CTRL_REG ) );
	fflush( stderr );
#endif
}

//---------------------------------------------------------------------------------------------

SSBAInstrument::SSBAInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus* hugeBus) :
        SSBAInstrumentBase(id,bigBus,0)
{
	hssinterface &hss(hssinterface::get());
	Core::RegisterBus *bus;
	bus = hss.getEdtBus("Edt8");
	if (bus != 0)
		getBus().registerRegBus(bus->registerToBusManager());	

	bus = hss.getEdtBus("Edt16");    
        if (bus != 0)
                getBus().registerRegBus(bus->registerToBusManager());

	bus = hss.getEdtBus("Edt32");
        if (bus != 0)
                getBus().registerRegBus(bus->registerToBusManager());
}

SSBAInstrument::~SSBAInstrument()
{
}

const std::string &SSBAInstrument::getFactoryName() const
{
        return SSBAInstrumentFac.name();
}


//---------------------------------------------------------------------------------------------

SSBAInstrumentBase::SSBAInstrumentBase(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus*) :
	Instrument(id),
    // This is a big bus-only instrument.  Ignore the passed-in huge bus arg, if any.
	_myBus(_instrInfo, bigBus, 0),
	_board(_instrInfo, _myBus.getBigBus())
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
}

SSBAInstrumentBase::~SSBAInstrumentBase()
{
}

const std::string &SSBAInstrumentBase::getInstallDir() const
{
	return SSBAInstrumentFac.findInstallDir();
}

void SSBAInstrumentBase::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool SSBAInstrumentBase::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void SSBAInstrumentBase::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void SSBAInstrumentBase::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void SSBAInstrumentBase::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//---------------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// Leave as a no-op for now.
void SSBAInstrumentBase::instantiateDrivers()
{
}

void SSBAInstrumentBase::identifyUnisonIDrivers()
{
}

//---------------------------------------------------------------------------
int SSBAInstrumentBase::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return NUM_SSBA_RESOURCES;
}

void SSBAInstrumentBase::hwProbe(Core::HWContext &hwc)
{ 
	Cosmos::BitMask xMsk; // The SSBA is on the Xseries register bus.
	for (int idx(NUM_SSBA_RESOURCES), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		xMsk += jdx;
	_myBus.initBus(xMsk);
	registerRsrcList(xMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void SSBAInstrumentBase::createSpecialGroups()
{
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk, bMsk;
	int slot = getSlotId();
	std::string chnName;
	int idx(0);
	Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());

	for (int i = 0; i < NUM_SSBA_RELAYS; ++i, ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc(); bMsk += tMsk;
		createNumberedResourceGroup(idx + 1, slot, UTL_XS_CHDESIG_ABUS, chnName, tMsk);
	}
	Xseries::XSResourceHelper::growResourceGroup(slot, UTL_XS_CHDESIG_ABUS, bMsk);
	//SPR 165983 - Added growResourceGroup 'ABUS'.
	//NOTE: This is the system ABUS - do not use for other instruments!
	rsrcMgr.growResourceGroup("ABUS", bMsk);

	// only register once
	if (getSlotId() == 1)
	{
	    //
	    // Add SYNC resources
	    bMsk = 0;
	    for (int i = 0; i < NUM_SSBA_SYNC; ++i, ++idx) {
			tMsk = 0; tMsk += idx + getBaseRsrc(); bMsk += tMsk;
		createNumberedResourceGroup(i + 1, 1, UTL_XS_CHDESIG_SYNC, chnName, tMsk);
	    }
	    Xseries::XSResourceHelper::growResourceGroup(1, UTL_XS_CHDESIG_SYNC, bMsk); // resource group which contains all sync
	    rsrcMgr.growResourceGroup("SSBASYNC", bMsk);

	    //
	    // Add SYSTRIG resources
	    bMsk = 0;
	    for (int i = 0; i < NUM_SSBA_SYSTRIG; ++i, ++idx) {
			tMsk = 0; tMsk += idx + getBaseRsrc(); bMsk += tMsk;
		std::ostringstream chnName;
		chnName << "SYSTRIG" << ((i >= 8) ? "OUT" : "IN") << "_" << ((i % 8)+1);
		rsrcMgr.createResourceGroup(chnName.str(), tMsk);
	    }
	    rsrcMgr.growResourceGroup("SYSTRIG", bMsk); // resource group which contains all systrig
	}
}

void SSBAInstrumentBase::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}

