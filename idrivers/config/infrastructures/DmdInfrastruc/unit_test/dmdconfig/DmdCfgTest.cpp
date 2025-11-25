#include "cosmlib/unit_test/UnitTest.h"
#include "cap/area/CapArea.h"
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/file/FileUtil.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/silo/Silo.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/time/LoopTimer.h"

#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"

#include "registers/DPIN96.h"

#include <sstream>
#include <fstream>
#include <iomanip>

using namespace LTXC;

//----------------------------------------------------------------------------------
class DmdSysDump : public Cosmos::UnitTest
{
public:
	DmdSysDump(int argc, char *argv[]);
	~DmdSysDump() {};
	void Run();

	bool DoSpeedTest(Core::HWContext&);
	bool DoVecDump(Core::HWContext&);

private:
	bool processInput(int argc, char *argv[]);
	void printHelp();

	std::string slotName;
	int displayAll;

	bool doCheck;
	bool capServer;
	bool capHelp;
	bool capHelpDeep;
	bool dispExtraMode;
	bool dispRawMode;
	bool loadAllPlugins;

	unsigned int dumpAddr;
	unsigned int dumpSize;
};

namespace {
	Cosmos::CpuTickTime::RawTickVal _myStartTag = Cosmos::CpuTickTime::readCpuClockCount();

	Core::InstrumentId _idDpin32("LTXC","DMD_DD1096_32","A.1","671-7419-40");
	Core::InstrumentId _idDpin64("LTXC","DMD_DD1096_64","A.1","671-7419-50");
	Core::InstrumentId _idDibu  ("LTXC","DMD_DIBU","A.1");
	Core::InstrumentId _idDps16 ("LTXC","DMD_DPS16","A.1");
	Core::InstrumentId _idHdvi  ("LTXC","DMD_HDVI","A.1");
	Core::InstrumentId _idMwave ("LTXC","DMD_MULTIWAVE","A.1");
	Core::InstrumentId _idVis16 ("LTXC","DMD_VIS16","A.1");
}

//----------------------------------------------------------------------------------
DmdSysDump::DmdSysDump(int argc, char *argv[]):
	slotName("Slot9"), displayAll(0), doCheck(true), 
	capServer(false), capHelp(false), capHelpDeep(false),
	dispExtraMode(false), dispRawMode(false),
	loadAllPlugins(true), dumpAddr(0), dumpSize(0)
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

bool DmdSysDump::processInput(int argc, char *argv[])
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
			displayAll = capHelpDeep = dispExtraMode = true;
		else if (token == "nocheck")    doCheck     = false;
		else if (token == "capserver")  capServer   = true;
		else if (token == "caphelpnone") capHelpDeep = capHelp = false;
		else if (token == "caphelptop")  capHelp = true;
		else if (token == "caphelpdeep") capHelpDeep = true;
		else if (token == "extra") dispExtraMode = true;
		else if (token == "noextra") dispExtraMode = dispRawMode = false;
		else if (token == "raw") dispRawMode = true;
		else if (token == "loadall") loadAllPlugins = true;
		else if (token == "loaddemand") loadAllPlugins = false;
		else if (token == "vdump") dumpAddr=atoi(cptr);
		else if (token == "vdsiz") dumpSize=atoi(cptr);
		else if (c == '=') {
			if      (token == "slot") slotName = std::string("Slot")+cptr;
			else error = 1;
		}
		else error = 1;
	}
	return (error);
}

void DmdSysDump::printHelp() {
	std::cout << std::endl
			  << " DmdCfgTest [options]: "           << std::endl
			  << "  -pause       :: Pause with CIN for attaching debugger." << std::endl
			  << "  -slot=n      :: Slot/Instrument to use. (DIBU - Slot9 is default)" << std::endl
			  << "  -capserver   :: Run test and then pause in a CapServer mode." << std::endl
			  << "  -capHelpTop  :: Display Top-level CapAreas." << std::endl
			  << "  -capHelpDeep :: Display ALL Cap tokens." << std::endl
			  << "  -noCheck     :: Do not run data access tests."          << std::endl
			  << "  -displayall  :: Display all test info."                 << std::endl
			  << "  -extra       :: Display instrument Extra info."         << std::endl
			  << "  -noextra     :: Disable instrument display Extra."      << std::endl
			  << "  -raw         :: Display instrument Raw mode."           << std::endl
			  << "  -loadDemand  :: Load plugins on demand (as needed one-by-one)." << std::endl
			  << "  -loadAll     :: Load all plugins (to see everything possible)." << std::endl
			  << "  -vdump=addr  :: DD1096 vector dump selection. Load all plugins (to see everything possible)." << std::endl
			  << "  -vdsiz=size  :: Load all plugins (to see everything possible)." << std::endl
			  << std::endl;
}

