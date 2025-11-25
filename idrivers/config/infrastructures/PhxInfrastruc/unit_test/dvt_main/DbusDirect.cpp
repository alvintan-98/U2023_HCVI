/**************************************************************************    
 (c) Copyright 2010-2023 Cohu, Inc., unpublished work.             *
   This computer program includes Confidential, Proprietary Information  *    
   and is a trade secret of Cohu, Inc.  All use, disclosure, and/or   *    
   reproduction is prohibited unless authorized in writing by an officer *    
   of Cohu, Inc.  All Rights Reserved.                                *
**************************************************************************/
#include "cosmlib/unit_test/UnitTest.h"
#include "cap/area/CapArea.h"
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/file/FileUtil.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/time/LoopTimer.h"
#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "PhxInfrastruc/databus/CpiRegisterBus.h"

#include <sstream>
#include <fstream>
#include <iomanip>

#include "registers/CPIN_ONLY.h"
#include "registers/HSIO.h"

using namespace LTXC;

//----------------------------------------------------------------------------------
class DbusValidation : public Cosmos::UnitTest
{
public:
	DbusValidation(int argc, char *argv[]);
	~DbusValidation() {};
	void Run();

	bool Test_Speed     (Core::HWContext&, const Core::Instrument &);
	bool Test_TagDelay  (Core::HWContext&);
	bool Test_EepAccess (Core::HWContext&, const std::string&);

	bool Test_ThreadPerfA(Core::HWContext&);
    void Test_ThreadCancel();

	void checkBusStatus(const std::string&);

private:
	bool processInput(int argc, char *argv[]);
	void printHelp();

	Cosmos::CapArea::Pointer getDmaControlCap(const Core::Resource&, const std::string&);
	void makePat(int patId,  Core::Eeprom&, Cosmos::ArrayOfInt&);
	bool writeEep(int patId, Core::Eeprom&, Core::HWContext&, const Cosmos::ConstArrayOfInt&);
	bool verifyEep(int patId,Core::Eeprom&, Core::HWContext&, const Cosmos::ConstArrayOfInt&);

    struct DmaCaptInfo {
        Cosmos::ArrayOfInt dscTbl; // Dma descriptor table.
        Cosmos::ArrayOfInt segLog; // Seg log
        Cosmos::ArrayOfInt ippLog; // PCIe Input  log to see Seg0-Interupt control
        Cosmos::ArrayOfInt opaLog; // PCIe Output log to see Interupt signal.
        std::vector<double> lexTime;
        DmaCaptInfo(bool isSim);
    };
    void initCaptLog(Core::Register&);
    void enableCaptLog(Core::Register&, int);
    void getDmaCaptInfo(DmaCaptInfo&, Core::Register&);
    void printDmaCaptInfo(const std::string&, const DmaCaptInfo&, bool descOnly=false);
    void printDmaDescrTable(const Cosmos::ArrayOfInt&);

    typedef std::map<double, std::vector<std::string> > TimeLog;
    void printSegLog(const Cosmos::ArrayOfInt&, TimeLog&);
    void printIppLog(const Cosmos::ArrayOfInt&, TimeLog&);
    void printOpaLog(const Cosmos::ArrayOfInt&, TimeLog&);

    int checkLfsrBuffer(const std::string &, Cosmos::ArrayOfInt&, unsigned int intValue);

	Cosmos::CapArea::Pointer cap;

	std::string slotName;
	int displayAll;
    bool displayRaw;

	std::vector<std::string> eepList;
	std::vector<int> patList;
	int patStart;
	int patSize;
	bool useDma;
	int bigDmaSize;
	bool skipRegSpeed;
	std::string tperfList;
	int tperfLog;
	int tperfSmDly;
};

//----------------------------------------------------------------------------------
DbusValidation::DbusValidation(int argc, char *argv[]):
	slotName("Slot30"), displayAll(0), displayRaw(0), patStart(0), patSize(256), 
	useDma(false), bigDmaSize(-1), skipRegSpeed(false), tperfLog(0), tperfSmDly(50)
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

bool DbusValidation::processInput(int argc, char *argv[])
{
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
		else if (token == "displayall") displayAll = true;
		else if (token == "displayraw") displayAll = displayRaw = true;
		else if (token == "skipreg")    skipRegSpeed = true;
		else if (token == "usedma")     useDma       = true;
		else if (token == "nodma")      useDma       = false;
		else if (c == '=') {
			if      (token == "slot") slotName = std::string("Slot")+cptr;
			else if (token == "patstart")  patStart = atoi(cptr);
			else if (token == "tperf")    tperfList = cptr;
			else if (token == "tplog")    tperfLog  = atoi(cptr);
			else if (token == "tpdly")    tperfSmDly= atoi(cptr);
			else if (token == "patsize")   patSize  = atoi(cptr);
			else if (token == "bigsize") bigDmaSize = atoi(cptr);
			else if (token == "eeps") {
				std::string tlist(cptr);
				unsigned int i(0);
				while(true) {
					unsigned int j(tlist.find(',',i));
					if (j == std::string::npos) j = tlist.size();
					if (i >= j) break;
					eepList.push_back(tlist.substr(i,j-i));
					i = j+1;
				}
			}
			else if (token == "pats") {
				std::string tlist(cptr);
				unsigned int i(0);
				while(true) {
					unsigned int j(tlist.find(',',i));
					if (j == std::string::npos) j = tlist.size();
					if (i >= j) break;
					patList.push_back(atoi(tlist.substr(i,j-i).c_str()));
					i = j+1;
				}
			}
			else error = 1;
		}
		else error = 1;
	}
	return (error);
}

void DbusValidation::printHelp() {
	std::cout << "\n DbusValidation [options]: "
			  << "\n  -pause       :: Pause with CIN for attaching debugger."
			  << "\n  -displayall  :: Display all test info." 
			  << "\n  -displayraw  :: Display raw dma log info."
			  << "\n  -slot=n      :: Slot/Instrument to use. (THCTL - Slot30 is default)"
			  << "\n  -skipReg     :: Skip Register speed test."
			  << "\n  -usedma      :: Use dma in testing." 
			  << "\n  -nodma       :: Do not use dma in testing."
			  << "\n  -bigsize     :: Size for big dma transfer (262144 dflt)."
			  << "\n  -eeps=x,y,z  :: List of eeproms to test access speed."
			  << "\n  -pats=1,2,3  :: Pattern ids for eeprom test."
			  << "\n  -patsize=n   :: Size of eeprom buffer to write."
			  << "\n  -patstart=n  :: Start location in eeprom to write."
			  << "\n\n ** ThreadPerformance tests: use 'setenv COSMOS_THREADPOOL_LIMIT #' to limit thread size"
			  << "\n  -tperf=<ritems> :: Do Thread Perfomance test on rsrcItems."
			  << "\n  -tplog=flags :: Dlog bit flags 0x0f.  0 - no extra info"
			  << "\n  -tpdly=usdly :: UsDly used for small delay tests."
			  << "\n"<<std::endl;
}

Cosmos::CapArea::Pointer DbusValidation::getDmaControlCap(const Core::Resource &rsrc, const std::string &segName)
{
	Cosmos::CapArea::Pointer rsrcCap(cap->getArea("TesterBus.Resource"));
	rsrcCap->setS("Name",rsrc.getName());
	Cosmos::CapArea::Pointer rItmCap(rsrcCap->getArea("FirstRsrcItem"));
	Cosmos::CapArea::Pointer instCap(rItmCap->getArea("Instrument"));
	instCap->setS("Select",segName);
	return instCap->getArea("RegisterBus");
}

namespace {
	Core::InstrumentId _simThctlId("LTXC", "PHX_THCTL", "A.0");
	Core::InstrumentId _simSduId("LTXC", "PHX_SDU", "A.0");
}

void DbusValidation::Run()
{
	std::cout<<" Step1: BusDetect"<<std::endl;
	Core::TesterBusIf().busDetect();
	
	// Once busDetect is done first-time, TesterBus is established.
	cap = Cosmos::CapArea::rootArea("");
	cap->setS("TesterBus.ContextName","DbusDirect testCase");
	
	std::cout<<" Step2: Instantiate available instruments"<<std::endl;
	Core::TesterBusIf::InstrumentIDMap simTbl; // Assure a THCTL is instantiated even in sim Mode.
	simTbl.insert(Core::TesterBusIf::InstrumentIDMap::value_type(30, _simThctlId));
	simTbl.insert(Core::TesterBusIf::InstrumentIDMap::value_type(0, _simSduId));
	simTbl.insert(Core::TesterBusIf::InstrumentIDMap::value_type(1, _simSduId));
	simTbl.insert(Core::TesterBusIf::InstrumentIDMap::value_type(2, _simSduId));
	simTbl.insert(Core::TesterBusIf::InstrumentIDMap::value_type(3, _simSduId));
	Core::TesterBusIf().probeBus(simTbl);
	Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());

	Core::InstrumentConfig::ConfigMode cfgMode = 
		Core::InstrumentConfig::Update; // Full mode will do bootstrap / fpga loading

	std::cout<<" Step3: InstrumentTable config"<<std::endl;
	Core::TesterBusIf().configBus(cfgMode);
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

	std::cout<<" Step7: Initialize instrument"<<std::endl;
	std::cout<<"         and register drivers"<<std::endl;

	std::cout<<" Step8: Reset the system"<<std::endl;
	for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher push(context, *rItr);
		Core::Instrument &instr(rItr.getInstrument());
		std::cout<<"   Initing: "<<instr<<std::endl;
		instr.initialize(context);
	}

	Core::Resource tstRsrc(slotName);
	Core::SlotRsrcIter slotItr(tstRsrc);
	Core::HWContext hwc;
	if (!slotItr.atEnd()) {
		std::cout<<std::endl<<"******* Instrument displayConfig:"<<std::endl;
		Core::ConfigDisplay::Flags dispFlags = Core::ConfigDisplay::Normal;
		if (displayAll) dispFlags = Core::ConfigDisplay::AllInfo;
		Core::HWContext::ResourcePusher push(hwc, *slotItr);
		const Core::Instrument &inst(slotItr.getInstrument());
		inst.displayConfig(hwc, std::cout, dispFlags, "  ");

		std::cout<<"  Available eeproms: CalStore";
		const Core::Instrument::EepromList &ilist(inst.getEeproms());
		if (!ilist.empty())
			for(unsigned int i(0); i < ilist.size(); ++i)
				std::cout<<","<<ilist[i]->getName();
		std::cout<<std::endl;
		std::cout<<std::endl;

		checkBusStatus("pre testStatus");

		if (!skipRegSpeed) {
			bool speedTestOk = false;
			try {
				speedTestOk = Test_Speed(hwc, inst);
				checkBusStatus("after TestSpeed");
			}
			catch (std::exception &err) {
				checkBusStatus("** TestSpeed-Exception");
				throw err;
			}
			UT_CONFIRM(speedTestOk);
			std::cout<<std::endl;

			bool tagDelayOk = false;
			try {
				tagDelayOk = Test_TagDelay(hwc);
				checkBusStatus("after TagDelay");
			}
			catch (std::exception &err) {
				checkBusStatus("** TagDelay-Exception");
				throw err;
			}
			UT_CONFIRM(tagDelayOk);
			std::cout<<std::endl;
		}
		for(unsigned int i(0); i < eepList.size(); ++i) {
			bool eepAccessOk = false;
			try {
				eepAccessOk = Test_EepAccess(hwc, eepList[i]);
				checkBusStatus("after eepAccess:");
			}
			catch (std::exception &err) {
				checkBusStatus("** eepAccess-Exception:");
				throw err;
			}
			UT_CONFIRM(eepAccessOk);
			std::cout<<std::endl;
		}
	}
	else 
		std::cout<<slotName<<" not available, skipping test."<<std::endl;

	if (!tperfList.empty()) {
		Cosmos::BitMask rItems(tperfList);
		Cosmos::BitMask slots(allSlots & rItems); // For the selected slots, use the entire instrument RsrcGroup
		for(Cosmos::BitMask::iterator bitr(slots.begin()); !bitr.atEnd(); ++bitr)
			rItems |= iTbl.getInstrument(*bitr)->getRsrcId().getMask();
		rItems &= (Core::ResourceManager::Reference().getResourceId("AllSystemResources").getMask());
		Core::Resource perfRsrc(Core::ResourceManager::Reference().
								createResourceGroup("ThreadPerf", rItems));

		if (perfRsrc.empty()) 
			std::cout<<" ** No HW Resources available for thread Testing, selection="<<tperfList<<std::endl;
		else {
			Core::HWContext::ResourcePusher push(hwc, perfRsrc);
			UT_CONFIRM(Test_ThreadPerfA(hwc));
			std::cout<<std::endl;
		}
	}

    Test_ThreadCancel();
}

void DbusValidation::checkBusStatus(const std::string &name)
{
	cap->setS("TesterBus.ContextName",("DbusDirect:"+name));
	cap->setS("TesterBus.ErrorStatus",""); // Trigger log to stdout.
}

void DbusValidation::makePat(int patId, Core::Eeprom &eep, Cosmos::ArrayOfInt &buf)
{
	int dsz = eep.getSize() / 4;
	if (dsz > patSize) dsz = patSize;
	buf.resize(dsz);
	patId <<= 24;
	for (int i(0); i < dsz; ++i)
		buf[i] = patId + i;
}

bool DbusValidation::writeEep(int patId, Core::Eeprom &eep, Core::HWContext &hwc, const Cosmos::ConstArrayOfInt &wbuf)
{
	Cosmos::CpuTickTime start;
	eep.write(hwc, patStart, (const unsigned char*)wbuf.getBuffer(), wbuf.size()*4);
	double delta(Cosmos::CpuTickTime().time(start));
	std::cout<<" Wrote Eep:"<<eep.getName()<<" Pattern "<<patId<<", "<<wbuf.size()
			 <<"words, Time= "<<Cosmos::SecondsValue(delta)<<std::endl;
	return false;
}

bool DbusValidation::verifyEep(int patId, Core::Eeprom &eep, Core::HWContext &hwc, const Cosmos::ConstArrayOfInt &ebuf) 
{
	Cosmos::ArrayOfInt rbuf(ebuf.size());
	Cosmos::CpuTickTime start;
	eep.read(hwc, patStart, (unsigned char*)rbuf.getBuffer(), rbuf.size()*4);
	double delta(Cosmos::CpuTickTime().time(start));
	std::cout<<" Read  Eep:"<<eep.getName()<<" Pattern "<<patId<<", "<<rbuf.size()
			 <<"words, Time= "<<Cosmos::SecondsValue(delta)<<std::endl;
	int esz(ebuf.size());
	if (rbuf.size() != esz) {
		std::cout<<"   Buffer len misMatch"<<esz<<"!="<<rbuf.size()<<std::endl;
		if (esz > rbuf.size())
			esz = rbuf.size();
	}
	int numErrs(0), ferr(-1);
	if (!hwc.isSimMode())
		for(int i(0); i < esz; ++i)
			if (rbuf[i] != ebuf[i]) {
				++numErrs;
				if (ferr < 0) ferr = i;
				if (numErrs < 32)
					std::cout<<"   ErrAdd "<<i<<" "<<std::hex<<rbuf[i]<<"!="<<ebuf[i]
							 <<std::dec<<std::endl;
			}
	if (numErrs > 0)
		std::cout<<"   NumErrs "<<numErrs<<", First "<<ferr<<" "
				 <<std::hex<<rbuf[ferr]<<"!="<<ebuf[ferr]
				 <<std::dec<<std::endl;
	return numErrs != 0;
}

