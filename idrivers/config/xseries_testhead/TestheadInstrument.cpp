/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "TestheadInstrument.h" // 1st include to assure can compile standalone.
#include "testerbus/manager/InstrumentTable.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"

#include <boost/lexical_cast.hpp>

using namespace LTXC;
using namespace LTXC::Xseries;

namespace {

	InstrumentFactory<   CX_TESTHEADInstrument     > LTXC_CX_TESTHEADInstrumentFac    ("LTXC_CX_BACKPLANE"    );
	InstrumentFactory<   DX_TESTHEADInstrument     > LTXC_DX_TESTHEADInstrumentFac    ("LTXC_DX_BACKPLANE"    );
	InstrumentFactory<   RX_TESTHEADInstrument     > LTXC_RX_TESTHEADInstrumentFac    ("LTXC_RX_BACKPLANE"    );
	InstrumentFactory<   EX_TESTHEADInstrument     > LTXC_EX_TESTHEADInstrumentFac    ("LTXC_EX_BACKPLANE"    );
	InstrumentFactory<   EX_TESTHEAD_FX1Instrument > LTXC_EX_TESTHEAD_FX1InstrumentFac("LTXC_EX_BACKPLANE_FX1");
	InstrumentFactory<   MX_TESTHEADInstrument     > LTXC_MX_TESTHEADInstrumentFac    ("LTXC_MX_BACKPLANE"    );
	InstrumentFactory<MX20C_TESTHEADInstrument     > LTXC_MX20C_TESTHEADInstrumentFac ("LTXC_MX20C_BACKPLANE" );
	InstrumentFactory< POKY_TESTHEADInstrument     > LTXC_POKY_TESTHEADInstrumentFac  ("LTXC_POKY_BACKPLANE"  );
	InstrumentFactory<   LX_TESTHEADInstrument     > LTXC_LX_TESTHEADInstrumentFac    ("LTXC_LX_BACKPLANE"    );

}

//----------------------------------------------------------
// Constructor/Destructor
TestheadInstrument::TestheadInstrument(
	const Core::InstrumentId &id, Core::RegisterBus &bigBus,
    Core::RegisterBus*
)
	: Instrument(id)
	, _myBus(_instrInfo, bigBus, 0)
	, _board(_instrInfo, bigBus)
	, _systemTypeName(XseriesIdTranslator::systemTypeName(id, /* _cageCount*/ 1))
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
}

TestheadInstrument::~TestheadInstrument()
{
}

const std::string &TestheadInstrument::getInstallDir() const
{
	return LTXC_EX_TESTHEADInstrumentFac.findInstallDir();
}


//----------------------------------------------------------
// Constructor/Destructor

CX_TESTHEADInstrument::CX_TESTHEADInstrument(
	const Core::InstrumentId &id, Core::RegisterBus &bigBus,
    Core::RegisterBus *hugeBus
)
	: TestheadInstrument(id, bigBus, hugeBus)
{
}

CX_TESTHEADInstrument::~CX_TESTHEADInstrument()
{
}

const std::string &CX_TESTHEADInstrument::getFactoryName() const
{
	return LTXC_CX_TESTHEADInstrumentFac.name();
}

//----------------------------------------------------------

DX_TESTHEADInstrument::DX_TESTHEADInstrument(
	const Core::InstrumentId &id, Core::RegisterBus &bigBus,
    Core::RegisterBus *hugeBus
)
	: TestheadInstrument(id, bigBus, hugeBus)
{
}

DX_TESTHEADInstrument::~DX_TESTHEADInstrument()
{
}

const std::string &DX_TESTHEADInstrument::getFactoryName() const
{
	return LTXC_DX_TESTHEADInstrumentFac.name();
}

//----------------------------------------------------------

RX_TESTHEADInstrument::RX_TESTHEADInstrument(
	const Core::InstrumentId &id, Core::RegisterBus &bigBus,
    Core::RegisterBus *hugeBus
)
	: TestheadInstrument(id, bigBus, hugeBus)
{
}

RX_TESTHEADInstrument::~RX_TESTHEADInstrument()
{
}

const std::string &RX_TESTHEADInstrument::getFactoryName() const
{
	return LTXC_RX_TESTHEADInstrumentFac.name();
}

//----------------------------------------------------------

EX_TESTHEADInstrument::EX_TESTHEADInstrument(
	const Core::InstrumentId &id, Core::RegisterBus &bigBus,
    Core::RegisterBus *hugeBus
)
	: TestheadInstrument(id, bigBus, hugeBus)
{
}

EX_TESTHEADInstrument::~EX_TESTHEADInstrument()
{
}

const std::string &EX_TESTHEADInstrument::getFactoryName() const
{
	return LTXC_EX_TESTHEADInstrumentFac.name();
}