void DmdSysDump::Run()
{
	if (doCheck) {
		if (loadAllPlugins) 
			Cosmos::Silo::Manager::loadAllPlugins("config/optional/DMD", false, true);
		Cosmos::Silo::Manager::display(std::cout);

		std::cout<<" Step1: BusDetect"<<std::endl;
		Core::TesterBusIf().busDetect();
		
		// If restarting clear out prior info.
		Core::ResourceManager::Reference().clear();
		Core::TesterBus::InstrumentTable::getInstrumentTable().clear();

		Core::InstrumentConfig::ConfigMode cfgMode = 
			Core::InstrumentConfig::Update; // Full mode will do bootstrap / fpga loading
		//Core::InstrumentConfig::Full; // Full mode will do bootstrap / fpga loading

		typedef Core::TesterBusIf::InstrumentIDMap::value_type SimId;
		typedef Core::TesterBusIf::InstrumentIDMap SimTbl;
		SimTbl simTbl;
		simTbl.insert(SimId( 9,  _idDibu)); // DIBU always in slot9.
		simTbl.insert(SimId( 8,  _idDps16));
		simTbl.insert(SimId( 6,  _idHdvi));
		simTbl.insert(SimId( 4,  _idVis16));
		simTbl.insert(SimId( 3,  _idDpin32));
		simTbl.insert(SimId( 2,  _idMwave));
		simTbl.insert(SimId( 1,  _idDpin64));

		std::cout<<" Step2: Instantiate instruments: simTbl["<<simTbl.size()<<"]"<<std::endl;
		Core::TesterBusIf().probeBus(simTbl);
		Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());

		std::cout<<" Step3: InstrumentTable config SystemType("<<Core::TesterBusIf().getSystemTypeName()<<")"<<std::endl;
		Core::TesterBusIf().configBus(cfgMode);
		Core::TesterBusIf().initBus();

		std::cout<<" Step4: Probe instruments (by slot)"<<std::endl;
		Core::HWContext context;
		Cosmos::BitMask allSlots(iTbl.getAllSlots());
		for(Cosmos::BitMask::iterator slot(allSlots.begin()); !slot.atEnd(); ++slot) {
			Core::Instrument *instr(iTbl.getInstrument(*slot));
			std::cout<<"   Probing: "<<*instr<<std::endl;
			instr->probeConfig(context);
		}
		std::cout<<" Step5: Configure ResourceManager"<<std::endl;
		Core::ResourceManager::Reference().initialize();

		std::cout<<" Step6: Configure instruments (by type)"<<std::endl;
		Core::Resource allRsrcs("AllSystemResources");
		for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
			Core::HWContext::ResourcePusher push(context, *rItr);
			Core::Instrument &instr(rItr.getInstrument());
			std::cout<<"   Config:  "<<instr<<std::endl;
			instr.hwConfig(context, cfgMode);
		}

		std::cout<<" Step7: Initialize instrument"<<std::endl;
		std::cout<<"         and register drivers"<<std::endl;


		std::cout<<" Step8: Reset the system (by type)"<<std::endl;
		for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
			Core::HWContext::ResourcePusher push(context, *rItr);
			Core::Instrument &instr(rItr.getInstrument());
			std::cout<<"   Initing: "<<instr<<std::endl;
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

		std::cout<<std::endl<<"******* RegBus by type display:"<<std::endl;
		for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
			const Core::InstrumentTypeInfo &tInfo(rItr.getInstrTypeInfo());
			const Core::Instrument &inst(Core::SlotRsrcIter(*rItr).getInstrument());
			const Core::InstrumentBusSM::RegBusTable &rbTbl(inst.getBus().getRegBuses());
			std::cout<<std::endl
					 <<"  IType:  "<<tInfo.getFactoryName()
					 <<", num RegBus's= "<<rbTbl.size()
					 <<std::endl;
			for(unsigned int i(0); i<rbTbl.size(); ++i)
				std::cout<<"   RegBus["<<i<<"]:"<<rbTbl[i]->getName()<<std::endl;
		}
		std::cout<<std::endl<<std::endl;


		Core::Resource tstRsrc(slotName);
		Core::SlotRsrcIter slotItr(tstRsrc);
		Core::HWContext hwc;
		if (!slotItr.atEnd()) {
			Core::HWContext::ResourcePusher push(hwc, *slotItr);
			DoSpeedTest(hwc);

			if (dumpSize > 0) 
				DoVecDump(hwc);
		}
		else 
			std::cout<<slotName<<" not available, skipping test."<<std::endl;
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
	class TestAccess : public Core::HwAccess {
		bool _isValid;
	public:
		TestAccess(): _isValid(false) {}
		~TestAccess() {}
		bool isValid() const { return _isValid; }
		void setRegisterBus(Core::RegisterBus &b) {
			HwAccess::setRegisterBus(b); _isValid = true; }
	private: // Disallow copies of any kind.
		TestAccess(const TestAccess&);
		TestAccess &operator=(const TestAccess&);
	};
}