namespace {
	class TestAccess : public Core::HwAccess {
		Core::RegisterBus *_bus;
	public:
		TestAccess(): _bus(0) {}
		~TestAccess() {}
		bool isValid() const { return _bus != 0; }
		Core::RegisterBus &getBus() const { return *_bus; }
		void setRegisterBus(Core::RegisterBus &b) {
			HwAccess::setRegisterBus(b); _bus = &b; }
	private: // Disallow copies of any kind.
		TestAccess(const TestAccess&);
		TestAccess &operator=(const TestAccess&);
	};

	void thdWr(Core::RegisterBus &bus, int addr, int data) {
		Core::Register &reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
		reg.setRegisterBus(bus);
		reg.write(addr,data);
	}
	unsigned int thdRd(Core::RegisterBus &bus, int addr) {
		Core::Register &reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
		reg.setRegisterBus(bus);
		return reg.read(addr);
	}
	void cxtWr(Core::HWContext &hwc, Core::RegisterBus &bus, int addr, int data) {
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(bus);
		reg.write(addr,data);
	}
	unsigned int cxtRd(Core::HWContext &hwc, Core::RegisterBus &bus, int addr) {
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(bus);
		return reg.read(addr);
	}
}

const char *didTbl[] = { "UnUsed0", "SegAddr", "CpuAdrL", "CpuAdrH", 
                         "XfCScat", "XfHydWr", "XfHydRd", "XfMfifo", 
                         "XfRegRd", "ReadReg", "PokeAdd", "PokeDat", 
                         "Tbl-End", "Loop-To", "UnUsedE", "UnUsedF" };
void DbusValidation::printDmaDescrTable(const Cosmos::ArrayOfInt &dtbl)
{
    for(int i(0); i<dtbl.size(); i += 2) {
        int code(dtbl[i+1] & 0xf);
        std::cout<<"  ["<<std::setw(3)<<(i/2)<<"]= "<<didTbl[code]
                 <<": 0x"<<std::hex<<std::setw(8)<<dtbl[i]<<std::dec
                 <<std::endl;
        if (code == 0xC) break; // TblEnd command.
    }
}

const char *codeTbl[] = {"      ", "CRd   ", "CWa   ", "CWd   ", 
                         "  xDxx", "   DSR", "   DSW", "   DSd",
                         "  xxSx", "    SR", "  xxSx", "  xxSx",
                         "xDMA  ", " DRd  ", " DWa  ", " DWd  " };
void DbusValidation::printSegLog(const Cosmos::ArrayOfInt &dtbl, TimeLog &mergeLog)
{
    if (displayRaw)
        std::cout<<"\n  SLogCsr= 0x"<<std::hex<<std::setw(8)<<dtbl[0]
                 <<", SLogCsr= 0x"<<std::setw(8)<<dtbl[1]
                 <<"  SLogPtr= 0x"<<std::setw(8)<<dtbl[2]
                 <<", SLogHld= 0x"<<std::setw(8)<<dtbl[3]
                 <<std::dec<<std::endl;
    double rtcLsb(500e-9/16);
    unsigned int pcnt(0);
    double prev(0), lastSectionOffs(0);
    double pStr(0); // Prev DMA start time
    double pNSp(0); // Prev non-StatusPoller action.
    std::vector<TimeLog*> logTable; // Log sections
    TimeLog *currSection(0);
    std::string *priorItem(0);
    for(int offs(4), i(offs), j(dtbl[2]>>16); i<dtbl.size(); i += 2, j++) {
        j &= 0x1ff; // Assure wraps at 512.

        unsigned int msw(dtbl[(j*2)+1+offs]);
        unsigned int lsw(dtbl[(j*2)+0+offs]);
        //unsigned int msw(dtbl[i+1]);
        //unsigned int lsw(dtbl[i]);
        unsigned int cnt(msw&0xfff);
        while (cnt < pcnt)
            cnt += 0x1000;
        double curr(cnt * rtcLsb);

        std::stringstream sstr;
        if (msw & 0x8000) {
            sstr<<" =Rd: "<<std::setw(8)<<lsw<<std::dec
                <<" dt:"<<Cosmos::SecondsValue(curr-prev);
            if (priorItem) (*priorItem) += sstr.str();
            continue;
        }
        if (!currSection) currSection = new TimeLog;

        sstr<<" SegLog["<<std::hex<<std::setw(3)<<j<<"]= "<<codeTbl[(msw>>16)&0xf]
            <<std::setw(22)<<msw<<" "<<std::setw(8)<<lsw<<std::dec;

        if (msw & 0x80000000) {
            double etime(lsw*rtcLsb);
            lastSectionOffs = etime - curr;
            sstr<<"  End="<<Cosmos::SecondsValue(etime)
                <<" of:"<<Cosmos::SecondsValue(etime-curr);
            
            (*currSection)[curr].push_back(sstr.str());
            logTable.push_back(currSection);
            currSection = 0;
            priorItem = 0;
        }
        else {
            if ((msw & 0xf0000) != 0x90000) {
                if (pNSp > 1e-15)
                    sstr<<"  CmdTime:"<<Cosmos::SecondsValue(curr-pNSp);
                pNSp = curr;

                if ((msw & 0xf0000) == 0x20000) {
                    if (lsw == 0x10000e8) {
                        pStr = curr; // Set DMA start time.
                        sstr<<" Dma-UserStart****";
                    }
                    else if ((lsw == 0x1000020) && (pStr > 1e-15))
                        sstr<<" DmaTrg-Time:"<<Cosmos::SecondsValue(curr-pStr);
                    else if ((lsw == 0x1000008) && (pStr > 1e-15))
                        sstr<<" Dma-UserEnd="<<Cosmos::SecondsValue(curr-pStr);
                }
            } 
            (*currSection)[curr].push_back(sstr.str());
            priorItem = &((*currSection)[curr].back());
        }
        prev = curr;
        pcnt = cnt;
    }
    if (displayRaw) {
        for(int i(0); i< logTable.size(); ++i)
            for(TimeLog::const_iterator itr(logTable[i]->begin()), etr(logTable[i]->end()); itr != etr; ++itr)
                for(int j(0); j < itr->second.size(); ++j) 
                    std::cout<<"  "<<std::setprecision(7)<<Cosmos::SecondsValue(itr->first)<<" S"<<i<<"::"<<itr->second[j]<<std::endl;
        std::cout<<std::endl;
    }

    if (!logTable.empty()) 
        for(TimeLog::const_iterator itr(logTable.back()->begin()), etr(logTable.back()->end()); itr != etr; ++itr)
            for(int j(0); j < itr->second.size(); ++j) 
                if (itr->second[j].find(codeTbl[9]) == std::string::npos) // Do not merge in StatusPoller reads.
                    mergeLog[itr->first+lastSectionOffs].push_back(itr->second[j]);
}

void DbusValidation::printIppLog(const Cosmos::ArrayOfInt &dtbl, TimeLog &mergeLog)
{
    if (displayRaw)
        std::cout<<"\n  IppLogCsr= 0x"<<std::hex<<std::setw(8)<<dtbl[0]
                 <<", IppLogCsr= 0x"<<std::setw(8)<<dtbl[1]
                 <<"  IppLogPtr= 0x"<<std::setw(8)<<dtbl[2]
                 <<", IppPktErr= 0x"<<std::setw(8)<<dtbl[3]
                 <<std::dec<<std::endl;
    double rtcLsb(500e-9);
    unsigned int pcnt(0);
    std::vector<TimeLog*> logTable; // Log sections
    TimeLog *currSection(0);
    double prev(0), lastSectionOffs(0);
    for(int offs(4), i(offs), j(dtbl[2]>>17); i<dtbl.size(); i += 8, j++) {
        j &= 0xff; // Assure wraps at 256.

        unsigned int dw0(dtbl[(j*8)+0+offs]);
        unsigned int dw1(dtbl[(j*8)+1+offs]);
        unsigned int dw2(dtbl[(j*8)+4+offs]);
        unsigned int dw3(dtbl[(j*8)+5+offs]);
        unsigned int cnt(dtbl[(j*8)+6+offs] & 0xff);
        unsigned int ctl(dtbl[(j*8)+2+offs]);
        cnt |= (ctl << 4) & 0x700;
        ctl &= 0x8f;
        while (cnt < pcnt)
            cnt += 0x800;
        double curr(cnt * rtcLsb);

        if (!currSection) currSection = new TimeLog;
        std::stringstream sstr;
        sstr<<" IppLog["<<std::hex<<std::setw(3)<<j<<"]=   "<<std::setw(3)<<ctl<<std::setw(5)<<cnt
            <<std::setw(9)<<dw0<<std::setw(9)<<dw1<<std::setw(9)<<dw2;
        if (dw3 != 0) sstr<<std::setw(9)<<dw3;
        sstr<<std::dec;

        if (ctl & 0x80) {
            double etime(dw0*rtcLsb);
            lastSectionOffs = etime-curr;
            sstr<<"  End="<<Cosmos::SecondsValue(etime)
                <<" of:"<<Cosmos::SecondsValue(lastSectionOffs);

            (*currSection)[curr].push_back(sstr.str());
            logTable.push_back(currSection);
            currSection = 0;
        }
        else 
            (*currSection)[curr].push_back(sstr.str());

        prev = curr;
        pcnt = cnt;
        (void) prev; // Stop un-used (rhs) err message.
    }
    if (displayRaw) {
        for(int i(0); i< logTable.size(); ++i)
            for(TimeLog::const_iterator itr(logTable[i]->begin()), etr(logTable[i]->end()); itr != etr; ++itr)
                for(int j(0); j < itr->second.size(); ++j) 
                    std::cout<<"  "<<std::setprecision(7)<<Cosmos::SecondsValue(itr->first)<<" S"<<i<<"::"<<itr->second[j]<<std::endl;
        std::cout<<std::endl;
    }

    if (!logTable.empty()) 
        for(TimeLog::const_iterator itr(logTable.back()->begin()), etr(logTable.back()->end()); itr != etr; ++itr)
            for(int j(0); j < itr->second.size(); ++j) 
                mergeLog[itr->first+lastSectionOffs].push_back(itr->second[j]);
}

void DbusValidation::printOpaLog(const Cosmos::ArrayOfInt &dtbl, TimeLog &mergeLog)
{
    if (displayRaw)
        std::cout<<"\n  OpaLogCsr= 0x"<<std::hex<<std::setw(8)<<dtbl[0]
                 <<", OpaLogCsr= 0x"<<std::setw(8)<<dtbl[1]
                 <<"  OpaLogPtr= 0x"<<std::setw(8)<<dtbl[2]
                 <<", OpaPktErr= 0x"<<std::setw(8)<<dtbl[3]
                 <<std::dec<<std::endl;
    double rtcLsb(500e-9);
    unsigned int pcnt(0);
    std::vector<TimeLog*> logTable; // Log sections
    TimeLog *currSection(0);
    double prev(0), lastSectionOffs(0);
    for(int offs(4), i(offs), j(dtbl[2]>>17);   i<dtbl.size(); i += 8, j++) {
        j &= 0xff; // Assure wraps at 256.

        unsigned int dw0(dtbl[(j*8)+0+offs]);
        unsigned int dw1(dtbl[(j*8)+1+offs]);
        unsigned int dw2(dtbl[(j*8)+4+offs]);
        unsigned int dw3(dtbl[(j*8)+5+offs]);
        unsigned int cnt(dtbl[(j*8)+6+offs] & 0xff);
        unsigned int ctl(dtbl[(j*8)+2+offs]);
        cnt |= (ctl << 4) & 0x700;
        ctl &= 0x8f;
        while (cnt < pcnt)
            cnt += 0x800;
        double curr(cnt * rtcLsb);

        if (!currSection) currSection = new TimeLog;
        std::stringstream sstr;
        sstr<<" OpaLog["<<std::hex<<std::setw(3)<<j<<"]=   "<<std::setw(3)<<ctl<<std::setw(5)<<cnt
            <<std::setw(9)<<dw0<<std::setw(9)<<dw1<<std::setw(9)<<dw2;
        if (dw3 != 0) sstr<<std::setw(9)<<dw3;
        sstr<<std::dec;

        if (ctl & 0x80) {
            double etime(dw0*rtcLsb);
            lastSectionOffs = etime-curr;
            sstr<<"  End="<<Cosmos::SecondsValue(etime)
                <<" of:"<<Cosmos::SecondsValue(lastSectionOffs);

            (*currSection)[curr].push_back(sstr.str());
            logTable.push_back(currSection);
            currSection = 0;
        }
        else 
            (*currSection)[curr].push_back(sstr.str());

        prev = curr;
        pcnt = cnt;
        (void) prev; // Stop un-used (rhs) err message.
    }
    if (displayRaw) {
        for(int i(0); i< logTable.size(); ++i)
            for(TimeLog::const_iterator itr(logTable[i]->begin()), etr(logTable[i]->end()); itr != etr; ++itr)
                for(int j(0); j < itr->second.size(); ++j) 
                    std::cout<<"  "<<std::setprecision(7)<<Cosmos::SecondsValue(itr->first)<<" S"<<i<<"::"<<itr->second[j]<<std::endl;
        std::cout<<std::endl;
    }

    if (!logTable.empty()) 
        for(TimeLog::const_iterator itr(logTable.back()->begin()), etr(logTable.back()->end()); itr != etr; ++itr)
            for(int j(0); j < itr->second.size(); ++j) 
                mergeLog[itr->first+lastSectionOffs].push_back(itr->second[j]);
}

void DbusValidation::printDmaCaptInfo(const std::string &name, const DbusValidation::DmaCaptInfo &captInfo, bool descOnly)
{
    std::cout<<"*************\n"
             <<" Dma descriptorTable for "<<name<<std::endl;
    printDmaDescrTable(captInfo.dscTbl);
    if (descOnly) return;

    TimeLog mergeLog;
    printSegLog(captInfo.segLog, mergeLog);
    printIppLog(captInfo.ippLog, mergeLog);
    printOpaLog(captInfo.opaLog, mergeLog);

    std::cout<<"\n Dma capture log for "<<name;
    const char *sep="\n  Exec Times= ";
    for(int i(0); i<captInfo.lexTime.size(); ++i, sep=", ") 
        std::cout<<sep<<Cosmos::SecondsValue(captInfo.lexTime[i]);
    std::cout<<std::endl;

    bool skip(true);
    double prev(mergeLog.begin()->first);
    for(TimeLog::const_iterator itr(mergeLog.begin()), etr(mergeLog.end()); itr != etr; ++itr) 
        for(int j(0); j < itr->second.size(); ++j) {
            if (itr->second[j].find("UserStart") != std::string::npos) {
                std::cout<<std::endl;
                skip = false;
            }
            if (!skip) {
                std::cout<<"  "<<std::setprecision(7)<<Cosmos::SecondsValue(itr->first);
                if (prev != itr->first) std::cout<<" dt:"<<Cosmos::SecondsValue(itr->first-prev);
                else                    std::cout<<"             ";
                std::cout<<itr->second[j]<<std::endl;
            }
            prev = itr->first;
        }
    std::cout<<std::endl;
}

