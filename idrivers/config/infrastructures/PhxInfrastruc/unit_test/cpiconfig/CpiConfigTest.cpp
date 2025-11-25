#include "cosmlib/unit_test/UnitTest.h"
#include "cap/area/CapArea.h"
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/file/FileUtil.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/silo/Silo.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/time/CpuTickTime.h"

#include "instrument_generic/generic/Instrument.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"

#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
// To be able to print SimRegtable structure.
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"

// Include some CPIN register definitions.
#define INSTALL_REGTABLE 1
#include "registers/CPIN_ONLY.h"

#include <sstream>
#include <fstream>
#include <iomanip>

using namespace LTXC;

extern int access2THCTL(Core::HWContext&);
extern int access3THCTL(Core::HWContext&);
extern int access2SDU(Core::HWContext&);
extern int access3SDU(Core::HWContext&);

//----------------------------------------------------------------------------------
class CpiCfgTest : public Cosmos::UnitTest
{
public:
	CpiCfgTest(int argc, char *argv[]);
	~CpiCfgTest() {};
	void Run();

	void RegTest();

	void checkBusStatus(const std::string&);

private:
	bool processInput(int argc, char *argv[]);
	void printHelp();

	int displayAll;
	bool doCheck;
	bool capServer;
	bool capHelp;
	bool capHelpDeep;
	bool dispRegTable;
	bool dispExtraMode;
	bool dispRawMode;
	bool loadAllPlugins;
};

namespace {
	Cosmos::CpuTickTime::RawTickVal _myStartTag = Cosmos::CpuTickTime::readCpuClockCount();

	//-----------------------------------------------------------------------
	namespace TSTREG {
		const XDB::REG_ADDR_TYPE GLOBAL1 = 0x100;
		const XDB::REG_ADDR_TYPE GLOBAL2 = 0x104;
		const XDB::REG_MASK_TYPE GLOBAL2_VAL3     = 0x5fbac000;
		const XDB::REG_MASK_TYPE GLOBAL2_DATA2_WE = 0x00001000;
		const XDB::REG_MASK_TYPE GLOBAL2_DATA2    = 0x00000ff0;
		const XDB::REG_MASK_TYPE GLOBAL2_STATX    = 0x00000008;
		const XDB::REG_MASK_TYPE GLOBAL2_DATA1_WE = 0x00000004;
		const XDB::REG_MASK_TYPE GLOBAL2_DATA1    = 0x00000003;

		const XDB::REG_ADDR_TYPE R48_B1  = 0x110;
		const XDB::REG_ADDR_TYPE R48_B2  = 0x114;
		const XDB::REG_ADDR_TYPE R48_B4  = 0x118;
		const XDB::REG_MASK_TYPE R48_B4_DATA2_WE  = 0x00004000;
		const XDB::REG_MASK_TYPE R48_B4_DATA2     = 0x00003f00;
		const XDB::REG_MASK_TYPE R48_B4_DATA1_WE  = 0x00000010;
		const XDB::REG_MASK_TYPE R48_B4_DATA1     = 0x0000000f;

		const XDB::REG_ADDR_TYPE R48_B8  = 0x11C;
		const XDB::REG_ADDR_TYPE R48_B16 = 0x120;
		const XDB::REG_ADDR_TYPE R48_B24 = 0x124;

		const XDB::REG_ADDR_TYPE HY_GBL = 0x130;
		const XDB::REG_ADDR_TYPE HY_GBL_P = 0x134;
		const XDB::REG_MASK_TYPE HY_GBL_P_ADR_WE = 0x1000;
		const XDB::REG_MASK_TYPE HY_GBL_P_ADR    = 0x0ff0;

		const XDB::REG_ADDR_TYPE HY_48    = 0x138;
		const XDB::REG_ADDR_TYPE HY_48_P  = 0x13C;
		const XDB::REG_MASK_TYPE HY_48_P_ADR_WE = 0x8000;
		const XDB::REG_MASK_TYPE HY_48_P_ADR    = 0x7fff;

		const XDB::REG_ADDR_TYPE HY_B4    = 0x140;
		const XDB::REG_ADDR_TYPE HY_B4_P  = 0x144;
		const XDB::REG_MASK_TYPE HY_B4_P_ADR = 0x0fffffc;

		const XDB::REG_ADDR_TYPE HY_B8    = 0x148;
		const XDB::REG_ADDR_TYPE HY_BX_P  = 0x14C;
		const XDB::REG_MASK_TYPE HY_BX_P_ADR_WE = 0x00100;
		const XDB::REG_MASK_TYPE HY_BX_P_ADR    = 0x0007f;
	