extern void funcDive(int);
//------------------------------------------------------------------------------------------
bool DmdSysDump::DoSpeedTest(Core::HWContext &hwc)
{
	bool err(false);

	std::cout << std::endl;
	std::cout <<"Measuring register access speed:"<<std::endl;

	Cosmos::LoopTimer f00Timer(" EmptyLoop     Time");
	Cosmos::LoopTimer f10Timer(" Func10Loop    Time");
	Cosmos::LoopTimer prTimer (" 9656-read32   Time");
	Cosmos::LoopTimer pwTimer (" 9656-write32  Time");
	Cosmos::LoopTimer crTimer (" Cfg-read32    Time");
	Cosmos::LoopTimer cwTimer (" Cfg-write32   Time");
	Cosmos::LoopTimer dbrTimer(" DmdBI-read32  Time");
	Cosmos::LoopTimer dbwTimer(" DmdBI-write32 Time");

	TestAccess dmdReg;
	TestAccess plxReg;
	TestAccess cfgReg;
	Core::Instrument &instr(hwc.getResource().getFirstResourceItem().getInstrument());
	const Core::InstrumentBusSM::RegBusTable &regs(instr.getBus().getRegBuses());
	for(unsigned int i(0); i < regs.size(); ++i) {
		if      (regs[i]->getName(false) == "Plx9656") plxReg.setRegisterBus(*regs[i]);
		else if (regs[i]->getName(false) == "DmdBus")  dmdReg.setRegisterBus(*regs[i]);
		else if (regs[i]->getName(false) == "DmdCfgBus") cfgReg.setRegisterBus(*regs[i]);
	}
	Cosmos::MicroSecDelay::wait(100000); // Let previous IO flush.


	int regIterations(10000);

	while (f00Timer  .loop(regIterations)) funcDive(0);
	while (f10Timer  .loop(regIterations)) funcDive(10);
	if (cfgReg.isValid()) {
		while (cwTimer .loop(regIterations)) cfgReg.write(0x00,0x1234);
		while (crTimer .loop(regIterations)) cfgReg.read (0x00);
	}
	if (plxReg.isValid()) { // Use mailBox 6 as temp space
		while (pwTimer .loop(regIterations)) plxReg.write(0x58,0x1234);
		while (prTimer .loop(regIterations)) plxReg.read (0x58);
	}
	if (dmdReg.isValid()) { // Use busCheck register common to all (we think) boards.
		while (dbwTimer  .loop(regIterations)) dmdReg.write(0x38,0xabcd);
		while (dbrTimer  .loop(regIterations)) dmdReg.read (0x38);
	}

	instr.displayConfig(hwc, std::cout, Core::ConfigDisplay::AllInfo, "  ");
	std::cout<< f00Timer <<std::endl;
	std::cout<< f10Timer <<std::endl;
	std::cout<< cwTimer  <<"  "<<std::hex<<cfgReg.read(0x00)<<std::dec <<std::endl;
	std::cout<< crTimer  <<"  "<<std::hex<<cfgReg.read(0x04)<<std::dec <<std::endl;

	plxReg.write(0x58,0x1ab953fe);
	std::cout<< pwTimer  <<"  "<<std::hex<<plxReg.read(0x58)<<std::dec <<std::endl;
	plxReg.write(0x58,0x7915c238);
	std::cout<< prTimer  <<"  "<<std::hex<<plxReg.read(0x58)<<std::dec <<std::endl;

	dmdReg.write(0x38,0x53fe1957);
	std::cout<< dbwTimer <<"  "<<std::hex<<dmdReg.read(0x38)<<std::dec <<std::endl;
	dmdReg.write(0x38,0x19ba7915);
	std::cout<< dbrTimer <<"  "<<std::hex<<dmdReg.read(0x38)<<std::dec <<std::endl;
	std::cout<<std::endl;
	return !err;
}