void DbusValidation::initCaptLog(Core::Register &s0Reg) 
{
    using namespace CPIN_ONLY::SEG0::CPIN;
    s0Reg.write(SLG_CSR_S2, SLG_CSR_S2_EN_WE); // Disable seg2 logging
    s0Reg.write(SLG_CSR_S2, SLG_CSR_S2_TRIG_WE); // Assure Seg2 does not make a global trigger.
    s0Reg.write(SLG_CSR_S1, SLG_CSR_S1_EN_WE); // Disable logging
    s0Reg.write(SLG_CSR_S1, (SLG_CSR_S1_TRG_EN_WE | SLG_CSR_S1_WRT_EN | // Trigger on write.
                             SLG_CSR_S1_HDRFLT_WE | SLG_CSR_S1_HDRFLT | // Capture headers only
                             SLG_CSR_S1_CP_SZ_WE  | // Trigger is end of capture.
                             SLG_CSR_S1_TRIG_WE | SLG_CSR_S1_GBL)); // Make Seg1 Trigger global
    s0Reg.write(SLG_TADR_S1, CPIN_ONLY::SEG1::CPIN::SEG_STATL); // Trigger is STATL
    s0Reg.write(SLG_AMSK_S1, 0xffffffff);      // Exact match
    s0Reg.write(SLG_DMSK_S1, 0x0); // No data compare.

    s0Reg.write(IPP_LOG_CSR, IPP_LOG_CSR_EN_WE); // Disable IPP logging.
    s0Reg.write(IPP_LOG_CSR, (0xfffc0000 | // Enable all segments.
                              IPP_LOG_CSR_TRIG_WE)); // Clear trigger selection.
    s0Reg.write(IPP_LOG_FILT, (IPP_LOG_FILT_BAR_WE | (7 <<IPP_LOG_FILT_BAR_OFFSET) | // Capture Bar0 (seg0) only.
                               IPP_LOG_FILT_TYPE_EN_WE | 
                               IPP_LOG_FILT_CPLD_EN | IPP_LOG_FILT_CPL_EN | 
                               IPP_LOG_FILT_MW64_EN | IPP_LOG_FILT_MW32_EN | // Capture input Write/Reads to seg0
                               IPP_LOG_FILT_MR64_EN | IPP_LOG_FILT_MR32_EN | 
                               IPP_LOG_FILT_EN_WE | IPP_LOG_FILT_EN)); // Capture all Bar0 (seg0) packets.

    s0Reg.write(OPA_LOG_CSR, OPA_LOG_CSR_EN_WE); // Disable OPA logging.
    s0Reg.write(OPA_LOG_CSR, (0xfffc0000 | // Enable all segments.
                              OPA_LOG_CSR_TRIG_WE)); // Clear trigger selection.
    s0Reg.write(OPA_LOG_FILT, (OPA_LOG_FILT_BAR_WE | (7 <<OPA_LOG_FILT_BAR_OFFSET) | // Capture Bar0 (seg0) only.
                               OPA_LOG_FILT_TYPE_EN_WE | 
                               OPA_LOG_FILT_CPLD_EN | OPA_LOG_FILT_CPL_EN | 
                               OPA_LOG_FILT_MW64_EN | OPA_LOG_FILT_MW32_EN | 
                               OPA_LOG_FILT_MR64_EN | OPA_LOG_FILT_MR32_EN | 
                               OPA_LOG_FILT_CAP_EN_WE | OPA_LOG_FILT_CAP_EN)); // Capture all Bar0 (seg0) packets.
}

void DbusValidation::enableCaptLog(Core::Register &s0Reg, int numTrig) 
{
    using namespace CPIN_ONLY::SEG0::CPIN;
    s0Reg.write(IPP_LOG_CSR, IPP_LOG_CSR_EN_WE); // Disable IPP logging.
    s0Reg.write(OPA_LOG_CSR, OPA_LOG_CSR_EN_WE); // Disable OPA logging.
    s0Reg.write(SLG_CSR_S1,  SLG_CSR_S1_EN_WE);  // Disable Seg logging.

    s0Reg.write(IPP_LOG_CSR, (IPP_LOG_CSR_SIZE_WE | IPP_LOG_CSR_SIZE)); // Capture max entries.
    s0Reg.write(OPA_LOG_CSR, (OPA_LOG_CSR_SIZE_WE | OPA_LOG_CSR_SIZE)); // Capture max entries.
    s0Reg.write(SLG_HLDOFF_S1, numTrig-1); // Set to n triggers then stop logging.

    s0Reg.write(IPP_LOG_CSR, IPP_LOG_CSR_EN_WE | IPP_LOG_CSR_EN); // Enable IPP logging.
    s0Reg.write(OPA_LOG_CSR, OPA_LOG_CSR_EN_WE | OPA_LOG_CSR_EN); // Enable OPA logging.
    s0Reg.write(SLG_CSR_S1,    SLG_CSR_S1_EN_WE | SLG_CSR_S1_EN); // Enable Seg logging.
}

DbusValidation::DmaCaptInfo::DmaCaptInfo(bool isSim):
    dscTbl(isSim?8:512),
    segLog(isSim?12:1028),
    ippLog(isSim?32:2052),
    opaLog(isSim?32:2052)
{
}

void DbusValidation::getDmaCaptInfo(DmaCaptInfo &capInfo, Core::Register &s0Reg) 
{
    using namespace CPIN_ONLY::SEG0::CPIN;

    // Read ipp capture info.
    capInfo.ippLog[0] = s0Reg.read(IPP_LOG_CSR);
    if (capInfo.ippLog[0] &1) 
        s0Reg.write(IPP_LOG_CSR, IPP_LOG_CSR_EN_WE); // Disable logging to read.

    // Read opa capture info.
    capInfo.opaLog[0] = s0Reg.read(OPA_LOG_CSR);
    if (capInfo.opaLog[0] &1) 
        s0Reg.write(OPA_LOG_CSR, OPA_LOG_CSR_EN_WE); // Disable logging to read.

    // Read seg1 SegLog capture info.
    capInfo.segLog[0] = s0Reg.read(SLG_CSR_S1);
    if (capInfo.segLog[0] &1) 
        s0Reg.write(SLG_CSR_S1, SLG_CSR_S1_EN_WE); // Disable logging to read.
    capInfo.segLog[1] = s0Reg.read(SLG_CSR_S1);
    capInfo.segLog[2] = s0Reg.read(SLG_MEM_P_S1);
    capInfo.segLog[3] = s0Reg.read(SLG_HLDOFF_S1);
    s0Reg.write(SLG_MEM_P_S1, 0x8000); // Point to SegLog table loc 0
    for(int i(4); i<capInfo.segLog.size(); ++i)
        capInfo.segLog[i] = s0Reg.read(SLG_MEM_S1);

    // Read ipp capture info.
    capInfo.ippLog[1] = s0Reg.read(IPP_LOG_CSR);
    capInfo.ippLog[2] = s0Reg.read(IPP_LOG_PTR);
    capInfo.ippLog[3] = s0Reg.read(IPP_PKT_ERR);
    s0Reg.write(IPP_LOG_PTR, 0x8000); // Point to IPPLog table loc 0
    for(int i(4); i<capInfo.ippLog.size(); ++i)
        capInfo.ippLog[i] = s0Reg.read(IPP_LOG_RDAT);

    // Read opa capture info.
    capInfo.opaLog[1] = s0Reg.read(OPA_LOG_CSR);
    capInfo.opaLog[2] = s0Reg.read(OPA_LOG_PTR);
    capInfo.opaLog[3] = s0Reg.read(OPA_PKT_ERR);
    s0Reg.write(OPA_LOG_PTR, 0x8000); // Point to OPALog table loc 0
    for(int i(4); i<capInfo.opaLog.size(); ++i)
        capInfo.opaLog[i] = s0Reg.read(OPA_LOG_RDAT);

    // Read seg1 Descriptor table.
    s0Reg.write(DBG_DTA_P_S1, 0); // Point to Seg1 Dma descriptor table loc 0.
    for(int i(0); i<capInfo.dscTbl.size(); ++i)
        capInfo.dscTbl[i] = s0Reg.read(DBG_DTA_S1);
}

int DbusValidation::checkLfsrBuffer(const std::string &name, Cosmos::ArrayOfInt &dtbl, unsigned int intVal) {
    int fcnt(0);
    unsigned int expVal(intVal);
    for(int i(0); i<dtbl.size(); ++i) {
        if (expVal != dtbl[i]) {
            if (!fcnt)
                std::cout<<"*** "<<name<<" had data miscompare";
            std::cout<<"\n   ["<<i<<"] rd:"<<std::hex<<dtbl[i]<<" != "<<expVal<<std::dec;
            fcnt++;
        }
        int lsb = expVal & 0x00000001; // lfsr[0]
        lsb ^= (((expVal & 0x00000002) == 0) ? 0 : 1); // lfsr[1]
        lsb ^= (((expVal & 0x00200000) == 0) ? 0 : 1); // lfsr[21]
        lsb ^= (((expVal & 0x80000000) == 0) ? 0 : 1); // lfsr[31]
        expVal<<=1;
        expVal+=lsb;
        if (expVal == 0) expVal = 1;
    }
    if (fcnt != 0)
        std::cout<<std::endl;

    return fcnt;
}

