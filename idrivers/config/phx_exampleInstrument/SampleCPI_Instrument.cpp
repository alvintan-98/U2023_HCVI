/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "SampleCPI_Instrument.h" // 1st include to assure can compile standalone.
#include "testerbus/resource/RsrcItemIter.h"
#include "config/infrastructures/PhxInfrastruc/databus/CPIqModule.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/infrastructures/PhxInfrastruc/independent/ICpiFabric.h" // Needed for testharness.
#include "config/infrastructures/PhxInfrastruc/databus/CpiDcSyncControl.h"
#include "SampleBoardCalData.h"

#define CREATE_CODEFLASH_TESTHARNESS 1
//#define SELFLOAD_CPI_TESTHARNESS 1

using namespace LTXC;
using Phoenix::SampleInstr::SampleCPI;

namespace {
	Phoenix::InstrumentFactory<SampleCPI> SampleCPI_Fac("LTXC_PHX_SAMPLECPI");

#ifdef SELFLOAD_CPI_TESTHARNESS
	class LoaderShadow : public Phoenix::CpiFpga::LoadPort {
		Phoenix::CpiShadowSpi       _spiShadower;
		Phoenix::CpiFpga::LoadPort &_shadowPort;
	public: 
		LoaderShadow(const Core::InstrumentInfo &i, Phoenix::CpiFpga::LoadPort &p):
			_spiShadower(i), _shadowPort(p) { }
		~LoaderShadow() { }
		void triggerLoad(Core::HWContext &hwc) { _shadowPort.triggerLoad(hwc); }
		Core::SPI_Bus             &getSpiBus() { return _spiShadower; }
		void        setSpi(Core::SPI_Bus &spi) { _spiShadower.setShadow(spi); }
	private: // Disallow copies of any kind.
		LoaderShadow(const LoaderShadow&);
		LoaderShadow &operator=(const LoaderShadow&);
	};

	Phoenix::InstrumentPciFabric &shadowLoader(const Core::InstrumentInfo &iInfo,
											   Phoenix::InstrumentPciFabric &pci) {
		pci.setLoadPort(*new LoaderShadow(iInfo, pci.getCpiLoadPort()));
		return pci;
	}

	void createSelfLoadSpi(Phoenix::InstrumentPciFabric &pci,
						   Core::InstrumentBusSM &busSM) {
		static_cast<LoaderShadow&>(pci.getCpiLoadPort())
			.setSpi(*new Phoenix::ICpi::SupportFabric::ICpi_CodeSpi
					(busSM.getI2cBus("CpiB1").getMutex(), *busSM.getRegBuses()[1]));
	}
#else
#define shadowLoader(a,b) b
#define createSelfLoadSpi(a,b) 
#endif

#ifdef CREATE_CODEFLASH_TESTHARNESS
	class TestLocalAccess : public Core::InstrumentModule {
	public:
		TestLocalAccess(Core::InstrumentInfo &iInfo):
			InstrumentModule(iInfo, "LocalCode"),
			_internalSpi(iInfo.getInstr().getBus().getI2cBus("CpiId").getMutex(), 
						 iInfo.getInstr().getRegisterBusByIndex(1)),
			_codeFlash(iInfo, "LocalCode", _internalSpi, 0x800000, 256, 31) 
		{
		}
		~TestLocalAccess() 
		{
		}

		Core::Eeprom *findEeprom(const std::string &n, std::string *lst) {
			Cosmos::Token tok(n.c_str());
			if (tok == "LocalImage") return &_codeFlash;
			if (lst && n.empty()) *lst = "LocalImage";
			return 0; 
		}

	private:
		Phoenix::ICpi::SupportFabric::ICpi_CodeSpi _internalSpi;
		Core::SPI_FlashX25 _codeFlash;

		// Disallow copies of any kind.
		TestLocalAccess(const TestLocalAccess&);
		TestLocalAccess &operator=(const TestLocalAccess&);
	};

#define createCodeAccess(a) new TestLocalAccess(a)
#else
#define createCodeAccess(a) 0
#endif

	Phoenix::CPInativeModule &mapCPI(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &pci) {
		if (pci.getCpiDevice().getBarSize(3) > 0) return *new Phoenix::CPIqModule(iInfo, pci);
		return *new Phoenix::CPInModule(iInfo, pci);
	}
}