		XDB::RegisterTable &installRegTable(XDB::RegisterTable &tbl) {
			XDB::RegisterTable &myRegs = tbl.addLevel("TSTREG");
			myRegs.add(new XDB::RegisterInfo("GLOBAL1", GLOBAL1, 0));
			myRegs.add(new XDB::RegisterInfo("GLOBAL2", GLOBAL2, 0, 0x5fbacff3),
					   new XDB::RWBitControl("WE", GLOBAL2_DATA2_WE, GLOBAL2_DATA2,
											 "WE", GLOBAL2_DATA1_WE, GLOBAL2_DATA1, 0));

			myRegs.add(new XDB::RegisterInfo("R48_B1",  R48_B1,  "0-47"));
			myRegs.add(new XDB::RegisterInfo("R48_B2",  R48_B2,  "0,2..47"));
			myRegs.add(new XDB::RegisterInfo("R48_B4",  R48_B4,  "0,4..47", 0x8aff3fef),
					   new XDB::RWBitControl("WE", R48_B4_DATA1_WE, R48_B4_DATA1,
											 "WE", R48_B4_DATA2_WE, R48_B4_DATA2, 0));
			myRegs.add(new XDB::RegisterInfo("R48_B8",  R48_B8,  "0,8..47"));
			myRegs.add(new XDB::RegisterInfo("R48_B16", R48_B16, "0,16..47"));
			myRegs.add(new XDB::RegisterInfo("R48_B24", R48_B24, "0,24..47"));

			// Simple global Hydrant, addr/depth match
			myRegs.add(new XDB::RegisterInfo("HY_GBL", HY_GBL, 0),
					   new XDB::MemHydrant(256,HY_GBL_P,HY_GBL_P_ADR));
			myRegs.add(new XDB::RegisterInfo("HY_GBL_P", HY_GBL_P, 0),
					   new XDB::RWBitControl("WE", HY_GBL_P_ADR_WE, HY_GBL_P_ADR, 0));

			// Per rsrc, Hydrant sim depth set to 1024, reg defines 32k.
			myRegs.add(new XDB::RegisterInfo("HY_48", HY_48, "0-47"),
					   new XDB::MemHydrant(1024,HY_48_P,HY_48_P_ADR));
			myRegs.add(new XDB::RegisterInfo("HY_48_P", HY_48_P, "0-47"),
					   new XDB::RWBitControl("WE", HY_48_P_ADR_WE, HY_48_P_ADR, 0));

			// By4 rsrc, Deep memory Hydrant.
			myRegs.add(new XDB::RegisterInfo("HY_B4", HY_B4, "0,4..47"),
					   new XDB::MemHydrant(0xfffff,HY_B4_P,HY_B4_P_ADR));
			myRegs.add(new XDB::RegisterInfo("HY_B4_P", HY_B4_P, "0,4..47"));

			// By8 rsrc memory, by16 address, small memory Hydrant.
			myRegs.add(new XDB::RegisterInfo("HY_B8", HY_B8, "0,8..47"),
					   new XDB::MemHydrant(64,HY_BX_P,HY_BX_P_ADR));
			myRegs.add(new XDB::RegisterInfo("HY_BX_P", HY_BX_P, "0,16..47"),
					   new XDB::RWBitControl("WE", HY_BX_P_ADR_WE, HY_BX_P_ADR, 0));
			return tbl;
        }
	}
	XDB::RegisterTable &installTestRegTable(XDB::RegisterTable &tbl) {
		CPIN_ONLY::SEG1::CPIN::installRegTable(tbl); // Include standard Page0 registers.
        TSTREG::installRegTable(tbl);
        return tbl;
	}
	const XDB::RegisterTable &tstReg(installTestRegTable(*new XDB::RegisterTable("TestRegs")));

	//-----------------------------------------------------------------------
	Cosmos::Mutex _nullSpiMutex;
	class NullSpi : public Core::SPI_Bus {
	public:
		NullSpi(): SPI_Bus("NullSPI") {}
		~NullSpi() {}
		Cosmos::Mutex &getMutex() { return _nullSpiMutex; }
		void init (Core::HWContext&, int mhzSpeed, SpiMode mode=SPIMode0) {}
		bool hasError(Core::HWContext&, std::string*) { return false; }
		void write(Core::HWContext&, const unsigned char data[], int, bool) {}
		void read (Core::HWContext&,       unsigned char data[], int, bool) {}
	private: // Disallow copies of any kind.
		NullSpi(const NullSpi&);
		NullSpi &operator=(const NullSpi&);
	};
	NullSpi _nullSpi;
	//---------------------------------------------
	class NullLoadPort : public Phoenix::CpiFpga::LoadPort {
	public:
		NullLoadPort() { }
		~NullLoadPort() { }
		Core::SPI_Bus &getSpiBus() { return _nullSpi; }
		void triggerLoad(Core::HWContext&) { }
	private: // Disallow copies of any kind.
		NullLoadPort(const NullLoadPort&);
		NullLoadPort &operator=(const NullLoadPort&);
	};
	NullLoadPort _nullLoadPort;	// Used by the TestInstrument mechanism.
	//-----------------------------------------------------------------------
	// A 96 channel dual segment instrument. (48 rsrcs per each segment).
	class DmyAInstr : public Core::Instrument {
		Phoenix::CPInModule _myBus;
	public:
		DmyAInstr(Core::InstrumentId const &brdId, Phoenix::InstrumentPciFabric &pci):
			Instrument(brdId), _myBus(_instrInfo, pci)
		{
			registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
			_myBus.updateSegRegTbl(1, tstReg);
			_myBus.updateSegRegTbl(2, tstReg);
			// After all completion of all sections/segments finalize the Construction.
			_myBus.finalizeConstruction // Includes definition of the CPIn JTag device.
				(new Core::JTagDevice(_myBus.getJTagPort("JTagA0"), "CPIn", 
									  1, _myBus.getJTagDevControl()));
		}

		const std::string &getFactoryName() const;
		int getResourceSpaceSize() const { return 96; }

		void getThreadableRsrcTable(ThreadableRsrcTable &tTbl) { _myBus.getThreadableRsrcTable (tTbl); }
		bool checkAndClearStatus(Core::TesterBus::ErrorStatus&) { return false; }

		void initialize(Core::HWContext&) {}
		void fullReset (Core::HWContext&) {}
		void fastReset (Core::HWContext&) {}

	private:
		~DmyAInstr() {}

		void instantiateDrivers() {};

		void hwProbe (Core::HWContext &hwc) {
			_myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.
			registerUniqueId(_myBus.getUid(hwc)); // Register our Uid if we have one.
			Cosmos::BitMask seg1Msk;
			Cosmos::BitMask seg2Msk;
			for(int i( 0); i < 48; ++i) seg1Msk += getBaseRsrc()+i;
			for(int i(48); i < 96; ++i) seg2Msk += getBaseRsrc()+i;
			_myBus.initBus(0, Cosmos::BitMask::emptyMask()); // Update seg0 rsrc masks.
			_myBus.initBus(1, seg1Msk); // Update seg1 rsrc masks.
			_myBus.initBus(2, seg2Msk); // Update seg2 rsrc masks.

			registerRsrcList(seg1Msk + seg2Msk); // Report total to our parent.
			_state = Instanciated;
		}