extern void funcDive(int);
bool DbusValidation::Test_Speed(Core::HWContext &hwc, const Core::Instrument &inst)
{
	bool err(false);

	std::cout << "DbusDirect::Test_Speed instrument name = " << inst.getName() << std::endl;
	Cosmos::LoopTimer f00Timer (" EmptyLoop    Time");
	Cosmos::LoopTimer f10Timer (" Func10Loop   Time");
	Cosmos::LoopTimer rPlxITimr(" PlxIma-rd32  Time");
	Cosmos::LoopTimer wPlxITimr(" PlxIma-wr32  Time");
	Cosmos::LoopTimer rPlxUTimr(" PlxUp-rd32   Time");
	Cosmos::LoopTimer wPlxUTimr(" PlxUp-wr32   Time");
	Cosmos::LoopTimer rPlxLTimr(" PlxLo-rd32   Time");
	Cosmos::LoopTimer wPlxLTimr(" PlxLo-wr32   Time");
	Cosmos::LoopTimer r32Timer (" Cpi-read32   Time");
	Cosmos::LoopTimer r64Timer (" Cpi-read64   Time");
	Cosmos::LoopTimer w32Timer (" Cpi-write32  Time");
	Cosmos::LoopTimer w64Timer (" Cpi-write64  Time");
	Cosmos::LoopTimer rUSCxtTmr(" TCxt-Cpir32  Time");
	Cosmos::LoopTimer wUSCxtTmr(" TCxt-Cpiw32  Time");
	Cosmos::LoopTimer rUSThdTmr(" Thrd-Cpir32  Time");
	Cosmos::LoopTimer wUSThdTmr(" Thrd-Cpiw32  Time");
	Cosmos::LoopTimer fr32Timer(" Fpga-read32  Time");
	Cosmos::LoopTimer fr64Timer(" Fpga-read64  Time");
	Cosmos::LoopTimer fw32Timer(" Fpga-write32 Time");
	Cosmos::LoopTimer fw64Timer(" Fpga-write64 Time");
	Cosmos::LoopTimer rP81Timer(" Plx8112-rd32 Time");
	Cosmos::LoopTimer wP81Timer(" Plx8112-wr32 Time");
	Cosmos::LoopTimer rP96Timer(" Plx9656-rd32 Time");
	Cosmos::LoopTimer wP96Timer(" Plx9656-wr32 Time");
	Cosmos::LoopTimer rDBusTimr(" Dmd-read32   Time");
	Cosmos::LoopTimer wDBusTimr(" Dmd-write32  Time");
	Cosmos::LoopTimer rUDThdTmr(" Thrd-Dmdr32  Time");
	Cosmos::LoopTimer wUDThdTmr(" Thrd-Dmdw32  Time");
	Cosmos::LoopTimer rBBusTimr(" Big-read32   Time");
	Cosmos::LoopTimer wBBusTimr(" Big-write32  Time");
	Cosmos::LoopTimer bwd4Timer(" bigBCnt-dmaWrite(1024)  Time");
	Cosmos::LoopTimer brd4Timer(" bigBCnt-dmaRead (131072)  Time");
	Cosmos::LoopTimer rHBusTimr(" Huge-read32  Time");
	Cosmos::LoopTimer wHBusTimr(" Huge-write32 Time");
	Cosmos::LoopTimer rCCfgTimr(" CpiCfg-rd32  Time");
	Cosmos::LoopTimer wCCfgTimr(" CpiCfg-wr32  Time");
	Cosmos::LoopTimer rDCfgTimr(" DmdCfg-rd32  Time");
	Cosmos::LoopTimer wDCfgTimr(" DmdCfg-wr32  Time");
	Cosmos::LoopTimer swd1Timer(" segDiag-dmaWrite(1)     Time");
	Cosmos::LoopTimer swd2Timer(" segDiag-dmaWrite(4)     Time");
	Cosmos::LoopTimer swd3Timer(" segDiag-dmaWrite(16)    Time");
	Cosmos::LoopTimer swd4Timer(" segDiag-dmaWrite(1024)  Time");
	Cosmos::LoopTimer swd5Timer(" segDiag-dmaWrite()      Time");
	Cosmos::LoopTimer srd1Timer(" segDiag-dmaRead(1)      Time");
	Cosmos::LoopTimer srd2Timer(" segDiag-dmaRead(4)      Time");
	Cosmos::LoopTimer srd3Timer(" segDiag-dmaRead(16)     Time");
	Cosmos::LoopTimer srd4Timer(" segDiag-dmaRead(1024)   Time");
	Cosmos::LoopTimer srd5Timer(" segDiag-dmaRead()       Time");
	Cosmos::LoopTimer fwd1Timer(" fpgaDiag-dmaWrite(1)    Time");
	Cosmos::LoopTimer fwd2Timer(" fpgaDiag-dmaWrite(4)    Time");
	Cosmos::LoopTimer fwd3Timer(" fpgaDiag-dmaWrite(16)   Time");
	Cosmos::LoopTimer fwd4Timer(" fpgaDiag-dmaWrite(1024) Time");
	Cosmos::LoopTimer fwd5Timer(" fpgaDiag-dmaWrite()     Time");
	Cosmos::LoopTimer frd1Timer(" fpgaDiag-dmaRead(1)     Time");
	Cosmos::LoopTimer frd2Timer(" fpgaDiag-dmaRead(4)     Time");
	Cosmos::LoopTimer frd3Timer(" fpgaDiag-dmaRead(16)    Time");
	Cosmos::LoopTimer frd4Timer(" fpgaDiag-dmaRead(1024)  Time");
	Cosmos::LoopTimer frd5Timer(" fpgaDiag-dmaRead()      Time");
	Cosmos::LoopTimer frd6Timer(" fpgaDiag-dmaRead(32)    Time");
	Cosmos::LoopTimer frd8Timer(" fpgaDiag-dmaRead(128)   Time");
	Cosmos::LoopTimer frd9Timer(" fpgaDiag-dmaRead(256)   Time");

	Cosmos::LoopTimer fb64Timer(" fpgaDiag-dmaRead(64)    Time");
	Cosmos::LoopTimer fw64ABTim(" fpgaDiag-dmaAcc(wrR64)  Time");
	Cosmos::LoopTimer fl64ABTim(" fpgaDiag-dmaAcc(int64)  Time");
	Cosmos::LoopTimer ft64ABTim(" fpgaDiag-dmaAcc(tbl64)  Time");
	Cosmos::LoopTimer frd16kTim(" fpgaDiag-dmaRead(N)     Time");
	Cosmos::LoopTimer fsrdABTim(" fpgaDiag-dmaAcc(s*N/s)  Time");

	Cosmos::CapArea::Pointer seg1Cap(getDmaControlCap(hwc.getResource(), "seg1"));
	std::string ovSaved;
	seg1Cap->getS("CAP.CPI.RegBus.OverRide",ovSaved);
	if (useDma) seg1Cap->setS("CAP.CPI.RegBus.Enable",  "RDMA,WDMA,SDMA,ADMA,W64,R64");
	else        seg1Cap->setS("CAP.CPI.RegBus.OverRide","RDMA,WDMA,SDMA,ADMA");

	std::string ovState;
	seg1Cap->getS("CAP.CPI.RegBus.OverRide",ovState);
	std::cout << std::endl;
	std::cout <<"Measuring register access speed: OverRide state= "<<ovState<<std::endl;

	Core::Instrument &instr(hwc.getResource().getFirstResourceItem().getInstrument());
	TestAccess segReg;
	segReg.setRegisterBus(instr.getRegisterBusByIndex(1));
	using namespace CPIN_ONLY::SEG1;
	segReg.write (CPIN::SEG_DIAG,0xababab);
	segReg.read  (CPIN::SEG_DIAG);
	segReg.write (CPIN::FPGA_DIAG,0xbababa);
	unsigned int rdata(segReg.read(CPIN::FPGA_DIAG));
	bool hasFpga(rdata == 0xbababa);

	TestAccess cpiCfg;
	TestAccess plxImaReg;
	TestAccess plxUpReg;
	TestAccess plxLoReg;
	TestAccess plx81Reg;
	TestAccess plx96Reg;
	TestAccess dmdBus;
	TestAccess bigBus;
	TestAccess hugeBus;
	TestAccess dmdCfg;
	const Core::InstrumentBusSM::RegBusTable &regs(instr.getBus().getRegBuses());
	for(unsigned int i(0); i < regs.size(); ++i) {
		if      (regs[i]->getName(false) == "CpiCfgBus") cpiCfg.setRegisterBus(*regs[i]);
		else if (regs[i]->getName(false) == "DmdCfgBus") dmdCfg.setRegisterBus(*regs[i]);
		else if (regs[i]->getName(false) == "DmdBus")    dmdBus.setRegisterBus(*regs[i]);
		else if (regs[i]->getName(false) == "BigBus")    bigBus.setRegisterBus(*regs[i]);
		else if (regs[i]->getName(false) == "HugeBus")   hugeBus.setRegisterBus(*regs[i]);
		else if (regs[i]->getName(false) == "PlxSpi")    plx81Reg.setRegisterBus(*regs[i]);
		else if (regs[i]->getName(false) == "Plx8112")   plx81Reg.setRegisterBus(*regs[i]);
		else if (regs[i]->getName(false) == "Plx9656")   plx96Reg.setRegisterBus(*regs[i]);
		else if (regs[i]->getName(false) == "PlxIma") {
			plxImaReg.setRegisterBus(*regs[i]);
			plxImaReg.write(0x218, 0xababab); // Changed to 218 since this exists in VTAP (PEX8734) as well.
			plxImaReg.read (0x218);
		}
		if (regs[i]->getName(false) == "PlxUp") {
			plxUpReg.setRegisterBus(*regs[i]);
			plxUpReg.write(0x21C, 0xababab);
			plxUpReg.read (0x21C);
		}
		if (regs[i]->getName(false) == "PlxLo") {
			plxLoReg.setRegisterBus(*regs[i]);
			plxLoReg.write(0x21C, 0xababab);
			plxLoReg.read (0x21C);
		}
	}
	Cosmos::MicroSecDelay::wait(100000); // Let previous IO flush.

	int regIterations(10000);
	int dmaIterations(100);
	Cosmos::ArrayOfInt buf1(1);
	Cosmos::ArrayOfInt buf2(4);
	Cosmos::ArrayOfInt buf3(16);
	Cosmos::ArrayOfInt buf6(32);
	Cosmos::ArrayOfInt buf8(128);
	Cosmos::ArrayOfInt buf9(256);
	Cosmos::ArrayOfInt buf4(1024);
	Cosmos::ArrayOfInt bufb(1024*128);
	Cosmos::ArrayOfInt bufd(1024*128);
	int bufSize = 1024*1024*10;
	if (!useDma) bufSize = 1024*256;
	if (bigDmaSize > 0) bufSize = bigDmaSize;
	Cosmos::ArrayOfInt buf5(bufSize);

	Cosmos::ArrayOfInt buf17k(17408);
    unsigned long long bptr((unsigned long long)(&buf17k[0]));
    bptr += 0xfff;
    bptr &= ~0xfff; // Round to even 4kbyte (1kword) pointer.
    Core::DmaAccessBuffer wrRABuf(segReg,128);
    Core::DmaAccessBuffer lrdABuf(segReg,128);
    Core::DmaAccessBuffer trdABuf(segReg,128);
    Core::DmaAccessBuffer srdABuf(segReg,128);
    Cosmos::ArrayOfInt buf64((int*)bptr, 64, false);
    wrRABuf.write(CPIN::SBUS_LFSR, 0x12921108);
    for(int r(0); r<buf64.size(); ++r) {
        //rsrcRd.setResource();
        //trdABuf.write(CPIN::FPGA_DIAG, r);
        //lrdABuf.write(CPIN::FPGA_DIAG, r);
        wrRABuf.write(CPIN::FPGA_DIAG, ((unsigned int)buf64[r]));
        trdABuf.postRead(CPIN::SBUS_LFSR, *((unsigned int*)&buf64[r]));
        lrdABuf.postRead(CPIN::SBUS_LFSR);
    }
    wrRABuf.write(CPIN::SBUS_LFSR, 0);
    int secSize(64), numSec(10);
	Cosmos::ArrayOfInt buf16k((int*)bptr, secSize*numSec, false);
    for(int r(0); r<numSec; ++r) {
        //rsrcRd.setResource();
        Cosmos::ArrayOfInt sec(&buf16k[r*secSize], secSize, false);
        srdABuf.write(CPIN::FPGA_DIAG, r*secSize);
        srdABuf.postDmaRead(CPIN::SBUS_LFSR, sec);
    }

    // Dma capture tables read from HW.
    int dmaLogLCnt(10);
    DmaCaptInfo dcD64(hwc.isSimMode() || !displayAll);
    DmaCaptInfo dcW64(hwc.isSimMode() || !displayAll);
    DmaCaptInfo dcI64(hwc.isSimMode() || !displayAll);
    DmaCaptInfo dcT64(hwc.isSimMode() || !displayAll);
    DmaCaptInfo dcB16(hwc.isSimMode() || !displayAll);
    DmaCaptInfo dcSxN(hwc.isSimMode() || !displayAll);

    TestAccess dmprS0Reg;
	dmprS0Reg.setRegisterBus(instr.getRegisterBusByIndex(0));
    if (displayAll) initCaptLog(dmprS0Reg);

	while (f00Timer  .loop(regIterations)) funcDive(0);
	while (f10Timer  .loop(regIterations)) funcDive(10);

	if (cpiCfg.isValid()) {  // Dev/VenID is read only.  writes go to bit-bucket.
		while (wCCfgTimr.loop(regIterations)) cpiCfg.write(0x00,0x1234);
		while (rCCfgTimr.loop(regIterations)) cpiCfg.read (0x00);
	}
	while (w32Timer  .loop(regIterations)) segReg.write  (CPIN::SEG_DIAG,0x1234);
	while (r32Timer  .loop(regIterations)) segReg.read   (CPIN::SEG_DIAG);
	while (w64Timer  .loop(regIterations)) segReg.write64(CPIN::SEG_DIAG,0xabcd);
	while (r64Timer  .loop(regIterations)) segReg.read64 (CPIN::SEG_DIAG);
	while (wUSCxtTmr.loop(regIterations)) cxtWr(hwc, segReg.getBus(),CPIN::SEG_DIAG,0x8173);
	while (rUSCxtTmr.loop(regIterations)) cxtRd(hwc, segReg.getBus(),CPIN::SEG_DIAG);
	while (wUSThdTmr.loop(regIterations)) thdWr(segReg.getBus(),CPIN::SEG_DIAG,0x8173);
	while (rUSThdTmr.loop(regIterations)) thdRd(segReg.getBus(),CPIN::SEG_DIAG);

	if (hasFpga) {
		while (fw32Timer .loop(regIterations)) segReg.write  (CPIN::FPGA_DIAG,0x1234);
		while (fr32Timer .loop(regIterations)) segReg.read   (CPIN::FPGA_DIAG);
		while (fw64Timer .loop(regIterations)) segReg.write64(CPIN::FPGA_DIAG,0xabcd);
		while (fr64Timer .loop(regIterations)) segReg.read64 (CPIN::FPGA_DIAG);
	}

	if (plxImaReg.isValid()) { // Use noop register.
		while (wPlxITimr.loop(regIterations)) plxImaReg.write(0x218,0x5234);
		while (rPlxITimr.loop(regIterations)) plxImaReg.read (0x218);
	}
	if (plxUpReg.isValid()) {
		while (wPlxUTimr.loop(regIterations)) plxUpReg.write(0x21c,0x6274);
		while (rPlxUTimr.loop(regIterations)) plxUpReg.read (0x21c);
	}
	if (plxLoReg.isValid()) {
		while (wPlxLTimr.loop(regIterations)) plxLoReg.write(0x21c,0xa2c4);
		while (rPlxLTimr.loop(regIterations)) plxLoReg.read (0x21c);
	}
	if (plx81Reg.isValid()) {
		while (wP81Timer.loop(regIterations)) plx81Reg.write(0x8000,0xc249);
		while (rP81Timer.loop(regIterations)) plx81Reg.read (0x8000);
	}
	if (plx96Reg.isValid()) { // MailBox 6 is used as scratch pad space.
		while (wP96Timer.loop(regIterations)) plx96Reg.write(0x58,0x1234);
		while (rP96Timer.loop(regIterations)) plx96Reg.read (0x58);
	}
	if (dmdCfg.isValid()) {  // Dev/VenID is read only.  writes go to bit-bucket.
		while (wDCfgTimr.loop(regIterations)) dmdCfg.write(0x00,0xd248);
		while (rDCfgTimr.loop(regIterations)) dmdCfg.read (0x00);
	}
	if (dmdBus.isValid()) { // Use the common (we think) busCheck register.
		while (wDBusTimr.loop(regIterations)) dmdBus.write(0x38,0x8173);
		while (rDBusTimr.loop(regIterations)) dmdBus.read (0x38);
		while (wUDThdTmr.loop(regIterations)) thdWr(dmdBus.getBus(),0x38,0x8173);
		while (rUDThdTmr.loop(regIterations)) thdRd(dmdBus.getBus(),0x38);
	}
	if (bigBus.isValid()) { // Use the common (we think) busCheck register.
		while (wBBusTimr.loop(regIterations)) bigBus.write(0x5,0x183a);
		while (rBBusTimr.loop(regIterations)) bigBus.read (0x5);
	}
	if (hugeBus.isValid()) { // Use the common (we think) busCheck register.
		while (wHBusTimr.loop(regIterations)) hugeBus.write(0x38,0x8173);
		while (rHBusTimr.loop(regIterations)) hugeBus.read (0x38);
	}

	while (swd1Timer .loopTag(dmaIterations)) segReg.dmaWrite(CPIN::SEG_DIAG, buf1);
	while (swd2Timer .loopTag(dmaIterations)) segReg.dmaWrite(CPIN::SEG_DIAG, buf2);
	while (swd3Timer .loopTag(dmaIterations)) segReg.dmaWrite(CPIN::SEG_DIAG, buf3);
	while (swd4Timer .loopTag(dmaIterations)) segReg.dmaWrite(CPIN::SEG_DIAG, buf4);
	while (swd5Timer .loopTag(4)) segReg.dmaWrite(CPIN::SEG_DIAG, buf5);

	while (srd1Timer .loopTag(dmaIterations)) segReg.dmaRead(CPIN::SEG_DIAG, buf1);
	while (srd2Timer .loopTag(dmaIterations)) segReg.dmaRead(CPIN::SEG_DIAG, buf2);
	while (srd3Timer .loopTag(dmaIterations)) segReg.dmaRead(CPIN::SEG_DIAG, buf3);
	while (srd4Timer .loopTag(dmaIterations)) segReg.dmaRead(CPIN::SEG_DIAG, buf4);
	while (srd5Timer .loopTag(4)) segReg.dmaRead(CPIN::SEG_DIAG, buf5);
    int rdsegDg(segReg.read(CPIN::SEG_DIAG));
    int rdfpgDg(0xda4a0);

	if (hasFpga) {
		while (fwd1Timer .loopTag(dmaIterations)) segReg.dmaWrite(CPIN::FPGA_DIAG, buf1);
		while (fwd2Timer .loopTag(dmaIterations)) segReg.dmaWrite(CPIN::FPGA_DIAG, buf2);
		while (fwd3Timer .loopTag(dmaIterations)) segReg.dmaWrite(CPIN::FPGA_DIAG, buf3);
		while (fwd4Timer .loopTag(dmaIterations)) segReg.dmaWrite(CPIN::FPGA_DIAG, buf4);
		while (fwd5Timer .loopTag(4)) segReg.dmaWrite(CPIN::FPGA_DIAG, buf5);

		while (frd1Timer .loopTag(dmaIterations)) segReg.dmaRead(CPIN::FPGA_DIAG, buf1);
		while (frd2Timer .loopTag(dmaIterations)) segReg.dmaRead(CPIN::FPGA_DIAG, buf2);
		while (frd3Timer .loopTag(dmaIterations)) segReg.dmaRead(CPIN::FPGA_DIAG, buf3);
		while (frd6Timer .loopTag(dmaIterations)) segReg.dmaRead(CPIN::FPGA_DIAG, buf6);
		while (frd8Timer .loopTag(dmaIterations)) segReg.dmaRead(CPIN::FPGA_DIAG, buf8);
		while (frd9Timer .loopTag(dmaIterations)) segReg.dmaRead(CPIN::FPGA_DIAG, buf9);
		while (frd4Timer .loopTag(dmaIterations)) segReg.dmaRead(CPIN::FPGA_DIAG, buf4);
		while (frd5Timer .loopTag(4)) segReg.dmaRead(CPIN::FPGA_DIAG, buf5);
        rdfpgDg = segReg.read(CPIN::FPGA_DIAG);

        Cosmos::CpuTickTime strTag, stpTag;
        if (displayAll) 
            enableCaptLog(dmprS0Reg, dmaLogLCnt);
		while (fb64Timer .loopTag(dmaLogLCnt)) {
            strTag.tag();
            segReg.write(CPIN::SBUS_LFSR, 0x0);
            segReg.dmaRead(CPIN::SBUS_LFSR, buf64);
            segReg.write(CPIN::SEG_STATL, 0x0);
            stpTag.tag();
            dcD64.lexTime.push_back(stpTag.time(strTag));
        }
        if (displayAll) 
            getDmaCaptInfo(dcD64, dmprS0Reg);

        checkLfsrBuffer("DmaRead(64)", buf64, 0);
        
        if (displayAll)
            enableCaptLog(dmprS0Reg, dmaLogLCnt);
		while (fw64ABTim .loopTag(dmaLogLCnt)) {
            strTag.tag();
            segReg.write(CPIN::SBUS_LFSR, 0x8);
            wrRABuf.doDma();
            segReg.write(CPIN::SEG_STATL, 0x0);
            stpTag.tag();
            dcW64.lexTime.push_back(stpTag.time(strTag));
        }
        if (displayAll)
            getDmaCaptInfo(dcW64, dmprS0Reg);

        if (displayAll)
            enableCaptLog(dmprS0Reg, dmaLogLCnt);
		while (fl64ABTim .loopTag(dmaLogLCnt)) {
            strTag.tag();
            segReg.write(CPIN::SBUS_LFSR, 0xaa);
            lrdABuf.doDma();
            segReg.write(CPIN::SEG_STATL, 0x0);
            stpTag.tag();
            dcI64.lexTime.push_back(stpTag.time(strTag));
        }
        if (displayAll)
            getDmaCaptInfo(dcI64, dmprS0Reg);
        for(int i(0); i<buf64.size(); ++i) 
            buf64[i] = lrdABuf.retrieveRead(i);
        checkLfsrBuffer("DmaAccess int64", buf64, 0xaa);

        if (displayAll)
            enableCaptLog(dmprS0Reg, dmaLogLCnt);
		while (ft64ABTim .loopTag(dmaLogLCnt)) {
            strTag.tag();
            segReg.write(CPIN::SBUS_LFSR, 0xff);
            trdABuf.doDma();
            segReg.write(CPIN::SEG_STATL, 0x0);
            stpTag.tag();
            dcT64.lexTime.push_back(stpTag.time(strTag));
        }
        if (displayAll)
            getDmaCaptInfo(dcT64, dmprS0Reg);
        checkLfsrBuffer("DmaAccess tbl64", buf64, 0xff);

        if (displayAll)
            enableCaptLog(dmprS0Reg, dmaLogLCnt);
		while (frd16kTim .loopTag(dmaLogLCnt)) {
            strTag.tag();
            segReg.write(CPIN::SBUS_LFSR, 0x0);
            segReg.dmaRead(CPIN::SBUS_LFSR, buf16k);
            segReg.write(CPIN::SEG_STATL, 0x0);
            stpTag.tag();
            dcB16.lexTime.push_back(stpTag.time(strTag));
        }
        if (displayAll)
            getDmaCaptInfo(dcB16, dmprS0Reg);

        if (displayAll)
            enableCaptLog(dmprS0Reg, dmaLogLCnt);
		while (fsrdABTim .loopTag(dmaLogLCnt)) {
            strTag.tag();
            segReg.write(CPIN::SBUS_LFSR, 0x0);
            srdABuf.doDma();
            segReg.write(CPIN::SEG_STATL, 0x0);
            stpTag.tag();
            dcSxN.lexTime.push_back(stpTag.time(strTag));
        }
        if (displayAll)
            getDmaCaptInfo(dcSxN, dmprS0Reg);
	}
	if (bigBus.isValid()) { // Use the common (we think) busCheck register.
	  if (inst.getName() == "PHX_SWGHSB" || inst.getName() == "PHX_DIGHSB" || inst.getName() == "PHX_AWGHSB") {
		while (bwd4Timer .loop(dmaIterations)) bigBus.dmaWrite(0x5, buf4);
		while (brd4Timer .loop(dmaIterations)) {
		  bigBus.write(0x12A, 1); // DMA reset
		  Cosmos::MicroSecDelay::wait(10);
		  bigBus.write(0x124, (bufb.size() / 2) - 1); // Set MEMDMA length
		  bigBus.write(0x125, 0);
		  bigBus.write(0x126, 0);
		  bigBus.write(0x127, 0);
		  bigBus.write(0x122, 0x0); // Set MEMDMA test mode
		  bigBus.dmaRead (0x104, bufb);
		}
	  }
	  else if (inst.getName() == "PHX_HSIO") {
	        int loop = 0x1000000;
		while (brd4Timer .loop(dmaIterations)) {
		  for (int k = 0;k < bufd.size();k++)
		    bufd[k] = (loop & 0x7FFFFFF) | ((k / 0x800) << 16) | k & 0x7FF;
		  loop += 0x1000000;
		  hugeBus.write(PHX_HSIO::HSIO_HUGE::FX1::SSDRIX & 0xFFFFFFF, 0);
		  hugeBus.dmaWrite(PHX_HSIO::HSIO_HUGE::FX1::SSDRDA & 0xFFFFFFF, bufd);
		  hugeBus.write(PHX_HSIO::HSIO_HUGE::FX1::SSDRIX & 0xFFFFFFF, 0); // Set hydrant starting address
		  bigBus.dmaRead (0x17, bufb);
		  for (int k = 0;k < bufb.size() && k < bufd.size();k++)
		    if (bufb[k] != bufd[k])
		      std::cout << "Mismatch in HSIO burst at " << k << std::endl;
		}
	  }
	}
	seg1Cap->setS("CAP.CPI.RegBus.OverRide",ovSaved);

	std::cout << f00Timer  << std::endl;
	std::cout << f10Timer  << std::endl;
	if (plxImaReg.isValid()) {
		std::cout << wPlxITimr << std::endl;
		std::cout << rPlxITimr << std::endl;
	}
	if (plxUpReg.isValid()) {
		std::cout << wPlxUTimr << std::endl;
		std::cout << rPlxUTimr << std::endl;
	}
	if (plxLoReg.isValid()) {
		std::cout << wPlxLTimr << std::endl;
		std::cout << rPlxLTimr << std::endl;
	}
	std::cout << w32Timer  << std::endl;
	std::cout << w64Timer  << std::endl;
	std::cout << r32Timer  << std::endl;
	std::cout << r64Timer  << std::endl;
	std::cout << rUSCxtTmr << std::endl;
	std::cout << wUSCxtTmr << std::endl;
	std::cout << rUSThdTmr << std::endl;
	std::cout << wUSThdTmr << std::endl;
	if (hasFpga) {
		std::cout << fw32Timer << std::endl;
		std::cout << fw64Timer << std::endl;
		std::cout << fr32Timer << std::endl;
		std::cout << fr64Timer << std::endl;
	}

	if (plx81Reg.isValid()) {
		std::cout << wP81Timer << std::endl;
		std::cout << rP81Timer << std::endl;
	}
	if (plx96Reg.isValid()) {
		plx96Reg.write(0x58,0x1ab953fe);
		std::cout << wP96Timer <<"  "<<std::hex<<plx96Reg.read(0x58)<<std::dec <<std::endl;
		plx96Reg.write(0x58,0x7915c238);
		std::cout << rP96Timer <<"  "<<std::hex<<plx96Reg.read(0x58)<<std::dec <<std::endl;
	}
	if (dmdBus.isValid()) {
		dmdBus.write(0x38,0x53fe1957);
		std::cout << wDBusTimr <<"  "<<std::hex<<dmdBus.read(0x38)<<std::dec <<std::endl;
		dmdBus.write(0x38,0x19ba7915);
		std::cout << rDBusTimr <<"  "<<std::hex<<dmdBus.read(0x38)<<std::dec <<std::endl;
		std::cout << rUDThdTmr << std::endl;
		std::cout << wUDThdTmr << std::endl;
	}
	if (bigBus.isValid()) {
		bigBus.write(0x5,0x1957);
		std::cout << wBBusTimr <<"  "<<std::hex<<bigBus.read(0x5)<<std::dec <<std::endl;
		bigBus.write(0x5,0x7915);
		std::cout << rBBusTimr <<"  "<<std::hex<<bigBus.read(0x5)<<std::dec <<std::endl;
	}
	if (hugeBus.isValid()) {
		hugeBus.write(0x38,0x53fe1957);
		std::cout << wHBusTimr <<"  "<<std::hex<<hugeBus.read(0x38)<<std::dec <<std::endl;
		hugeBus.write(0x38,0x19ba7915);
		std::cout << rHBusTimr <<"  "<<std::hex<<hugeBus.read(0x38)<<std::dec <<std::endl;
	}
	if (cpiCfg.isValid()) {
		std::cout << wCCfgTimr <<"  "<<std::hex<<cpiCfg.read(0x00)<<std::dec <<std::endl;
		std::cout << rCCfgTimr <<"  "<<std::hex<<cpiCfg.read(0x04)<<std::dec <<std::endl;
	}
	if (dmdCfg.isValid()) {
		std::cout << wDCfgTimr <<"  "<<std::hex<<dmdCfg.read(0x00)<<std::dec <<std::endl;
		std::cout << rDCfgTimr <<"  "<<std::hex<<dmdCfg.read(0x04)<<std::dec <<std::endl;
	}

	std::cout << swd1Timer << std::endl;
	std::cout << swd2Timer << std::endl;
	std::cout << swd3Timer << std::endl;
	std::cout << swd4Timer << std::endl;
	std::cout << swd5Timer << " DmaSize="<<bufSize<<std::endl;
	std::cout << srd1Timer << std::endl;
	std::cout << srd2Timer << std::endl;
	std::cout << srd3Timer << std::endl;
	std::cout << srd4Timer << std::endl;
    std::cout << srd5Timer << " DmaSize="<<bufSize<<std::hex<<" "<<rdsegDg<<std::dec<<std::endl;

	if (hasFpga) {
		std::cout << fwd1Timer << std::endl;
		std::cout << fwd2Timer << std::endl;
		std::cout << fwd3Timer << std::endl;
		std::cout << fwd4Timer << std::endl;
		std::cout << fwd5Timer << " DmaSize="<<bufSize<<std::endl;
		std::cout << frd1Timer << std::endl;
		std::cout << frd2Timer << std::endl;
		std::cout << frd3Timer << std::endl;
		std::cout << frd6Timer << std::endl;
		std::cout << frd8Timer << std::endl;
		std::cout << frd9Timer << std::endl;
		std::cout << frd4Timer << std::endl;
		std::cout << frd5Timer << " DmaSize="<<bufSize<<std::hex<<" "<<rdfpgDg<<std::dec<<std::endl;
		std::cout << fb64Timer << std::endl;
		std::cout << fw64ABTim << std::endl;
		std::cout << fl64ABTim << std::endl;
		std::cout << ft64ABTim << std::endl;
		std::cout << frd16kTim << " DmaSize="<<buf16k.size()<<" / "<<numSec<<" sections = "<<secSize<<std::endl;
		std::cout << fsrdABTim <<std::hex<<" "<<buf16k[0]<<" "<<buf16k[secSize]<<" "<<buf16k[secSize*2]<<" "<<buf16k[(secSize*numSec)-1]<<std::dec<<std::endl;

        if (displayAll) {
            printDmaCaptInfo("BlockRead 64",  dcD64);
            printDmaCaptInfo("DmaAccess W64", dcW64);
            printDmaCaptInfo("DmaAccess I64", dcI64);
            printDmaCaptInfo("DmaAccess T64", dcT64);
            printDmaCaptInfo("BlockRead NX ", dcB16, true);
            printDmaCaptInfo("DmaAccess SxN", dcSxN, true);
        }
    }
	if (bigBus.isValid()) {
		std::cout << bwd4Timer << std::endl;
		std::cout << brd4Timer << std::endl;
	}
	std::cout<<std::endl;
	return !err;
}

