/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "DD1096Instrument.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/DmdInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "DPinEvents.h"
#include "config/dmd_dd1096/DD1096BoardCalData.h"

#define INSTALL_REGTABLE 1
#include "registers/DPIN96.h"

#include <boost/lexical_cast.hpp>

using namespace LTXC;
using Phoenix::DD1096Instrument;
using Phoenix::DD1096Instrument64;
using Phoenix::DD1096Instrument32;

namespace {
	Phoenix::InstrumentFactory<DD1096Instrument32> DD1096InstrumentFac("LTXC_PHX_DD1096", Phoenix::InstrumentPciFabric::DAdapter);
	Phoenix::InstrumentFactory<DD1096Instrument32> DD1096InstrumentFac32("LTXC_PHX_DD1096_32", Phoenix::InstrumentPciFabric::DAdapter);
	Phoenix::InstrumentFactory<DD1096Instrument64> DD1096InstrumentFac64("LTXC_PHX_DD1096_64", Phoenix::InstrumentPciFabric::DAdapter);
	Core::InstrumentId _adaptedId32("LTXC","DMD_DD1096_32","40.AA","671-7419"); // 32Meg is required on Phx.
	Core::InstrumentId _adaptedId64("LTXC","DMD_DD1096_64","50.AA","671-7419"); // 64Meg is required on Phx.

	// Get Diamond instrument factory.  This will load the DLL, resolving all outstanding Diamond symbols.
	Diamond::InstrFactoryItf *_dmdFac32(Diamond::InstrFactoryItf::findFactory(_adaptedId32,true));
	Diamond::InstrFactoryItf *_dmdFac64(Diamond::InstrFactoryItf::findFactory(_adaptedId64,true));

	void createNumberedResourceGroup(int idx, int slot, int maxChns, char const *chDesig, std::string &chnName, Cosmos::BitMask const &mask) {
		if(!chDesig)
			COSMOS_THROW(Cosmos::RuntimeError, "Phoenix::DD1096Instrument::createNumberedResourceGroup ", "baseName is NULL");

		chnName = Phoenix::PHXResourceHelper::getSlotChannelSyntax(idx, slot, chDesig);

		Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
	}

	enum { BI_Priority=1, IC_Priority=2, VMC_OMNI_Priority= 3 };
	class PhxDPinPrioritizer : public Phoenix::CpiRegBus::PollerPrioritizer {
	public: // Priority 0 is always polled, other levels can be disabled.
		PhxDPinPrioritizer(): PollerPrioritizer("PHX_DD1096") {}
		~PhxDPinPrioritizer() {}
		unsigned int getPriority(unsigned int dmdAddr) const {
			if (dmdAddr < 0x00ffff) return BI_Priority;
			if (dmdAddr < 0x08ffff) return VMC_OMNI_Priority; // VMC0
			if (dmdAddr < 0x1fffff) return IC_Priority;
			return VMC_OMNI_Priority; // Everything else is VMC1 or Omni0/1
		}
	private: // Disallow copies of any kind.
		PhxDPinPrioritizer(const PhxDPinPrioritizer&);
		PhxDPinPrioritizer &operator=(const PhxDPinPrioritizer&);
	};
	PhxDPinPrioritizer _dpinPrioritizer;

	// Pattern startup latency of DPIN96 with respect to MP1, expressed in
	// units of 10 nsec clock cycles.  Postive numbers mean DPIN96 starts up
	// faster.
	// TODO:  Extend the design to accommodate multiple digital instruments,
	// without centralized knowledge of all instrument types.
	unsigned const MP1_TO_DPIN96_PRE_MOON_LATENCY = 25;
	unsigned const MP1_TO_DPIN96_POST_MOON_LATENCY = 0;

}


static XDB::RegisterTable &DPIN96Seg0()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("DPIN96_Seg0", PHX_DPIN96::SEG0::installRegTable);

	return *instance;
}


static XDB::RegisterTable &DPIN96Seg1()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("DPIN96_Seg1", PHX_DPIN96::SEG1::installRegTable);

	return *instance;
}


static XDB::RegisterTable &DPIN96Dmd()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("DPIN96_Dmd", PHX_DPIN96::DMD::installRegTable, true);

	return *instance;
}

//-----------------------------------------------------------------------------------------
DD1096Instrument64::DD1096Instrument64(const Core::InstrumentId &id, InstrumentPciFabric &pci) :
	DD1096Instrument(id,pci,_adaptedId64)
{
}

