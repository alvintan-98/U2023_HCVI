#include "cosmlib/unit_test/UnitTest.h"
#include "cap/area/CapArea.h"
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/file/FileUtil.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/silo/Silo.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/time/CpuTickTime.h"

#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/hwaccess/RegisterBus.h"       // for Core::RegisterBus
#include "instrument_generic/generic/InstrumentBusSM.h"    // for Core::InstrumentBusSM
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"

#include <sstream>
#include <fstream>
#include <iomanip>

using namespace LTXC;

//----------------------------------------------------------------------------------
class CpiCfgTest : public Cosmos::UnitTest
{
public:
	CpiCfgTest(int argc, char *argv[]);
	~CpiCfgTest() {};
	void Run();

	void RegTest();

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

	//                           vendor    name                    rev.subRev   partNum        serialNum 
	Core::InstrumentId backplane ("LTXC",   "CX_TESTHEAD"         , "00.AA", "956-0164-00", "01010101");
	Core::InstrumentId ssbaId1   ("LTXC",   "STEPBUSII_ADAPT_NEW" , "02.06", "974-0026-02", "12345678");
	Core::InstrumentId oviId2    ("LTXC",   "OCTAL_VI"            , "00.09", "974-0122-00", "00000002");
	Core::InstrumentId qfviId5   ("LTXC",   "QFVI_VI"             , "00.AC", "974-1073-00", "00002222");
	Core::InstrumentId digHsbId7 ("LTXC",   "DIGHSB"              , "00.AA", "974-1004-00", "10001111");
	Core::InstrumentId awgHsbId8 ("LTXC",   "AWGHSB"              , "00.AD", "974-1005-00", "10002222");
	Core::InstrumentId swgHsbId9 ("LTXC",   "SWGHSB"              , "00.BA", "974-1157-00", "10003333");
	Core::InstrumentId swgHsbId10("LTXC",   "AWGHSB"              , "00.BB", "974-1157-00", "10004444");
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
		if (loadAllPlugins) 
			Cosmos::Silo::Manager::loadAllPlugins("config/optional/Xseries", false, true);
		Cosmos::Silo::Manager::display(std::cout);

		std::cout<<" Step1: BusDetect"<<std::endl;
		Core::TesterBusIf().busDetect();
		
		// If restarting clear out prior info.
		Core::ResourceManager::Reference().clear();
		Core::TesterBus::InstrumentTable::getInstrumentTable().clear();

		Core::InstrumentConfig::ConfigMode cfgMode = 
			Core::InstrumentConfig::Update; // Full mode will do bootstrap / fpga loading
		//Core::InstrumentConfig::Full; // Full mode will do bootstrap / fpga loading

		typedef Core::TesterBusIf::InstrumentIDMap SimTbl;
		typedef Core::TesterBusIf::InstrumentIDMap::value_type SimId;
		SimTbl simTbl;
		simTbl.insert(SimId( 1,   ssbaId1 )); // SSBA    in slot 1 of every Xseries cage
		simTbl.insert(SimId( 2,    oviId2 )); // OVI     in slot 2 of every Xseries cage
		simTbl.insert(SimId( 5,   qfviId5 ));
		simTbl.insert(SimId( 7, digHsbId7 ));
		simTbl.insert(SimId( 0, backplane ));
		simTbl.insert(SimId( 8, awgHsbId8 ));
		simTbl.insert(SimId( 9, swgHsbId9 ));
		simTbl.insert(SimId(10, swgHsbId10));

		std::cout<<" Step2: Instantiate instruments: simTbl["<<simTbl.size()<<"]"<<std::endl;
		Core::TesterBusIf().probeBus(simTbl);
		Core::TesterBus::InstrumentTable &instTable(Core::TesterBus::InstrumentTable::getInstrumentTable());

		std::cout<<" Step3: InstrumentTable config SystemType("<<Core::TesterBusIf().getSystemTypeName()<<")"<<std::endl;
		Core::TesterBusIf().configBus(cfgMode);
		Core::TesterBusIf().initBus();

		std::cout<<" Step4: Probe instruments"<<std::endl;
		Core::HWContext context;
		Cosmos::BitMask allSlots(instTable.getAllSlots());
		for(Cosmos::BitMask::iterator slot(allSlots.begin()); !slot.atEnd(); ++slot) {
			Core::Instrument *instr(instTable.getInstrument(*slot));
			std::cout<<"   Probing: "<<*instr<<std::endl;
			instr->probeConfig(context);
		}
		std::cout<<" Step5: Configure ResourceManager"<<std::endl;
		Core::ResourceManager::Reference().initialize();

		// Step6: Configure instruments
		Core::Resource allRsrcs("AllSystemResources");
		for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
			Core::HWContext::ResourcePusher push(context, *rItr);
			Core::Instrument &instr(rItr.getInstrument());
			std::cout << "   Config Type: " << std::setw(20) << instr.getName() << "  " << (*rItr) << std::endl;
			instr.hwConfig(context, Core::InstrumentConfig::Update);
		}

		std::cout<<" Step7: Driver Registration"<<std::endl;
		instTable.registerDrivers();

		// Step8: Reset the system
		std::cout<<"    and Initialize instruments"<<std::endl;
		for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
			Core::HWContext::ResourcePusher push(context, *rItr);
			Core::Instrument &instr(rItr.getInstrument());
			std::cout << "   Init   Type: " << std::setw(20) << instr.getName() << "  " << (*rItr) << std::endl;
			instr.initialize(context);
		}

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

		std::cout<<std::endl<<"******* RegBus by slot:"<<std::endl;
		for(Cosmos::BitMask::iterator slot(allSlots.begin()); !slot.atEnd(); ++slot)
		{
			Core::Instrument *instr(instTable.getInstrument(*slot));
			const Core::InstrumentBusSM::RegBusTable &rbTbl(instr->getBus().getRegBuses());
			for(unsigned int i(0); i<rbTbl.size(); ++i) {
				std::cout<<"  Slot:"<<(*slot);
				std::cout<<".RegBus["<<i<<"]:"<<rbTbl[i]->getName()<<std::endl;
			}
		}
		std::cout<<std::endl;
	}

	if (capHelp || capHelpDeep) {
		Cosmos::CapArea::Pointer myArea(Cosmos::CapArea::rootArea(""));
		std::cout<<std::endl;
		std::cout<<" Cap      created: area = "<<myArea->getAreaName().c_str()<<std::endl;
		if (capHelpDeep)
			std::cout<<" Help out:"<<myArea->help("*")<<std::endl;
		else
			std::cout<<" CapTop level:"<<myArea->help("")<<std::endl;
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
}
namespace {
	Cosmos::CpuTickTime::RawTickVal _myReadyTag = Cosmos::CpuTickTime::readCpuClockCount();
	void printTime(const char *name, const Cosmos::CpuTickTime::RawTickVal val, const Cosmos::CpuTickTime &ref) {
		Cosmos::CpuTickTime time;
		time=val;
		std::cout<<name<<val<<", t="<<Cosmos::SecondsValue(time.time(ref))<<std::endl;
	}
}

int main(int argc, char*argv[])
{
	CpiCfgTest test(argc, argv);
	test.DoRun();
}