		// Disallow copies of any kind.
		DmyAInstr(const DmyAInstr&);
		DmyAInstr &operator=(const DmyAInstr&);
	};

	//-----------------------------------------------------------------------
	//-----------------------------------------------------------------------
	// A 12 channel single segment instrument. (12 rsrcs on Seg2, Seg1 is global)
	class DmyBInstr : public Core::Instrument {
		Phoenix::CPInModule _myBus;
	public:
		DmyBInstr(Core::InstrumentId const &brdId, Phoenix::InstrumentPciFabric &pci):
			Instrument(brdId), _myBus(_instrInfo, pci)
		{
			registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
			_myBus.updateSegRegTbl(1, tstReg);
			_myBus.updateSegRegTbl(2, tstReg);
			// After all completion of all sections/segments finalize the Construction.
			_myBus.finalizeConstruction // Includes definition of the CPIn JTag device.
				(new Core::JTagDevice(_myBus.getJTagPort("JTagA0"), "CPIn", 
									  1, _myBus.getJTagDevControl()));
		}
	private:
		~DmyBInstr() {}
		const std::string &getFactoryName() const;
		int getResourceSpaceSize() const { return 16; }

		void getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs) {}
		bool checkAndClearStatus(Core::TesterBus::ErrorStatus&) { return false; }
		void initialize(Core::HWContext&) {}
		void fullReset (Core::HWContext&) {};
		void fastReset (Core::HWContext&) {};
		void instantiateDrivers() {};

		void hwProbe (Core::HWContext &hwc) {
			_myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.
			registerUniqueId(_myBus.getUid(hwc)); // Register our Uid if we have one.
			Cosmos::BitMask seg1Msk;
			Cosmos::BitMask seg2Msk;
			for(int i(0); i < 12; ++i) seg2Msk += getBaseRsrc()+i;
			seg1Msk += getBaseRsrc()+15; // Assure Seg2 has a Rsrc for testing purposes.
			_myBus.initBus(0, Cosmos::BitMask::emptyMask()); // Update segBus0.
			_myBus.initBus(1, seg1Msk); // Update segBus1.
			_myBus.initBus(2, seg2Msk); // Update segBus2.
			registerRsrcList(seg1Msk + seg2Msk); // Report total to our parent.
			_state = Instanciated;
		}

		// Disallow copies of any kind.
		DmyBInstr(const DmyBInstr&);
		DmyBInstr &operator=(const DmyBInstr&);
	};

	//-----------------------------------------------------------------------
	//-----------------------------------------------------------------------
	// A 32 channel dual segment instrument. (16 rsrcs per each segment).
	class DmyCInstr : public Core::Instrument {
		Phoenix::CPInModule _myBus;
	public:
		DmyCInstr(Core::InstrumentId const &brdId, Phoenix::InstrumentPciFabric &pci):
			Instrument(brdId), _myBus(_instrInfo, pci)
		{
			registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
			_myBus.updateSegRegTbl(1, tstReg);
			_myBus.updateSegRegTbl(2, tstReg);
			// After all completion of all sections/segments finalize the Construction.
			_myBus.finalizeConstruction // Includes definition of the CPIn JTag device.
				(new Core::JTagDevice(_myBus.getJTagPort("JTagA0"), "CPIn", 
									  1, _myBus.getJTagDevControl()));
		}
	private:
		~DmyCInstr() {}
		const std::string &getFactoryName() const;
		int getResourceSpaceSize() const { return 32; }

		void getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs) {}
		bool checkAndClearStatus(Core::TesterBus::ErrorStatus&) { return false; }

		void initialize(Core::HWContext&) {}
		void fullReset (Core::HWContext&) {};
		void fastReset (Core::HWContext&) {};

		void instantiateDrivers() {};

		void hwProbe (Core::HWContext &hwc) {
			_myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.
			registerUniqueId(_myBus.getUid(hwc)); // Register our Uid if we have one.
			Cosmos::BitMask seg1Msk;
			Cosmos::BitMask seg2Msk;
			for(int i( 0); i < 16; ++i) seg1Msk += getBaseRsrc()+i;
			for(int i(16); i < 32; ++i) seg2Msk += getBaseRsrc()+i;
			_myBus.initBus(0, Cosmos::BitMask::emptyMask()); // Update segBus0.
			_myBus.initBus(1, seg1Msk); // Update segBus1.
			_myBus.initBus(2, seg2Msk); // Update segBus2.
			registerRsrcList(seg1Msk + seg2Msk); // Report total to our parent.
			_state = Instanciated;
		}

		// Disallow copies of any kind.
		DmyCInstr(const DmyCInstr&);
		DmyCInstr &operator=(const DmyCInstr&);
	};
	//-----------------------------------------------------------------------
	//-----------------------------------------------------------------------
	// The Dummy Instrument factories.
	Phoenix::InstrumentFactory<DmyAInstr> dmyAFac("LTXC_DmyA");
	Phoenix::InstrumentFactory<DmyBInstr> dmyBFac("LTXC_DmyB");
	Phoenix::InstrumentFactory<DmyCInstr> dmyCFac("LTXC_DmyC");

	const std::string &DmyAInstr::getFactoryName() const { return dmyAFac.name(); }
	const std::string &DmyBInstr::getFactoryName() const { return dmyBFac.name(); }
	const std::string &DmyCInstr::getFactoryName() const { return dmyCFac.name(); }

	typedef struct instrTypes {
		int slot;
		std::string parent;
		std::string name;
	} DmyInstrType;

	Core::InstrumentId thcId("LTXC","PHX_THCTL","A.1");
	Core::InstrumentId sduId("LTXC","PHX_SDU","A.1");
	// The following 2 lines test the PHXIdTranslator,
	// which converts "THCTL" to "PHX_THCTL" and "SDU" to "PHX_SDU"
	Core::InstrumentId lthId("LTXC","THCTL","A.1");
	Core::InstrumentId lsdId("LTXC","SDU","A.1");
	Core::InstrumentId xadId("LTXC","PHX_XAdapter","A.1");
	Core::InstrumentId dadId("LTXC","PHX_DAdapter","A.1");
	// Diamond boards.
	Core::InstrumentId dpsId("LTXC","PHX_DPS16","A.1","745-1939-34"); // test that PN is transfered to adapted board.
	Core::InstrumentId dpinId("LTXC","PHX_DD1096","A.1","745-7119-21");
	Core::InstrumentId hdviId("LTXC","PHX_HDVI","A.1");
	Core::InstrumentId mwavId("LTXC","PHX_MULTIWAVE","A.1");
	Core::InstrumentId visId("LTXC","PHX_VIS16","A.1");
	// XSeries boards.
	Core::InstrumentId awgrId("LTXC","PHX_AWGHR","A.1");
	Core::InstrumentId awgId("LTXC","PHX_AWGHSB","A.1");
	Core::InstrumentId swgId("LTXC","PHX_SWGHSB","A.1");
	Core::InstrumentId digId("LTXC","PHX_DIGHSB","A.1");
	Core::InstrumentId rf32Id("LTXC","PHX_RF32_ADAPTER","A.1");
	Core::InstrumentId hsioId("LTXC","PHX_HSIO","A.1");
	// Dummy board types.
	Core::InstrumentId dmyaId("LTXC","DmyA","A.1");
	Core::InstrumentId dmybId("LTXC","DmyB","A.1");
	Core::InstrumentId dmycId("LTXC","DmyC","A.1");
	Core::InstrumentId plxId("PLX8648","Eval","A.0");
}