// Modeled after sapphire/hw/instrument/TestHeadIf/src/config/TestHeadIf.cpp
SampleCPI::SampleCPI(Core::InstrumentId const &id, Phoenix::InstrumentPciFabric &pci):
	Instrument(id),
	_myBus(mapCPI(_instrInfo, pci)),
	_myHwGuts(_instrInfo, *_myBus.getRegBuses()[1], _myBus.getJTagPort("JTag1_1")),
	_plugOnMod1(_instrInfo, _myBus.getI2cBus("CpiB1"), 0), // Each module get separate bus.
	_plugOnMod2(_instrInfo, _myBus.getI2cBus("CpiB2"), 0)
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_myHwGuts);

	// Test structure to access code Flash locally.
	createSelfLoadSpi(pci, _myBus);
	Core::InstrumentModule *testCodeAccess(createCodeAccess(_instrInfo));
	if (testCodeAccess) registerModule(*testCodeAccess);

	// After all completion of all sections/segments finalize the Construction.
	_myBus.finalizeConstruction(0);
}

SampleCPI::~SampleCPI()
{
}

const std::string &SampleCPI::getInstallDir() const
{
	return SampleCPI_Fac.findInstallDir();
}

std::string const &SampleCPI::getFactoryName() const
{
	return SampleCPI_Fac.name();
}

void SampleCPI::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool SampleCPI::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _myHwGuts.checkAndClearStatus(estat);
	return err;
}

void SampleCPI::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// SampleCPI must do serial initialization for each module / segBus section.
	Instrument::initSerial(hwc);
}
// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void SampleCPI::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// SampleCPI must do serial reset for each module / segBus section.
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void SampleCPI::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

namespace {
	void updateFactoryCal(const Core::InstrumentInfo &iInfo, Core::HWContext &hwc) {
		Phoenix::SampleInstr::SampleBoardCalData *calTbl(0);
		try { // catch the exception in case of bad calData reference and output the error message
			calTbl = &(Phoenix::SampleInstr::SampleBoardCalData::reference(iInfo, Core::InstrCal::FACTORY_CAL));
		}
		catch (Cosmos::BaseException &exc) {
			calTbl = 0;
			std::cout<<std::endl
				<<"**** Warning: Failed to reference calData."<<std::endl
				<<" Instrument="<<iInfo.getName()
				<<" Slot="<<iInfo.getSlotId()
				<<", error:"<<exc.getErrorData().getDetail()
				<<std::endl;
		}
		Cosmos::BaseException::clearException();

		if (calTbl) {
			Core::Resource rsrc;
			rsrc = hwc.getResource();
			calTbl->factoryCal.dacOverlap.maskToValidResources(rsrc);
			for(Core::RsrcItemIter itr(rsrc); !itr.atEnd(); ++itr)
				calTbl->factoryCal.dacOverlap.accessElement()[itr.getInstrRelativeId()].setIArray
					(calTbl->factoryCal.dacOverlap.getDefault());

			rsrc = hwc.getResource();
			calTbl->factoryCal.impedance.maskToValidResources(rsrc);
			for(Core::RsrcItemIter itr(rsrc); !itr.atEnd(); ++itr)
				calTbl->factoryCal.impedance.accessElement()[itr.getInstrRelativeId()].setD
					(calTbl->factoryCal.impedance.getDefault());

			int numItems(calTbl->factoryCal.vrefTemperature.getElement().numItems());
			for(int i(0); i < numItems; ++i) 
				calTbl->factoryCal.vrefTemperature.accessElement()[i].setD
					(calTbl->factoryCal.vrefTemperature.getDefault(i));

			calTbl->save();
		}
	}

