/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "QTMPInstrument.h" // Assure can compile standalone.
#include "QTMPGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"

#include <boost/lexical_cast.hpp>

// lc-comp/core/testerbus

#define INSTALL_REGTABLE 1
#include "registers/QTMP.h"

using namespace LTXC;
using Xseries::QTMPBaseInstrument;
using Xseries::QTMPInstrument;
using Xseries::QTMUInstrument;
using Xseries::XSResourceHelper;

namespace {
	Xseries::InstrumentFactory<QTMPInstrument> QTMPInstrumentFac("LTXC_QTMP");
	Xseries::InstrumentFactory<QTMUInstrument> QTMUInstrumentFac("LTXC_QTMU");

#if 0
	const XDB::RegisterTable &DigBig(XSeries_QTMP::BIG::installRegTable(*new XDB::RegisterTable(true, "QTMP_Big")));
#else
	const XDB::RegisterTable DigBig("QTMP_Big", XSeries_QTMP::BIG::installRegTable, true);
#endif
}

//---------------------------------------------------------------------------------------------
QTMPInstrument::QTMPInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus* hugeBus) :
	QTMPBaseInstrument(id,bigBus,0)
{
}

QTMPInstrument::~QTMPInstrument()
{
}

void QTMPInstrument::identifyUnisonIDrivers()
{
}

const std::string &QTMPInstrument::getInstallDir() const
{
     return QTMPInstrumentFac.findInstallDir();
}

const std::string &QTMPInstrument::getFactoryName() const
{
	return QTMPInstrumentFac.name();
}

//---------------------------------------------------------------------------------------------
QTMUInstrument::QTMUInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus* hugeBus) :
	QTMPBaseInstrument(id,bigBus,hugeBus)
{
}

QTMUInstrument::~QTMUInstrument()
{
}

void QTMUInstrument::identifyUnisonIDrivers()
{
}


const std::string &QTMUInstrument::getInstallDir() const
{
     return QTMUInstrumentFac.findInstallDir();
}


const std::string &QTMUInstrument::getFactoryName() const
{
	return QTMUInstrumentFac.name();
}

//---------------------------------------------------------------------------------------------
QTMPBaseInstrument::QTMPBaseInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus*) :
	Instrument(id),
	_myBus(_instrInfo, bigBus),
	_board(_instrInfo, _myBus.getBigBus()),
	_tmuA(_instrInfo, 0, _myBus.getBigBus()),
	_tmuB(_instrInfo, 1, _myBus.getBigBus())
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);
	registerModule(_tmuA);
	registerModule(_tmuB);

	// Update / Install XDB register table(s).
	_myBus.updateRegTbl(DigBig);

	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
}

QTMPBaseInstrument::~QTMPBaseInstrument()
{
}

void QTMPBaseInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool QTMPBaseInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	err |= _tmuA.checkAndClearStatus(estat);
	err |= _tmuB.checkAndClearStatus(estat);
	return err;
}

void QTMPBaseInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

//	// Do parallel initialization across all boards / modules.
//	paraInit(hwc); // First instr top level, then
//	doParaInit(_board, hwc);
//	doParaInit(_myBus, hwc);

	// XSeries BigBus instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void QTMPBaseInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

//	// Do parallel full reset across all boards / modules.
//	paraFullReset(hwc); // First instr top level, then
//	doParaFullReset(_board, hwc);
//	doParaFullReset(_myBus, hwc);

	// XSeries BigBus instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void QTMPBaseInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

//	// Do parallel fast reset across all boards / modules.
//	paraFastReset(hwc); // First instr top level, then
//	doParaFastReset(_board, hwc);
//	doParaFastReset(_myBus, hwc);

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void QTMPBaseInstrument::instantiateDrivers()
{
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
}

int QTMPBaseInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_QTMP;
}

void QTMPBaseInstrument::hwProbe(Core::HWContext &hwc)
{
	int stat(0x600);
	if (!hwc.isSimMode()) {
		Core::Register &reg(hwc.getRegister());
		using namespace XSeries_QTMP::BIG::QTMP; 
		reg.setRegisterBus(_myBus.getBigBus());
		stat = reg.read(QTMU_BDCTRL);
	}
	else if (getInstrInfo().getId().partNum().find("1045") != std::string::npos)
		stat = 0;
	{
		Core::HWContext::ResourcePusher push(hwc, Core::ResourceManager::Reference().getNullResource(),
											 (stat & 0x200)); // Use nullResource if Rider is not present.
		doHwProbe(_tmuA, hwc);
	}
	{
		Core::HWContext::ResourcePusher push(hwc, Core::ResourceManager::Reference().getNullResource(),
											 (stat & 0x400)); // Use nullResource if Rider is not present.
		doHwProbe(_tmuB, hwc);
	}

	Cosmos::BitMask xMsk; // The QTMP is on the XSeries register bus.
	for (int idx(MAX_RESOURCES_PER_BOARD_QTMP), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		xMsk += jdx;
	_myBus.initBus(xMsk);
	registerRsrcList(xMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void QTMPBaseInstrument::createSpecialGroups()
{
    Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	Cosmos::BitMask tMsk, tmuAMsk, tmuBMsk;

	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_QTMP; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();

		const char* suff[] = { "_A", "_B", "_TRIG"};
		int chanId = (idx / 3);
		int suffId = (idx % 3);

		std::string chnName = "Slot";
		chnName += boost::lexical_cast<std::string>(getSlotId());
        chnName += ".TMU_";
        chnName += boost::lexical_cast<std::string>(chanId +1);
        chnName += suff[suffId];
        rMgr.createResourceGroup(chnName, tMsk); // First name is the User AdapterBoard channel ID.

		// Build up the TMUA/B masks.
		if (chanId < 2) tmuAMsk += tMsk.first();
		else            tmuBMsk += tMsk.first();
	}

	tMsk = 0;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_QTMP; ++idx)
		tMsk += idx + getBaseRsrc();
	Xseries::XSResourceHelper::growResourceGroup(getSlotId(), UTL_XS_CHDESIG_TMU, tMsk);

	if (_tmuA.doesExist()) _tmuA.setRsrcList(tmuAMsk);
	if (_tmuB.doesExist()) _tmuB.setRsrcList(tmuBMsk);
}

void QTMPBaseInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}