//----------------------------------------------------------------------------------
CpiCfgTest::CpiCfgTest(int argc, char *argv[]):
	displayAll(0), doCheck(true), capServer(false), capHelp(false), capHelpDeep(false), 
	dispRegTable(false), dispExtraMode(false), dispRawMode(false),
	loadAllPlugins(true)
{
	bool error = false;
	try {
		error = processInput(argc, argv);
	}
	catch (Cosmos::BaseException &err) {
		std::cout << "Err caught in processing Input args" << std::endl;
		std::cout << err.what() << std::endl;
		error = 1;
	}
	if (error) {
		printHelp();
		UT_FAIL("invalid argument");
	}
}

bool CpiCfgTest::processInput(int argc, char *argv[])
{
	doCheck = true;
	bool error = false;
	for (int i = 1; ((i < argc) && (!error)); i++) {
		char c, *cptr = argv[i];
		if (((c = *cptr++) != '-') && (c != '?')) {
			error = true;
			continue;
		}
		std::string token;
		while (((c = *cptr++) != 0) && (c != '='))
			token += tolower(c);	// Force input tokens to lowercase.

		if (token == "pause") {
			std::cout << "Pausing, waiting for return::";
			std::string tmpIn;
			std::cin >> tmpIn;
			std::cout << std::endl;
		}
		else if (token == "displayall") 
			displayAll = capHelpDeep = dispRegTable = dispExtraMode = true;
		else if (token == "nocheck")    doCheck     = false;
		else if (token == "capserver")  capServer   = true;
		else if (token == "caphelpnone") capHelpDeep = capHelp = false;
		else if (token == "caphelptop")  capHelp = true;
		else if (token == "caphelpdeep") capHelpDeep = true;
		else if (token == "displayregtable") dispRegTable = true;
		else if (token == "extra") dispExtraMode = true;
		else if (token == "noextra") dispExtraMode = dispRawMode = false;
		else if (token == "raw") dispRawMode = true;
		else if (token == "loadall") loadAllPlugins = true;
		else if (token == "loaddemand") loadAllPlugins = false;
		else error = 1;
	}
	return (error);
}

void CpiCfgTest::printHelp() {
	std::cout << std::endl
			  << " instrGenericTest [options]: "           << std::endl
			  << "  -pause       :: Pause with CIN for attaching debugger." << std::endl
			  << "  -capserver   :: Run test and then pause in a CapServer mode." << std::endl
			  << "  -capHelpTop  :: Display Top-level CapAreas." << std::endl
			  << "  -capHelpDeep :: Display ALL Cap tokens." << std::endl
			  << "  -noCheck     :: Do not run data access tests."          << std::endl
			  << "  -displayall  :: Display all test info."                 << std::endl
			  << "  -displayRegTable :: Display sim RegTable info."         << std::endl
			  << "  -extra       :: Display instrument Extra info."         << std::endl
			  << "  -noextra     :: Disable instrument display Extra."      << std::endl
			  << "  -raw         :: Display instrument Raw mode."           << std::endl
			  << "  -loadDemand  :: Load plugins on demand (as needed one-by-one)." << std::endl
			  << "  -loadAll     :: Load all plugins (to see everything possible)." << std::endl
			  << std::endl;
}

