#include "cosmlib/unit_test/UnitTest.h"
#include "cap/area/CapArea.h"
#include "cosmlib/file/FileUtil.h"
#include "instrument_generic/eeprom/Eeprom.h"
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/time/CpuTickTime.h"

#include <sstream>
#include <fstream>
#include <iomanip>

using namespace LTXC;

//----------------------------------------------------------------------------------
class DbusClient : public Cosmos::UnitTest
{
public:
	DbusClient(int argc, char *argv[]);
	~DbusClient() {};
	void Run();

	bool Test_CalDma(Cosmos::CapArea::Pointer);
	bool Test_2     (Cosmos::CapArea::Pointer);

private:
	bool processInput(int argc, char *argv[]);
	void printHelp();

	Cosmos::CapArea::Pointer cap;
	int displayAll;
	bool isSimMode;
};

//----------------------------------------------------------------------------------
DbusClient::DbusClient(int argc, char *argv[]):
	displayAll(0), isSimMode(false)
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
	else
		cap = Cosmos::CapArea::rootArea("");
}

bool DbusClient::processInput(int argc, char *argv[])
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
		else error = 1;
	}
	return (error);
}

void DbusClient::printHelp() {
	std::cout << std::endl
			  << " DbusClient [options]: "           << std::endl
			  << "  -pause       :: Pause with CIN for attaching debugger." << std::endl
			  << "  -displayall  :: Display all test info."                 << std::endl
			  << std::endl;
}

void DbusClient::Run()
{
	Cosmos::CapArea::Pointer rsrcCap(cap->getArea("TesterBus.Resource"));
	rsrcCap->setS("Name","PHX_THCTL");
	bool isEmpty;
	rsrcCap->getB("Empty",isEmpty);
	if (isEmpty) {
		std::cout<<"PHX_THCTL not available, skipping test."<<std::endl;
		return;
	}
	rsrcCap->getB("CAP.TesterBus.IsSimMode",isSimMode);

	Cosmos::CapArea::Pointer rItmCap(rsrcCap->getArea("FirstRsrcItem"));
	Cosmos::CapArea::Pointer instCap(rItmCap->getArea("Instrument"));
	std::string dispInfo;
	instCap->getS("Display", dispInfo);
	std::cout<<dispInfo<<std::endl
			 <<std::endl;

	UT_CONFIRM(Test_CalDma(instCap));
	UT_CONFIRM(Test_2(instCap));
}

namespace {
	void makePat(int patId, int eeSize, Cosmos::ArrayOfInt &buf) {
		int dsz = eeSize / 4;
		int msz = (1024 * 1024);
		if (dsz > msz) dsz = msz;
		buf.resize(dsz);
		patId <<= 24;
		for (int i(0); i < dsz; ++i)
			buf[i] = patId + i;
	}

	bool writeEep(int patId, Cosmos::CapArea::Pointer eep, const Cosmos::ConstArrayOfInt &wbuf) {
		Cosmos::CpuTickTime start;
		eep->setIarray("Data", 0, wbuf);
		double delta(Cosmos::CpuTickTime().time(start));
		std::string eeName;
		eep->getS("Name",eeName);
		std::cout<<" Wrote Eep:"<<eeName<<" Pattern "<<patId<<", "<<wbuf.size()
				 <<"words, Time= "<<Cosmos::SecondsValue(delta)<<std::endl;
		return false;
	}
	bool verifyEep(int patId, bool simMode, Cosmos::CapArea::Pointer eep, const Cosmos::ConstArrayOfInt &ebuf) {
		Cosmos::ArrayOfInt rbuf;
		Cosmos::CpuTickTime start;
		eep->getIarray("Data", rbuf, 0, ebuf.size());
		double delta(Cosmos::CpuTickTime().time(start));
		std::string eeName;
		eep->getS("Name",eeName);
		std::cout<<" Read  Eep:"<<eeName<<" Pattern "<<patId<<", "<<rbuf.size()
				 <<"words, Time= "<<Cosmos::SecondsValue(delta)<<std::endl;
		int esz(ebuf.size());
		if (rbuf.size() != esz) {
			std::cout<<"   Buffer len misMatch"<<esz<<"!="<<rbuf.size()<<std::endl;
			if (esz > rbuf.size())
				esz = rbuf.size();
		}
		int numErrs(0), ferr(-1);
		if (!simMode)
			for(int i(0); i < esz; ++i)
				if (rbuf[i] != ebuf[i]) {
					++numErrs;
					if (ferr < 0) ferr = i;
				}
		if (numErrs > 0)
			std::cout<<"   NumErrs "<<numErrs<<", First "<<ferr<<" "
					 <<std::hex<<rbuf[ferr]<<"!="<<ebuf[ferr]
					 <<std::dec<<std::endl;
		return numErrs != 0;
	}
}

bool DbusClient::Test_CalDma(Cosmos::CapArea::Pointer instCap)
{
	bool err(false);
	Cosmos::CapArea::Pointer calStore(instCap->getArea("CalStorage"));
	int eeSize;
	calStore->getI("Size",eeSize);

	instCap->setS("Select","seg1");
	Cosmos::CapArea::Pointer seg1Cap(instCap->getArea("RegisterBus"));

	std::cout<<"Testing CalEeprom DMA access & speed"<<std::endl;
	std::string ovSaved;
	seg1Cap->getS("CAP.CPI.RegBus.OverRide", ovSaved);
	seg1Cap->setS("CAP.CPI.RegBus.OverRide","RDMA,WDMA,SDMA,ADMA");

	int patId = 1; // valid Id's are 1,2,3
	std::cout<<" Pattern 1 load/verify with DMA disabled, origState: "<<ovSaved<<std::endl;
	Cosmos::ArrayOfInt buf1;
	makePat(patId,eeSize,buf1);
	err |= writeEep(patId,calStore,buf1);
	err |= verifyEep(patId,isSimMode,calStore,buf1);

	std::cout<<" Pattern 1 verify with DMA enabled:"<<std::endl;
	seg1Cap->setS("CAP.CPI.RegBus.Enable","RDMA,WDMA,SDMA,ADMA");
	err |= verifyEep(patId,isSimMode,calStore,buf1);

	patId = 2; // valid Id's are 1,2,3
	std::cout<<" Pattern 2 load / verify with DMA enabled:"<<std::endl;
	Cosmos::ArrayOfInt buf2;
	makePat(patId,eeSize,buf2);
	err |= writeEep(patId,calStore,buf2);
	err |= verifyEep(patId,isSimMode,calStore,buf2);

	seg1Cap->setS("CAP.CPI.RegBus.OverRide",ovSaved);

	return !err;
}

bool DbusClient::Test_2(Cosmos::CapArea::Pointer instCap)
{
	bool err(false);
	return !err;
}

int main(int argc, char*argv[])
{
	DbusClient test(argc, argv);
	test.DoRun();
}