DD1096Instrument64::~DD1096Instrument64()
{
}

std::string const &DD1096Instrument64::getFactoryName() const
{
	return DD1096InstrumentFac64.name();
}

//-----------------------------------------------------------------------------------------
DD1096Instrument32::DD1096Instrument32(const Core::InstrumentId &id, InstrumentPciFabric &pci) :
	DD1096Instrument(id,pci,_adaptedId32)
{
}

DD1096Instrument32::~DD1096Instrument32()
{
}

std::string const &DD1096Instrument32::getFactoryName() const
{
	return DD1096InstrumentFac32.name();
}

//-----------------------------------------------------------------------------------------
DD1096Instrument::DD1096Instrument(const Core::InstrumentId &id, Phoenix::InstrumentPciFabric &pci, const Core::InstrumentId &adaptID) :
	Instrument(id),
	_regAccess(_instrInfo, pci.getDmdDevice()),
	_myBus(_instrInfo, pci, _regAccess.getBus(), false), // DPin used variable clock from adapter.
	_BIFpga(_instrInfo, "DD1096_BI"),
	_BI(_instrInfo, pci.getDmdDevice(), _BIFpga, _myBus.getDmdBus(), &_brdId),
	_board(_instrInfo, _myBus.getDmdBus(), pci.getDmdDevice(), pci.initAdapterIdEeprom(_BI, _brdId, adaptID)),
	_idFixer(_myBus.idEeprom())
{
	_myBus.establishDBusSM(_BI);
	_myBus.definePollerPrioritizer(_dpinPrioritizer);

	registerCore(_myBus, _idFixer, _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_BI);
	registerModule(_board);

	// Update / Install XDB register table(s).
	_myBus.updateSegRegTbl(0, DPIN96Seg0());
	_myBus.updateSegRegTbl(1, DPIN96Seg1());
	_myBus.updateDmdRegTbl(DPIN96Dmd());

	// Set the load assist
	_BIFpga.setLoadPort(_myBus.getLoadPort());

	// Establish the DPin Event capabilities.
	DPinEvent::registerToLink(_myBus.getEventLink());

	// Fill in the JTag umbillical chains and then finalize the Construction.
	_BI.constructJtagChain(_myBus.getJTagPort("JTagB0"));
	_board.constructJtagChain(_myBus.getJTagPort("JTagB1"));
	_myBus.finalizeConstruction();
	_BI.finalizeConstruction();
}

DD1096Instrument::~DD1096Instrument()
{
}

const std::string &DD1096Instrument::getInstallDir() const
{
	return DD1096InstrumentFac.findInstallDir();
}

//std::string const &DD1096Instrument::getFactoryName() const
//{
//	return ((_board.is16_32_64Meg() == 64)?DD1096InstrumentFac64.name():DD1096InstrumentFac32.name());
//}

void DD1096Instrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool DD1096Instrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void DD1096Instrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Diamond instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void DD1096Instrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Diamond instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