void CpiCfgTest::Run()
{
	if (doCheck) {
		if (loadAllPlugins) // Load all PHX plugins to validate loadability.
			Cosmos::Silo::Manager::loadAllPlugins("config/optional/PHX", false, true);

		std::cout<<"Step1: BusDetect"<<std::endl;
		Core::TesterBusIf().busDetect(); // This will load the configurators.

		Cosmos::Silo::Manager::display(std::cout); // Show all know plugins at the point (config + instr).
		
		// If restarting clear out prior info.
		Core::ResourceManager::Reference().clear();
		Core::TesterBus::InstrumentTable::getInstrumentTable().clear();

		Core::InstrumentConfig::ConfigMode cfgMode = 
			Core::InstrumentConfig::Update; // Full mode will do bootstrap / fpga loading
		//Core::InstrumentConfig::Full; // Full mode will do bootstrap / fpga loading

		typedef Core::TesterBusIf::InstrumentIDMap::value_type SimId;
		typedef Core::TesterBusIf::InstrumentIDMap SimTbl;
		SimTbl simTbl;
		simTbl.insert(SimId( 1, sduId)); // Bucket0: SDU always in slot0 of IMA module.
		simTbl.insert(SimId( 2, rf32Id));
		simTbl.insert(SimId( 3, mwavId));
		simTbl.insert(SimId( 4, dpinId));
		simTbl.insert(SimId( 5, visId));
		simTbl.insert(SimId( 6, hdviId));
		simTbl.insert(SimId( 7, dpsId));
		simTbl.insert(SimId( 8, xadId));
		simTbl.insert(SimId( 9, dadId));
		simTbl.insert(SimId(10, dmyaId));
		simTbl.insert(SimId(11, hsioId));
		simTbl.insert(SimId(12, dpinId));
		simTbl.insert(SimId(13, plxId));
		simTbl.insert(SimId(15, visId));
		simTbl.insert(SimId(16, awgId));
		simTbl.insert(SimId(17, awgrId));
		simTbl.insert(SimId(18, swgId));
		simTbl.insert(SimId(19, digId));
		simTbl.insert(SimId(31, thcId));
		simTbl.insert(SimId(33, lsdId)); // Bucket1: SDU always in slot1 of IMA module.
		simTbl.insert(SimId(34, rf32Id));
		simTbl.insert(SimId(35, awgId));
		simTbl.insert(SimId(36, swgId));
		simTbl.insert(SimId(37, mwavId));
		simTbl.insert(SimId(38, dmybId));
		simTbl.insert(SimId(39, dmycId));
		simTbl.insert(SimId(40, swgId));
		simTbl.insert(SimId(41, digId));
		simTbl.insert(SimId(42, awgrId));
		simTbl.insert(SimId(43, hdviId));
		simTbl.insert(SimId(44, dmybId));
		simTbl.insert(SimId(45, hsioId));
		simTbl.insert(SimId(46, sduId)); // SDU can be in other slots also for more cbits.
		simTbl.insert(SimId(49, dmyaId));
		simTbl.insert(SimId(63, lthId));

		std::cout<<" Step2: Instantiate instruments: simTbl["<<simTbl.size()<<"]"<<std::endl;
		Core::TesterBusIf().probeBus(simTbl);
		Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());

		std::cout<<" Step3: InstrumentTable config SystemType("<<Core::TesterBusIf().getSystemTypeName()<<")"<<std::endl;
		Core::TesterBusIf().configBus(cfgMode, simTbl);
		Core::TesterBusIf().initBus();

		std::cout<<" Step4: Probe instruments"<<std::endl;
		Core::HWContext context;
		Cosmos::BitMask allSlots(iTbl.getAllSlots());
		for(Cosmos::BitMask::iterator slot(allSlots.begin()); !slot.atEnd(); ++slot) {
			Core::Instrument *instr(iTbl.getInstrument(*slot));
			std::cout<<"   Probing: "<<*instr<<std::endl;
			instr->probeConfig(context);
		}
		std::cout<<" Step5: Configure ResourceManager"<<std::endl;
		Core::ResourceManager::Reference().initialize();

		std::cout<<" Step6: Configure instruments"<<std::endl;
		Core::Resource allRsrcs("AllSystemResources");
		for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
			Core::HWContext::ResourcePusher push(context, *rItr);
			Core::Instrument &instr(rItr.getInstrument());
			std::cout<<"   Config:  "<<instr<<std::endl;
			instr.hwConfig(context, cfgMode);
		}

		std::cout<<" Step7: Register drivers"<<std::endl;
		setenv("DMD",".",0); // Assure DMD env is set for DMD startup (otherwise segV's).
		iTbl.registerDrivers();  

		std::cout<<" Step8: Initialize the system"<<std::endl;
		Cosmos::CapArea::rootArea("")->setS("Config.Reset", "SystemInitialize");

		bool stat = 1;
		UT_CONFIRM(stat);
		std::cout<< std::endl
				 <<"Display======================================================"<<std::endl;

		Core::ResourceManager::Reference().displayConfig(std::cout, Core::ConfigDisplay::Extra);
		Core::TesterBusIf().displayConfig(std::cout, Core::ConfigDisplay::Extra);
		Core::TesterBus::InstrumentTable::getInstrumentTable().displayConfig(std::cout, Core::ConfigDisplay::Extra);
		std::cout<<" SlotMask="<<Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots()<<std::endl;

		std::cout<<std::endl<<std::endl
				 <<"Iters======================================================"<<std::endl;
		std::cout<<" Iter by Type:"<<std::endl;
		for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
			const Core::InstrumentTypeInfo &tInfo(rItr.getInstrTypeInfo());
			std::cout<<"  IType:  "<<tInfo.getTypeName()<<std::endl;
			std::cout<<"   Rsrc="<<tInfo.getInstrRsrcId()<<std::endl;
		}

		std::cout<<std::endl<<" Iter by Item:"<<std::endl;
		for(Core::InstrItemRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
			const Core::InstrumentInfo &iInfo(rItr.getInstrInfo());
			std::cout<<"  Item:  "<<iInfo<<std::endl;
			std::cout<<"   Rsrc="<<iInfo.getRsrcId()<<std::endl;
		}

		std::cout<<std::endl<<" Iter by Slot:"<<std::endl;
		for(Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
			const Core::InstrumentInfo &iInfo(rItr.getInstrInfo());
			std::cout<<"  Slot: "<<rItr.getSlotId()<<" "<<iInfo<<std::endl;
		}

		std::cout<<std::endl<<" Iter by SegBus:"<<std::endl;
		for(Core::SegmentRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
			std::cout<<"  SegBus: "<<rItr.getRegisterBus().getName()<<" "<<*rItr<<std::endl;
		}
			
		std::cout<<std::endl<<"******* Instrument displayConfig:"<<std::endl;
		Core::ConfigDisplay::Flags dispFlags = Core::ConfigDisplay::Normal;
		if (dispExtraMode) dispFlags = Core::ConfigDisplay::AllInfo;
		if (dispRawMode) dispFlags = (Core::ConfigDisplay::Flags)0xffff;
		for(Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
			Core::HWContext::ResourcePusher push(context, *rItr);
			const Core::Instrument &inst(rItr.getInstrument());
			std::cout<<std::endl<<"  Slot:"<<rItr.getSlotId()<<" ";
			inst.displayConfig(context, std::cout, dispFlags, "  ");
		}

		std::cout<<std::endl<<"******* RegBus by type display:"<<std::endl;
		for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
			const Core::InstrumentTypeInfo &tInfo(rItr.getInstrTypeInfo());
			const Core::Instrument &inst(Core::SlotRsrcIter(*rItr).getInstrument());
			const Core::InstrumentBusSM::RegBusTable &rbTbl(inst.getBus().getRegBuses());
			std::cout<<std::endl
					 <<"  IType:  "<<tInfo.getFactoryName()
					 <<", num RegBus's= "<<rbTbl.size()
					 <<std::endl;
			for(unsigned int i(0); i<rbTbl.size(); ++i) {
				if (dispRegTable) {
					std::cout<<std::endl<<"   RegBus["<<i<<"]:"<<rbTbl[i]->getName()<<std::endl;
					Phoenix::CpiRegMirror *simBus(dynamic_cast<Phoenix::CpiRegMirror*>(rbTbl[i]));
					if (simBus) simBus->displaySimTable(std::cout);
					else rbTbl[i]->getRegisterTable().displayTable(std::cout, true, "    ");
				}
				else std::cout<<"   RegBus["<<i<<"]:"<<rbTbl[i]->getName()<<std::endl;
			}
		}
		std::cout<<std::endl<<std::endl;
		RegTest();
	}
	Cosmos::CapArea::Pointer capMain(Cosmos::CapArea::rootArea(""));
	capMain->setS("TesterBus.ContextName","CpiConfigTest");
	capMain->setS("TesterBus.ErrorStatus",""); // Trigger log to stdout.

	if (capHelp || capHelpDeep) {
		std::cout<<std::endl;
		std::cout<<" Cap      created: area = "<<capMain->getAreaName().c_str()<<std::endl;
		if (capHelpDeep)
			std::cout<<" Help out:"<<capMain->help("*")<<std::endl;
		else
			std::cout<<" CapTop level:"<<capMain->help("")<<std::endl;
	}

	if (capServer) {
		std::cout<<"** Pausing CapService Mode: hit return to exit"<<std::endl;
		std::string tmpIn;
		std::cin>>tmpIn;
		std::cout<<"** Exiting CapService Mode."<<std::endl;
	}
}