namespace {
	int readVmc(Core::Register &dmdReg, unsigned int vmc, unsigned int vecAddr, 
				unsigned int numVec, std::ostream &outFile, double &dtime, double &minPTime)
	{
		enum { VecPerTrans = 64, ReadsPerVec = 7 };
		int idxTbl[VecPerTrans*ReadsPerVec];
		//Cosmos::ArrayOfInt dtbl(VecPerTrans*ReadsPerVec);
		Core::DmaAccessBuffer dmaAcc(dmdReg);
		using namespace DMD_DPIN96::DMD;

		dmdReg.write(vmc + DPIN96_VMC::VMC_VLC_AUTO_INC_0, 0x4000); // Auto inc on word6 access.
		//dmdReg.write(vmc + DPIN96_VMC::VMC_VLC_AUTO_INC_0, 0x0000); // Disable auto inc.
		dmdReg.write(vmc + DPIN96_VMC::VMC_VLC_CSR_0,        0x83); // Auto fill / flush
		dmdReg.write(vmc + DPIN96_VMC::VMC_VLD_PTR_0,     vecAddr); // Vector address to start dump.

		for(int i(0), j(0); i < VecPerTrans; ++i) { // Read N vectors with each DmaAccess transaction.
			//idxTbl[j++] = dmaAcc.postRead(DPIN96_BI::BI_FW_REV);
			//idxTbl[j++] = dmaAcc.postRead(DPIN96_BI::BI_FW_REV);
			//idxTbl[j++] = dmaAcc.postRead(DPIN96_BI::BI_FW_REV);
			//idxTbl[j++] = dmaAcc.postRead(DPIN96_BI::BI_FW_REV);
			//idxTbl[j++] = dmaAcc.postRead(DPIN96_BI::BI_FW_REV);
			//idxTbl[j++] = dmaAcc.postRead(DPIN96_BI::BI_FW_REV);
			//idxTbl[j++] = dmaAcc.postRead(DPIN96_BI::BI_FW_REV);

			idxTbl[j++] = dmaAcc.postRead(vmc + DPIN96_VMC::VMC_VLC_DIRECT_ACCESS_0_0);
			idxTbl[j++] = dmaAcc.postRead(vmc + DPIN96_VMC::VMC_VLC_DIRECT_ACCESS_1_0);
			idxTbl[j++] = dmaAcc.postRead(vmc + DPIN96_VMC::VMC_VLC_DIRECT_ACCESS_2_0);
			idxTbl[j++] = dmaAcc.postRead(vmc + DPIN96_VMC::VMC_VLC_DIRECT_ACCESS_3_0);
			idxTbl[j++] = dmaAcc.postRead(vmc + DPIN96_VMC::VMC_VLC_DIRECT_ACCESS_4_0);
			idxTbl[j++] = dmaAcc.postRead(vmc + DPIN96_VMC::VMC_VLC_DIRECT_ACCESS_5_0);
			idxTbl[j++] = dmaAcc.postRead(vmc + DPIN96_VMC::VMC_VLC_DIRECT_ACCESS_6_0);
			//dmaAcc.write(vmc + DPIN96_VMC::VMC_VLC_CSR_0, 0x400); // Inc pointer
		}
		
		/* // Test code to determine serialization limit for PhxAdaptDInfra::DmdRegisterDirector 
		Cosmos::ArrayOfInt arr1(5140); // W/R 8000/4200 1000/8000 5200/5200 locked
		Cosmos::ArrayOfInt arr2(5140); // W/R 8000/3500 1000/7200 5130/5130 worked
		dmaAcc.postDmaWrite(DPIN96_BI::BI_FW_REV, arr1);
		dmaAcc.postDmaRead (DPIN96_BI::BI_FW_REV, arr2);
		*/
		Cosmos::CpuTickTime sTime, eTime;
		for(int rdCnt(0); rdCnt < numVec; rdCnt += VecPerTrans) {
			sTime.tag();
			//dmdReg.dmaRead(DPIN96_BI::BI_FW_REV,dtbl);
			//dmdReg.dmaRead(DPIN96_IC::IC_VP_MAP_RAM,dtbl);
			//dmdReg.dmaRead((vmc + DPIN96_VMC::VMC_VLC_DIRECT_ACCESS_0_0),dtbl);
			//dmdReg.dmaRead((vmc + DPIN96_VMC::VMC_VLC_DIRECT_ACCESS_6_0),dtbl);
			dmaAcc.doDma();
			eTime.tag();
			double pageTime(eTime.time(sTime));
			dtime += pageTime;
			if (pageTime < minPTime) minPTime = pageTime;

			for(int i(0), j(0); i < VecPerTrans; ++i) { // Read N vectors with each DmaAccess transaction.
				int vecW0(dmaAcc.retrieveRead(idxTbl[j++]));
				int vecW1(dmaAcc.retrieveRead(idxTbl[j++]));
				int vecW2(dmaAcc.retrieveRead(idxTbl[j++]));
				int vecW3(dmaAcc.retrieveRead(idxTbl[j++]));
				int vecW4(dmaAcc.retrieveRead(idxTbl[j++]));
				int vecW5(dmaAcc.retrieveRead(idxTbl[j++]));
				int vecW6(dmaAcc.retrieveRead(idxTbl[j++]));

				outFile<<" Vec["<<std::hex<<vecAddr<<"]="
					   <<" "<<std::setw(8)<<vecW0
					   <<" "<<std::setw(8)<<vecW1
					   <<" "<<std::setw(8)<<vecW2
					   <<" "<<std::setw(8)<<vecW3
					   <<" "<<std::setw(8)<<vecW4
					   <<" "<<std::setw(8)<<vecW5
					   <<" "<<std::setw(8)<<vecW6
					   <<std::dec<<std::endl;
				vecAddr++;
			}
			//vecAddr+=VecPerTrans;
		}
		return vecAddr;
	}
	std::string makeFName(Core::Instrument &instr, int vmc, int fileIdx) {
		std::stringstream fname;
		fname<<"DD1096S"<<instr.getSlotId()<<".V"<<vmc<<"_sec"<<fileIdx;
		return fname.str();
	}
}