bool DbusValidation::Test_TagDelay(Core::HWContext &hwc)
{
	bool err(false);

	Core::Instrument &instr(hwc.getResource().getFirstResourceItem().getInstrument());
	Core::RegisterBus &bus0(instr.getRegisterBusByIndex(0));
	Core::RegisterBus &bus1(instr.getRegisterBusByIndex(1));
	Core::RegisterBus &bus2(instr.getRegisterBusByIndex(2));

	Phoenix::CpiRegBus *cpi0(dynamic_cast<Phoenix::CpiRegBus*>(&bus0.wrappedBus()));
	Phoenix::CpiRegBus *cpi1(dynamic_cast<Phoenix::CpiRegBus*>(&bus1.wrappedBus()));
	Phoenix::CpiRegBus *cpi2(dynamic_cast<Phoenix::CpiRegBus*>(&bus2.wrappedBus()));
	if (!cpi0 || !cpi1) return false;

	Core::HwAccess seg0Reg; seg0Reg.setRegisterBus(bus0);
	Core::HwAccess seg1Reg; seg1Reg.setRegisterBus(bus1);

	seg0Reg.write(CPIN_ONLY::SEG0::CPIN::SEG0_STATL, 0);
	Cosmos::CpuTickTime s0Time;
	Cosmos::ulong64 stat0a = cpi0->getMirroredStatus();
	Cosmos::CpuTickTime b0Time;
	Core::HwStatus::TagPtr tag0a(seg0Reg.getTag(0));
	Cosmos::CpuTickTime c0Time;
	Cosmos::ulong64 stat0b = cpi0->getMirroredStatus();
	Cosmos::MicroSecDelay::wait(tag0a.get());
	Cosmos::ulong64 stat0e = cpi0->getMirroredStatus();
	Cosmos::CpuTickTime e0Time;
	seg0Reg.write(CPIN_ONLY::SEG0::CPIN::SEG0_STATL, 1);

	seg0Reg.write(CPIN_ONLY::SEG0::CPIN::SEG0_STATL, 0);
	Cosmos::CpuTickTime sx0Time;
	Cosmos::ulong64 statx0a = cpi0->getMirroredStatus();
	Cosmos::CpuTickTime bx0Time;
	Core::HwStatus::TagPtr tagx0a(seg0Reg.getTag(0));
	Cosmos::CpuTickTime cx0Time;
	Cosmos::ulong64 statx0b = cpi0->getMirroredStatus();
	Cosmos::MicroSecDelay::wait(tagx0a.get());
	Cosmos::ulong64 statx0e = cpi0->getMirroredStatus();
	Cosmos::CpuTickTime ex0Time;
	seg0Reg.write(CPIN_ONLY::SEG0::CPIN::SEG0_STATL, 1);

	unsigned int tval1a = seg1Reg.read(CPIN_ONLY::SEG1::CPIN::TAGDELAY);
	seg1Reg.write(CPIN_ONLY::SEG1::CPIN::SEG_STATL, 0);
	Cosmos::CpuTickTime s1Time;
	Cosmos::ulong64 stat1a = cpi1->getMirroredStatus();
	Cosmos::CpuTickTime b1Time;
	Core::HwStatus::TagPtr tag1a(seg1Reg.getTag(20000));
	Cosmos::CpuTickTime c1Time;
	Core::HwStatus::TagPtr tag1b(seg1Reg.getTag(0));
	Cosmos::ulong64 stat1b = cpi1->getMirroredStatus();
	Cosmos::MicroSecDelay::wait(tag1b.get());
	Cosmos::ulong64 stat1c = cpi1->getMirroredStatus();
	unsigned int tval1b = seg1Reg.read(CPIN_ONLY::SEG1::CPIN::TAGDELAY);
	Cosmos::MicroSecDelay::wait(tag1a.get());
	Cosmos::ulong64 stat1e = cpi1->getMirroredStatus();
	Cosmos::CpuTickTime e1Time;
	seg1Reg.write(CPIN_ONLY::SEG1::CPIN::SEG_STATL, 1);

	unsigned int tvalx1a = seg1Reg.read(CPIN_ONLY::SEG1::CPIN::TAGDELAY);
	seg1Reg.write(CPIN_ONLY::SEG1::CPIN::SEG_STATL, 0);
	Cosmos::CpuTickTime sx1Time;
	Cosmos::ulong64 statx1a = cpi1->getMirroredStatus();
	Cosmos::CpuTickTime bx1Time;
	Core::HwStatus::TagPtr tagx1a(seg1Reg.getTag(20000));
	Cosmos::CpuTickTime cx1Time;
	Core::HwStatus::TagPtr tagx1b(seg1Reg.getTag(0));
	Cosmos::ulong64 statx1b = cpi1->getMirroredStatus();
	Cosmos::MicroSecDelay::wait(tagx1b.get());
	Cosmos::ulong64 statx1c = cpi1->getMirroredStatus();
	unsigned int tvalx1b = seg1Reg.read(CPIN_ONLY::SEG1::CPIN::TAGDELAY);
	Cosmos::MicroSecDelay::wait(tagx1a.get());
	Cosmos::ulong64 statx1e = cpi1->getMirroredStatus();
	Cosmos::CpuTickTime ex1Time;
	seg1Reg.write(CPIN_ONLY::SEG1::CPIN::SEG_STATL, 1);

	unsigned int tval2a(0), tval2b(0);
	Core::HwStatus::TagPtr tag2a, tag2b, tag3a, tag3b;
	Cosmos::ulong64 stat2a(0), stat2b(0), stat2c(0), stat2e(0);
	Cosmos::ulong64 stat3a(0), stat3b(0), stat3c(0), stat3e(0), stat3j(0), stat3k(0);
	Cosmos::CpuTickTime s2Time, b2Time, c2Time, e2Time;
	Cosmos::CpuTickTime s3Time, b3Time, c3Time, e3Time, x3Time, y3Time, z3Time;

	if (cpi2) {
		Core::HwAccess seg2Reg; seg2Reg.setRegisterBus(bus2);
		seg2Reg.write(CPIN_ONLY::SEG2::CPIN::SEG_DIAG,  0xff00);
		//seg2Reg.write(CPIN_ONLY::SEG2::CPIN::FPGA_DIAG, 0xff00);
		tval2a = seg2Reg.read(CPIN_ONLY::SEG2::CPIN::TAGDELAY);
		seg2Reg.write(CPIN_ONLY::SEG2::CPIN::SEG_STATL, 0);
		s2Time.tag();
		stat2a = cpi2->getMirroredStatus();
		b2Time.tag();
		tag2a = seg2Reg.getTag(4000);
		c2Time.tag();
		tag2b = seg2Reg.getTag(0);
		stat2b = cpi2->getMirroredStatus();
		Cosmos::MicroSecDelay::wait(tag2b.get());
		stat2c = cpi2->getMirroredStatus();
		tval2b = seg2Reg.read(CPIN_ONLY::SEG2::CPIN::TAGDELAY);
		Cosmos::MicroSecDelay::wait(tag2a.get());
		stat2e = cpi2->getMirroredStatus();
		e2Time.tag();
		seg2Reg.write(CPIN_ONLY::SEG2::CPIN::SEG_STATL, 1);
		seg2Reg.write(CPIN_ONLY::SEG2::CPIN::SEG_DIAG,  0x0000);
		//seg2Reg.write(CPIN_ONLY::SEG2::CPIN::FPGA_DIAG, 0x0000);
		
		cpi2->setupStatusPoller(false, seg2Reg, seg0Reg, true);
		cpi2->registerStatusItem("Seg2_TC1Dmy0", Core::HwStatus::Info, CPIN_ONLY::SEG2::CPIN::SEG_DIAG,  0x0100,0,true);
		cpi2->registerStatusItem("Seg2_TC1Dmy1", Core::HwStatus::Info, CPIN_ONLY::SEG2::CPIN::SEG_DIAG,  0x0200,0,true);
		cpi2->registerStatusItem("Seg2_TC1Dmy2", Core::HwStatus::Info, CPIN_ONLY::SEG2::CPIN::SEG_DIAG,  0x0400,0,true);
		cpi2->registerStatusItem("Seg2_TC1Dmy3", Core::HwStatus::Info, CPIN_ONLY::SEG2::CPIN::SEG_DIAG,  0x0800,0,true);
		cpi2->registerStatusItem("Seg2_TC1Dmy4", Core::HwStatus::Info, CPIN_ONLY::SEG2::CPIN::SEG_DIAG,  0x1000,0,true);
		cpi2->registerStatusItem("Seg2_TC1Dmy5", Core::HwStatus::Info, CPIN_ONLY::SEG2::CPIN::SEG_DIAG,  0x2000,0,true);
		cpi2->registerStatusItem("Seg2_TC1Dmy6", Core::HwStatus::Info, CPIN_ONLY::SEG2::CPIN::SEG_DIAG,  0x4000,0,true);
		cpi2->registerStatusItem("Seg2_TC1Dmy7", Core::HwStatus::Info, CPIN_ONLY::SEG2::CPIN::SEG_DIAG,  0x8000,0,true);
		//cpi2->registerStatusItem("Seg2_TC2Dmy0", Core::HwStatus::Info, CPIN_ONLY::SEG2::CPIN::FPGA_DIAG, 0x0100,0,true);
		//cpi2->registerStatusItem("Seg2_TC2Dmy1", Core::HwStatus::Info, CPIN_ONLY::SEG2::CPIN::FPGA_DIAG, 0x0200,0,true);
		//cpi2->registerStatusItem("Seg2_TC2Dmy2", Core::HwStatus::Info, CPIN_ONLY::SEG2::CPIN::FPGA_DIAG, 0x0400,0,true);
		//cpi2->registerStatusItem("Seg2_TC2Dmy3", Core::HwStatus::Info, CPIN_ONLY::SEG2::CPIN::FPGA_DIAG, 0x0800,0,true);
		seg0Reg.write(CPIN_ONLY::SEG0::CPIN::ITR_CTL, 0xa0);
		cpi2->setupStatusPoller( true, seg2Reg, seg0Reg, true);

		seg2Reg.write(CPIN_ONLY::SEG2::CPIN::SEG_STATL, 4);
		s3Time.tag();
		seg2Reg.write(CPIN_ONLY::SEG2::CPIN::SEG_DIAG, 0xab00);
		stat3a = cpi2->getMirroredStatus();
		b3Time.tag();
		tag3a = seg2Reg.getTag(4000);
		c3Time.tag();
		tag3b = seg2Reg.getTag(0);
		stat3b = cpi2->getMirroredStatus();
		Cosmos::MicroSecDelay::wait(tag3b.get());
		seg2Reg.write(CPIN_ONLY::SEG2::CPIN::SEG_DIAG, 0x9100);
		stat3c = cpi2->getMirroredStatus();
		Cosmos::MicroSecDelay::wait(tag3a.get());
		stat3e = cpi2->getMirroredStatus();
		e3Time.tag();
		seg2Reg.write(CPIN_ONLY::SEG2::CPIN::SEG_STATL, 5);
		seg2Reg.write(CPIN_ONLY::SEG2::CPIN::SEG_DIAG,  0xff00);
		//seg2Reg.write(CPIN_ONLY::SEG2::CPIN::FPGA_DIAG, 0xff00);
		x3Time.tag();
		for(int i(1000); ((stat3j = cpi2->getMirroredStatus()) == stat3e) && (--i > 0); );
		y3Time.tag();
		for(int i(1000); ((stat3k = cpi2->getMirroredStatus()) == stat3j) && (--i > 0); );
		z3Time.tag();
	}

	std::cout<<"Seg0 test: 0x"<<std::hex<<stat0a<<std::dec<<"            "
			 <<"  "<<Cosmos::SecondsValue(b0Time.time(s0Time))<<std::endl
			 <<"           0x"<<std::hex<<stat0b<<std::dec<<" Delay=  0mS"
			 <<"  "<<Cosmos::SecondsValue(c0Time.time(b0Time))<<std::endl
			 <<"           0x"<<std::hex<<stat0e<<std::dec
			 <<" "<<Cosmos::SecondsValue(e0Time.time(s0Time))<<std::endl
			 <<std::endl;
	std::cout<<"Segx0test: 0x"<<std::hex<<statx0a<<std::dec<<"            "
			 <<"  "<<Cosmos::SecondsValue(bx0Time.time(sx0Time))<<std::endl
			 <<"           0x"<<std::hex<<statx0b<<std::dec<<" Delay=  0mS"
			 <<"  "<<Cosmos::SecondsValue(cx0Time.time(bx0Time))<<std::endl
			 <<"           0x"<<std::hex<<statx0e<<std::dec
			 <<" "<<Cosmos::SecondsValue(ex0Time.time(sx0Time))<<std::endl
			 <<std::endl;
	std::cout<<"Seg1 test: 0x"<<std::hex<<stat1a<<std::dec<<"            "
			 <<"  "<<Cosmos::SecondsValue(b1Time.time(s1Time))<<std::endl
			 <<"           0x"<<std::hex<<stat1b<<std::dec<<" Delay= 20mS"
			 <<"  "<<Cosmos::SecondsValue(c1Time.time(b1Time))<<std::endl
			 <<"           0x"<<std::hex<<stat1c<<", Tag0x "<<tval1a<<" /  "<<tval1b<<std::dec<<std::endl
			 <<"           0x"<<std::hex<<stat1e<<std::dec
			 <<" "<<Cosmos::SecondsValue(e1Time.time(s1Time))<<std::endl
			 <<std::endl;
	std::cout<<"Segx1test: 0x"<<std::hex<<statx1a<<std::dec<<"            "
			 <<"  "<<Cosmos::SecondsValue(bx1Time.time(sx1Time))<<std::endl
			 <<"           0x"<<std::hex<<statx1b<<std::dec<<" Delay= 20mS"
			 <<"  "<<Cosmos::SecondsValue(cx1Time.time(bx1Time))<<std::endl
			 <<"           0x"<<std::hex<<statx1c<<", Tag0x "<<tvalx1a<<" /  "<<tvalx1b<<std::dec<<std::endl
			 <<"           0x"<<std::hex<<statx1e<<std::dec
			 <<" "<<Cosmos::SecondsValue(ex1Time.time(sx1Time))<<std::endl
			 <<std::endl;

	if (cpi2) {
		std::cout<<"Seg2 test: 0x"<<std::hex<<stat2a<<std::dec<<"            "
				 <<"  "<<Cosmos::SecondsValue(b2Time.time(s2Time))<<std::endl
				 <<"           0x"<<std::hex<<stat2b<<std::dec<<" Delay=  4mS"
				 <<"  "<<Cosmos::SecondsValue(c2Time.time(b2Time))<<std::endl
				 <<"           0x"<<std::hex<<stat2c<<", Tag0x "<<tval2a<<" /  "<<tval2b<<std::dec<<std::endl
				 <<"           0x"<<std::hex<<stat2e<<std::dec
				 <<" "<<Cosmos::SecondsValue(e2Time.time(s2Time))<<std::endl
				 <<std::endl;
		Cosmos::ulong64 stat3z = cpi2->getMirroredStatus();
		std::cout<<"Seg2b test: 0x"<<std::hex<<stat3a<<std::dec<<"            "
				 <<"  "<<Cosmos::SecondsValue(b3Time.time(s3Time))<<std::endl
				 <<"            0x"<<std::hex<<stat3b<<std::dec<<" Delay=  4mS"
				 <<"  "<<Cosmos::SecondsValue(c3Time.time(b3Time))<<std::endl
				 <<"            0x"<<std::hex<<stat3c<<std::dec<<std::endl
				 <<"            0x"<<std::hex<<stat3e<<std::dec
				 <<" "<<Cosmos::SecondsValue(e3Time.time(s3Time))<<std::endl
				 <<"            0x"<<std::hex<<stat3j<<std::dec
				 <<" "<<Cosmos::SecondsValue(y3Time.time(x3Time))<<std::endl
				 <<"            0x"<<std::hex<<stat3k<<std::dec
				 <<" "<<Cosmos::SecondsValue(z3Time.time(y3Time))<<std::endl
				 <<"            0x"<<std::hex<<stat3z<<std::dec<<std::endl
				 <<std::endl;
	}
	return !err;
}