namespace {
	void dumpRegs(Core::HWContext &hwc, const std::string &printMsg, 
				  const std::string &secName, const XDB::RegisterTable::FuncSet &dumpset, 
				  std::ostream &ostr, const std::string &offs) {
		const Core::Resource &rsrc(hwc.getResource());
		Core::RegisterBus *bus(rsrc.currRegisterBus());
		if (!bus) return;
		const XDB::RegisterTable *regTbl(bus->getRegisterTable().findLevel(secName.c_str()));
		if (!regTbl) return;

		Core::Register &reg(hwc.getRegister());
		XDB::RegisterTable::FuncSet rdset;
		if (dumpset.empty()) regTbl->listRegFuncs(rdset, true);
		const XDB::RegisterTable::FuncSet &funcs(dumpset.empty()?rdset:dumpset);

		ostr<<offs<<printMsg<<" register dump for "<<bus->getName();
		if (!secName.empty()) ostr<<" Section:"<<secName;
		ostr<<std::endl;
		for(XDB::RegisterTable::FuncSet::const_iterator itr(funcs.begin()); itr != funcs.end(); ++itr) {
			const XDB::RegisterInfo &rInfo(regTbl->getReg(*itr));
			ostr<<offs<<"  Reg "<<std::left<<std::setw(10)<<rInfo.getName()<<std::right<<" ["
				<<std::hex<<std::setfill('0')<<std::setw(3)<<rInfo.getFunc()
				<<std::dec<<std::setfill(' ')<<"]";
			if (rInfo.getRsrcs().empty()) {
				reg.setResource(rsrc);
				ostr<<"="<<std::hex<<std::setfill('0')
					<<std::setw(8)<<reg.read(rInfo.getFunc())
					<<std::dec<<std::setfill(' ')<<std::endl;
			}
			else {
				ostr<<" Item";
				int icount((rInfo.getRsrcs().numBits() > 5) ? 8 : 0);
				for(Cosmos::BitMask::iterator bItr(rInfo.getRsrcs().begin()); 
					!bItr.atEnd(); ++bItr, ++icount) {
					if (icount >= 8) {
						ostr<<std::endl<<offs<<"  ";
						icount = 0;
					}
					reg.setResource(Core::ResourceManager::Reference().getResourceItem
										 (bus->getBaseRsrc()+*bItr));
					ostr<<" ("<<*bItr<<")="<<std::hex<<std::setfill('0')
						<<std::setw(8)<<reg.read(rInfo.getFunc())
						<<std::dec<<std::setfill(' ');
				}
				ostr<<std::endl;
			}
		}
	}
}