void DD1096Instrument::selfFinalReset(Core::HWContext &hwc)
{ // REM: Per instance call.
    // Must reprogram PHX special after standard diamond reset to assure this is what
    //  is used on the Phoenix system.
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_myBus.getDmdBus());
    using namespace PHX_DPIN96::DMD;
    // Fail pipeline changes for Phoenix fail path differences (Adapter & THCTL[EVS])
    reg.write(DPIN96_IC::IC_SF_PIPE_DPTH, 0xa4a0); // Major=36, Minor=32
    reg.write(DPIN96_IC::IC_SF_BRD_LOOP_EN, 0x41); // Phoenix mode, loopback disable.
    reg.write(DPIN96_VMC_32MEG::VMC_FUNC_CSR_0, 0x2d800); // VMC0- rtd add 13 pipes.
    reg.write(DPIN96_VMC_32MEG::VMC_FUNC_CSR_1, 0x2d800); // VMC1- rtd add 13 pipes.
    reg.write(DPIN96_VMC_32MEG::VGEN_FRAME_0, 400); // VMC0- frame length of 4uS (10nS tick)
    reg.write(DPIN96_VMC_32MEG::VGEN_FRAME_1, 400); // VMC1- frame length of 4uS (10nS tick)
    reg.write(DPIN96_VMC_32MEG::VMC_RESUME_LATENCY_CNT_0, 0x01080110); // VMC0 - Mixed Digital resume latency count value (from H/W Engr.)
    reg.write(DPIN96_VMC_32MEG::VMC_RESUME_LATENCY_CNT_1, 0x01080110); // VMC1 - Mixed Digital resume latency count value (from H/W Engr.)
    reg.write(DPIN96_VMC_32MEG::PAT_TRG_DLY_0, 0x57); // VMC0 - Pin Trigger Delay alignment with Pattern Trigger (from H/W Engr.), Default: dly=7, eneva=false
    reg.write(DPIN96_VMC_32MEG::PAT_TRG_DLY_1, 0x57); // VMC1 - Pin Trigger Delay alignment with Pattern Trigger (from H/W Engr.), Default: dly=7, eneva=false

    {
        using namespace LTXC::PHX_DPIN96::SEG1::CPID;
        reg.setRegisterBus(getRegisterBusByIndex(1)); // Get Seg1 bus.

        // Set the pre-moon and post-moon delay registers.
        reg.write(PAT_ST_PM,  (MP1_TO_DPIN96_PRE_MOON_LATENCY << PAT_ST_PM_DLY_OFFSET) & PAT_ST_PM_DLY);
        reg.write(PAT_ST_LAT, (MP1_TO_DPIN96_POST_MOON_LATENCY << PAT_ST_LAT_VAL_OFFSET) & PAT_ST_LAT_VAL);

        // Program the CPId to delay the pattern start event until the end of
        // the next moon period.
        // Selection of PTR == 0 here depends on the code in DPinEvents.cpp
        // which associates PTR 0 with the pattern start opcode in this
        // register.
        unsigned const patSelect = (DIATRGDLY_PAT_SEL_WE | (1 << DIATRGDLY_PAT_SEL_OFFSET));
        reg.write(DIATRGDLY, ((DIATRGDLY_PTR_WE | (0 << DIATRGDLY_PTR_OFFSET)) | patSelect));   // 0 == pat start
        reg.write(PAT_ST_CSR, PAT_ST_CSR_MOON_WE | (1 << PAT_ST_CSR_MOON_OFFSET));
        reg.write(MOON_CTL, MOON_CTL_CVAL_WE | (((1000 / 10) - 1) << MOON_CTL_CVAL_OFFSET));    // default to 1us moon period
        reg.write(EVTRG_DLY, ((EVTRG_DLY_ENEVA_WE | ( 0 << EVTRG_DLY_ENEVA_WE_OFFSET)) |        // default to disable
                              (EVTRG_DLY_SCDLY_WE | (10 << EVTRG_DLY_SCDLY_OFFSET))));          // default delay value to 9
    }
}
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void DD1096Instrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