bool DbusValidation::Test_EepAccess(Core::HWContext &hwc, const std::string &name)
{
	Core::Eeprom &tstEep((name == "CalStore")
						 ?hwc.getResource().getInstrument().getCalStorage()
						 :hwc.getResource().getInstrument().getEeprom(name));
	bool err(false);
	std::cout << std::endl;
	std::cout <<"Testing "<<tstEep.getName()<<" access & speed"<<std::endl;

	Cosmos::CapArea::Pointer seg1Cap(getDmaControlCap(hwc.getResource(), "seg1"));
	std::string ovSaved;
	seg1Cap->getS("CAP.CPI.RegBus.OverRide",ovSaved);
	if (useDma) seg1Cap->setS("CAP.CPI.RegBus.Enable",  "RDMA,WDMA,SDMA,ADMA,W64,R64");
	else        seg1Cap->setS("CAP.CPI.RegBus.OverRide","RDMA,WDMA,SDMA,ADMA");

	std::string ovState;
	seg1Cap->getS("CAP.CPI.RegBus.OverRide",ovState);
	std::cout<<" Pattern load/verify, OverRide state: "<<ovState<<std::endl;

	for(unsigned int i(0); i < patList.size(); ++i) {
		int patId(patList[i]);
		Cosmos::ArrayOfInt buf1;
		makePat(patId,tstEep,buf1);
		err |= writeEep(patId,tstEep,hwc,buf1);
		err |= verifyEep(patId,tstEep,hwc,buf1);
	}

	seg1Cap->setS("CAP.CPI.RegBus.OverRide",ovSaved);

	return !err;
}

//-----------------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//- Begin of Read capture with threaded support. ------------------------------
#include "cosmlib/thread_support/FutureData.h"

namespace {
	class ThreadableSegTester { 
		int _mode;
		int _dly;
		Cosmos::ArrayOfInt _writeBuf;

		class SegReader : public Cosmos::FutureData { // REM this is a managed object.
			const ThreadableSegTester &_parent;
			Core::RegisterBus &_rbus;

			Cosmos::ArrayOfInt _readBuf;

			Cosmos::CpuTickTime _trigTime; 
			Cosmos::CpuTickTime _wakeTime;
			Cosmos::CpuTickTime _doneTime;
			Cosmos::CpuTickTime _dectTime;
			Cosmos::BasicThread::ThreadHandle _thrdId;

			virtual ~SegReader() { } // Only deleteable by base-class destroy method.
		public:
			SegReader(const ThreadableSegTester &p, Core::RegisterBus &b): 
				_parent(p), _rbus(b), 
				_trigTime(0), _wakeTime(0), _doneTime(0), _dectTime(0) { 
			}

			Core::RegisterBus &regBus() const { return _rbus; }

			const Cosmos::CpuTickTime &getTrigTime() const { return _trigTime; }
			const Cosmos::CpuTickTime &getWakeTime() const { return _wakeTime; }
			const Cosmos::CpuTickTime &getDoneTime() const { return _doneTime; }
			const Cosmos::CpuTickTime &getDectTime() const { return _dectTime; }
			Cosmos::BasicThread::ThreadHandle getExecTid() const { return _thrdId; }

			virtual void reinitialize(int rsz) {
				_trigTime=0; _wakeTime=0; _doneTime=0; _dectTime=0;
				if ((rsz > 0) && (rsz != _readBuf.size())) _readBuf.resize(rsz);
				FutureData::reinitialize();
			}

			virtual void triggerExecution() {
				_trigTime.tag();
				FutureData::triggerExecution();
			}
			virtual bool waitForDone(Cosmos::MicroSecDelay &tOut) {
				if (!FutureData::waitForDone(tOut)) return false;
				if (!_dectTime.count()) _dectTime.tag(); // Mark time done first detected.
				return false;
			}