	void updateFieldCal(const Core::InstrumentInfo &iInfo, Core::HWContext &hwc) {
		Phoenix::SampleInstr::SampleBoardCalData *calTbl(0);
		try { // catch the exception in case of bad calData reference and output the error message
			calTbl = &(Phoenix::SampleInstr::SampleBoardCalData::reference(iInfo, Core::InstrCal::FIELD_CAL));
		}
		catch (Cosmos::BaseException &exc) {
			calTbl = 0;
			std::cout<<std::endl
				<<"**** Warning: Failed to reference calData."<<std::endl
				<<" Instrument="<<iInfo.getName()
				<<" Slot="<<iInfo.getSlotId()
				<<", error:"<<exc.getErrorData().getDetail()
				<<std::endl;
		}
		Cosmos::BaseException::clearException();

		if (calTbl) {
			{ // calSupport section
				int numItems(calTbl->calSupport.resistorTree.getElement().numItems());
				for(int i(0); i < numItems; ++i) 
					calTbl->calSupport.resistorTree.accessElement()[i].setD
						(calTbl->calSupport.resistorTree.getDefault(i));

				calTbl->calSupport.adc.accessElement().setDArray
					(calTbl->calSupport.adc.getDefault());
			}

			{ // ppmu section
				Core::Resource rsrc(hwc.getResource());
				calTbl->ppmu.maskToValidResources(rsrc);
				for(Core::RsrcItemIter itr(rsrc); !itr.atEnd(); ++itr) {
					calTbl->ppmu.mv.accessElement()[itr.getInstrRelativeId()].setDArray(calTbl->ppmu.mv.getDefault());
					calTbl->ppmu.fv.accessElement()[itr.getInstrRelativeId()].setDArray(calTbl->ppmu.fv.getDefault());
					for(int i(0); i < Phoenix::SampleInstr::SampleBoardCalData::Ppmu::RANGEI_MAX; ++i) {
						calTbl->ppmu.mi.accessElement()[i][itr.getInstrRelativeId()].setDArray(calTbl->ppmu.mi.getDefault());
						calTbl->ppmu.fi.accessElement()[i][itr.getInstrRelativeId()].setDArray(calTbl->ppmu.fi.getDefault());
					}
				}
			}

			{ // levels section
				Core::Resource rsrc(hwc.getResource());
				calTbl->levels.maskToValidResources(rsrc);
				for(Core::RsrcItemIter itr(rsrc); !itr.atEnd(); ++itr) {
					calTbl->levels.dvh.accessElement()[itr.getInstrRelativeId()].setDArray(calTbl->levels.dvh.getDefault());
					calTbl->levels.dvl.accessElement()[itr.getInstrRelativeId()].setDArray(calTbl->levels.dvl.getDefault());
					calTbl->levels.cv .accessElement()[itr.getInstrRelativeId()].setDArray(calTbl->levels.cv .getDefault());
					calTbl->levels.vtt.accessElement()[itr.getInstrRelativeId()].setDArray(calTbl->levels.vtt.getDefault());
				}
			}

			{ // timing section
				Core::Resource rsrc(hwc.getResource());
				calTbl->timing.maskToValidResources(rsrc);
				for(Core::RsrcItemIter itr(rsrc); !itr.atEnd(); ++itr) {
					for(int i(0); i < Phoenix::SampleInstr::SampleBoardCalData::Timing::PinVernier::DELAY_MAX; ++i) {
						calTbl->timing.pinVernier.drive.accessElement()
							[i][itr.getInstrRelativeId()].setDArray(calTbl->timing.pinVernier.drive.getDefault());
						calTbl->timing.pinVernier.enable.accessElement()
							[i][itr.getInstrRelativeId()].setDArray(calTbl->timing.pinVernier.enable.getDefault());
						calTbl->timing.pinVernier.compare.accessElement()
							[i][itr.getInstrRelativeId()].setDArray(calTbl->timing.pinVernier.compare.getDefault());
					}
					calTbl->timing.deskew.drive.accessElement()
						[itr.getInstrRelativeId()].setD(calTbl->timing.deskew.drive.getDefault());
					calTbl->timing.deskew.enable.accessElement()
						[itr.getInstrRelativeId()].setD(calTbl->timing.deskew.enable.getDefault());
					calTbl->timing.deskew.compare.accessElement()
						[itr.getInstrRelativeId()].setD(calTbl->timing.deskew.compare.getDefault());
				}
				calTbl->timing.deskewSlotOffset.accessElement().setD(calTbl->timing.deskewSlotOffset.getDefault());
				calTbl->timing.deskewSlotOffset.setSlotId(iInfo.getSlotId());
			}
			calTbl->save();
		}
	}
}