bool DmdSysDump::DoVecDump(Core::HWContext &hwc)
{
	std::cout << std::endl;

	TestAccess dmdReg;
	Core::Instrument &instr(hwc.getResource().getFirstResourceItem().getInstrument());
	const Core::InstrumentBusSM::RegBusTable &regs(instr.getBus().getRegBuses());
	for(unsigned int i(0); i < regs.size(); ++i)
		if (regs[i]->getName(false) == "DmdBus")  dmdReg.setRegisterBus(*regs[i]);

	if (!dmdReg.isValid()) { // Use busCheck register common to all (we think) boards.
		std::cout <<"DmdBus not found. Skipping vector dump."
				  << std::endl;
		return false;
	}

	if (instr.getName().find("DD1096") == std::string::npos) {
		std::cout <<"DD1096 instrument not selected. Skipping vector dump."
				  << std::endl;
		return false;
	}
	
	std::cout<<"Performing Vector dump: addr="<<std::hex
			 <<dumpAddr<<", Size="<<dumpSize<<std::dec
			 << std::endl;

	Cosmos::CpuTickTime prevTime;
	for(int vmc(0); vmc < 2; ++vmc) {
		enum { VecPerFile = 0x40000 };
		unsigned int endAddr(dumpAddr + dumpSize);
		unsigned int fileIdx(0);
		unsigned int usedSize(VecPerFile);
		std::ofstream *outFile(0);
		double dmaTime(0), minPTime(999999);
		for(unsigned int vecAddr(dumpAddr); vecAddr < endAddr; ) {
			if (usedSize >= VecPerFile) {
				if (outFile) {
					outFile->close();
					delete outFile;
				}
				std::string fname(makeFName(instr,vmc,fileIdx++));
				outFile = new std::ofstream(fname.c_str());
				usedSize = 0;
				Cosmos::CpuTickTime cTime;
				std::cout<<" VecDump:"<<cTime.time(prevTime)<<", Dma:"<<dmaTime<<" "<<minPTime
						 <<" VecAddr="<<vecAddr
						 <<" :: "<<fname<<" "<<outFile->fail()
						 <<std::endl;
				dmaTime = 0;
				minPTime = 999999;
				prevTime = cTime;
			}
			int rdSize(endAddr - vecAddr);
			if (rdSize > VecPerFile) rdSize = VecPerFile;
			vecAddr = readVmc(dmdReg, vmc, vecAddr, rdSize, *outFile, dmaTime, minPTime);
			usedSize += rdSize;
		}
		if (outFile) {
			outFile->close();
			delete outFile;
		}
	}
	return true;
}

//------------------------------------------------------------------------------------------
int main(int argc, char*argv[])
{
	DmdSysDump test(argc, argv);
	test.DoRun();
}

//------------------------------------------------------------------------------------------