			//***********************************************************************
			void DoTest() {
				Core::HwAccess reg;
				reg.setRegisterBus(_rbus);
				if      (_parent._mode == 0) reg.dmaWrite(CPIN_ONLY::SEG1::CPIN::SEG_LFSR, _parent._writeBuf);
				else if (_parent._mode == 1) {
					for(int x(0), z(_parent._writeBuf.size()); x < z; ++x)
						reg.write(CPIN_ONLY::SEG1::CPIN::SEG_LFSR, _parent._writeBuf[x]);
				}
				else if (_parent._mode == 2) reg.dmaRead(CPIN_ONLY::SEG1::CPIN::SEG_LFSR, _readBuf);
				else if (_parent._mode == 3) {
					for(int x(0), z(_readBuf.size()); x < z; ++x)
						_readBuf[x] = reg.read(CPIN_ONLY::SEG1::CPIN::SEG_LFSR);
				}
				else if (_parent._mode == 4) {
					if (_parent._writeBuf.size() > 0)
						reg.dmaWrite(CPIN_ONLY::SEG1::CPIN::SEG_LFSR, _parent._writeBuf);
					reg.waitForTag(reg.getTag(_parent._dly));
				} 
				else 
					Cosmos::MicroSecDelay::wait(_parent._dly);
			}
		private:
			void UserCode() {
				_wakeTime.tag();
				_thrdId = pthread_self();
				DoTest();
				_doneTime.tag();
			}
			// End of threading code.
			//***********************************************************************
			// Disallow copies of any kind.
			SegReader(const SegReader&);
			SegReader &operator=(const SegReader&);
		};
		typedef Cosmos::ManagedObjectMap<int, SegReader> ThreadTable;
		ThreadTable _tTbl;

	public:
		struct Stats {
			int mode;
			double initTim;
			double serExec;
			double parExec;
			double minWake;
			double maxWake;
			double minExec;
			double maxExec;
			std::set<unsigned int> tids;
			//------
			void print(std::ostream &ostr, int rid=-1, const char *name=0) {
				if (rid >= 0) ostr<<"Run["<<std::setw(2)<<rid<<"]:";
				if (name != 0) ostr<<std::setw(7)<<name<<":";
				ostr<<"TestMode:";
				switch(mode) {
				case 0: ostr<<"DmaWr"; break;
				case 1: ostr<<"PioWr"; break;
				case 2: ostr<<"DmaRd"; break;
				case 3: ostr<<"PioRd"; break;
				case 4: ostr<<"dTag "; break;
				case 5: ostr<<"uDly "; break;
				default: ostr<<"Unknw"; break;
				}
				ostr<<" Wake="<<Cosmos::SecondsValue(minWake)<<" / "<<Cosmos::SecondsValue(maxWake)
					<<" Exec="<<Cosmos::SecondsValue(minExec)<<" / "<<Cosmos::SecondsValue(maxExec)
					<<" TotalTime="<<Cosmos::SecondsValue(parExec)
					<<" ("<<Cosmos::SecondsValue(initTim)
					<<") on "<<tids.size()<<" threads"
					<<" SerialTime="<<Cosmos::SecondsValue(serExec)
					<<std::endl;
			}
		};
		struct SeqState {
			enum ctype { None, Trig, Assign, Wake, Done, Detect } _code; 
			void * _dataId;
			Cosmos::BasicThread::ThreadHandle _threadId;
			SeqState(): _code(None), _dataId(0), _threadId(0) {}
			SeqState(enum ctype c, void *d, Cosmos::BasicThread::ThreadHandle t):
				_code(c), _dataId(d), _threadId(t) {}
		};
		typedef std::map<Cosmos::CpuTickTime::RawTickVal, std::vector<SeqState> > TimeTable;

		//-------------------------------------------------------------------------
		ThreadableSegTester():
			_mode(-1), _dly(0) {
		}
		~ThreadableSegTester() { }

		int numSegs() const { return _tTbl.size(); }

		void addSeg(Core::RegisterBus &rbus) {
			_tTbl.insert(rbus.getUid(), new SegReader(*this, rbus));
		}

		void doTest(int mode, int dly, int wsz, int rsz, Stats &stats, TimeTable *ttbl=0) {
			Cosmos::CpuTickTime initTime;

			if ((wsz > 0) && (wsz != _writeBuf.size())) {
				_writeBuf.resize(wsz);				
				for(int x(0); x<wsz; ++x) _writeBuf[x] = x;
			}
			if (dly > 0)  _dly = dly;
			if (mode >= 0) _mode = mode;

			for(ThreadTable::const_iterator itr(_tTbl.begin()), etr(_tTbl.end()); itr != etr; ++itr)
				itr->second->reinitialize(rsz);

			Cosmos::CpuTickTime kickTime;

			Cosmos::FutureData::ThreadPool::Reserve(_tTbl.size());
			for(ThreadTable::const_iterator itr(_tTbl.begin()), etr(_tTbl.end()); itr != etr; ++itr)
				itr->second->triggerExecution();

			// For each card wait for done, using 5sec as an arbitrary timeout value.
			//  NOTE this is read data so is only dependent on data size, 5 sec is way overkill.
			//  Use reverse iteration from triggering to optimize thread handling.
			Cosmos::MicroSecDelay timOut(5000000);
			for(ThreadTable::const_reverse_iterator itr(_tTbl.rbegin()), etr(_tTbl.rend()); itr != etr; ++itr)
				//for(ThreadTable::const_iterator itr(_tTbl.begin()), etr(_tTbl.end()); itr != etr; ++itr)
				itr->second->waitForDone(timOut);

			Cosmos::CpuTickTime doneTime;

			for(ThreadTable::const_iterator itr(_tTbl.begin()), etr(_tTbl.end()); itr != etr; ++itr)
				itr->second->DoTest();

			Cosmos::CpuTickTime serialTime;

			// For each card see if there is an error and process it.
			//  An exception has precidence over a timeout.
			SegReader *tOutSeg(0);
			SegReader *exceptionSeg(0);
			for(ThreadTable::const_iterator itr(_tTbl.begin()), etr(_tTbl.end()); itr != etr; ++itr) {
				if (!itr->second->isDone()) {
					tOutSeg = itr->second; // For timeout, setSegBus.
					itr->second->kill(); // Timeout, kill thread to trigger shutdown.
				}
				else if (itr->second->hasException())
					exceptionSeg = itr->second; // Last card with exception is fine.
			}

			if (exceptionSeg) { // Exceptions take precidence over timeouts.
				if (exceptionSeg->getBaseException() != 0) {
					std::cout<<"Recieved Cosm-exception: "<<exceptionSeg->regBus().getName()
							 <<exceptionSeg->getBaseException()->what()<<std::endl;
				}
				else if (!exceptionSeg->getStdExceptionString().empty()) {
					std::cout<<"Recieved std::exception: "<<exceptionSeg->regBus().getName()
							 <<exceptionSeg->getStdExceptionString().c_str()<<std::endl;
				}
				else
					std::cout<<"Recieved unknown exception: "<<exceptionSeg->regBus().getName()<<std::endl;
			}
			else if (tOutSeg) 
				std::cout<<"Detected time on: "<<tOutSeg->regBus().getName()<<std::endl;

			// Process stats;
			stats.mode    = _mode;
			stats.initTim = kickTime.time(initTime);
			stats.parExec = doneTime.time(kickTime);
			stats.serExec = serialTime.time(doneTime);
			stats.minWake = stats.parExec;
			stats.maxWake = 0;
			stats.minExec = stats.parExec;
			stats.maxExec = 0;

			for(ThreadTable::const_iterator itr(_tTbl.begin()), etr(_tTbl.end()); itr != etr; ++itr) {
				SegReader &rdr(*itr->second);
				stats.tids.insert(rdr.getExecTid());
				double wtime(rdr.getWakeTime().time(rdr.getTrigTime()));
				double etime(rdr.getDoneTime().time(rdr.getWakeTime()));
				if (wtime < stats.minWake) stats.minWake = wtime;
				if (wtime > stats.maxWake) stats.maxWake = wtime;
				if (etime < stats.minExec) stats.minExec = etime;
				if (etime > stats.maxExec) stats.maxExec = etime;

				Cosmos::BasicThread::ThreadHandle tid(Cosmos::BasicThread::getCurrentThreadId());
				if (ttbl) {
					(*ttbl)[rdr.getTrigTime().count()].push_back(SeqState(SeqState::Trig,   &rdr, tid));
					(*ttbl)[rdr.getWakeTime().count()].push_back(SeqState(SeqState::Wake,   &rdr, rdr.getExecTid()));
					(*ttbl)[rdr.getDoneTime().count()].push_back(SeqState(SeqState::Done,   &rdr, rdr.getExecTid()));
					(*ttbl)[rdr.getDectTime().count()].push_back(SeqState(SeqState::Detect, &rdr, tid));
				}
			}
		}

	private: // Disallow copies of any kind.
		ThreadableSegTester(const ThreadableSegTester&);
		ThreadableSegTester &operator=(const ThreadableSegTester&);
	};

	typedef std::map<void*, std::string> IdTbl;
	typedef std::map<Cosmos::BasicThread::ThreadHandle, std::string> IidTbl;
	void makeIds(IdTbl &ids) {
		int b2(ids.size() > 26);
		int i(0);
		for(IdTbl::iterator itr(ids.begin()), etr(ids.end()); itr != etr; ++itr, ++i) {
			itr->second += 'A' + (i % 26);
			if (b2) itr->second += 'A' + (i / 26);
		}
	}
	void makeIds(IidTbl &ids) {
		int b2(ids.size() > 26);
		int i(0);
		for(IidTbl::iterator itr(ids.begin()), etr(ids.end()); itr != etr; ++itr, ++i) {
			itr->second += 'A' + (i % 26);
			if (b2) itr->second += 'A' + (i / 26);
		}
	}
	void traceTime(const ThreadableSegTester::TimeTable &ttbl) {
		IdTbl idTbl;
		for(ThreadableSegTester::TimeTable::const_iterator itr(ttbl.begin()), etr(ttbl.end()); itr != etr; ++itr) 
			for(int x(0); x < itr->second.size(); ++x)
				idTbl[itr->second[x]._dataId] = ""; // Assure all elements exist and init to empty.
		makeIds(idTbl);

		Cosmos::CpuTickTime::RawTickVal ptime(0);
		for(ThreadableSegTester::TimeTable::const_iterator itr(ttbl.begin()), etr(ttbl.end());
			itr != etr; ++itr) {
			if (ptime == 0) ptime = itr->first;
			double dtime((itr->first - ptime)/Cosmos::CpuTickTime::getTickRate());
			for(int x(0); x < itr->second.size(); ++x, dtime = 0) 
				std::cout<<" "<<itr->second[x]._threadId
						 <<" "<<idTbl[itr->second[x]._dataId]<<itr->second[x]._code
						 <<" "<<Cosmos::SecondsValue(dtime)
						 <<std::endl;
		}
	}
	struct StateTime {
		int _code; 
		void *_dataId;
		Cosmos::BasicThread::ThreadHandle _threadId;
		Cosmos::CpuTickTime::RawTickVal _raw;
		StateTime(int c, void *d, Cosmos::CpuTickTime::RawTickVal r, Cosmos::BasicThread::ThreadHandle t):
			_code(c), _dataId(d), _threadId(t), _raw(r) {}
	};
	typedef std::map<Cosmos::BasicThread::ThreadHandle, std::vector<StateTime> > SeqTTbl;
	void traceThread(const ThreadableSegTester::TimeTable &ttbl) {
		IdTbl idTbl;
		SeqTTbl seqTbl;
		Cosmos::CpuTickTime::RawTickVal ftime(0);
		for(ThreadableSegTester::TimeTable::const_iterator itr(ttbl.begin()), etr(ttbl.end());
			itr != etr; ++itr) {
			if (!ftime) ftime = itr->first;
			for(int x(0); x < itr->second.size(); ++x) {
				idTbl[itr->second[x]._dataId] = ""; // Assure all elements exist and init to empty.
				seqTbl[itr->second[x]._threadId].push_back
					(StateTime(itr->second[x]._code, itr->second[x]._dataId, 
							   itr->first, itr->second[x]._threadId));
			}
		}
		makeIds(idTbl);
		for(SeqTTbl::const_iterator itr(seqTbl.begin()), etr(seqTbl.end()); itr != etr; ++itr) {
			Cosmos::CpuTickTime::RawTickVal ptime(ftime);
			std::cout<<" Thread"<<(void*)itr->first;
			for(int x(0); x<itr->second.size(); ++x) {
				const StateTime &sTime(itr->second[x]);
				std::cout<<" "<<idTbl[sTime._dataId]<<sTime._code
						 <<"="<<Cosmos::SecondsValue((sTime._raw-ptime)/Cosmos::CpuTickTime::getTickRate());
				ptime = sTime._raw;
			}
			std::cout<<std::endl;
		}
	}
	
	typedef std::map<void*, StateTime > DatTTbl;
	typedef std::map<unsigned int, DatTTbl > SeqDTbl;
	void traceStep(const ThreadableSegTester::TimeTable &ttbl) {
		IdTbl idTbl;
		IidTbl tdTbl;
		SeqDTbl seqTbl;
		Cosmos::CpuTickTime::RawTickVal ftime(0);
		for(ThreadableSegTester::TimeTable::const_iterator itr(ttbl.begin()), etr(ttbl.end());
			itr != etr; ++itr) {
			if (!ftime) ftime = itr->first;
			for(int x(0); x < itr->second.size(); ++x) {
				idTbl[itr->second[x]._dataId] = ""; // Assure all elements exist and init to empty.
				tdTbl[itr->second[x]._threadId] = "t"; // Assure all elements exist and init to empty.
				seqTbl[itr->second[x]._code].insert
					(DatTTbl::value_type(itr->second[x]._dataId,
										 StateTime(itr->second[x]._code, itr->second[x]._dataId, 
												   itr->first, itr->second[x]._threadId)));
			}
		}
		makeIds(idTbl);
		makeIds(tdTbl);
		for(SeqDTbl::const_iterator itr(seqTbl.begin()), etr(seqTbl.end()), ftr(seqTbl.end()); 
			itr != etr; ftr = itr, ++itr) {
			switch(itr->first) {
			case ThreadableSegTester::SeqState::Trig:   std::cout<<" Trigger:"; break;
			case ThreadableSegTester::SeqState::Assign: std::cout<<" Assign :"; break;
			case ThreadableSegTester::SeqState::Wake:   std::cout<<" Run    :"; break;
			case ThreadableSegTester::SeqState::Done:   std::cout<<" Done   :"; break;
			case ThreadableSegTester::SeqState::Detect: std::cout<<" Detect :"; break;
			default:                                    std::cout<<" Unknown:"; break;
			}
			for(DatTTbl::const_iterator dtr(itr->second.begin()), gtr(itr->second.end()); dtr != gtr; ++dtr) {
				const StateTime &sTime(dtr->second);
				double rdelta(sTime._raw);
				if (ftr == etr) rdelta -= ftime;
				else {
					DatTTbl::const_iterator htr(ftr->second.find(dtr->first));
					if (htr != gtr) rdelta -= htr->second._raw;
				}
				std::cout<<" "<<idTbl[sTime._dataId]
						 <<"/"<<tdTbl[sTime._threadId]
						 <<"="<<Cosmos::SecondsValue(rdelta/Cosmos::CpuTickTime::getTickRate());
			}
			std::cout<<std::endl;
			if (itr->first == ThreadableSegTester::SeqState::Wake) {
				std::cout<<"  Start==";
				for(DatTTbl::const_iterator dtr(itr->second.begin()), gtr(itr->second.end()); dtr != gtr; ++dtr)
					std::cout<<"      "
							 <<Cosmos::SecondsValue((dtr->second._raw - ftime)/Cosmos::CpuTickTime::getTickRate());
				std::cout<<std::endl;
			}
		}
	}
}