void CpiCfgTest::RegTest()
{
	bool valid;
	Core::Resource rsrcS39("Slot39", &valid);
	if (!valid) {
		std::cout<<"Resource: Slot39 not available, skipping test."<<std::endl;
		return;
	}
	Core::SegmentRsrcIter b7Itr(rsrcS39);
	Core::Resource s39seg1=*b7Itr;  ++b7Itr;
	Core::Resource s39seg2=*b7Itr;

	Core::Resource rsrcS10("Slot10", &valid);
	if (!valid) {
		std::cout<<"Resource: Slot10 not available, skipping test."<<std::endl;
		return;
	}
	Core::SegmentRsrcIter b1Itr(rsrcS10);
	Core::Resource s10seg1=*b1Itr;  ++b1Itr;
	Core::Resource s10seg2=*b1Itr;

	std::cout <<std::endl;
	std::cout << "RegTest"<<std::endl;
	std::cout << "  "<<rsrcS39<<std::endl;
	std::cout << "  "<<s39seg1<<std::endl;
	std::cout << "  "<<s39seg2<<std::endl;
	std::cout << "  "<<rsrcS10<<std::endl;
	std::cout << "  "<<s10seg1<<std::endl;
	std::cout << "  "<<s10seg2<<std::endl;
	std::cout <<std::endl;

	Core::HWContext hwc;
	{
		Core::Register &reg(hwc.getRegister());
		Core::HWContext::ResourcePusher pusher(hwc, s10seg2);
		Core::RsrcItemIter rIItr(s10seg2);

		Core::Resource s10seg2_r0 =*rIItr;  ++rIItr;
		Core::Resource s10seg2_r1 =*rIItr;  ++rIItr;
		Core::Resource s10seg2_r2 =*rIItr;  ++rIItr;
		Core::Resource s10seg2_r3 =*rIItr;  ++rIItr;
		Core::Resource s10seg2_r4 =*rIItr;  ++rIItr;
		Core::Resource s10seg2_r5 =*rIItr;  ++rIItr;
		Core::Resource s10seg2_r6 =*rIItr;  ++rIItr;
		Core::Resource s10seg2_r7 =*rIItr;  ++rIItr;
		Core::Resource s10seg2_r8 =*rIItr;  rIItr+=7;
		Core::Resource s10seg2_r15=*rIItr;  rIItr+=8;
		Core::Resource s10seg2_r23=*rIItr;  ++rIItr;
		Core::Resource s10seg2_r24=*rIItr;  ++rIItr;
		Core::Resource s10seg2_r25=*rIItr;  ++rIItr;
		Core::Resource s10seg2_r26=*rIItr;  ++rIItr;
		Core::Resource s10seg2_r27=*rIItr;  ++rIItr;
		Core::Resource s10seg2_r28=*rIItr;  ++rIItr;
		Core::Resource s10seg2_r29=*rIItr;  ++rIItr;
		Core::Resource s10seg2_r30=*rIItr;  ++rIItr;
		Core::Resource s10seg2_r31=*rIItr;  rIItr+=4;
		Core::Resource s10seg2_r35=*rIItr;  ++rIItr;
		Core::Resource s10seg2_r36=*rIItr;  rIItr+=8;
		Core::Resource s10seg2_r44=*rIItr;  rIItr+=3;
		Core::Resource s10seg2_r47=*rIItr;
		if (rIItr.atEnd()) std::cout<<"Sequence Error1"<<std::endl;
		++rIItr;
		if (!rIItr.atEnd()) std::cout<<"Sequence Error2"<<std::endl;
		
		XDB::RegisterTable::FuncSet rdset, eset;
		rdset.insert(TSTREG::GLOBAL1);
		rdset.insert(TSTREG::R48_B1);
		rdset.insert(TSTREG::R48_B2);
		rdset.insert(TSTREG::R48_B8);
		rdset.insert(TSTREG::R48_B16);
		rdset.insert(TSTREG::R48_B24);

		std::cout<<"----------------------------------------------"<<std::endl;
		dumpRegs(hwc, "Initial condition", "TSTREG", eset, std::cout, "");

		reg.setResource(s10seg2_r0);
		reg.write(TSTREG::GLOBAL1, 0xabcd);
		reg.write(TSTREG::R48_B1, 0x48b10000);
		reg.write(TSTREG::R48_B2, 0x48b20000);
		reg.write(TSTREG::R48_B8, 0x48b80000);
		reg.write(TSTREG::R48_B16,0x48b16000);
		reg.write(TSTREG::R48_B24,0x48b24000);

		reg.setResource(s10seg2_r5);
		reg.write(TSTREG::R48_B1, 0x48b10005);
		reg.write(TSTREG::R48_B2, 0x48b20005);
		reg.write(TSTREG::R48_B8, 0x48b80005);
		reg.write(TSTREG::R48_B16,0x48b16005);
		reg.write(TSTREG::R48_B24,0x48b24005);

		reg.setResource(s10seg2_r15);
		reg.write(TSTREG::R48_B1, 0x48b10015);
		reg.write(TSTREG::R48_B2, 0x48b20015);
		reg.write(TSTREG::R48_B8, 0x48b80015);
		reg.write(TSTREG::R48_B16,0x48b16015);
		reg.write(TSTREG::R48_B24,0x48b24015);
		
		reg.setResource(s10seg2_r23);
		reg.write(TSTREG::R48_B1, 0x48b10023);
		reg.write(TSTREG::R48_B2, 0x48b20023);
		reg.write(TSTREG::R48_B8, 0x48b80023);
		reg.write(TSTREG::R48_B16,0x48b16023);
		reg.write(TSTREG::R48_B24,0x48b24023);
		
		reg.setResource(s10seg2_r36);
		reg.write(TSTREG::R48_B1, 0x48b10036);
		reg.write(TSTREG::R48_B2, 0x48b20036);
		reg.write(TSTREG::R48_B8, 0x48b80036);
		reg.write(TSTREG::R48_B16,0x48b16036);
		reg.write(TSTREG::R48_B24,0x48b24036);
		
		std::cout<<std::endl<<"----------------------------------------------"<<std::endl;
		dumpRegs(hwc, "IndividualRsrc", "TSTREG", rdset, std::cout, "");

		reg.setResource(s10seg2);
		reg.write(TSTREG::R48_B1, 0x48b10aaa);
		reg.write(TSTREG::R48_B2, 0x48b20aaa);
		reg.write(TSTREG::R48_B8, 0x48b80aaa);
		reg.write(TSTREG::R48_B16,0x48b16aaa);
		reg.write(TSTREG::R48_B24,0x48b24aaa);
		
		std::cout<<std::endl<<"----------------------------------------------"<<std::endl;
		dumpRegs(hwc, "AllGroupWrite", "TSTREG", rdset, std::cout, "");

		Core::Resource tmp(s10seg2_r5);
		std::cout<<std::endl<<"   "<<tmp<<" | "<<s10seg2_r8<<std::endl;
		tmp |= s10seg2_r8.getFirstResourceItem();
		tmp |= s10seg2_r25;
		tmp |= s10seg2_r27;
		tmp |= s10seg2_r30;
		tmp |= s10seg2_r47;
		reg.setResource(tmp);
		reg.write(TSTREG::R48_B1, 0xbbb48b01);
		reg.write(TSTREG::R48_B2, 0xccc48b02);
		reg.write(TSTREG::R48_B8, 0xddd48b08);
		reg.write(TSTREG::R48_B16,0xeee48b16);
		reg.write(TSTREG::R48_B24,0x77748b24);
		
		std::cout<<std::endl<<"----------------------------------------------"<<std::endl;
		dumpRegs(hwc, "TmpGroupWrite", "TSTREG", eset, std::cout, "");
	}

	
	Core::Resource thcRsrc("PHX_THCTL");
	Core::Resource sduRsrc("PHX_SDU");
	{
		Core::HWContext::ResourcePusher pusher(hwc, thcRsrc);
		std::cout<<" THCTL access check: "<<access2THCTL(hwc)<<std::endl;
	}
	{
		Core::HWContext::ResourcePusher pusher(hwc, sduRsrc);
		std::cout<<" SDU   access check: "<<access2SDU(hwc)<<std::endl;
	}
	{
		Core::HWContext::ResourcePusher pusher(hwc, thcRsrc);
		std::cout<<" THCTL access check: "<<access3THCTL(hwc)<<std::endl;
	}
	{
		Core::HWContext::ResourcePusher pusher(hwc, sduRsrc);
		std::cout<<" SDU   access check: "<<access3SDU(hwc)<<std::endl;
	}
}
namespace {
	Cosmos::CpuTickTime::RawTickVal _myReadyTag = Cosmos::CpuTickTime::readCpuClockCount();
	void printTime(const char *name, const Cosmos::CpuTickTime::RawTickVal val, const Cosmos::CpuTickTime &ref) {
		Cosmos::CpuTickTime time;
		time=val;
		std::cout<<name<<val<<", t="<<Cosmos::SecondsValue(time.time(ref))<<std::endl;
	}
}
namespace LTXC { 
	namespace Cosmos {
		extern Cosmos::CpuTickTime::RawTickVal dllTimeTag_CosmLibStart();
		extern Cosmos::CpuTickTime::RawTickVal dllTimeTag_CosmLibEnd();
		extern Cosmos::CpuTickTime::RawTickVal dllTimeTag_CapWorkerStart();
		extern Cosmos::CpuTickTime::RawTickVal dllTimeTag_CapWorkerEnd();
	}
	namespace Core {
		extern Cosmos::CpuTickTime::RawTickVal dllTimeTag_CoreLibStart();
		extern Cosmos::CpuTickTime::RawTickVal dllTimeTag_CoreLibEnd();
		extern Cosmos::CpuTickTime::RawTickVal dllTimeTag_TesterBusStart();
		extern Cosmos::CpuTickTime::RawTickVal dllTimeTag_TesterBusEnd();
		extern Cosmos::CpuTickTime::RawTickVal dllTimeTag_InstrGenericStart();
		extern Cosmos::CpuTickTime::RawTickVal dllTimeTag_InstrGenericEnd();
	}
}