//----------------------------------------------------------

EX_TESTHEAD_FX1Instrument::EX_TESTHEAD_FX1Instrument(
	const Core::InstrumentId &id, Core::RegisterBus &bigBus,
    Core::RegisterBus *hugeBus
)
	: TestheadInstrument(id, bigBus, hugeBus)
{
}

EX_TESTHEAD_FX1Instrument::~EX_TESTHEAD_FX1Instrument()
{
}

const std::string &EX_TESTHEAD_FX1Instrument::getFactoryName() const
{
	return LTXC_EX_TESTHEAD_FX1InstrumentFac.name();
}

//----------------------------------------------------------

MX_TESTHEADInstrument::MX_TESTHEADInstrument(
	const Core::InstrumentId &id, Core::RegisterBus &bigBus,
    Core::RegisterBus *hugeBus
)
	: TestheadInstrument(id, bigBus, hugeBus)
{
}

MX_TESTHEADInstrument::~MX_TESTHEADInstrument()
{
}

const std::string &MX_TESTHEADInstrument::getFactoryName() const
{
	return LTXC_MX_TESTHEADInstrumentFac.name();
}

//----------------------------------------------------------

MX20C_TESTHEADInstrument::MX20C_TESTHEADInstrument(
	const Core::InstrumentId &id, Core::RegisterBus &bigBus,
    Core::RegisterBus *hugeBus
)
	: TestheadInstrument(id, bigBus, hugeBus)
{
}

MX20C_TESTHEADInstrument::~MX20C_TESTHEADInstrument()
{
}

const std::string &MX20C_TESTHEADInstrument::getFactoryName() const
{
	return LTXC_MX20C_TESTHEADInstrumentFac.name();
}

//----------------------------------------------------------

POKY_TESTHEADInstrument::POKY_TESTHEADInstrument(
	const Core::InstrumentId &id, Core::RegisterBus &bigBus,
    Core::RegisterBus *hugeBus
)
	: TestheadInstrument(id, bigBus, hugeBus)
{
}

POKY_TESTHEADInstrument::~POKY_TESTHEADInstrument()
{
}

const std::string &POKY_TESTHEADInstrument::getFactoryName() const
{
	return LTXC_POKY_TESTHEADInstrumentFac.name();
}

//----------------------------------------------------------

LX_TESTHEADInstrument::LX_TESTHEADInstrument(
	const Core::InstrumentId &id, Core::RegisterBus &bigBus,
    Core::RegisterBus *hugeBus
)
	: TestheadInstrument(id, bigBus, hugeBus)
{
}

LX_TESTHEADInstrument::~LX_TESTHEADInstrument()
{
}

const std::string &LX_TESTHEADInstrument::getFactoryName() const
{
	return LTXC_LX_TESTHEADInstrumentFac.name();
}

//----------------------------------------------------------

int TestheadInstrument::getResourceSpaceSize() const
{
	// The backplane has no resources
	return 0;
}

void TestheadInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool TestheadInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void TestheadInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void TestheadInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void TestheadInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//---------------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void TestheadInstrument::instantiateDrivers()
{
	_board.instantiateDrivers();
}

void TestheadInstrument::identifyUnisonIDrivers()
{
}

//---------------------------------------------------------------------------
void TestheadInstrument::hwProbe(Core::HWContext &hwc)
{
	_state = Instanciated;
}

void TestheadInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}

void TestheadInstrument::instantiateDependencies(Core::InstrumentConfig::ConfigMode mode, Core::InstrumentIDMap const &/*simInstrIDs*/)
{
	// The Xseries LoadBoardHandler singleton is always slot 240.
	int lbrdSlot(240);

	Core::Instrument *lbHandler = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(lbrdSlot);
	if (lbHandler) {
		// Singleton already exists; add this cage's dutBus and i2c buses
		_lbrdHandler = dynamic_cast<Xseries::LoadBoardHandler*>(lbHandler);
		_lbrdHandler->addLbrdIf(_board.getLbrdIf());
	}
	else {
		// Create the loadboard handler singleton with the first (default) cage's HwInterface
		// Up to 3 more HwInterface's can be added. (one per cage)
		_lbrdHandler = new LoadBoardHandler(_board.getLbrdIf());

		std::string indexName("LBRD_ITEM");
		indexName += boost::lexical_cast<std::string>(lbrdSlot);
		_lbrdHandler->registerIndexName(indexName);

		// register the LoadBoardHandler to the the Instrument table.
		Core::TesterBus::InstrumentTable::getInstrumentTable().add(lbrdSlot, _lbrdHandler);
		_board.setLbrdHandler(*_lbrdHandler);
	}

} // end instantiateDependencies()