bool DbusValidation::Test_ThreadPerfA(Core::HWContext &hwc)
{
	const Core::Resource &perfRsrc(hwc.getResource());
	Core::Register &reg(hwc.getRegister());
	bool err(false);

	std::cout << std::endl;
	std::cout <<"Thread performance testing with Rsrc: "<<perfRsrc<<std::endl;

	Cosmos::CpuTickTime loadTime;
	ThreadableSegTester tTesterA;
	ThreadableSegTester tTesterB;
	ThreadableSegTester tTesterC;

	for(Core::SegmentRsrcIter sitr(perfRsrc); !sitr.atEnd(); ++sitr) {
		Core::HWContext::ResourcePusher p(hwc, *sitr);
		Core::RegisterBus &rbus(sitr.getRegisterBus());
		bool hasLfsr(rbus.getRegisterTable().findReg("SEG_LFSR"));
		//std::cout<<" Seg:"<<rbus.getName()<<" lfsrStat="<<hasLfsr<<std::endl;
		if (hasLfsr) {
			tTesterA.addSeg(rbus);
			tTesterB.addSeg(rbus);
			tTesterC.addSeg(rbus);
		}
	}

	std::vector<ThreadableSegTester::Stats> stats;

	Cosmos::CpuTickTime kickTime;
	//------------------------------------ First pass to init data.

	stats.push_back(ThreadableSegTester::Stats());
	tTesterA.doTest(0,0,0x40000,0,stats.back()); // 256K dmaWrite.

	stats.push_back(ThreadableSegTester::Stats());
	tTesterB.doTest(2,0,0,0x8000,stats.back());  // 32k dmaRead

	stats.push_back(ThreadableSegTester::Stats());
	tTesterC.doTest(4,500,0,0,stats.back());     // 500us TagDelay

	//------------------------------------
	int dmaWrIdx(stats.size());	
	stats.push_back(ThreadableSegTester::Stats());
	ThreadableSegTester::TimeTable dmaWrTrace;
	tTesterA.doTest(0,0,0,0,stats.back(), &dmaWrTrace); // dma write

	int dmaRdIdx(stats.size());	
	stats.push_back(ThreadableSegTester::Stats());
	ThreadableSegTester::TimeTable dmaRdTrace;
	tTesterB.doTest(2,0,0,0,stats.back(), &dmaRdTrace); // dma read

	int dTagIdx(stats.size());	
	stats.push_back(ThreadableSegTester::Stats());
	ThreadableSegTester::TimeTable dTagTrace;
	tTesterC.doTest(4,0,0,0,stats.back(), &dTagTrace); // tag delay

	int pioWrIdx(stats.size());	
	stats.push_back(ThreadableSegTester::Stats());
	ThreadableSegTester::TimeTable pioWrTrace;
	tTesterA.doTest(1,0,0,0,stats.back(), &pioWrTrace); // pio write

	int pioRdIdx(stats.size());	
	stats.push_back(ThreadableSegTester::Stats());
	ThreadableSegTester::TimeTable pioRdTrace;
	tTesterB.doTest(3,0,0,0,stats.back(), &pioRdTrace); // pio read

	int uDlyIdx(stats.size());	
	stats.push_back(ThreadableSegTester::Stats());
	ThreadableSegTester::TimeTable uDlyTrace;
	tTesterC.doTest(5,0,0,0,stats.back(), &uDlyTrace); // MicroSec delay

	//------------------------------------
	stats.push_back(ThreadableSegTester::Stats());
	tTesterA.doTest(0,0,0x40000,0,stats.back()); // 256K dmaWrite.
	stats.push_back(ThreadableSegTester::Stats());
	tTesterB.doTest(0,0,0x40000,0,stats.back()); // 256K dmaWrite.
	stats.push_back(ThreadableSegTester::Stats());
	tTesterC.doTest(0,0,0x40000,0,stats.back()); // 256K dmaWrite.
	//------------------------------------
	stats.push_back(ThreadableSegTester::Stats());
	tTesterA.doTest(1,0,0,0,stats.back()); // 256K pioWrite.
	stats.push_back(ThreadableSegTester::Stats());
	tTesterB.doTest(1,0,0,0,stats.back()); // 256K pioWrite.
	stats.push_back(ThreadableSegTester::Stats());
	tTesterC.doTest(1,0,0,0,stats.back()); // 256K pioWrite.
	//------------------------------------
	stats.push_back(ThreadableSegTester::Stats());
	tTesterA.doTest(2,0,0,0x8000,stats.back());  // 32k dmaRead
	stats.push_back(ThreadableSegTester::Stats());
	tTesterB.doTest(2,0,0,0x8000,stats.back());  // 32k dmaRead
	stats.push_back(ThreadableSegTester::Stats());
	tTesterC.doTest(2,0,0,0x8000,stats.back());  // 32k dmaRead
	//------------------------------------
	stats.push_back(ThreadableSegTester::Stats());
	tTesterA.doTest(3,0,0,0,stats.back());  // 32k pioRead
	stats.push_back(ThreadableSegTester::Stats());
	tTesterB.doTest(3,0,0,0,stats.back());  // 32k pioRead
	stats.push_back(ThreadableSegTester::Stats());
	tTesterC.doTest(3,0,0,0,stats.back());  // 32k pioRead
	//------------------------------------
	stats.push_back(ThreadableSegTester::Stats());
	tTesterA.doTest(4,500,0,0,stats.back());     // 500us TagDelay
	stats.push_back(ThreadableSegTester::Stats());
	tTesterB.doTest(4,500,0,0,stats.back());     // 500us TagDelay
	stats.push_back(ThreadableSegTester::Stats());
	tTesterC.doTest(4,500,0,0,stats.back());     // 500us TagDelay
	//------------------------------------
	stats.push_back(ThreadableSegTester::Stats());
	tTesterA.doTest(5,0,0,0,stats.back());     // 500us MicroSec
	stats.push_back(ThreadableSegTester::Stats());
	tTesterB.doTest(5,0,0,0,stats.back());     // 500us MicroSec
	stats.push_back(ThreadableSegTester::Stats());
	tTesterC.doTest(5,0,0,0,stats.back());     // 500us MicroSec
	//------------------------------------

	ThreadableSegTester smWrite;
	ThreadableSegTester smWrDelay;
	ThreadableSegTester smUsDelay;
	for(Core::SegmentRsrcIter sitr(perfRsrc); !sitr.atEnd(); ++sitr) {
		Core::HWContext::ResourcePusher p(hwc, *sitr);
		Core::RegisterBus &rbus(sitr.getRegisterBus());
		bool hasLfsr(rbus.getRegisterTable().findReg("SEG_LFSR"));
		//std::cout<<" Seg:"<<rbus.getName()<<" lfsrStat="<<hasLfsr<<std::endl;
		if (hasLfsr) {
			smWrite.addSeg(rbus);
			smWrDelay.addSeg(rbus);
			smUsDelay.addSeg(rbus);
		}
	}

	ThreadableSegTester::Stats smWrStats;
	ThreadableSegTester::TimeTable smWrTrace;
	smWrite.doTest(1,0,20,0,smWrStats, &smWrTrace); // 20 register pio write.

	ThreadableSegTester::Stats smWDlyStats;
	ThreadableSegTester::TimeTable smWDlyTrace;
	smWrDelay.doTest(4,50,10,0,smWDlyStats, &smWDlyTrace); // 10 writes + 50us tagDly.

	ThreadableSegTester::Stats smUDlyStats;
	ThreadableSegTester::TimeTable smUDlyTrace;
	smUsDelay.doTest(5,50,0,0,smUDlyStats, &smUDlyTrace); // 50us usDelay.

	//------------------------------------
	Cosmos::CpuTickTime doneTime;

	ThreadableSegTester::Stats allStats;
	typedef std::map<int, ThreadableSegTester::Stats> ModeStats;
	ModeStats modeStats;
	for(int x(0); x < stats.size(); ++x) {
		const ThreadableSegTester::Stats &stat(stats[x]);
		if (!modeStats.count(stat.mode)) 
			modeStats[stat.mode] = stat;
		else {
			ThreadableSegTester::Stats &mstat(modeStats[stat.mode]);
			if (mstat.serExec < stat.serExec) mstat.serExec = stat.serExec;
			if (mstat.parExec < stat.parExec) mstat.parExec = stat.parExec;
			if (mstat.minExec > stat.minExec) mstat.minExec = stat.minExec;
			if (mstat.maxExec < stat.maxExec) mstat.maxExec = stat.maxExec;
			if (mstat.minWake < stat.minWake) mstat.minWake = stat.minWake;
			if (mstat.maxWake < stat.maxWake) mstat.maxWake = stat.maxWake;
			mstat.tids.insert(stat.tids.begin(), stat.tids.end());
		}
		allStats.tids.insert(stat.tids.begin(), stat.tids.end());
	}

	std::cout<<" ThreadTest, loadTime="<<Cosmos::SecondsValue(kickTime.time(loadTime))
			 <<", kickTime="<<Cosmos::SecondsValue(doneTime.time(kickTime))
			 <<", numSegs="<<tTesterA.numSegs()
			 <<", numThreads="<<allStats.tids.size()
			 <<", numTests="<<stats.size()
			 <<", numModes="<<modeStats.size()
			 <<std::endl;

	for(ModeStats::iterator itr(modeStats.begin()); itr != modeStats.end(); ++itr)
		itr->second.print(std::cout);

	for(int x(0); x < stats.size(); ++x)
		stats[x].print(std::cout, x);

	if((tperfLog & 0x04) && (tperfLog & 0x0b)) {
		std::cout<<"\nDma Wr access trace::"<<dmaWrTrace.size()<<" entries"<<std::endl;
		stats[dmaWrIdx].print(std::cout);
		if(tperfLog & 0x08) traceTime(dmaWrTrace);
		if(tperfLog & 0x02) traceThread(dmaWrTrace);
		if(tperfLog & 0x01) traceStep(dmaWrTrace);

		std::cout<<"\nPio Wr access trace:: "<<pioWrTrace.size()<<" entries"<<std::endl;
		stats[pioWrIdx].print(std::cout);
		if(tperfLog & 0x08) traceTime(pioWrTrace);
		if(tperfLog & 0x02) traceThread(pioWrTrace);
		if(tperfLog & 0x01) traceStep(pioWrTrace);

		std::cout<<"\nDma Rd access trace::"<<dmaRdTrace.size()<<" entries"<<std::endl;
		stats[dmaRdIdx].print(std::cout);
		if(tperfLog & 0x08) traceTime(dmaRdTrace);
		if(tperfLog & 0x02) traceThread(dmaRdTrace);
		if(tperfLog & 0x01) traceStep(dmaRdTrace);

		std::cout<<"\nPio Rd access trace::"<<pioRdTrace.size()<<" entries"<<std::endl;
		stats[pioRdIdx].print(std::cout);
		if(tperfLog & 0x08) traceTime(pioRdTrace);
		if(tperfLog & 0x02) traceThread(pioRdTrace);
		if(tperfLog & 0x01) traceStep(pioRdTrace);

		std::cout<<"\nSeg dly access trace::"<<dTagTrace.size()<<" entries"<<std::endl;
		stats[dTagIdx].print(std::cout);
		if(tperfLog & 0x08) traceTime(dTagTrace);
		if(tperfLog & 0x02) traceThread(dTagTrace);
		if(tperfLog & 0x01) traceStep(dTagTrace);

		std::cout<<"\nMicrdly access trace::"<<uDlyTrace.size()<<" entries"<<std::endl;
		stats[uDlyIdx].print(std::cout);
		if(tperfLog & 0x08) traceTime(uDlyTrace);
		if(tperfLog & 0x02) traceThread(uDlyTrace);
		if(tperfLog & 0x01) traceStep(uDlyTrace);
	}

	if (tperfLog & 0x0b) std::cout<<"\nSmall Wr access trace:: "<<smWrTrace.size()<<" entries"<<std::endl;
	smWrStats.print(std::cout,-1, "SmWr");
	if(tperfLog & 0x08) traceTime(smWrTrace);
	if(tperfLog & 0x02) traceThread(smWrTrace);
	if(tperfLog & 0x01) traceStep(smWrTrace);

	if (tperfLog & 0x0b) std::cout<<"\nSmall Wr&tagDly("<<tperfSmDly<<") trace::"<<smWDlyTrace.size()<<" entries"<<std::endl;
	smWDlyStats.print(std::cout,-1,"SmWDly");
	if(tperfLog & 0x08) traceTime(smWDlyTrace);
	if(tperfLog & 0x02) traceThread(smWDlyTrace);
	if(tperfLog & 0x01) traceStep(smWDlyTrace);

	if (tperfLog & 0x0b) std::cout<<"\nSmall usDelay("<<tperfSmDly<<") trace::"<<smUDlyTrace.size()<<" entries"<<std::endl;
	smUDlyStats.print(std::cout,-1,"SmUDly");
	if(tperfLog & 0x08) traceTime(smUDlyTrace);
	if(tperfLog & 0x02) traceThread(smUDlyTrace);
	if(tperfLog & 0x01) traceStep(smUDlyTrace);

	return !err;
}

//-----------------------------------------------------------------------------------
namespace {
    class RegWaitThread : public Cosmos::BasicThread {

        Core::RegisterBus &_regBus;
        Cosmos::Mutex _mutex;
        bool _forceQuit;

        bool _waitReady;
        Cosmos::Mutex::WakeupCondition _wakeup;

		void Exec() {
            Core::HwAccess reg;
            reg.setRegisterBus(_regBus);

            Cosmos::Mutex::Lock wLock(_mutex);
            _waitReady = true;
            _wakeup.broadcast();
			while (!_forceQuit) {
                Core::HwStatus::TagPtr wTag = reg.getTag(100000);
                wLock.unlock();
                reg.waitForTag(wTag);
                wLock.lock();
			}
		}

	public:
		RegWaitThread(Core::RegisterBus &rbus): 
            BasicThread("RegWaitThread"), _regBus(rbus), _forceQuit(false), _waitReady(false) {
		}
		virtual ~RegWaitThread() {
			shutdown(5); // Assure shutdown prior to self deletion.
		}
		void kickIt() {
            startup();
        }
		bool cancelIt() {
            {   
                Cosmos::Mutex::Lock wLock(_mutex);
                Cosmos::MicroSecDelay tout(10000);
                while (!_waitReady && _wakeup.wait(_mutex, tout));
            }
            Cosmos::MicroSecDelay::wait(200000);
            return unitTestForceCancel();
        }
		void forceQuit() { _forceQuit = true; }

	private: // Disallow copies of any kind.
		RegWaitThread(const RegWaitThread&);
		RegWaitThread &operator=(const RegWaitThread&);
	};
}

void DbusValidation::Test_ThreadCancel() {
    Core::Resource evswRsrc("Slot30[0]");
    if (!evswRsrc.empty()) {
        std::cout<<" Starting cancelation test:"<<std::endl; 
        for(int i(20); --i > 0; ) {
            RegWaitThread testThread(evswRsrc.getRegisterBus());
            std::cout<<" ThreadCreated: "<<i<<std::endl;
            testThread.kickIt();
            std::cout<<" ThreadStarted: "<<testThread.getThreadId()<<std::endl;
            bool wasCancled(testThread.cancelIt());
            Cosmos::MicroSecDelay::wait(50000);
            std::cout<<" Cancelation state:"<<wasCancled<<" "<<testThread.isDone()<<std::endl;
            testThread.shutdown(5);
            std::cout<<" Thread deleted:"<<testThread.isRunning()<<std::endl;
        }
    }
    else 
        std::cout<<" No EVSW resources detected, cancelation test skipped"<<std::endl;
}

//-----------------------------------------------------------------------------------

int main(int argc, char*argv[])
{
	DbusValidation test(argc, argv);
	test.DoRun();
}