void SampleCPI::selfReset(Core::HWContext &hwc)
{
	std::cout<<" selfReset:"<<getInstrInfo()<<", rsrc="<<hwc.getResource()
			 <<", ManagedRsrc:"<<getInstrInfo().getManagedResources()
			 <<std::endl;
	SampleBoardCalData *calTbl(0);
	try { // catch the exception in case of bad calData reference and output the error message
		calTbl = &(SampleBoardCalData::reference(getInstrInfo()));
	}
	catch (Cosmos::BaseException &exc) {
		calTbl = 0;
		std::cout<<std::endl
			<<"**** Warning: Failed to reference calData."<<std::endl
			<<" Instrument="<<getInstrInfo().getName()
			<<" Slot="<<getInstrInfo().getSlotId()
			<<", error:"<<exc.getErrorData().getDetail()
			<<std::endl;
	}
	Cosmos::BaseException::clearException();

        if (calTbl) {
		try { // catch the exception in case of bad calData from file and output the error message
			calTbl->writeDataToHw(hwc); // Write Instrument calValues to HW.
		}
		catch (Cosmos::BaseException &exc) {
			std::cout<<std::endl
				<<"**** Warning: Failed writing calData to hardware."<<std::endl
				<<" Instrument="<<getInstrInfo().getName()
				<<" Slot="<<getInstrInfo().getSlotId()
				<<", error:"<<exc.getErrorData().getDetail()
				<<std::endl;
		}
		Cosmos::BaseException::clearException();

		if (calTbl->needsUpdate()) {
			std::cout<<std::endl<<" Need CalUpdate:"<<std::endl;
			calTbl->displayInfo(std::cout);
			std::cout<<std::endl;
		}

		if (calTbl->factoryCal.needsUpdate()) updateFactoryCal(getInstrInfo(), hwc);
		if (calTbl->needsUpdate())            updateFieldCal  (getInstrInfo(), hwc);

		std::cout<<std::endl;
		calTbl->displayInfo(std::cout);
		if (calTbl->needsUpdate())
			std::cout<<"**** CalTable shows updated needed: "<<calTbl->getCalStateString()
				 <<" "<<getInstrInfo()<<std::endl;
		std::cout<<std::endl;
	}
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// Leave as a no-op for now.
void SampleCPI::instantiateDrivers()
{
	_myBus.instantiateDrivers(_instrInfo.accessTypeInfo());

	// If CPI DCSync output pin is used, activate ITA control.
	new CpiDcSync_Control(_instrInfo.accessTypeInfo());
}

void SampleCPI::identifyUnisonIDrivers()
{
}

//------------------------------------------------------------------
int SampleCPI::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_BOARD_RSRCS;
}

void SampleCPI::hwProbe(Core::HWContext &hwc)
{
	_myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.

	int x(0);
	Cosmos::BitMask brdRsrcs, seg1Msk, seg2Msk;
	for(; x < CHANNELS_PER_BOARD; ++x) seg1Msk += getBaseRsrc() + x;
	brdRsrcs += seg1Msk;
	brdRsrcs += (seg2Msk += brdRsrcs.last()+1);

	_myBus.initBus(0, Cosmos::BitMask::emptyMask());
	_myBus.initBus(1, seg1Msk); 
	_myBus.initBus(2, seg2Msk);

	if (_myBus.getName() == "CPIq") {
		Cosmos::BitMask seg3Msk, seg4Msk;
		brdRsrcs += (seg3Msk += brdRsrcs.last()+1);
		brdRsrcs += (seg4Msk += brdRsrcs.last()+1);
		_myBus.initBus(3, seg3Msk);
		_myBus.initBus(4, seg4Msk);
	}

	registerRsrcList(brdRsrcs);
	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void SampleCPI::createSpecialGroups()
{
	// Establish our named module resource information.
	_myHwGuts.setRsrcList(_myBus.getSegBusMask(1));
}

void SampleCPI::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
	if (!isConfigured()) return;	

	// All our FPGA's are setup, start the statusMirror/Poller.
	Cosmos::BitMask pollerSegments;
	if (_myHwGuts.isConfigured()) pollerSegments += 1;
	_myBus.initializeMirror(hwc, pollerSegments);
}