int main(int argc, char*argv[])
{
	CpiCfgTest test(argc, argv);
	test.DoRun();

	std::cout<<std::endl;
	Cosmos::CpuTickTime startTime;
	startTime = Cosmos::dllTimeTag_CosmLibStart();
	std::cout<<"InitializationTimes:"<<std::endl;
	printTime("  CosmLibStart:   ",Cosmos::dllTimeTag_CosmLibStart(),startTime);
	printTime("  CosmLibEnd:     ",Cosmos::dllTimeTag_CosmLibEnd(),startTime);
	printTime("  CoreLibStart:   ",Core::dllTimeTag_CoreLibStart(),startTime);
	printTime("  CoreLibEnd:     ",Core::dllTimeTag_CoreLibEnd(),startTime);
	printTime("  CapWorkerStart: ",Cosmos::dllTimeTag_CapWorkerStart(),startTime);
	printTime("  CapWorkerEnd:   ",Cosmos::dllTimeTag_CapWorkerEnd(),startTime);
	printTime("  TesterBusStart: ",Core::dllTimeTag_TesterBusStart(),startTime);
	printTime("  TesterBusEnd:   ",Core::dllTimeTag_TesterBusEnd(),startTime);
	printTime("  InstrGenStart:  ",Core::dllTimeTag_InstrGenericStart(),startTime);
	printTime("  InstrGenEnd:    ",Core::dllTimeTag_InstrGenericEnd(),startTime);
	printTime("  TestCaseBegin:  ",_myStartTag,startTime);
	printTime("  TestCaseReady:  ",_myReadyTag,startTime);
}