void DD1096Instrument::selfInit(Core::HWContext &hwc)
{
  selfReset(hwc);

  if (_state >= Configured) {
    // Make sure the cal data object gets constructed before cal expired
    // checking occurs.
    // Don't want to do it unless the instrument is configured and Fpga is loaded.
    try { // catch the exception in case of bad calData reference and output the error message
      DD1096BoardCalData &caldata(DD1096BoardCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
    }
    catch (Cosmos::BaseException &exc) {
      std::cout<<std::endl
        <<"**** Warning: Failed to reference calData."<<std::endl
        <<" Instrument="<<getInstrInfo().getName()
        <<" Slot="<<getInstrInfo().getSlotId()
        <<", error:"<<exc.getErrorData().getDetail()
        <<std::endl;
    }
    Cosmos::BaseException::clearException();
  }
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void DD1096Instrument::instantiateDrivers()
{
	_myBus.instantiateDrivers(_instrInfo.accessTypeInfo());
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void DD1096Instrument::identifyUnisonIDrivers()
{
}

//------------------------------------------------------------------
int DD1096Instrument::getResourceSpaceSize() const
{
	return MAX_CHANNELS_PER_BOARD_DD1096_32;
}

void DD1096Instrument::hwProbe(Core::HWContext &hwc)
{
	_myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.

	const Cosmos::BitMask &seg1Msk(Cosmos::BitMask::emptyMask()); // Seg1 internal only.
	Cosmos::BitMask dmdMsk;	// The DD1096 is on the Dmd register bus.
	for (int idx(MAX_CHANNELS_PER_BOARD_DD1096_32), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		dmdMsk += jdx;

	// Set the Diamond BusSM resource mask incase it is needed.
	_BI.initBus(dmdMsk);

	_myBus.initBus(seg1Msk, dmdMsk);
	registerRsrcList(seg1Msk + dmdMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void DD1096Instrument::createSpecialGroups()
{
	const char *baseName((_board.is16_32_64Meg() == 64)?UTL_DMD_HWTYPE_DD1096_64:((_board.is16_32_64Meg() == 32)?UTL_DMD_HWTYPE_DD1096_32:""));
    const int maxChans(MAX_CHANNELS_PER_BOARD_DD1096_32);
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	int slot = getSlotId();
	std::string chnName;

	for (int idx(0); idx < maxChans; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx, slot, maxChans, UTL_PHX_CHDESIG_DP, chnName, tMsk);
	}

	tMsk = 0;
	for (int idx(0); idx < maxChans; ++idx)
		tMsk += idx + getBaseRsrc();
	PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_DP, tMsk);
	PHXResourceHelper::growResourceGroup(baseName, tMsk);
	PHXResourceHelper::growResourceGroup("DD1096", tMsk);
        PHXResourceHelper::growResourceGroup("UTL_MoonAlign_Needed", tMsk);
	PHXResourceHelper::growResourceGroup("UTL_PATBURST_CAPABLE", tMsk);
	PHXResourceHelper::growResourceGroup("UTL_PRESENT_FAIL_CAPABLE", tMsk);
	PHXResourceHelper::growResourceGroup("UTL_SEQUENTIAL_FAIL_CAPABLE", tMsk);
        PHXResourceHelper::growResourceGroup("UTL_FRAME_CAPABLE", tMsk);

	// Create board specific groups.
	_board.createSpecialGroups();

	_myBus.assignDmdBus(_board); // Assign and setup the DmdBus resource mapping to the board.
}

void DD1096Instrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
	if (!isConfigured()) return;
	_myBus.initializeMirror(hwc, _board.isConfigured()); // All our FPGA's are setup, start the statusMirror/Poller.
}

DD1096Instrument::IdFixer::IdFixer(Core::IdEeprom &id):
	IdEeprom(new Core::EepromSection(Core::Eeprom::getNullEeprom())), 
	_parent(id) // We exist as an IdEeprom to shadow and access our parent, not to sub-class it.
{
}

DD1096Instrument::IdFixer::~IdFixer()
{
}

void DD1096Instrument::IdFixer::registerId(Core::InstrumentId &id)
{
	_parent.registerId(id);
	IdEeprom::registerId(id);
	_fixId();					// Fix the PHX_DD1096_32 id.  _64 version un-changed.
}

void DD1096Instrument::IdFixer::updateEepromInfo(Core::HWContext &hwc, const Core::InstrumentId &id)
{
	// Step1:: When determined the legacy releases are not used we will 
	//  remove the generic "PHX_DD1096" name from the Id update process.
	Core::InstrumentId localId(id); // Make copy of given ID.
	if (id.partName() == "PHX_DD1096_32") { // For now cannot write PHX_DD1096_32 to eeprom, must maintain PHX_DD1096.
		Core::InstrumentId::Updater updater(localId);
		updater.setPartName("PHX_DD1096");
	}
	_parent.updateEepromInfo(hwc, localId); // Have the parent update the eeprom and parentId.
	_fixId();					// Fix the PHX_DD1096_32 id.  _64 version un-changed.
}

bool DD1096Instrument::IdFixer::updateInstrId(Core::HWContext &hwc)
{
	bool readOk(_parent.updateInstrId(hwc)); // Have the parent read the eeprom and update the ID.
	if (readOk) _fixId();       // Fix the PHX_DD1096_32 id.  _64 version un-changed.
	return readOk;
}

// Step2:: When determined all the _32meg hardware instrument ID"s are updated to PHX_DD1096_32
//   the following code can be removed.  This is atleast 1 year after step1 is removed.
void DD1096Instrument::IdFixer::_fixId()
{
	if (_parent.getId().partName() == "PHX_DD1096") { // default id maps to PHX_DD1096_32, _64 version unchanged.
		Core::InstrumentId::Updater updater(getParentId()); 
		updater.setPartName("PHX_DD1096_32");
	}
}

//------------------------------------------------------------------
